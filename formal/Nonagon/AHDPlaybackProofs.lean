import DSP.AHD.Playback
import Nonagon.AHDReverseState
import Nonagon.AHDPlayback

noncomputable section

namespace Nonagon.AHDReverse

open DSP.AHD.Playback (atCoordinate)

open DSP.AHD

@[local simp] private theorem mode_values :
    Playback.silent.val = 0 ∧ Playback.known.val = 1 ∧ Playback.waitingIdle.val = 2 ∧
      Playback.waitingHold.val = 3 ∧ Playback.releasing.val = 4 := by decide

attribute [local simp] isStage atCoordinate below atMost

def Timing.curve (t : Timing) : Playback.Curve ℝ :=
  ⟨t.attackIncrement, t.decayIncrement, t.attackEnd, t.holdEnd, t.decayEnd⟩

def relative (phase : ℝ) : Envelope → Playback.Envelope ℝ
  | .silent => ⟨Playback.silent, 0, none, none⟩
  | .known p => atCoordinate p
  | .waitingIdle previous => ⟨Playback.waitingIdle, 0, previous.map (· - phase), none⟩
  | .waitingHold previous next =>
    ⟨Playback.waitingHold, 0, previous.map (· - phase), next.map (· - phase)⟩
  | .releasing y => ⟨Playback.releasing, y, none, none⟩

def relativeForecast (t : Timing) (f : VoiceTick → Bool) (cell : VoiceTick) (phase : ℝ) :
    Playback.Recovery ℝ :=
  fun forward duration => (forecast t f cell duration forward).map (· - phase)

