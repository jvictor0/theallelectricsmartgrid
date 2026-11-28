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
        forward && f (s.cell + 1), backward && f s.cell, false,
        if backward then delta else 0⟩
    let result := Playback.step i (sampleForecast t f s delta forward backward)
      (playbackMemory t factor s)
    result.1 = playbackMemory t factor next ∧ result.2.level = next.level t := by
  dsimp only
  suffices h : (Playback.step
      ⟨settings, ⟨delta, releaseDelta⟩, eventFactor, forward, backward,
        forward && f (s.cell + 1), backward && f s.cell, false,
        if backward then delta else 0⟩
      (sampleForecast t f s delta forward backward) (playbackMemory t factor s)).1 =
        playbackMemory t factor next from ⟨h, step_output_value _ _ _ t factor next h⟩
  cases actions with
  | stationary =>
    simp [Playback.step, Playback.advance, playbackMemory, retime_same, curve, relative_not_releasing _ live]
  | forward delta within =>
    have pos := within.1
    simp only [Playback.step, Playback.advance, playbackMemory, curve, retime_same,
      relative_not_releasing _ live,
      Bool.false_and, Bool.or_false, Bool.not_false, Bool.and_false, Bool.false_eq_true,
      ↓reduceIte, pos, decide_true, Bool.or_true]
    rw [relative_forwardTick t s pos]
    rfl
  | backward delta within =>
    have pos := within.1
    have neg := neg_neg_of_pos pos
    simp only [Playback.step, Playback.advance, playbackMemory, curve, retime_same,
      relative_not_releasing _ live,
      Bool.false_and, Bool.or_false, Bool.not_false, Bool.and_false, Bool.false_eq_true,
      ↓reduceIte, neg, decide_true, Bool.true_or]
    rw [relative_backwardTick t s pos]
    rfl
  | forwardEdge delta within _ =>
    have pos := within.1
    have travel : (decide (delta < 0) || decide (0 < delta)) = true := by simp [pos]
    simp only [Playback.step, Playback.Sample.afterCrossing, Playback.advance, playbackMemory,
      curve, retime_same, relative_not_releasing _ live, sub_zero, lt_irrefl, decide_false,
      Bool.true_and, Bool.false_or, Bool.true_or, Bool.or_false, Bool.and_false,
      Bool.false_eq_true, ite_self, ↓reduceIte, travel, relative_forwardTick t s pos, sampleForecast]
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
    simp only [Playback.step, Playback.Sample.afterCrossing, Playback.advance, playbackMemory,
      curve, retime_same, relative_not_releasing _ live, sub_self, lt_irrefl, decide_false, ite_self,
      Bool.false_and, Bool.true_and, Bool.or_false, Bool.not_false, Bool.and_false,
      Bool.false_eq_true, ↓reduceIte, neg, decide_true, Bool.true_or, sampleForecast]
    rw [relative_backwardCell]
    exact congrArg (fun e => (⟨e, factor, some t.curve⟩ : Playback.Memory ℝ))
      (relative_backwardTick t (backwardCell t f s) pos)

/-- With positive travel on both sides, a forward sample executes the Veil
travel, crossing, and travel at the corresponding boundary. -/
theorem step_forward_subsample (t : Timing) (f : VoiceTick → Bool) (s : State)
    (settings : Playback.Settings ℝ) (factor before after releaseDelta : ℝ)
    (curve : settings.curve factor = t.curve) (live : ∀ y, s.envelope ≠ .releasing y)
    (pre : s.canTickForward t before) (edge : s.phase + before = t.cellPhase (s.cell + 1))
    (post : (forwardCell t f (forwardTick t s before)).canTickForward t after) :
    let boundary := forwardTick t s before
    let crossed := forwardCell t f boundary
    let i : Playback.Sample ℝ :=
      ⟨settings, ⟨before + after, releaseDelta⟩, factor, true, false,
        f (s.cell + 1), false, false, after⟩
    let result := Playback.step i (relativeForecast t f (s.cell + 1) (t.cellPhase (s.cell + 1)))
      (playbackMemory t factor s)
    let next := forwardTick t crossed after
    result.1 = playbackMemory t factor next ∧ result.2.level = next.level t := by
  dsimp only
  let boundary := forwardTick t s before
  let crossed := forwardCell t f boundary
  let query := relativeForecast t f (s.cell + 1) (t.cellPhase (s.cell + 1))
  let i : Playback.Sample ℝ :=
    ⟨settings, ⟨before + after, releaseDelta⟩, factor, true, false,
      f (s.cell + 1), false, false, after⟩
  let next := forwardTick t crossed after
  change (Playback.step i query (playbackMemory t factor s)).1 = playbackMemory t factor next ∧ _
  have split : i.afterCrossing = after := by
    simp [i, Playback.Sample.afterCrossing, post.1.le, le_add_of_nonneg_left pre.1.le]
  have move (e : Playback.Envelope ℝ) :
      Playback.advance t.curve before e = Playback.travel t.curve before e := by
    simp [Playback.advance, pre.1]
  have more (e : Playback.Envelope ℝ) :
      Playback.advance t.curve after e = Playback.travel t.curve after e := by
    simp [Playback.advance, post.1]
  have hit : Playback.forwardCell t.curve query (f (s.cell + 1))
      (relative boundary.phase boundary.envelope) =
      relative crossed.phase crossed.envelope := by
    have point : boundary.phase = t.cellPhase (s.cell + 1) := edge
    have samePhase : crossed.phase = boundary.phase := rfl
    rw [samePhase]
    change Playback.forwardCell t.curve (relativeForecast t f (boundary.cell + 1) (t.cellPhase (s.cell + 1)))
      (f (boundary.cell + 1)) (relative boundary.phase boundary.envelope) = _
    rw [← point]
    exact relative_forwardCell t f boundary
  change Playback.forwardCell t.curve query (f (s.cell + 1))
    (relative (s.phase + before) (forwardTick t s before).envelope) = _ at hit
  have stateEq : (Playback.step i query (playbackMemory t factor s)).1 =
      playbackMemory t factor next := by
    simp only [Playback.step, split, i, playbackMemory, curve, retime_same,
      relative_not_releasing _ live, Bool.false_eq_true, Bool.or_false, Bool.and_false,
      Bool.true_or, Bool.false_or, ↓reduceIte, add_sub_cancel_right, move,
      relative_forwardTick t s pre.1, more, next]
    cases fired : f (s.cell + 1)
    · simp only [fired, Bool.false_eq_true, ↓reduceIte] at hit ⊢
      rw [hit, relative_forwardTick t crossed post.1]
      rfl
    · simp only [fired, ↓reduceIte] at hit ⊢
      have start : Playback.atCoordinate ((relative (s.phase + before) (forwardTick t s before).envelope).level t.curve /
          t.curve.attackIncrement) = relative crossed.phase crossed.envelope := by
        simpa only [Playback.forwardCell, ↓reduceIte] using hit
      rw [start, relative_forwardTick t crossed post.1]
      rfl
  exact ⟨stateEq, step_output_value _ _ _ t factor _ stateEq⟩

