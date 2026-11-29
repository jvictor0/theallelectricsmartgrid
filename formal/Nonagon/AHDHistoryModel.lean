import DSP.AHD.SteadyProofs

namespace Nonagon.AHDHistory

open DSP.AHD.Playback

noncomputable section

/-- The fixed-grid proof uses the boundary stream supplied by Theory of
Time. Each boundary carries the effective forward trigger for the proof
trace. A reverse boundary receives that same trigger decision. -/
inductive Step where
  | travel (amount : {value : ℝ // 0 ≤ value})
  | crossing (triggered : Bool)

structure State where
  phase : ℝ
  envelope : Envelope ℝ
  history : List (Observation ℝ)

def initial : State := ⟨0, silentEnvelope, []⟩

def forward (t : SteadyTiming) (step : Step) (state : State) : State :=
  match step with
  | .travel amount =>
    let phase := state.phase + amount.val
    { state with phase, envelope := advance t.curve phase amount.val state.envelope }
  | .crossing triggered =>
    let entry := observe state.envelope t.curve t.holdFactor state.phase
    { state with
      envelope := if triggered then startAttack t state.envelope else state.envelope
      history := entry :: state.history }

/-- The fixed-grid specialization of the phase-ordered list. The newest
entry is at the crossing in a matched reverse trace. Consuming it here
is equivalent to leaving it until phase moves strictly below that edge. -/
def backward (t : SteadyTiming) (step : Step) (state : State) : State :=
  match step with
  | .travel amount =>
    let phase := state.phase - amount.val
    { state with phase, envelope := advance t.curve phase (-amount.val) state.envelope }
  | .crossing triggered =>
    match state.history with
    | [] => state
    | entry :: rest =>
      { state with
        envelope := if triggered then
          restore t.curve entry.recorded state.phase (state.envelope.level t.curve)
          else state.envelope
        history := rest }

def State.level (state : State) (t : SteadyTiming) : ℝ := state.envelope.level t.curve

def releaseSample (t : SteadyTiming) (delta : ℝ) (state : State) : State :=
  { state with envelope := release t.curve (delta * t.settings.releaseFactor) state.envelope }

theorem State.level_in_range (state : State) (t : SteadyTiming) :
    0 ≤ state.level t ∧ state.level t ≤ 1 :=
  level_bounds _ _

theorem forward_steady (t : SteadyTiming) (step : Step) (state : State)
    (lawful : state.envelope.steady) : (forward t step state).envelope.steady := by
  cases step with
  | travel amount =>
    rcases lawful with silentAt | ⟨p, nonnegative, coordinateAt⟩
    · left
      simp [forward, silentAt, advance, silentEnvelope, isStage]
    · right
      exact ⟨p + amount.val, add_nonneg nonnegative amount.property, by
        simp [forward, coordinateAt, advance, atCoordinate, isStage]⟩
  | crossing triggered =>
    cases triggered
    · exact lawful
    · exact startAttack_steady t state.envelope

theorem backward_forward (t : SteadyTiming) (step : Step) (state : State)
    (lawful : state.envelope.steady) : backward t step (forward t step state) = state := by
  cases step with
  | travel amount =>
    rcases lawful with silentAt | ⟨p, _, coordinateAt⟩
    · cases state
      simp_all [forward, backward, advance, silentEnvelope, isStage]
    · cases state
      simp_all [forward, backward, advance, atCoordinate, isStage]
  | crossing triggered =>
    cases triggered
    · cases state
      rfl
    · cases state
      simp [forward, backward, undo_forward_trigger t _ _ lawful]

def runForward (t : SteadyTiming) (steps : List Step) (state : State) : State :=
  steps.foldl (fun previous step => forward t step previous) state

def runBackward (t : SteadyTiming) (steps : List Step) (state : State) : State :=
  steps.foldr (backward t) state

theorem rewind_returns_state (t : SteadyTiming) (steps : List Step) (state : State)
    (lawful : state.envelope.steady) : runBackward t steps (runForward t steps state) = state := by
  induction steps generalizing state with
  | nil => rfl
  | cons step rest ih =>
    change backward t step (runBackward t rest (runForward t rest (forward t step state))) = state
    rw [ih (forward t step state) (forward_steady t step state lawful)]
    exact backward_forward t step state lawful

def forwardStates (t : SteadyTiming) : List Step → State → List State
  | [], state => [state]
  | step :: rest, state => state :: forwardStates t rest (forward t step state)

def backwardStates (t : SteadyTiming) : List Step → State → List State
  | [], state => [state]
  | step :: rest, state =>
    backwardStates t rest state ++ [backward t step (runBackward t rest state)]

/-- Every observation in a matched rewind agrees with its forward state.
The history records the actual stage, so envelopes may span multiple cells. -/
theorem rewind_replays_states (t : SteadyTiming) (steps : List Step) (state : State)
    (lawful : state.envelope.steady) :
    backwardStates t steps (runForward t steps state) =
      (forwardStates t steps state).reverse := by
  induction steps generalizing state with
  | nil => rfl
  | cons step rest ih =>
    let crossed := forward t step state
    change backwardStates t rest (runForward t rest crossed) ++
      [backward t step (runBackward t rest (runForward t rest crossed))] =
      (state :: forwardStates t rest crossed).reverse
    have stable := forward_steady t step state lawful
    rw [ih crossed stable, rewind_returns_state t rest crossed stable,
      backward_forward t step state lawful, List.reverse_cons]

theorem rewind_replays_levels (t : SteadyTiming) (steps : List Step) (state : State)
    (lawful : state.envelope.steady) :
    (backwardStates t steps (runForward t steps state)).map (·.level t) =
      ((forwardStates t steps state).map (·.level t)).reverse := by
  rw [rewind_replays_states t steps state lawful, List.map_reverse]

end
end Nonagon.AHDHistory
