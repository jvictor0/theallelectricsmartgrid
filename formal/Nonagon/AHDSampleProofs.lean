import Nonagon.AHDPlaybackProofs

noncomputable section

namespace Nonagon.AHDReverse

open DSP.AHD

/-- One sample is a short sequence of Veil actions. Forward edges are owned by
the arriving sample and backward edges by the departing sample. -/
inductive SampleActions (t : Timing) (f : VoiceTick → Bool) :
    State → ℝ → Bool → Bool → State → Prop
  | stationary (s : State) : SampleActions t f s 0 false false s
  | forward (s : State) (delta : ℝ) (within : s.canTickForward t delta) :
      SampleActions t f s delta false false (forwardTick t s delta)
  | backward (s : State) (delta : ℝ) (within : s.canTickBackward t delta) :
      SampleActions t f s (-delta) false false (backwardTick t s delta)
  | forwardEdge (s : State) (delta : ℝ) (within : s.canTickForward t delta)
      (arrives : s.phase + delta = t.cellPhase (s.cell + 1)) :
      SampleActions t f s delta true false (forwardCell t f (forwardTick t s delta))
  | backwardEdge (s : State) (delta : ℝ) (departs : s.phase = t.cellPhase s.cell)
      (within : (backwardCell t f s).canTickBackward t delta) :
      SampleActions t f s (-delta) false true (backwardTick t (backwardCell t f s) delta)

theorem SampleActions.forwardEndpoint {t : Timing} {f : VoiceTick → Bool}
    {s next : State} {delta : ℝ} {backward : Bool}
    (actions : SampleActions t f s delta true backward next) :
    s.phase + delta = t.cellPhase (s.cell + 1) := by
  cases actions with
  | forwardEdge _ _ arrives => exact arrives

theorem SampleActions.backwardEndpoint {t : Timing} {f : VoiceTick → Bool}
    {s next : State} {delta : ℝ} {forward : Bool}
    (actions : SampleActions t f s delta forward true next) : s.phase = t.cellPhase s.cell := by
  cases actions with
  | backwardEdge _ departs _ => exact departs

/-- The phase at which a crossing plans recovery and the cell that owns it. -/
def sampleForecast (t : Timing) (f : VoiceTick → Bool) (s : State)
    (delta : ℝ) (forward backward : Bool) : Playback.Recovery ℝ :=
  if backward then relativeForecast t f (s.cell - 1) s.phase
  else if forward then relativeForecast t f (s.cell + 1) (s.phase + delta)
  else fun _ _ => none

private theorem relative_not_releasing (s : State) (live : ∀ y, s.envelope ≠ .releasing y) :
    isStage (relative s.phase s.envelope).mode Playback.releasing = false := by
  cases h : s.envelope
  all_goals first | rfl | exact False.elim (live _ h)

theorem step_output_value (i : Playback.Sample ℝ) (query : Playback.Recovery ℝ)
    (memory : Playback.Memory ℝ) (t : Timing) (factor : ℝ) (s : State)
    (next : (Playback.step i query memory).1 = playbackMemory t factor s) :
    (Playback.step i query memory).2.level = s.level t := by
  have h : (Playback.step i query memory).2.level =
      (Playback.step i query memory).1.envelope.level
        ((Playback.step i query memory).1.lastCurve.getD (i.settings.curve memory.holdFactor)) := rfl
  rw [h, next]
  exact relative_level t s.envelope s.phase

/-- These are the only endpoints a sample can ask about. -/
def SameRecovery (t : Timing) (a b : Playback.Recovery ℝ) : Prop :=
  a false t.decayEnd = b false t.decayEnd ∧ a false t.attackEnd = b false t.attackEnd ∧
    a true t.holdEnd = b true t.holdEnd

theorem step_recovery_congr (t : Timing) (i : Playback.Sample ℝ) (s : Playback.Memory ℝ)
    (curve : i.settings.curve s.holdFactor = t.curve) {a b : Playback.Recovery ℝ}
    (agree : SameRecovery t a b) : Playback.step i a s = Playback.step i b s := by
  have plan (e : Playback.Envelope ℝ) :
      Playback.planWaiting t.curve a e = Playback.planWaiting t.curve b e := by
    simp only [Playback.planWaiting, Timing.curve, agree.1, agree.2.1, agree.2.2]
  have forward (trigger : Bool) (e : Playback.Envelope ℝ) :
      Playback.forwardCell t.curve a trigger e = Playback.forwardCell t.curve b trigger e := by
    simp only [Playback.forwardCell, plan]
  have backward (undo : Bool) (e : Playback.Envelope ℝ) :
      Playback.backwardCell t.curve a undo e = Playback.backwardCell t.curve b undo e := by
    simp only [Playback.backwardCell, plan]
  simp only [Playback.step, curve, forward, backward]

