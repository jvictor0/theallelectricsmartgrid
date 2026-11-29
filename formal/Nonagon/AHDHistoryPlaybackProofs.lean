import Nonagon.AHDHistoryModel
import DSP.AHD.HistoryRefinement

namespace Nonagon.AHDHistory

open DSP.AHD.Playback

noncomputable section

private theorem run_bind {S A B : Type} (action : StateM S A)
    (next : A → StateM S B) (state : S) :
    (action >>= next).run state =
      (next (action.run state).1).run (action.run state).2 := rfl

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

private theorem run_modify {S : Type} (state : S) (update : S → S) :
    (modify update : StateM S PUnit).run state = (⟨⟩, update state) := rfl

private theorem notReleaseB (voice : VoiceState ℝ) (h : voice.core.stage ≠ DSP.AHD.release) :
    DSP.AHD.isStage voice.core.stage DSP.AHD.release = false :=
  Bool.eq_false_iff.mpr (mt (isStage_iff _ _).mp h)

private theorem run_getVoice (memory : Memory ℝ) :
    (withVoice get).run memory = (memory.voice, memory) := by
  cases memory
  rfl

/-- Bypassing dispatch on an ordinary sample preserves the complete result. -/
theorem process_eq_processEvents (round : ℝ → ℝ)
    (step : DSP.AHD.Input ℝ → StateM (DSP.AHD.Memory ℝ) PUnit)
    (input : Sample ℝ) (memory : Memory ℝ) :
    (process step (processEvents round (travel step)) input).run memory =
      (processEvents round (travel step) input).run memory := by
  by_cases fast : input.ordinary memory.voice = true
  · have flags := fast
    simp only [Sample.ordinary, Bool.and_eq_true, Bool.not_eq_true',
      Option.isNone_iff_eq_none] at flags
    obtain ⟨⟨⟨⟨⟨⟨⟨⟨running, noStart⟩, forward⟩, backward⟩, trigger⟩, release⟩, stage⟩,
      recovery⟩, noTurn⟩ := flags
    have notRelease : memory.voice.core.stage ≠ DSP.AHD.release := by
      intro releasing
      have yes := (isStage_iff _ _).mpr releasing
      simp [yes] at stage
    have untouched := crossHistory_noBoundary input memory.voice memory.history running forward backward noTurn
    have regular := travel_ordinary step (input.phaseTravel input.phase input.deltas.deltaPhase)
      memory.voice recovery notRelease
    have sameStep : (sampleEvents round (travel step) input).run memory =
        (withVoice (runIntegrator step (input.integratorInput input.deltas.deltaPhase))).run memory := by
      simp only [sampleEvents, withVoice, run_bind, run_focus, run_get, forward, running, trigger,
        release, stage, untouched, Bool.true_and, Bool.false_or, Bool.false_eq_true,
        ↓reduceIte, Option.isNone]
      rw [regular]
      rfl
    simp only [process, processEvents, run_bind, run_getVoice, fast, noStart,
      Bool.false_eq_true, ↓reduceIte, sameStep]
  · simp only [process, run_bind, run_getVoice, Bool.eq_false_iff.mpr fast, Bool.false_eq_true, ↓reduceIte]

def travelSample (input : Sample ℝ) (voice : VoiceState ℝ) : VoiceState ℝ :=
  ((travel integrate (input.phaseTravel input.phase input.deltas.deltaPhase)).run voice).2

/-- A no-event sample uses the exact original signed-delta action, with its
live settings, existing stage progress and captured hold factor. -/
theorem process_ordinary (input : Sample ℝ) (memory : Memory ℝ)
    (running : input.transportRunning = true) (noStart : input.started = false)
    (forward : input.forwardCrossing = false) (backward : input.backwardCrossing = false)
    (trigger : input.trigger = false) (release : input.releaseRequested = false)
    (ordinary : memory.voice.recovery = none) (notRelease : memory.voice.core.stage ≠ DSP.AHD.release)
    (noTurn : input.turnaroundPhase = none) :
    let expected := (integrate (input.integratorInput input.deltas.deltaPhase)).run memory.voice.core
    let actual := (process integrate (processEvents id (travel integrate)) input).run memory
    actual.2.voice.core = expected.2 ∧ actual.1.level = expected.2.rawOutput ∧
      actual.2.history = memory.history := by
  have fast : input.ordinary memory.voice = true := by
    simp [Sample.ordinary, running, noStart, forward, backward, trigger, release,
      notReleaseB _ notRelease, ordinary, noTurn]
  simp only [process, run_bind, fast, ↓reduceIte, runIntegrator, withVoice, run_focus,
    run_get, run_pure, output]
  repeat' constructor

