import DSP.AHD.Playback
import Nonagon.Processor

namespace Nonagon
open DSP.Codegen

private def largestOffset : Int := Index.ofNat 9223372036854775807 (by
  unfold Index.Fits
  decide)

private def smallestOffset : Int := Index.sub 0 largestOffset (by
  unfold Index.Fits
  decide)

/-- A recovery source can only be at or before the crossed edge. Reject a
lookback outside the signed clock domain, including the arp's history. -/
def recoverySource (crossing : VoiceCellCrossing) (width : PeriodTicks) (offset : Int) :
    Option (ClockTick (arpHistory + 1)) :=
  let w := width.toInt
  let earliest := Index.add smallestOffset (arpHistory : Int) (by unfold Index.Fits; decide)
  have earliestEq : -(2 ^ 63 : Int) + ((arpHistory + 1 : Nat) : Int) = earliest := by decide
  let limit := Index.floorDiv largestOffset w width.toInt_pos
  let minOffset := Index.sub 0 limit (by
    have lo := Int.ediv_nonneg (show (0 : Int) ≤ 2 ^ 63 - 1 by decide) width.toInt_pos.le
    have hi := Int.ediv_le_self (a := (2 ^ 63 - 1 : Int)) w (by decide)
    change -(2 ^ 63 : Int) ≤ 0 - (2 ^ 63 - 1) / w ∧ 0 - (2 ^ 63 - 1) / w < 2 ^ 63
    rw [zero_sub]
    exact ⟨(show -(2 ^ 63 : Int) ≤ -(2 ^ 63 - 1) by decide).trans (neg_le_neg hi),
      (neg_nonpos.mpr lo).trans_lt (by decide)⟩)
  if offsetLo : minOffset ≤ offset then
    if offsetHi : offset ≤ 0 then
      have distanceLo : -(2 ^ 63 - 1 : Int) ≤ offset * w := by
        have bound : (2 ^ 63 - 1) / w * w ≤ 2 ^ 63 - 1 :=
          Int.ediv_mul_le _ width.toInt_pos.ne'
        have h := Int.mul_le_mul_of_nonneg_right offsetLo (show 0 ≤ w from width.toInt_pos.le)
        change (0 - (2 ^ 63 - 1) / w) * w ≤ offset * w at h
        rw [zero_sub, Int.neg_mul] at h
        exact (neg_le_neg bound).trans h
      have distanceHi : offset * w ≤ 0 :=
        Int.mul_nonpos_of_nonpos_of_nonneg offsetHi width.toInt_pos.le
      let distance := Index.mul offset w
        ⟨(show -(2 ^ 63 : Int) ≤ -(2 ^ 63 - 1) by decide).trans distanceLo,
          distanceHi.trans_lt (by decide)⟩
      let minimum := if low : crossing.tick.val ≤ (arpHistory : Int) then
        Index.sub earliest crossing.tick.val (by
          have bound : -(2 ^ 63 : Int) + 1 ≤ crossing.tick.val := crossing.tick.property.1
          refine ⟨?_, ?_⟩
          · exact (show -(2 ^ 63 : Int) ≤ earliest - (arpHistory : Int) by decide).trans
              (sub_le_sub_left low earliest)
          · exact (sub_le_sub_left bound earliest).trans_lt (by decide))
      else smallestOffset
      if room : minimum ≤ distance then
        have lower : earliest ≤ crossing.tick.val + distance := by
          unfold minimum at room
          split at room
          · change earliest - crossing.tick.val ≤ distance at room
            simpa only [add_comm] using sub_le_iff_le_add.mp room
          · rename_i high
            have high : (arpHistory : Int) ≤ crossing.tick.val := (le_of_not_ge high)
            exact (show earliest = (arpHistory : Int) + smallestOffset by decide).le.trans
              (add_le_add high room)
        have upper := crossing.tick.property.2
        have hi : crossing.tick.val + distance < 2 ^ 63 :=
          (add_le_of_nonpos_right (show distance ≤ 0 from distanceHi)).trans_lt upper
        some ⟨Index.add crossing.tick.val distance ⟨by
          exact (show -(2 ^ 63 : Int) ≤ earliest by decide).trans lower, hi⟩,
          ⟨earliestEq.le.trans lower, hi⟩⟩
      else none
    else none
  else none

theorem recoverySource_tick (crossing : VoiceCellCrossing) (width : PeriodTicks)
    (offset : Int) (source : ClockTick (arpHistory + 1))
    (found : recoverySource crossing width offset = some source) :
    source.val = crossing.tick.val + offset * width.toInt := by
  dsimp only [recoverySource] at found
  split at found <;> try contradiction
  split at found <;> try contradiction
  split at found
  all_goals split at found <;> try contradiction
  all_goals
    obtain rfl := Option.some.inj found
    rfl