/-- The exported transition's inner step implements the indicated Veil actions,
including the envelope value returned on that sample. -/
theorem step_matches_actions (t : Timing) (f : VoiceTick → Bool) (s next : State)
    (settings : Playback.Settings ℝ) (factor eventFactor delta releaseDelta : ℝ) (forward backward : Bool)
    (curve : settings.curve factor = t.curve)
    (capture : (forward && f (s.cell + 1)) = true → eventFactor = factor) (live : ∀ y, s.envelope ≠ .releasing y)
    (actions : SampleActions t f s delta forward backward next) :
    let i : Playback.Sample ℝ :=
      ⟨settings, ⟨delta, releaseDelta⟩, eventFactor, forward, backward,
        forward && f (s.cell + 1), backward && f s.cell, false⟩
    let result := Playback.step i (sampleForecast t f s delta forward backward)
      (playbackMemory t factor s)
    result.1 = playbackMemory t factor next ∧ result.2.level = next.level t := by
  dsimp only
  suffices h : (Playback.step
      ⟨settings, ⟨delta, releaseDelta⟩, eventFactor, forward, backward,
        forward && f (s.cell + 1), backward && f s.cell, false⟩
      (sampleForecast t f s delta forward backward) (playbackMemory t factor s)).1 =
        playbackMemory t factor next from ⟨h, step_output_value _ _ _ t factor next h⟩
  cases actions with
  | stationary =>
    simp [Playback.step, playbackMemory, retime_same, curve, relative_not_releasing _ live]
  | forward delta within =>
    have pos := within.1
    simp only [Playback.step, playbackMemory, curve, retime_same, relative_not_releasing _ live,
      Bool.false_and, Bool.or_false, Bool.not_false, Bool.and_false, Bool.false_eq_true,
      ↓reduceIte, pos, decide_true, Bool.or_true]
    rw [relative_forwardTick t s pos]
    rfl
  | backward delta within =>
    have pos := within.1
    have neg := neg_neg_of_pos pos
    simp only [Playback.step, playbackMemory, curve, retime_same, relative_not_releasing _ live,
      Bool.false_and, Bool.or_false, Bool.not_false, Bool.and_false, Bool.false_eq_true,
      ↓reduceIte, neg, decide_true, Bool.true_or]
    rw [relative_backwardTick t s pos]
    rfl
  | forwardEdge delta within _ =>
    have pos := within.1
    have travel : (decide (delta < 0) || decide (0 < delta)) = true := by simp [pos]
    simp only [Playback.step, playbackMemory, curve, retime_same, relative_not_releasing _ live,
      Bool.true_and, Bool.or_false, Bool.and_false, Bool.false_eq_true,
      ↓reduceIte, travel, relative_forwardTick t s pos, sampleForecast]
    have forward := relative_forwardCell t f (forwardTick t s delta)
    have phase : (forwardCell t f (forwardTick t s delta)).phase =
        (forwardTick t s delta).phase := rfl
    rw [phase]
    change Playback.forwardCell t.curve
      (relativeForecast t f (s.cell + 1) (s.phase + delta)) (f (s.cell + 1))
      (relative (s.phase + delta) (forwardTick t s delta).envelope) = _ at forward
    cases hf : f (s.cell + 1)
    · simp only [Bool.false_eq_true, ↓reduceIte]
      exact congrArg (fun e => (⟨e, factor, some t.curve⟩ : Playback.Memory ℝ))
        (by simpa only [hf] using forward)
    · have captured : eventFactor = factor := capture (by simp [hf])
      simp only [captured, curve, ↓reduceIte]
      exact congrArg (fun e => (⟨e, factor, some t.curve⟩ : Playback.Memory ℝ))
        (by simpa only [hf, Playback.forwardCell, ↓reduceIte] using forward)
  | backwardEdge delta _ within =>
    have pos := within.1
    have neg := neg_neg_of_pos pos
    simp only [Playback.step, playbackMemory, curve, retime_same, relative_not_releasing _ live,
      Bool.false_and, Bool.true_and, Bool.or_false, Bool.not_false, Bool.and_false,
      Bool.false_eq_true, ↓reduceIte, neg, decide_true, Bool.true_or, sampleForecast]
    rw [relative_backwardCell]
    exact congrArg (fun e => (⟨e, factor, some t.curve⟩ : Playback.Memory ℝ))
      (relative_backwardTick t (backwardCell t f s) pos)

/-- Release consumes release time independently of the signed transport step. -/
theorem step_matches_release (t : Timing) (s : State) (i : Playback.Sample ℝ)
    (query : Playback.Recovery ℝ) (factor elapsed : ℝ)
    (curve : i.settings.curve factor = t.curve) (noTrigger : i.trigger = false)
    (releasing : i.releaseRequested = true ∨ ∃ y, s.envelope = .releasing y)
    (nonneg : 0 ≤ elapsed)
    (rate : (i.deltas.releaseDelta * i.settings.releaseFactor) * t.decayIncrement =
      elapsed * t.releaseIncrement) :
    let next := release t s elapsed
    let result := Playback.step i query (playbackMemory t factor s)
    result.1 = playbackMemory t factor next ∧ result.2.level = next.level t ∧ 0 ≤ elapsed := by
  dsimp only
  have action : (i.releaseRequested ||
      isStage (relative s.phase s.envelope).mode Playback.releasing) = true := by
    rcases releasing with h | ⟨y, h⟩
    · simp [h]
    · simp [h, relative, isStage]
  have h : (Playback.step i query (playbackMemory t factor s)).1 =
      playbackMemory t factor (release t s elapsed) := by
    simp only [Playback.step, playbackMemory, curve, retime_same, noTrigger, action,
      Bool.not_false, Bool.true_and, ↓reduceIte]
    rw [relative_release t s _ elapsed rate]
    rfl
  exact ⟨h, step_output_value _ _ _ t factor _ h, nonneg⟩

end Nonagon.AHDReverse