/-- Taking a forward observation on a non-triggering sample never substitutes
the split edge evaluation for that sample's full ordinary integration step. -/
theorem forward_untriggered_core (t : SteadyTiming) (edge before after : ℝ)
    (memory : Memory ℝ) (notRelease : memory.voice.core.stage ≠ DSP.AHD.release) :
    let input := sample t edge before after true false false false false
    let result := (process integrate (processEvents id (travel integrate)) input).run memory
    result.2.voice.core = (travelSample input memory.voice).core := by
  let input := sample t edge before after true false false false false
  have noPrior (voice : VoiceState ℝ) :
      ((crossHistory input voice).run memory.history).1 = none := by
    simp only [input, sample, crossHistory, Bool.not_true, Bool.true_or, Bool.false_eq_true,
      ↓reduceIte, run_bind, run_pure]
  have started : input.started = false := rfl
  have crossing : input.forwardCrossing = true := rfl
  have running : input.transportRunning = true := rfl
  have trigger : input.trigger = false := rfl
  have release : input.releaseRequested = false := rfl
  change ((process integrate (processEvents id (travel integrate)) input).run memory).2.voice.core =
    (travelSample input memory.voice).core
  rw [process_eq_processEvents]
  simp only [processEvents, sampleEvents, output, withVoice, run_bind, run_focus, run_get, run_set, run_pure,
    started, crossing, running, trigger, release, noPrior, notReleaseB _ notRelease, travelSample,
    Bool.false_eq_true, Bool.false_or, Bool.and_false,
    ↓reduceIte]

set_option maxHeartbeats 400000 in
/-- The generated forward path records the value at the edge before applying
the trigger, then integrates the remaining part of the sample. -/
theorem process_forward_trigger (t : SteadyTiming) (edge before after : ℝ)
    (memory : Memory ℝ) (left : 0 ≤ before) (right : 0 ≤ after) :
    let input := sample t edge before after true false true false false
    let arrived := ((travel integrate (input.phaseTravel edge before)).run memory.voice).2
    let restarted := ((start id input).run arrived).2
    let rendered := ((travel integrate (input.phaseTravel (edge + after) after)).run restarted).2
    let actual := (process integrate (processEvents id (travel integrate)) input).run memory
    actual.2.voice.core = rendered.core ∧
      actual.2.history = ((crossHistory input arrived).run memory.history).2 := by
  let input := sample t edge before after true false true false false
  have fits : after ≤ before + after := by linarith
  have split : input.afterCrossing = after := by
    simp [input, sample, Sample.afterCrossing, right, fits]
  have beforeAt : input.deltas.deltaPhase - after = before := by
    change before + after - after = before
    ring
  have edgeAt : input.phase - after = edge := by
    change edge + after - after = edge
    ring
  have started : input.started = false := rfl
  have forward : input.forwardCrossing = true := rfl
  have running : input.transportRunning = true := rfl
  have trigger : input.trigger = true := rfl
  let arrived := ((travel integrate (input.phaseTravel edge before)).run memory.voice).2
  let restarted := ((start id input).run arrived).2
  let rendered := ((travel integrate (input.phaseTravel (edge + after) after)).run restarted).2
  change ((process integrate (processEvents id (travel integrate)) input).run memory).2.voice.core = rendered.core ∧
    ((process integrate (processEvents id (travel integrate)) input).run memory).2.history =
      ((crossHistory input arrived).run memory.history).2
  simp only [process_eq_processEvents, processEvents, sampleEvents, output, withVoice, run_bind, run_focus, run_get,
    split, started, forward, running, trigger, edgeAt, beforeAt,
    Bool.false_eq_true, Bool.true_and, Bool.not_true, ↓reduceIte]
  repeat' constructor

def reverseSample (t : SteadyTiming) (edge before after : ℝ) : Sample ℝ :=
  let input := sample t edge before after false true false true false
  { input with deltas := ⟨before + after, 0⟩ }