theorem relativeCandidate (t : Timing) (anchor : VoiceTick) (entered : CellDirection)
    (forward : Bool) (duration : ℝ) (offset : Int)
    (located : recoveryOffset entered forward t.cellWidth duration = some offset) :
    let lower : Int := if entered == CellDirection.forward then 0 else -1
    forecastSource t (anchor + lower) duration forward = anchor + offset := by
  let lower : Int := if entered == CellDirection.forward then 0 else -1
  change forecastSource t (anchor + lower) duration forward = anchor + offset
  have castLower : ((lower : Int) : ℝ) =
      if entered == CellDirection.forward then ((0 : Nat) : ℝ) else -((1 : Nat) : ℝ) := by
    cases entered <;> norm_num [lower]
  have dividePhase (side : Int) :
      (t.cellPhase (anchor + side) - duration) / t.cellWidth =
        (anchor : ℝ) + ((side : ℝ) - duration / t.cellWidth) := by
    simp only [Timing.cellPhase, Int.cast_add]
    field_simp [t.cellWidth_pos.ne']
    ring
  cases forward
  · have index : ⌊(lower : ℝ) + 1 - duration / t.cellWidth⌋ = offset := by
      rw [castLower]
      simpa [recoveryOffset, SelectorMath.floorInt] using located
    simp only [forecastSource, Bool.false_eq_true, ↓reduceIte]
    rw [add_assoc anchor lower 1, dividePhase, Int.floor_intCast_add, Int.cast_add, Int.cast_one, index]
  · simp only [recoveryOffset, ↓reduceIte, SelectorMath.floorInt, ← castLower] at located
    split at located
    · have index := Option.some.inj located
      change 0 - ⌊-((lower : ℝ) - duration / t.cellWidth)⌋ = offset at index
      rw [Int.floor_neg, zero_sub, neg_neg] at index
      simp only [forecastSource, ↓reduceIte]
      rw [dividePhase, Int.ceil_intCast_add, index]
    · contradiction

theorem unitLevel_relative (x : ℝ) : Playback.unitLevel x = unitLevel x := by
  by_cases lo : x < 0
  · simp [Playback.unitLevel, unitLevel, lo, max_eq_left lo.le]
  · have nonneg := le_of_not_gt lo
    by_cases hi : 1 < x
    · simp [Playback.unitLevel, unitLevel, lo, hi, max_eq_right nonneg, min_eq_left hi.le]
    · simp [Playback.unitLevel, unitLevel, lo, hi, max_eq_right nonneg, min_eq_right (le_of_not_gt hi)]

theorem relative_level (t : Timing) (e : Envelope) (phase : ℝ) :
    (relative phase e).level t.curve = e.level t := by
  cases e <;> simp [relative, Playback.Envelope.level, Envelope.level, Timing.curve,
    unitLevel_relative]

theorem relative_planWaiting (t : Timing) (f : VoiceTick → Bool) (cell : VoiceTick)
    (phase : ℝ) (e : Envelope) :
    Playback.planWaiting t.curve (relativeForecast t f cell phase) (relative phase e) =
      relative phase (planWaiting t f cell e) := by
  cases e <;> rfl

theorem relative_forwardCell (t : Timing) (f : VoiceTick → Bool) (s : State) :
    Playback.forwardCell t.curve (relativeForecast t f (s.cell + 1) s.phase) (f (s.cell + 1))
        (relative s.phase s.envelope) =
      relative s.phase (forwardCell t f s).envelope := by
  change (if f (s.cell + 1) then atCoordinate ((relative s.phase s.envelope).level t.curve /
    t.attackIncrement) else Playback.planWaiting t.curve (relativeForecast t f (s.cell + 1) s.phase)
      (relative s.phase s.envelope)) =
    relative s.phase (if f (s.cell + 1) then .known (s.level t / t.attackIncrement)
      else planWaiting t f (s.cell + 1) s.envelope)
  rw [relative_level]
  cases f (s.cell + 1)
  · exact relative_planWaiting t f _ _ _
  · rfl

theorem relative_undoTrigger (t : Timing) (f : VoiceTick → Bool) (cell : VoiceTick)
    (phase : ℝ) (e : Envelope) :
    Playback.backwardCell t.curve (relativeForecast t f cell phase) true (relative phase e) =
      relative phase (match e with
        | .releasing _ => e
        | _ => undoTrigger t f cell (e.level t)) := by
  have same (y : ℝ) (lo : 0 ≤ y) (hi : y ≤ 1) :
      (if y ≤ 0 then Playback.planWaiting t.curve (relativeForecast t f cell phase)
          ⟨Playback.waitingIdle, 0, none, none⟩
        else if 1 ≤ y then Playback.planWaiting t.curve (relativeForecast t f cell phase)
          ⟨Playback.waitingHold, 0, none, none⟩
        else atCoordinate (t.holdEnd + (1 - y) / t.decayIncrement)) =
        relative phase (undoTrigger t f cell y) := by
    have sameZero : y ≤ 0 ↔ y = 0 := ⟨fun h => le_antisymm h lo, fun h => h.le⟩
    have sameOne : 1 ≤ y ↔ y = 1 := ⟨fun h => le_antisymm hi h, fun h => h.ge⟩
    simp only [undoTrigger, sameZero, sameOne]
    by_cases zero : y = 0
    · rw [if_pos zero, if_pos zero]
      rfl
    · rw [if_neg zero, if_neg zero]
      by_cases one : y = 1
      · rw [if_pos one, if_pos one]
        rfl
      · rw [if_neg one, if_neg one]
        rfl
  cases e <;> simp only [Playback.backwardCell] <;>
    rw [relative_level] <;> first
      | rfl
      | exact same _ (Envelope.level_bounds t _).1 (Envelope.level_bounds t _).2

theorem relative_backwardCell (t : Timing) (f : VoiceTick → Bool) (s : State) :
    Playback.backwardCell t.curve (relativeForecast t f (s.cell - 1) s.phase) (f s.cell)
        (relative s.phase s.envelope) =
      relative s.phase (backwardCell t f s).envelope := by
  cases fired : f s.cell
  · cases e : s.envelope <;> simp only [backwardCell, fired, e, Bool.false_eq_true, ↓reduceIte]
    all_goals rfl
  · rw [relative_undoTrigger]
    cases e : s.envelope <;> simp only [backwardCell, fired, e, State.level, ↓reduceIte]

private theorem relative_map_shift (endpoint : Option ℝ) (phase delta : ℝ) :
    endpoint.map ((· - delta) ∘ (· - phase)) = endpoint.map (· - (phase + delta)) := by
  cases endpoint with
  | none => rfl
  | some endpoint => simp; ring

theorem relative_forwardTick (t : Timing) (s : State) {delta : ℝ} (pos : 0 < delta) :
    Playback.travel t.curve delta (relative s.phase s.envelope) =
      relative (s.phase + delta) (forwardTick t s delta).envelope := by
  rcases s with ⟨cell, phase, e⟩
  cases e with
  | silent | known | releasing => rfl
  | waitingIdle previous =>
    simp [Playback.travel, relative, forwardTick, pos, relative_map_shift]
  | waitingHold previous next =>
    cases next with
    | none => simp [Playback.travel, relative, forwardTick, pos, relative_map_shift]
    | some endpoint =>
      by_cases reaches : phase ≤ endpoint ∧ endpoint ≤ phase + delta
      · have upper : endpoint ≤ delta + phase := by linarith [reaches.2]
        simp [Playback.travel, relative, forwardTick, pos, reaches, upper, Timing.curve]
        ring
      · have missed : ¬(phase ≤ endpoint ∧ endpoint ≤ delta + phase) := by
          simpa only [add_comm delta phase] using reaches
        simp [Playback.travel, relative, forwardTick, pos, reaches, missed, relative_map_shift]
        ring

theorem relative_backwardTick (t : Timing) (s : State) {delta : ℝ} (pos : 0 < delta) :
    Playback.travel t.curve (-delta) (relative s.phase s.envelope) =
      relative (s.phase - delta) (backwardTick t s delta).envelope := by
  rcases s with ⟨cell, phase, e⟩
  have neg : ¬ 0 < -delta := by linarith
  cases e with
  | silent | releasing => rfl
  | known => simp [Playback.travel, relative, backwardTick, sub_eq_add_neg]
  | waitingIdle previous =>
    cases previous with
    | none => simp [Playback.travel, relative, backwardTick, neg]
    | some endpoint =>
      by_cases reaches : phase ≤ endpoint + delta ∧ endpoint ≤ phase
      · simp [Playback.travel, relative, backwardTick, neg, reaches, Timing.curve]
        ring
      · simp [Playback.travel, relative, backwardTick, neg, reaches]
        ring
  | waitingHold previous next =>
    cases previous with
    | none =>
      cases next <;> simp [Playback.travel, relative, backwardTick, neg]
      ring
    | some endpoint =>
      by_cases reaches : phase ≤ endpoint + delta ∧ endpoint ≤ phase
      · simp [Playback.travel, relative, backwardTick, neg, reaches, Timing.curve]
        ring
      · cases next <;> simp [Playback.travel, relative, backwardTick, neg, reaches] <;> (ring_nf; try simp)

theorem relative_release (t : Timing) (s : State) (elapsed idealElapsed : ℝ)
    (rate : elapsed * t.decayIncrement = idealElapsed * t.releaseIncrement) :
    Playback.release t.curve elapsed (relative s.phase s.envelope) =
      relative s.phase (release t s idealElapsed).envelope := by
  unfold Playback.release release
  rw [relative_level, unitLevel_relative]
  change Playback.Envelope.mk Playback.releasing
    (unitLevel (s.level t - elapsed * t.decayIncrement)) none none = _
  rw [rate]
  rfl

theorem retime_same (t : Timing) (e : Playback.Envelope ℝ) :
    Playback.retime t.curve t.curve e = e := by
  by_cases active : isStage e.mode Playback.known = true
  · have branch (p : ℝ) (a : ¬p ≤ t.attackEnd) (h : p ≤ t.holdEnd) :
        ¬ t.holdEnd - t.attackEnd ≤ 0 := by linarith
    simp only [Playback.retime, active, Bool.not_true, Bool.false_eq_true, ↓reduceIte,
      le_refl, Bool.and_self, decide_true, Timing.curve]
    split
    · rfl
    · rename_i attack
      split
      · rename_i hold
        simp [branch e.coordinate attack hold]
      · simp
  · have inactive : isStage e.mode Playback.known = false := Bool.eq_false_of_not_eq_true active
    simp only [Playback.retime, inactive, Bool.not_false, ↓reduceIte]

def playbackMemory (t : Timing) (factor : ℝ) (s : State) : Playback.Memory ℝ :=
  ⟨relative s.phase s.envelope, factor, some t.curve⟩

/-- An aligned reverse sample is Veil's backward crossing followed by phase
travel. The sample's preceding phase is the crossing's endpoint. -/
theorem step_backward_crossing (t : Timing) (f : VoiceTick → Bool) (s : State)
    (settings : Playback.Settings ℝ) (factor delta : ℝ) (positive : 0 < delta)
    (curve : settings.curve factor = t.curve)
    (live : ∀ y, s.envelope ≠ .releasing y) :
    let i : Playback.Sample ℝ :=
      ⟨settings, ⟨-delta, 0⟩, factor, false, true, false, f s.cell, false, -delta⟩
    let next := backwardTick t (backwardCell t f s) delta
    (Playback.step i (relativeForecast t f (s.cell - 1) s.phase) (playbackMemory t factor s)).1 =
      playbackMemory t factor next := by
  have active : isStage (relative s.phase s.envelope).mode Playback.releasing = false := by
    cases h : s.envelope
    all_goals first | rfl | exact False.elim (live _ h)
  have neg : -delta < 0 := neg_neg_of_pos positive
  simp only [Playback.step, Playback.Sample.afterCrossing, Playback.advance, playbackMemory, curve,
    retime_same, active, Bool.or_false, Bool.not_false, Bool.and_false, Bool.false_eq_true,
    ↓reduceIte, ite_self, sub_self, lt_irrefl, decide_false, neg, Bool.true_or, decide_true]
  rw [relative_backwardCell]
  exact congrArg (fun envelope => (⟨envelope, factor, some t.curve⟩ : Playback.Memory ℝ))
    (relative_backwardTick t (backwardCell t f s) positive)

end Nonagon.AHDReverse
