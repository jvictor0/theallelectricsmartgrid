import DSP.Codegen.Index
import Lean.Elab.Tactic.Omega
import Mathlib.Data.Nat.GCD.Basic

namespace Nonagon

open DSP.Codegen

abbrev Voice := Fin 9
abbrev Trio := Fin 3
abbrev Loop := Fin 6
abbrev GlobalTick := Int

def arpHistory : Nat := 15

abbrev ClockTick.Fits (history : Nat) (tick : Int) : Prop :=
  -(2 ^ 63 : Int) + (history : Int) ≤ tick ∧ tick < 2 ^ 63
/-- A signed tick with room to look back by the stated number of ticks. -/
abbrev ClockTick (history : Nat := 0) :=
  {tick : GlobalTick // ClockTick.Fits history tick}

def ClockTick.weaken {history reserve : Nat} (tick : ClockTick history) (covered : reserve ≤ history) :
    ClockTick reserve :=
  ⟨tick.val, ⟨by have := tick.property.1; change -(2 ^ 63 : Int) + (reserve : Int) ≤ tick.val; omega,
    tick.property.2⟩⟩

/-- Arbitrary view and phase queries enter the same signed lattice as playback. -/
def ClockTick.forQuery (tick : GlobalTick) : ClockTick arpHistory :=
  let lo : Int := -(2 ^ 63) + (arpHistory : Int)
  let hi : Int := 2 ^ 63 - 1
  let limited := max lo (min hi tick)
  have upper : limited ≤ hi := Int.max_le.mpr ⟨by decide, Int.min_le_left ..⟩
  ⟨limited, ⟨Int.le_max_left .., Int.lt_of_le_of_lt upper (by decide)⟩⟩
abbrev TimeSlice := BitVec 6
abbrev Lens := BitVec 6
abbrev PeriodTicks := {ticks : Nat // 0 < ticks ∧ ticks < 2 ^ 63 - arpHistory}

def PeriodTicks.toInt (period : PeriodTicks) : Int :=
  DSP.Codegen.Index.ofNat period.val (by
    change -(2 ^ 63 : Int) ≤ (period.val : Int) ∧ (period.val : Int) < 2 ^ 63
    have bound : period.val < 2 ^ 63 := lt_of_lt_of_le period.property.2 (Nat.sub_le ..)
    exact ⟨by omega, by exact_mod_cast bound⟩)

theorem PeriodTicks.toInt_pos (period : PeriodTicks) : 0 < period.toInt := by
  change 0 < (period.val : Int)
  exact_mod_cast period.property.1

def globalLoop : Loop := 5

def trioOf (voice : Voice) : Trio :=
  ⟨Index.divNat voice.val 3 (by decide), by
    unfold Index.divNat
    have := voice.isLt
    omega⟩

def voiceLane (voice : Voice) : Fin 3 :=
  ⟨Index.modNat voice.val 3 (by decide), Nat.mod_lt _ (by decide)⟩

structure Rhythm (capacity : Nat) where
  size : {length : Nat // 0 < length ∧ length ≤ capacity}
  gate : Fin capacity → Bool

def Rhythm.length {capacity : Nat} (rhythm : Rhythm capacity) : Nat := rhythm.size.val

def Rhythm.lengthInt {capacity : Nat} (rhythm : Rhythm capacity) (fits : capacity < 2 ^ 63) : Int :=
  Index.ofNat rhythm.length (by
    have bounded := rhythm.size.property.2
    change rhythm.length ≤ capacity at bounded
    change Index.Fits (rhythm.length : Int)
    unfold Index.Fits
    omega)

theorem Rhythm.lengthInt_pos {capacity : Nat} (rhythm : Rhythm capacity)
    (fits : capacity < 2 ^ 63) : 0 < rhythm.lengthInt fits := by
  have positive := rhythm.size.property.1
  change 0 < (rhythm.size.val : Int)
  omega

def Rhythm.slot {capacity : Nat} (rhythm : Rhythm capacity) (position : Int)
    (fits : capacity < 2 ^ 63) : Fin capacity :=
  let divisor := rhythm.lengthInt fits
  have positive := rhythm.lengthInt_pos fits
  let slot := Index.floorMod position divisor positive
  have lower : 0 ≤ slot := Int.emod_nonneg _ (Int.ne_of_gt positive)
  have upper : slot < divisor := Int.emod_lt_of_pos _ positive
  ⟨Index.toNat slot lower, by
    unfold Index.toNat
    have bounded := rhythm.size.property.2
    change slot < (rhythm.size.val : Int) at upper
    omega⟩

def Rhythm.gateAt {capacity : Nat} (rhythm : Rhythm capacity) (position : Int)
    (fits : capacity < 2 ^ 63) : Bool :=
  rhythm.gate (rhythm.slot position fits)

structure LoopRhythm where
  gates : Rhythm 16
  reset : Option Loop

structure TimeConfig where
  period : Loop → PeriodTicks
  rhythm : Loop → LoopRhythm

private def TimeConfig.includeLoopPeriod (time : TimeConfig) (includeLoop : Loop → Bool)
    (width : PeriodTicks) (loop : Loop) : PeriodTicks :=
  if includeLoop loop then
    ⟨Index.gcdNat width.val (time.period loop).val (by
      have bounds := width.property
      have fits := Nat.gcd_le_left (time.period loop).val bounds.1
      omega),
      Nat.gcd_pos_of_pos_left _ width.property.1,
      Nat.lt_of_le_of_lt (Nat.gcd_le_left _ width.property.1) width.property.2⟩
  else width

/-- The width in ticks of the lattice shared by the selected loops and the global loop. -/
def TimeConfig.cellWidth (time : TimeConfig) (includeLoop : Loop → Bool) : PeriodTicks :=
  Fin.foldl 6 (time.includeLoopPeriod includeLoop) (time.period globalLoop)

theorem TimeConfig.cellWidth_le_globalPeriod (time : TimeConfig) (includeLoop : Loop → Bool) :
    (time.cellWidth includeLoop).val ≤ (time.period globalLoop).val := by
  have fold_le (loops : List Loop) (width : PeriodTicks) :
      (loops.foldl (time.includeLoopPeriod includeLoop) width).val ≤ width.val := by
    induction loops generalizing width with
    | nil => exact Nat.le_refl _
    | cons loop rest ih =>
      apply Nat.le_trans (ih (time.includeLoopPeriod includeLoop width loop))
      unfold TimeConfig.includeLoopPeriod
      split
      · exact Nat.gcd_le_left _ width.property.1
      · exact Nat.le_refl _
  simpa [cellWidth, Fin.foldl_eq_finRange_foldl] using
    fold_le (List.finRange 6) (time.period globalLoop)

/-- The common grid for all loop crossings, including crossings in different trios. -/
def TimeConfig.globalCellWidth (time : TimeConfig) : PeriodTicks := time.cellWidth (fun _ => true)

theorem TimeConfig.globalCellWidth_dvd_cellWidth (time : TimeConfig) (includeLoop : Loop → Bool) :
    time.globalCellWidth.val ∣ (time.cellWidth includeLoop).val := by
  have fold_dvd (loops : List Loop) (all selected : PeriodTicks) (h : all.val ∣ selected.val) :
      (loops.foldl (time.includeLoopPeriod (fun _ => true)) all).val ∣
        (loops.foldl (time.includeLoopPeriod includeLoop) selected).val := by
    induction loops generalizing all selected with
    | nil => exact h
    | cons loop rest ih =>
      apply ih
      have seed := (Nat.gcd_dvd_left all.val (time.period loop).val).trans h
      by_cases included : includeLoop loop = true
      · simpa [TimeConfig.includeLoopPeriod, Index.gcdNat, included] using
          Nat.dvd_gcd seed (Nat.gcd_dvd_right all.val (time.period loop).val)
      · simpa [TimeConfig.includeLoopPeriod, Index.gcdNat, included] using seed
  simpa [globalCellWidth, cellWidth, Fin.foldl_eq_finRange_foldl] using
    fold_dvd (List.finRange 6) (time.period globalLoop) (time.period globalLoop) (dvd_refl _)

theorem TimeConfig.globalCellWidth_dvd_period (time : TimeConfig) (loop : Loop) :
    time.globalCellWidth.val ∣ (time.period loop).val := by
  have fold_dvd (loops : List Loop) (start : PeriodTicks) :
      let result := loops.foldl (time.includeLoopPeriod (fun _ => true)) start
      result.val ∣ start.val ∧ ∀ loop ∈ loops, result.val ∣ (time.period loop).val := by
    induction loops generalizing start with
    | nil => simp
    | cons head tail ih =>
      let next := time.includeLoopPeriod (fun _ => true) start head
      have h := ih next
      have first : next.val ∣ start.val := Nat.gcd_dvd_left _ _
      have second : next.val ∣ (time.period head).val := Nat.gcd_dvd_right _ _
      refine ⟨h.1.trans first, fun loop member => ?_⟩
      rcases List.mem_cons.mp member with rfl | member
      · exact h.1.trans second
      · exact h.2 loop member
  simpa only [globalCellWidth, cellWidth, Fin.foldl_eq_finRange_foldl] using
    (fold_dvd (List.finRange 6) (time.period globalLoop)).2 loop (by simp)

abbrev ResetCycles := {count : Nat // count < 2 ^ 63}

structure ClockPoint where
  reset : ResetCycles
  position : ClockTick arpHistory

structure TimePoint where
  tick : GlobalTick
  timeSlice : TimeSlice
  clock : ClockPoint

def TimePoint.clockPosition (point : TimePoint) : Int := point.clock.position.val

def TimePoint.resetCycleCount (point : TimePoint) : Nat := point.clock.reset.val

/-- A zero count means the clock runs without a valid reset. -/
def resetCycleCount (period : PeriodTicks) (reset : Option PeriodTicks) : ResetCycles :=
  match reset with
  | some reset =>
    if Index.modNat reset.val period.val period.property.1 == 0 then
      ⟨Index.divNat reset.val period.val period.property.1, Nat.lt_of_le_of_lt (Nat.div_le_self ..)
        (lt_of_lt_of_le reset.property.2 (Nat.sub_le ..))⟩
    else ⟨0, by decide⟩
  | none => ⟨0, by decide⟩

theorem ClockTick.divided_fits {period : Int} (positive : 0 < period) (tick : ClockTick arpHistory) :
    ClockTick.Fits arpHistory (tick.val / period) := by
  have oneLe : 1 ≤ period := by omega
  refine ⟨(Int.le_ediv_iff_mul_le positive).mpr ?_, (Int.ediv_lt_iff_lt_mul positive).mpr ?_⟩
  · have h : -(2 ^ 63 : Int) + (arpHistory : Int) ≤ 0 := by decide
    have scaled : (-(2 ^ 63 : Int) + (arpHistory : Int)) * period ≤
        -(2 ^ 63 : Int) + (arpHistory : Int) := by
      simpa using Int.mul_le_mul_of_nonpos_left h oneLe
    exact Int.le_trans scaled tick.property.1
  · have scaled : (2 ^ 63 : Int) ≤ 2 ^ 63 * period := by
      simpa using Int.mul_le_mul_of_nonneg_left oneLe (by decide : (0 : Int) ≤ 2 ^ 63)
    exact Int.lt_of_lt_of_le tick.property.2 scaled

def ResetCycles.toInt (count : ResetCycles) : Int :=
  DSP.Codegen.Index.ofNat count.val (by
    change -(2 ^ 63 : Int) ≤ (count.val : Int) ∧ (count.val : Int) < 2 ^ 63
    exact ⟨by omega, by exact_mod_cast count.property⟩)

def clockPoint (period : PeriodTicks) (reset : Option PeriodTicks) (tick : ClockTick arpHistory) :
    ClockPoint :=
  let position := DSP.Codegen.Index.floorDiv tick.val period.toInt period.toInt_pos
  let count := resetCycleCount period reset
  if positive : 0 < count.val then
    have cp : 0 < count.toInt := by
      change 0 < (count.val : Int)
      omega
    let wrapped := Index.floorMod position count.toInt cp
    have lower : 0 ≤ wrapped := Int.emod_nonneg _ (Int.ne_of_gt cp)
    have upper : wrapped < count.toInt := Int.emod_lt_of_pos _ cp
    have countFits : count.toInt < 2 ^ 63 := by
      change (count.val : Int) < 2 ^ 63
      exact_mod_cast count.property
    ⟨count, ⟨wrapped, ⟨Int.le_trans (by decide) lower, Int.lt_trans upper countFits⟩⟩⟩
  else
    ⟨count, ⟨position, ClockTick.divided_fits period.toInt_pos tick⟩⟩

def timeSliceOf (active : Loop → Bool) : TimeSlice :=
  Fin.foldl 6 (fun bits loop =>
    if active loop then bits ||| ((1 : BitVec 6) <<< loop.val) else bits) 0

def timeSliceAt (time : TimeConfig) (tick : ClockTick arpHistory) : TimeSlice :=
  timeSliceOf fun loop =>
    let rhythm := time.rhythm loop
    let clock := clockPoint (time.period loop) (rhythm.reset.map time.period) tick
    rhythm.gates.gateAt clock.position.val (by decide)

def ClockPoint.zero : ClockPoint := ⟨⟨0, by decide⟩, ⟨0, by decide⟩⟩

def selectedClockPoint (time : TimeConfig) (tick : ClockTick arpHistory)
    (clock reset : Option Loop) : ClockPoint :=
  match clock with
  | some loop => clockPoint (time.period loop) (reset.map time.period) tick
  | none => .zero

def timePoint (time : TimeConfig) (tick : ClockTick arpHistory) (clock reset : Option Loop) : TimePoint :=
  ⟨tick.val, timeSliceAt time tick, selectedClockPoint time tick clock reset⟩

end Nonagon