/-- Every candidate in the supported lookback and clock domains is returned. -/
theorem recoverySource_exists (crossing : VoiceCellCrossing) (width : PeriodTicks)
    (offset : Int) (nonpos : offset ≤ 0)
    (distanceFits : -(2 ^ 63 - 1 : Int) ≤ offset * width.toInt)
    (sourceFits : ClockTick.Fits (arpHistory + 1)
      (crossing.tick.val + offset * width.toInt)) :
    ∃ source, recoverySource crossing width offset = some source := by
  have lower : -(largestOffset / width.toInt) ≤ offset := by
    rw [neg_le]
    apply (Int.le_ediv_iff_mul_le width.toInt_pos).mpr
    rw [Int.neg_mul]
    exact neg_le.mp distanceFits
  dsimp only [recoverySource]
  have range : 0 - largestOffset / width.toInt ≤ offset := by simpa only [zero_sub] using lower
  split <;> try exact False.elim (by rename_i h; exact h range)
  split
  all_goals
    split
    · exact ⟨_, rfl⟩
    · rename_i noRoom
      exfalso
      apply noRoom
      first
      | exact distanceFits
      | change (-(2 ^ 63 : Int) + ((arpHistory + 1 : Nat) : Int)) - crossing.tick.val ≤
          offset * width.toInt
        exact sub_le_iff_le_add'.mpr sourceFits.1

/-- A forward forecast owns the lower edge of the entered cell. A backward
forecast owns its upper edge. The offset is in voice cells from the crossing. -/
def recoveryOffset {R : Type} [SelectorMath R] (entered : CellDirection)
    (forward : Bool) (phaseWidth duration : R) : Option Int :=
  let lower : R := if entered == .forward then (0 : Nat) else -((1 : Nat) : R)
  let one : R := (1 : Nat)
  if forward then
    let offset := SelectorMath.floorInt (-(lower - duration / phaseWidth))
    if fits : smallestOffset ≤ offset ∧ offset ≤ largestOffset then
      some (Index.sub 0 offset (by
        change -(2 ^ 63 - 1 : Int) ≤ offset ∧ offset ≤ 2 ^ 63 - 1 at fits
        unfold Index.Fits
        omega))
    else none
  else some (SelectorMath.floorInt (lower + one - duration / phaseWidth))

structure AHDRecoveryInput (R S : Type) where
  config : NonagonConfig S
  routing : TriggerConfig
  crossing : VoiceCellCrossing
  voice : Voice
  forward : Bool
  duration : R
  /-- Nonagon already resolves this candidate when setting the reverse cell gate. -/
  enteredCellTrigger : Option Bool

/-- Relative to the clock edge, find the one configured trigger whose endpoint
can lie in the entered cell. All route decisions use both sides of that tick. -/
def recoveryEndpoint {R S : Type} [SelectorMath R] [SelectorMath S]
    (input : AHDRecoveryInput R S) : Option R := do
  let width := voiceCellWidth input.config (trioOf input.voice)
  let phaseWidth : R := phaseAtTick input.config.time (width.toInt)
  let offset ← recoveryOffset input.crossing.direction input.forward phaseWidth input.duration
  let cached := if input.crossing.direction == .backward && offset == -1 then
    input.enteredCellTrigger else none
  let fires ← match cached with
    | some fires => some fires
    | none => do
      let source ← recoverySource input.crossing width offset
      let routed := forwardTriggersAt input.config input.routing source.predecessor
        (source.weaken (Nat.le_succ _))
      some (routed.fires input.voice)
  if fires then some ((offset : R) * phaseWidth + input.duration) else none

structure PlaybackInput (R S : Type) where
  config : NonagonConfig S
  routing : TriggerConfig
  change : Option (NonagonChange R)
  controls : SampleControls R
  phase : R
  voice : Voice
  settings : DSP.AHD.Playback.Settings R

/-- Borrow the accepted time grid and harmonic sheaf from Nonagon. The AHD
receives only signed phase deltas and relative recovery distances. -/
def playback {R S : Type} [SelectorMath R] [SelectorMath S] [OfNat R 0] [OfNat R 1]
    (input : PlaybackInput R S) (memory : DSP.AHD.Playback.Memory R) :
    DSP.AHD.Playback.Memory R × DSP.AHD.Playback.Output R :=
  let trio := trioOf input.voice
  let lane : Fin 3 := ⟨input.voice.val % 3, Nat.mod_lt _ (by decide)⟩
  let control := input.controls.ahd trio
  let crossing := input.change.bind fun change => change.crossings trio
  let forward := crossing.any fun edge => edge.direction == .forward
  let backward := crossing.any fun edge => edge.direction == .backward
  let undo := backward && input.change.any (fun change => change.noteStarted input.voice)
  let query := fun direction duration => do
    let edge ← crossing
    let entered := input.change.bind fun change => (change.enteredCellTrigger trio).map (· lane)
    let endpoint ← recoveryEndpoint ⟨input.config, input.routing, edge, input.voice, direction, duration, entered⟩
    let boundary := phaseAtTick input.config.time edge.tick.val
    let observed := if backward then input.phase - control.deltas.deltaPhase else input.phase
    some (endpoint + (boundary - observed))
  let memory := if input.change.any (·.rebased) then
    { memory with envelope := { memory.envelope with previous := none, next := none } }
  else memory
  DSP.AHD.Playback.step
    ⟨input.settings, control.deltas, control.events.holdFactor, forward, backward,
      control.events.trigger lane, undo, control.events.release lane⟩ query memory

def processPlayback {R S : Type} [SelectorMath R] [SelectorMath S] [OfNat R 0] [OfNat R 1]
    (input : PlaybackInput R S) : StateM (DSP.AHD.Playback.Memory R) (DSP.AHD.Playback.Output R) := do
  let (memory, output) := playback input (← get)
  set memory
  return output

end Nonagon