/-- The same decomposition applies in reverse, using the level at the boundary
for undo and consulting the forecast for the entered cell. -/
theorem step_backward_subsample (t : Timing) (f : VoiceTick → Bool) (s : State)
    (settings : Playback.Settings ℝ) (factor before after releaseDelta : ℝ)
    (curve : settings.curve factor = t.curve) (live : ∀ y, s.envelope ≠ .releasing y)
    (pre : s.canTickBackward t before) (edge : s.phase - before = t.cellPhase s.cell)
    (post : (backwardCell t f (backwardTick t s before)).canTickBackward t after) :
    let boundary := backwardTick t s before
    let crossed := backwardCell t f boundary
    let i : Playback.Sample ℝ :=
      ⟨settings, ⟨-before - after, releaseDelta⟩, factor, false, true,
        false, f s.cell, false, -after⟩
    let result := Playback.step i (relativeForecast t f (s.cell - 1) (t.cellPhase s.cell))
      (playbackMemory t factor s)
    let next := backwardTick t crossed after
    result.1 = playbackMemory t factor next ∧ result.2.level = next.level t := by
  dsimp only
  let boundary := backwardTick t s before
  let crossed := backwardCell t f boundary
  let query := relativeForecast t f (s.cell - 1) (t.cellPhase s.cell)
  let i : Playback.Sample ℝ :=
    ⟨settings, ⟨-before - after, releaseDelta⟩, factor, false, true,
      false, f s.cell, false, -after⟩
  let next := backwardTick t crossed after
  change (Playback.step i query (playbackMemory t factor s)).1 = playbackMemory t factor next ∧ _
  have split : i.afterCrossing = -after := by
    have inSample : -before - after ≤ -after := by linarith [pre.1]
    simp [i, Playback.Sample.afterCrossing, inSample, (neg_neg_of_pos post.1).le]
  have move (e : Playback.Envelope ℝ) :
      Playback.advance t.curve (-before) e = Playback.travel t.curve (-before) e := by
    simp [Playback.advance, neg_neg_of_pos pre.1]
  have more (e : Playback.Envelope ℝ) :
      Playback.advance t.curve (-after) e = Playback.travel t.curve (-after) e := by
    simp [Playback.advance, neg_neg_of_pos post.1]
  have hit : Playback.backwardCell t.curve query (f s.cell) (relative boundary.phase boundary.envelope) =
      relative crossed.phase crossed.envelope := by
    have point : boundary.phase = t.cellPhase s.cell := edge
    have samePhase : crossed.phase = boundary.phase := rfl
    rw [samePhase]
    change Playback.backwardCell t.curve (relativeForecast t f (boundary.cell - 1) (t.cellPhase s.cell))
      (f boundary.cell) (relative boundary.phase boundary.envelope) = _
    rw [← point]
    exact relative_backwardCell t f boundary
  change Playback.backwardCell t.curve query (f s.cell)
    (relative (s.phase - before) (backwardTick t s before).envelope) = _ at hit
  have signedPre : -before - after - -after = -before := by ring
  have stateEq : (Playback.step i query (playbackMemory t factor s)).1 =
      playbackMemory t factor next := by
    simp only [Playback.step, split, i, playbackMemory, curve, retime_same,
      relative_not_releasing _ live, Bool.not_false, Bool.or_false, Bool.true_and,
      Bool.false_eq_true, ↓reduceIte, signedPre, move, relative_backwardTick t s pre.1,
      hit, more, relative_backwardTick t crossed post.1, next]
    rfl
  exact ⟨stateEq, step_output_value _ _ _ t factor _ stateEq⟩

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