/-- A matched reverse event uses the record selected by the ring cutoff at the
boundary. The remainder of the same sample uses the restored stage. -/
theorem process_matched_reverse (t : SteadyTiming) (edge before after : ℝ)
    (memory : Memory ℝ) (count : Fin (historyCapacity + 1)) (stage : RecordedStage ℝ)
    (left : before ≤ 0) (right : after ≤ 0)
    (cut : memory.history.IsCut edge count.val)
    (selected : ({ memory.history with count }).newestStage = some stage) :
    let input := reverseSample t edge before after
    let arrived := ((travel integrate (input.phaseTravel edge before)).run memory.voice).2
    let restored := restore t.settings stage edge arrived
    let action := if DSP.AHD.isStage restored.core.stage DSP.AHD.release then releaseVoice input
      else travel integrate (input.phaseTravel (edge + after) after)
    let actual := (process integrate (processEvents id (travel integrate)) input).run memory
    actual.2.voice.core = (action.run restored).2.core ∧
      actual.2.history = { memory.history with count } := by
  let input := reverseSample t edge before after
  have ringState := reverseCrossing_reads_cut input memory.voice memory.history count rfl rfl rfl rfl cut
  have picked : (crossHistory input memory.voice).run memory.history =
      (some stage, { memory.history with count }) := ringState.trans (by rw [selected])
  have fits : before + after ≤ after := by linarith
  have split : input.afterCrossing = after := by
    simp [input, reverseSample, sample, Sample.afterCrossing, right, fits]
  have beforeAt : input.deltas.deltaPhase - after = before := by
    change before + after - after = before
    ring
  have edgeAt : input.phase - after = edge := by
    change edge + after - after = edge
    ring
  have started : input.started = false := rfl
  have forward : input.forwardCrossing = false := rfl
  have running : input.transportRunning = true := rfl
  have trigger : input.trigger = false := rfl
  have release : input.releaseRequested = false := rfl
  let arrived := ((travel integrate (input.phaseTravel edge before)).run memory.voice).2
  let restored := restore input.settings stage input.edgePhase arrived
  let action := if DSP.AHD.isStage restored.core.stage DSP.AHD.release then releaseVoice input
    else travel integrate (input.phaseTravel input.phase after)
  change ((process integrate (processEvents id (travel integrate)) input).run memory).2.voice.core =
    (action.run restored).2.core ∧
    ((process integrate (processEvents id (travel integrate)) input).run memory).2.history =
      { memory.history with count }
  simp only [process_eq_processEvents, processEvents, sampleEvents, output, withVoice, run_bind,
    run_focus, run_get, run_pure,
    run_modify, split, picked, started, forward, running, trigger, release,
    edgeAt, beforeAt, Bool.false_eq_true, Bool.true_and, Bool.false_or,
    Bool.false_and, Option.isNone, ↓reduceIte]
  let state : Memory ℝ := ⟨restored, { memory.history with count }⟩
  let playback : StateM (Memory ℝ) PUnit :=
    if DSP.AHD.isStage restored.core.stage DSP.AHD.release then withVoice (releaseVoice input)
    else withVoice (travel integrate (input.phaseTravel input.phase after))
  change (playback.run state).2.voice.core = (action.run restored).2.core ∧
    (playback.run state).2.history = { memory.history with count }
  have focusAction : playback = withVoice action := by
    by_cases releasing : DSP.AHD.isStage restored.core.stage DSP.AHD.release = true
    · simp only [playback, action, releasing, if_true]
    · simp only [playback, action, releasing, Bool.false_eq_true, ↓reduceIte]
  rw [focusAction]
  exact ⟨rfl, rfl⟩

/-- An observed, strictly later forward trigger puts its pre-trigger record
into the same ordered tape consumed by the reverse rule. -/
theorem process_forward_records (t : SteadyTiming) (edge before after : ℝ)
    (memory : Memory ℝ) (records : List (Observation ℝ))
    (view : memory.history.Represents records)
    (ordered : records.Pairwise (fun a b => a.phase < b.phase))
    (later : ∀ entry ∈ records, entry.phase < edge)
    (left : 0 ≤ before) (right : 0 ≤ after) :
    let input := sample t edge before after true false true false false
    let arrived := ((travel integrate (input.phaseTravel edge before)).run memory.voice).2
    let actual := (process integrate (processEvents id (travel integrate)) input).run memory
    actual.2.history.Represents (records.drop (if records.length = historyCapacity then 1 else 0) ++
      [observe arrived t.settings edge]) := by
  intro input arrived actual
  rw [(process_forward_trigger t edge before after memory left right).2]
  exact crossHistory_fresh_refines input arrived memory.history records view ordered rfl rfl rfl later

/-- The sampled renderer restores the latest record from its chronological
tape. The tape invariant supplies the binary-search cutoff and selected slot. -/
theorem process_reverse_from_tape (t : SteadyTiming) (edge before after : ℝ)
    (memory : Memory ℝ) (records : List (Observation ℝ)) (entry : Observation ℝ)
    (view : memory.history.Represents records)
    (ordered : records.Pairwise (fun a b => a.phase < b.phase))
    (latest : (records.filter (fun o => decide (o.phase ≤ edge))).getLast? = some entry)
    (left : before ≤ 0) (right : after ≤ 0) :
    let input := reverseSample t edge before after
    let arrived := ((travel integrate (input.phaseTravel edge before)).run memory.voice).2
    let restored := restore t.settings entry.recorded edge arrived
    let action := if DSP.AHD.isStage restored.core.stage DSP.AHD.release then releaseVoice input
      else travel integrate (input.phaseTravel (edge + after) after)
    let actual := (process integrate (processEvents id (travel integrate)) input).run memory
    actual.2.voice.core = (action.run restored).2.core ∧
      actual.2.history.Represents (records.filter fun o => decide (o.phase ≤ edge)) := by
  obtain ⟨count, cut, kept⟩ := view.cut ordered edge
  have selected := kept.newest
  rw [latest] at selected
  obtain ⟨voice, history⟩ := process_matched_reverse t edge before after memory count entry.recorded
    left right cut selected
  intro input arrived restored action actual
  exact ⟨voice, history.symm ▸ kept⟩

end
end Nonagon.AHDHistory
