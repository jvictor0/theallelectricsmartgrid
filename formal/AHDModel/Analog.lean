import DSP.AHD.PhaseModel

namespace DSP.AHD.Analog

noncomputable section

inductive Step where
  | travel (delta : ℝ)
  | trigger (width : ℝ)

/-- The retained observations contain the prior envelope at each retrigger.
A silent envelope has no active segment. -/
structure TraceState (Envelope : Type) where
  phase : ℝ
  active : Option Envelope
  history : List (Option Envelope)

abbrev State := TraceState Segment

def TraceState.level {Envelope : Type} (s : TraceState Envelope)
    (render : Envelope → ℝ → ℝ) : ℝ :=
  match s.active with
  | none => 0
  | some envelope => render envelope s.phase

theorem TraceState.level_mem {Envelope : Type} (s : TraceState Envelope)
    {render : Envelope → ℝ → ℝ} (bounded : ∀ envelope q, render envelope q ∈ Set.Icc 0 1) :
    s.level render ∈ Set.Icc 0 1 := by
  unfold TraceState.level
  split
  · exact ⟨le_rfl, zero_le_one⟩
  · exact bounded _ _

def State.level (s : State) (c : Controls) : ℝ :=
  TraceState.level s (fun envelope q => envelope.level c q)

theorem State.level_mem (s : State) (c : Controls) : s.level c ∈ Set.Icc 0 1 := by
  exact TraceState.level_mem s (fun envelope q => envelope.level_mem c q)

def TraceState.move {Envelope : Type} (s : TraceState Envelope) (delta : ℝ) :
    TraceState Envelope :=
  { s with phase := s.phase + delta }

theorem TraceState.move_add {Envelope : Type} (s : TraceState Envelope) (a b : ℝ) :
    (s.move a).move b = s.move (a + b) := by
  simp [TraceState.move, add_assoc]

def TraceState.forward {Envelope : Type} (start : TraceState Envelope → ℝ → Envelope)
    (s : TraceState Envelope) : Step → TraceState Envelope
  | .travel delta => s.move delta
  | .trigger width =>
    { s with
      active := some (start s width)
      history := s.active :: s.history }

def backward {Envelope : Type} (s : TraceState Envelope) : Step → TraceState Envelope
  | .travel delta => s.move (-delta)
  | .trigger _ =>
    match s.history with
    | [] => s
    | prior :: rest => { s with active := prior, history := rest }

@[simp] theorem TraceState.backward_forward {Envelope : Type}
    (start : TraceState Envelope → ℝ → Envelope) (s : TraceState Envelope) (step : Step) :
    backward (TraceState.forward start s step) step = s := by
  cases step <;> simp [TraceState.forward, backward, TraceState.move]

private theorem rewind_finish {Envelope : Type} (start : TraceState Envelope → ℝ → Envelope)
    (s : TraceState Envelope) (steps : List Step) :
    steps.foldr (fun step state => backward state step) (steps.foldl (TraceState.forward start) s) = s := by
  induction steps generalizing s with
  | nil => rfl
  | cons first rest ih => simp [ih]

theorem TraceState.rewind_states {Envelope : Type} (start : TraceState Envelope → ℝ → Envelope)
    (s : TraceState Envelope) (steps : List Step) :
    steps.reverse.scanl backward (steps.foldl (TraceState.forward start) s) =
      (steps.scanl (TraceState.forward start) s).reverse := by
  induction steps generalizing s with
  | nil => simp
  | cons first rest ih =>
    simp only [List.reverse_cons, List.scanl_append, List.foldl_cons, List.scanl_cons]
    rw [ih]
    simp [List.foldl_reverse, rewind_finish]

def forward (c : Controls) : State → Step → State :=
  TraceState.forward (fun s width => c.segment s.phase (State.level s c) width)

@[simp] theorem forward_trigger_level (c : Controls) (s : State) (width : ℝ) :
    State.level (forward c s (.trigger width)) c = State.level s c :=
  c.level_at_trigger s.phase (State.level s c) width (State.level_mem s c)

/-- In exact phase travel with retained retriggers, the reverse traversal
replays every forward raw level under phase-dependent attack, hold, and decay. -/
theorem rewind_replays_phase_modulated (c : Controls) (s : State) (steps : List Step) :
    (steps.reverse.scanl backward (steps.foldl (forward c) s)).map (State.level · c) =
      ((steps.scanl (forward c) s).map (State.level · c)).reverse := by
  rw [forward, TraceState.rewind_states, List.map_reverse]

end
end DSP.AHD.Analog
