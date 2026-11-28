import Nonagon.Melody

namespace Nonagon

open DSP.Codegen

structure Playhead (R : Type) where
  tick : GlobalTick
  fraction : R

/-- The phase is absolute modulated time, in global cycles. -/
def playheadAt {R : Type} [Ring R] [LinearOrder R] [FloorRing R]
    (time : TimeConfig) (phase : R) : Playhead R :=
  let position := phase * ((time.period globalLoop).val : R)
  let tick := Int.floor position
  ⟨tick, position - (tick : R)⟩

def maxViewTicks : Nat := 256

/-- `none` means the repeat exceeds the view budget or has no finite repeat under the view policy. -/
abbrev ViewPeriod := Option {ticks : Nat // 0 < ticks ∧ ticks ≤ maxViewTicks}

private def withinBudget (ticks : Nat) : ViewPeriod :=
  if h : 0 < ticks ∧ ticks ≤ maxViewTicks then some ⟨ticks, h⟩ else none

private def singleTick : ViewPeriod := some ⟨1, by decide⟩

private def cappedProduct (left right : Nat) (leftPos : 0 < left) (rightPos : 0 < right) :
    ViewPeriod :=
  let limit := Index.divNat maxViewTicks right rightPos
  if within : left ≤ limit then
    have bound : left * right ≤ maxViewTicks :=
      (Nat.mul_le_mul_right right within).trans (Nat.div_mul_le_self ..)
    some ⟨Index.mulNat left right (bound.trans_lt (by decide)), Nat.mul_pos leftPos rightPos, bound⟩
  else none

private def cappedLcm (first second : ViewPeriod) : ViewPeriod :=
  match first, second with
  | some first, some second =>
    have gcdPos := Nat.gcd_pos_of_pos_left second.val first.property.1
    have gcdLe := Nat.gcd_le_left second.val first.property.1
    let gcd := Index.gcdNat first.val second.val (gcdLe.trans_lt (first.property.2.trans_lt (by decide)))
    let factor := Index.divNat first.val gcd gcdPos
    cappedProduct factor second.val (Nat.div_pos gcdLe gcdPos) second.property.1
  | _, _ => none

private def jointPeriod (gates : Rhythm 16) (count : Fin (maxViewTicks + 1))
    (countPos : 0 < count.val) : Nat :=
  have productFits : gates.length * count.val < 2 ^ 64 := by
    have countLe : count.val ≤ maxViewTicks := Nat.le_of_lt_succ count.isLt
    have gatesLe : gates.length ≤ 16 := gates.size.property.2
    exact (Nat.mul_le_mul gatesLe countLe).trans_lt (by decide)
  let gcd := Index.gcdNat gates.length count.val
    ((Nat.gcd_le_left _ gates.size.property.1).trans_lt
      (gates.size.property.2.trans_lt (by decide)))
  Index.divNat (Index.mulNat gates.length count.val productFits) gcd
    (Nat.gcd_pos_of_pos_right _ countPos)

private def rhythmGate (rhythm : Rhythm 16) (slot : Nat) : Bool :=
  let wrapped := Index.modNat slot rhythm.length rhythm.size.property.1
  rhythm.gate ⟨wrapped, (Nat.mod_lt _ rhythm.size.property.1).trans_le rhythm.size.property.2⟩

private def smaller (first second : Nat) : Nat := if first < second then first else second

def loopPeriod (time : TimeConfig) (loop : Loop) : ViewPeriod :=
  let period := time.period loop
  let rhythm := time.rhythm loop
  let resetCount := (resetCycleCount period (rhythm.reset.map time.period)).val
  let size := rhythm.gates.length
  let cycles := if resetCount == 0 then size else resetCount
  let firstGate := rhythm.gates.gate 0
  let constant := Fin.foldl (smaller cycles size)
    (fun all slot => all && rhythm.gates.gate ⟨slot.val, by
      have sizeLe : size ≤ 16 := rhythm.gates.size.property.2
      have slotLt := slot.isLt
      unfold smaller at slotLt
      split at slotLt <;> omega⟩ == firstGate) true
  if constant then singleTick
  else
    let candidates := smaller cycles (Index.divNat maxViewTicks period.val period.property.1)
    have candidatesLe : candidates ≤ maxViewTicks := by
      have divLe : Index.divNat maxViewTicks period.val period.property.1 ≤ maxViewTicks :=
        Nat.div_le_self maxViewTicks period.val
      unfold candidates smaller
      split <;> exact by omega
    Fin.foldl candidates (fun result candidate =>
      if result.isSome then result
      else
        let count := Index.addFin candidate.val 1 (maxViewTicks + 1) (by
          have := candidate.isLt
          omega)
        have positive : 0 < count.val := by simp [count]
        if Index.modNat cycles count.val positive == 0 then
          -- The stored and candidate rhythms repeat together after their joint period.
          let checks := smaller cycles (jointPeriod rhythm.gates count positive)
          let repeats := Fin.foldl checks (fun all slot =>
            all && (slot.val < count.val || rhythmGate rhythm.gates slot.val ==
              rhythmGate rhythm.gates (Index.modNat slot.val count.val positive))) true
          if repeats then cappedProduct period.val count.val period.property.1 positive else none
        else none) none

def arpPeriod {R : Type} [Zero R] [BEq R] (time : TimeConfig) (arp : ArpConfig R)
    (visible : Voice → Bool) : ViewPeriod :=
  let zeroPages := Fin.foldl 9
    (fun all voice => all && (!visible voice || (arp.settings voice).pageInterval == 0)) true
  Fin.foldl 9 (fun result voice =>
    if visible voice then
      match clockSelect arp voice with
      | none => result
      | some clock =>
        let clockPeriod := time.period clock
        let resetPeriod := (resetSelect arp voice).map time.period
        let resetCount := (resetCycleCount clockPeriod resetPeriod).val
        let rhythm := (arp.settings voice).rhythm
        let period :=
          if resetCount > 0 && (!zeroPages || Index.modNat resetCount rhythm.length rhythm.size.property.1 != 0) then
            resetPeriod.bind (fun p => withinBudget p.val)
          else if zeroPages then
            cappedProduct clockPeriod.val rhythm.length clockPeriod.property.1 rhythm.size.property.1
          else none
        cappedLcm result period
    else result) singleTick

private def isSingleTick (period : ViewPeriod) : Bool :=
  match period with
  | some period => period.val == 1
  | none => false

def viewPeriod {R : Type} [Zero R] [BEq R] (time : TimeConfig) (arp : ArpConfig R) (lens : Lens)
    (visible : Voice → Bool) : ViewPeriod :=
  let periods : Vector ViewPeriod 6 :=
    Vector.ofFn (fun loop => if lens.getLsb loop then loopPeriod time loop else singleTick)
  let combine := fun (reduce : Loop → Bool) =>
    Fin.foldl 6 (fun result loop =>
      let period := periods.get loop
      cappedLcm result (if reduce loop && !isSingleTick period
        then withinBudget (time.period loop).val else period)) singleTick
  let readPeriod := combine (fun _ => false)
  let fullPeriod := cappedLcm readPeriod (arpPeriod time arp visible)
  if fullPeriod.isSome then fullPeriod
  else
    -- Drop the arp first, then reduce gate rhythms to clock periods in loop order.
    Fin.foldl 6 (fun result loop =>
      if result.isSome || isSingleTick (periods.get loop) then result
      else combine (fun reduced => reduced.val ≤ loop.val)) readPeriod

structure TickWindow where
  start : GlobalTick
  length : Nat
  deriving DecidableEq, Repr

abbrev WindowTick := {tick : GlobalTick //
  -(2 ^ 63 : Int) + (maxViewTicks : Int) ≤ tick ∧ tick ≤ (2 ^ 63 : Int) - 1 - (maxViewTicks : Int)}

structure ViewWindow where
  start : GlobalTick
  endExclusive : GlobalTick
  alignedPeriod : ViewPeriod
  deriving DecidableEq, Repr

private theorem windowBounds_fits (tick : WindowTick) (offset length : Int)
    (offsetLo : 0 ≤ offset) (offsetLe : offset ≤ length) (lengthLe : length ≤ (maxViewTicks : Int)) :
    Index.Fits (tick.val - offset) ∧ Index.Fits (tick.val - offset + length) := by
  have startLo : -(2 ^ 63 : Int) ≤ tick.val - offset := by
    have h := sub_le_sub tick.property.1 (offsetLe.trans lengthLe)
    simpa only [add_sub_cancel_right] using h
  have startLeEnd : tick.val - offset ≤ tick.val - offset + length :=
    Int.le_add_of_nonneg_right (offsetLo.trans offsetLe)
  have endLe : tick.val - offset + length ≤ (2 ^ 63 : Int) - 1 := calc
    _ ≤ tick.val + (maxViewTicks : Int) := add_le_add (Int.sub_le_self _ offsetLo) lengthLe
    _ ≤ (2 ^ 63 : Int) - 1 := by
      simpa only [sub_add_cancel] using
        add_le_add tick.property.2 (le_refl (maxViewTicks : Int))
  have endHi : tick.val - offset + length < 2 ^ 63 := endLe.trans_lt (by decide)
  exact ⟨⟨startLo, startLeEnd.trans_lt endHi⟩, ⟨startLo.trans startLeEnd, endHi⟩⟩

def windowAt (tick : WindowTick) (period : ViewPeriod) : ViewWindow :=
  match period with
  | some p =>
    let length := Index.ofNat p.val (by
      have bounded : p.val ≤ 256 := p.property.2
      change -(2 ^ 63 : Int) ≤ (p.val : Int) ∧ (p.val : Int) < 2 ^ 63
      omega)
    have positive : 0 < length := by
      change 0 < (p.val : Int)
      have := p.property.1
      omega
    let offset := Index.floorMod tick.val length positive
    have offsetLo : 0 ≤ offset := Int.emod_nonneg tick.val (Int.ne_of_gt positive)
    have offsetHi : offset < length := Int.emod_lt_of_pos tick.val positive
    have lengthLe : length ≤ (maxViewTicks : Int) := by
      change (p.val : Int) ≤ (maxViewTicks : Int)
      exact_mod_cast p.property.2
    have bounds := windowBounds_fits tick offset length offsetLo offsetHi.le lengthLe
    let start := Index.sub tick.val offset bounds.1
    let endExclusive := Index.add start length bounds.2
    ⟨start, endExclusive, some p⟩
  | none =>
    let half := Index.ofNat (maxViewTicks / 2) (by unfold Index.Fits; decide)
    have bounds := windowBounds_fits tick half (2 * half) (by decide) (by decide) (by decide)
    ⟨Index.sub tick.val half bounds.1,
     Index.add tick.val half (by
      simpa only [two_mul, ← add_assoc, sub_add_cancel] using bounds.2), none⟩

def sampleWindow {R : Type} (melody : Melody R) (window : TickWindow) : Array (VoicePoint R) :=
  Array.ofFn (fun i : Fin window.length => melody (window.start + (i.val : Int)))

/-- Identify the occurrence of the held motive, including rests crossing a reset. -/
def motiveAt {R : Type} (config : NonagonConfig R) (voice : Voice)
    (tick : ClockTick arpHistory) (clock : ClockPoint) : Int × Int :=
  if (clockSelect config.arp voice).isNone then (0, 0)
  else
    let settings := config.arp.settings voice
    let held := forwardCoordinates settings clock
    let occurrence := match resetSelect config.arp voice with
      | some reset =>
        if clock.reset.val > 0 then
          let period := config.time.period reset
          let cycle := DSP.Codegen.Index.floorDiv tick.val period.toInt period.toInt_pos
          let current := coordinates settings clock.position.val
          if held.motivePosition > current.motivePosition ||
              (held.motivePosition == current.motivePosition && held.rhythmSlot.val > current.rhythmSlot.val)
          then DSP.Codegen.Index.sub cycle 1 (by
            have bounds := ClockTick.divided_fits period.toInt_pos tick
            change ClockTick.Fits arpHistory cycle at bounds
            have lower := bounds.1
            have upper := bounds.2
            unfold arpHistory at lower
            unfold DSP.Codegen.Index.Fits
            omega)
          else cycle
        else 0
      | none => 0
    (occurrence, held.motivePosition)

end Nonagon
