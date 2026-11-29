import Nonagon.AHDHistoryModel

namespace Nonagon.AHDHistory

open DSP.AHD.Playback

noncomputable section

/-- A reverse crossing sample split at its exact event phase. Both phase
segments are signed. The effective reverse trigger is an input. -/
def reverseSample (t : SteadyTiming) (edge before after : ℝ) : Sample ℝ :=
  ⟨t.settings, ⟨before + after, 0⟩, t.holdFactor, false, true, false, true,
    false, after, edge, edge + after, true, false⟩

def forwardSample (t : SteadyTiming) (edge before after : ℝ) (triggered : Bool) : Sample ℝ :=
  ⟨t.settings, ⟨before + after, 0⟩, t.holdFactor, true, false, triggered, false,
    false, after, edge, edge + after, true, false⟩

private theorem reverse_after (t : SteadyTiming) (edge before after : ℝ)
    (left : before ≤ 0) (right : after ≤ 0) :
    (reverseSample t edge before after).afterCrossing = after := by
  have inside : before + after ≤ after := by linarith
  simp [reverseSample, Sample.afterCrossing, inside, right]

private theorem steady_is_not_release (e : Envelope ℝ) (lawful : e.steady) :
    isStage e.mode releasing = false := by
  rcases lawful with rfl | ⟨p, _, rfl⟩ <;> rfl

