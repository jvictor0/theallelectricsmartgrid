import DSP.AHD.SteadyProofs

namespace Nonagon.AHDHistory

open DSP.AHD.Playback

noncomputable section

/-- Each boundary carries the effective trigger accepted by the envelope. -/
inductive Step where
  | travel (amount : {value : ℝ // 0 ≤ value})
  | crossing (triggered : Bool)

structure State where
  phase : ℝ
  voice : VoiceState ℝ
  history : List (Observation ℝ)

def initial : State := ⟨0, VoiceState.initial, []⟩

def sample (t : SteadyTiming) (edge before after : ℝ)
    (forward backward trigger reverse release : Bool) : Sample ℝ :=
  ⟨t.settings, ⟨before + after, before + after⟩, t.holdFactor, forward, backward,
    trigger, reverse, release, after, edge, edge + after, true, false, none⟩

def move (t : SteadyTiming) (delta : ℝ) (state : State) : State :=
  let phase := state.phase + delta
  let input := sample t phase delta 0 false false false false false
  let step := travel integrate (input.phaseTravel phase delta)
  let voice := (step.run state.voice).2
  { state with phase, voice }

def turnaround (phase : ℝ) (state : State) : State :=
  { state with history := state.history.filter (fun entry => decide (entry.phase ≤ phase)) }

def crossedHistory (state : State) : List (Observation ℝ) :=
  (turnaround state.phase state).history

def forward (t : SteadyTiming) (step : Step) (state : State) : State :=
  match step with
  | .travel amount => move t amount.val state
  | .crossing triggered =>
    let entry := observe state.voice t.settings state.phase
    let prior := (crossedHistory state).filter (fun old => decide (old.phase < state.phase))
    let input := sample t state.phase 0 0 true false triggered false false
    let voice := if triggered then ((start id input).run state.voice).2 else state.voice
    { state with
      voice
      history := (entry :: prior).take historyCapacity }

def backward (t : SteadyTiming) (step : Step) (state : State) : State :=
  match step with
  | .travel amount => move t (-amount.val) state
  | .crossing triggered =>
    let history := crossedHistory state
    let voice := if triggered then
      match history with
      | [] => state.voice
      | newest :: _ => restore t.settings newest.recorded state.phase state.voice
      else state.voice
    { state with voice, history }

def releaseSample (t : SteadyTiming) (delta : ℝ) (state : State) : State :=
  let input := sample t state.phase delta 0 false false false false true
  { state with voice := ((releaseVoice input).run state.voice).2 }

def State.historyFits (state : State) : Prop := state.history.length ≤ historyCapacity

theorem initial_history_bounded : initial.historyFits := by
  simp [State.historyFits, initial]

theorem forward_history_bounded (t : SteadyTiming) (step : Step) (state : State)
    (bounded : state.historyFits) : (forward t step state).historyFits := by
  cases step with
  | travel => exact bounded
  | crossing =>
    simp only [State.historyFits, forward, List.length_take]
    exact Nat.min_le_left _ _

theorem backward_history_bounded (t : SteadyTiming) (step : Step) (state : State)
    (bounded : state.historyFits) : (backward t step state).historyFits := by
  cases step with
  | travel => exact bounded
  | crossing =>
    exact (List.length_filter_le _ _).trans bounded

theorem release_history_bounded (t : SteadyTiming) (delta : ℝ) (state : State)
    (bounded : state.historyFits) : (releaseSample t delta state).historyFits := bounded

theorem turnaround_history_bounded (phase : ℝ) (state : State) (bounded : state.historyFits) :
    (turnaround phase state).historyFits :=
  (List.length_filter_le _ _).trans bounded

theorem clear_history_bounded (state : State) : ({ state with history := [] } : State).historyFits := by
  simp [State.historyFits]

/-- A matched reverse trigger uses the saved stage and leaves the current
level continuous at the crossing, before integrating the rest of the sample. -/
theorem backward_crossing_level (t : SteadyTiming) (triggered : Bool) (state : State)
    (lo : 0 ≤ state.voice.core.rawOutput) (hi : state.voice.core.rawOutput ≤ 1) :
    (backward t (.crossing triggered) state).voice.core.rawOutput = state.voice.core.rawOutput := by
  cases triggered
  · rfl
  · cases h : crossedHistory state with
    | nil => simp [backward, h]
    | cons entry rest => simpa [backward, h] using restore_level t.settings entry.recorded state.phase state.voice lo hi

end
end Nonagon.AHDHistory
