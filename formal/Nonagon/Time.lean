import Lean.Elab.Tactic.Omega
import Mathlib.Data.Nat.GCD.Basic

namespace Nonagon

abbrev Voice := Fin 9
abbrev Trio := Fin 3
abbrev Loop := Fin 6
abbrev GlobalTick := Int
abbrev TimeSlice := BitVec 6
abbrev Lens := BitVec 6
abbrev PeriodTicks := {ticks : Nat // 0 < ticks}

def globalLoop : Loop := 5

def trioOf (voice : Voice) : Trio :=
  ⟨voice.val / 3, by have := voice.isLt; omega⟩

structure Rhythm (capacity : Nat) where
  length : Nat
  lengthPositive : 0 < length
  lengthFits : length ≤ capacity
  gate : Fin capacity → Bool

def Rhythm.slot {capacity : Nat} (rhythm : Rhythm capacity) (position : Int) : Fin capacity :=
  have positive : 0 < (rhythm.length : Int) := by have := rhythm.lengthPositive; omega
  have lower := Int.emod_nonneg position (by omega : (rhythm.length : Int) ≠ 0)
  have upper := Int.emod_lt_of_pos position positive
  ⟨(position % (rhythm.length : Int)).toNat, by have := rhythm.lengthFits; omega⟩

def Rhythm.gateAt {capacity : Nat} (rhythm : Rhythm capacity) (position : Int) : Bool :=
  rhythm.gate (rhythm.slot position)

structure LoopRhythm where
  gates : Rhythm 16
  reset : Option Loop

structure TimeConfig where
  period : Loop → PeriodTicks
  rhythm : Loop → LoopRhythm

private def TimeConfig.includeLoopPeriod (time : TimeConfig) (includeLoop : Loop → Bool)
    (width : PeriodTicks) (loop : Loop) : PeriodTicks :=
  if includeLoop loop then
    ⟨Nat.gcd width.val (time.period loop).val, Nat.gcd_pos_of_pos_left _ width.property⟩
  else width

/-- The width in ticks of the lattice shared by the selected loops and the global loop. -/
def TimeConfig.cellWidth (time : TimeConfig) (includeLoop : Loop → Bool) : PeriodTicks :=
  (List.finRange 6).foldl (time.includeLoopPeriod includeLoop) (time.period globalLoop)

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
      · simpa [TimeConfig.includeLoopPeriod, included] using
          Nat.dvd_gcd seed (Nat.gcd_dvd_right all.val (time.period loop).val)
      · simpa [TimeConfig.includeLoopPeriod, included] using seed
  exact fold_dvd _ _ _ (dvd_refl _)

structure ClockPoint where
  position : Int
  resetCycleCount : Nat
  deriving DecidableEq, Repr

structure TimePoint where
  tick : GlobalTick
  timeSlice : TimeSlice
  clockPosition : Int
  resetCycleCount : Nat
  deriving DecidableEq, Repr

/-- A zero count means the clock runs without a valid reset. -/
def resetCycleCount (period : PeriodTicks) (reset : Option PeriodTicks) : Nat :=
  match reset with
  | some reset => if reset.val % period.val == 0 then reset.val / period.val else 0
  | none => 0

def clockPoint (period : PeriodTicks) (reset : Option PeriodTicks) (tick : GlobalTick) : ClockPoint :=
  let position := tick / (period.val : Int)
  let count := resetCycleCount period reset
  ⟨if count == 0 then position else position % (count : Int), count⟩

def timeSliceOf (active : Loop → Bool) : TimeSlice :=
  (List.finRange 6).foldl (fun bits loop =>
    if active loop then bits ||| ((1 : BitVec 6) <<< loop.val) else bits) 0

def timeSliceAt (time : TimeConfig) (tick : GlobalTick) : TimeSlice :=
  timeSliceOf fun loop =>
    let rhythm := time.rhythm loop
    let clock := clockPoint (time.period loop) (rhythm.reset.map time.period) tick
    rhythm.gates.gateAt clock.position

def timePoint (time : TimeConfig) (tick : GlobalTick) (clock reset : Option Loop) : TimePoint :=
  let clock := match clock with
    | some loop => clockPoint (time.period loop) (reset.map time.period) tick
    | none => ⟨0, 0⟩
  ⟨tick, timeSliceAt time tick, clock.position, clock.resetCycleCount⟩

end Nonagon