private theorem run_bind {S A B : Type} (action : StateM S A)
    (next : A → StateM S B) (state : S) :
    (action >>= next).run state =
      (next (action.run state).1).run (action.run state).2 := by
  show (match action.run state with | (value, state') => (next value).run state') = _
  cases action.run state
  rfl

private theorem run_focus {S T A : Type} (project : S → T) (replace : S → T → S)
    (action : StateM T A) (state : S) :
    (DSP.focus project replace action).run state =
      ((action.run (project state)).1, replace state (action.run (project state)).2) := rfl

private theorem run_get {S : Type} (state : S) :
    (get : StateM S S).run state = (state, state) := rfl

private theorem run_set {S : Type} (state value : S) :
    (set value : StateM S PUnit).run state = (⟨⟩, value) := rfl

private theorem run_pure {S A : Type} (state : S) (value : A) :
    (pure value : StateM S A).run state = (value, state) := rfl

private theorem observe_factor (e : Envelope ℝ) (t : SteadyTiming) (phase : ℝ) :
    (observe e t.curve t.holdFactor phase).recorded.holdFactor = t.holdFactor := by
  unfold observe
  repeat' first | rfl | split

/-- A sample within a cell advances the exact envelope without accessing
the ring. This also covers reverse phase movement between cell boundaries. -/
theorem process_steady_travel (t : SteadyTiming) (input : Sample ℝ) (memory : Memory ℝ)
    (settings : input.settings = t.settings)
    (factor : memory.voice.holdFactor = t.holdFactor)
    (oldCurve : memory.voice.lastCurve = some t.curve)
    (running : input.transportRunning = true)
    (noStart : input.started = false)
    (forward : input.forwardCrossing = false) (backward : input.backwardCrossing = false)
    (trigger : input.trigger = false) (release : input.releaseRequested = false)
    (lawful : memory.voice.envelope.steady) :
    let expected := advance t.curve input.phase input.deltas.deltaPhase memory.voice.envelope
    let result := (process input).run memory
    result.1.level = expected.level t.curve ∧ result.2.voice.envelope = expected ∧
      result.2.history = memory.history := by
  have curve : input.settings.curve memory.voice.holdFactor = t.curve := by
    rw [settings, factor]
    rfl
  have untouched := crossHistory_noBoundary input memory.voice memory.voice.envelope
    t.curve memory.history running forward backward
  simp only [process, run_bind, run_focus, run_get, run_set, run_pure, noStart,
    Bool.false_eq_true, ↓reduceIte, curve, oldCurve, retime_same]
  simp [untouched, running, forward, backward, trigger, release, steady_is_not_release _ lawful]

/-- A forward sample records its pre-trigger envelope at the edge, then
renders the travel after the edge using the history model's forward step. -/
theorem process_steady_forward (t : SteadyTiming) (edge before after : ℝ)
    (triggered : Bool) (memory : Memory ℝ)
    (left : 0 ≤ before) (right : 0 ≤ after)
    (factor : memory.voice.holdFactor = t.holdFactor)
    (oldCurve : memory.voice.lastCurve = some t.curve)
    (lawful : memory.voice.envelope.steady) :
    let input := forwardSample t edge before after triggered
    let arrived := advance t.curve edge before memory.voice.envelope
    let model := forward t (.crossing triggered) ⟨edge, arrived, []⟩
    let expected := advance t.curve (edge + after) after model.envelope
    let result := (process input).run memory
    result.1.level = expected.level t.curve ∧ result.2.voice.envelope = expected ∧
      result.2.history = ((crossHistory input memory.voice arrived t.curve).run memory.history).2 := by
  have fits : after ≤ before + after := by linarith
  have split : (forwardSample t edge before after triggered).afterCrossing = after := by
    simp [forwardSample, Sample.afterCrossing, right, fits]
  have beforeAt : before + after - after = before := by ring
  have edgeAt : edge + after - after = edge := by ring
  have curve : t.settings.curve memory.voice.holdFactor = t.curve :=
    congrArg t.settings.curve factor
  have settings : (forwardSample t edge before after triggered).settings = t.settings := rfl
  have noStart : (forwardSample t edge before after triggered).started = false := rfl
  have noRelease := steady_is_not_release _ lawful
  have noPrior :
      ((crossHistory (forwardSample t edge before after triggered) memory.voice
        (advance t.curve edge before memory.voice.envelope) t.curve).run memory.history).1 =
        none := by
    simp only [forwardSample, crossHistory, Bool.not_true, Bool.true_or, Bool.false_eq_true,
      ↓reduceIte, run_bind, run_pure]
  simp only [process, run_bind, run_focus, run_get, run_set, run_pure,
    noStart, Bool.false_eq_true, ↓reduceIte, settings, curve, oldCurve, retime_same, split]
  simp only [forwardSample] at noPrior
  cases triggered <;> simp_all [forwardSample, forward, startAttack, SteadyTiming.curve]

/-- At a matched reverse trigger, the actual sample processor advances to the
edge, selects the recorded observation from the physical ring, restores the
forward pre-trigger state and renders after the remaining sample travel. -/
theorem process_matched_reverse (t previous : SteadyTiming) (edge before after : ℝ)
    (memory : Memory ℝ) (preTrigger : Envelope ℝ)
    (left : before ≤ 0) (right : after ≤ 0)
    (stable : preTrigger.steady)
    (sameSettings : t.settings = previous.settings)
    (factor : memory.voice.holdFactor = t.holdFactor)
    (oldCurve : memory.voice.lastCurve = some t.curve)
    (tour : memory.voice.envelope.steady)
    (levelAtEdge : (advance t.curve edge before memory.voice.envelope).level t.curve =
      preTrigger.level previous.curve)
    (count : Fin (historyCapacity + 1))
    (cut : memory.history.IsCut (rememberLow memory.voice.lowestPhase edge) count.val)
    (recorded : ({ memory.history with count }).newestStage =
      some (observe preTrigger previous.curve previous.holdFactor edge).recorded) :
    let expected := advance previous.curve (edge + after) after preTrigger
    let result := ((process (reverseSample t edge before after)).run memory).1
    result.level = expected.level previous.curve := by
  let input := reverseSample t edge before after
  let arrived := advance t.curve edge before memory.voice.envelope
  have history := reverseCrossing_reads_cut input memory.voice arrived t.curve memory.history count
    rfl rfl rfl rfl cut
  have picked : ((crossHistory input memory.voice arrived t.curve).run memory.history).1 =
      some (observe preTrigger previous.curve previous.holdFactor edge).recorded := by
    exact (congrArg Prod.fst history).trans recorded
  have split : (reverseSample t edge before after).afterCrossing = after :=
    reverse_after t edge before after left right
  have noRelease := steady_is_not_release _ tour
  have beforeAt : before + after - after = before := by ring
  have edgeAt : edge + after - after = edge := by ring
  have oldCurveEq : t.settings.curve memory.voice.holdFactor = t.curve :=
    congrArg t.settings.curve factor
  have settings : (reverseSample t edge before after).settings = t.settings := rfl
  have noStart : (reverseSample t edge before after).started = false := rfl
  change ((process (reverseSample t edge before after)).run memory).1.level = _
  simp only [process, run_bind, run_focus, run_get, run_set, run_pure,
    noStart, Bool.false_eq_true, ↓reduceIte, settings, oldCurveEq, oldCurve, retime_same, split]
  simp [reverseSample, beforeAt, edgeAt, noRelease]
  simp only [input, reverseSample, arrived] at picked
  rw [picked]
  simp only [observe_factor]
  have restoredCurve : t.settings.curve previous.holdFactor = previous.curve :=
    congrArg (·.curve previous.holdFactor) sameSettings
  rw [restoredCurve, levelAtEdge, observe_restore previous preTrigger edge stable]

end
end Nonagon.AHDHistory
