import Nonagon.AHDOneCell
import Nonagon.AHDSampleProofs

noncomputable section

namespace Nonagon.AHDReverse

/-- Within a forward cell, the envelope either started at its lower edge or
is silent. Known coordinates in a silent cell can continue past decay. -/
def ForwardCellState (t : Timing) (f : VoiceTick → Bool) (s : State) : Prop :=
  if f s.cell then s.envelope = .known (s.phase - t.cellPhase s.cell)
  else s.envelope = .silent ∨ ∃ p, s.envelope = .known p ∧ t.decayEnd ≤ p

theorem ForwardCellState.level {t : Timing} {f : VoiceTick → Bool} {s : State}
    (h : ForwardCellState t f s) : s.level t = cellLevel t f s.cell s.phase := by
  cases fired : f s.cell
  · simp only [ForwardCellState, fired, Bool.false_eq_true, ↓reduceIte] at h
    rcases h with silent | ⟨p, known, ended⟩
    · simp [State.level, silent, cellLevel, fired, Envelope.level]
    · simpa [State.level, known, cellLevel, fired] using level_after_decay t ended
  · simpa [State.level, ForwardCellState, cellLevel, fired] using
      congrArg (Envelope.level t) (by simpa [ForwardCellState, fired] using h :
        s.envelope = .known (s.phase - t.cellPhase s.cell))

theorem ForwardCellState.tick {t : Timing} {f : VoiceTick → Bool} {s : State}
    (h : ForwardCellState t f s) {delta : ℝ} (nonneg : 0 ≤ delta) :
    ForwardCellState t f (forwardTick t s delta) := by
  have cell : (forwardTick t s delta).cell = s.cell := rfl
  cases fired : f s.cell
  · simp only [ForwardCellState, cell, fired, Bool.false_eq_true, ↓reduceIte] at h ⊢
    rcases h with h | ⟨p, h, ended⟩
    · exact Or.inl (by simp [forwardTick, h])
    · exact Or.inr ⟨p + delta, by simp [forwardTick, h], by linarith⟩
  · simp only [ForwardCellState, cell, fired, ↓reduceIte] at h ⊢
    simp [forwardTick, h]
    ring

theorem ForwardCellState.cross {t : Timing} {f : VoiceTick → Bool} {s : State}
    (h : ForwardCellState t f s) (fits : t.decayEnd ≤ t.cellWidth)
    (atEdge : s.phase = t.cellPhase (s.cell + 1)) : ForwardCellState t f (forwardCell t f s) := by
  have expired : s.envelope = .silent ∨ ∃ p, s.envelope = .known p ∧ t.decayEnd ≤ p := by
    cases fired : f s.cell
    · simpa [ForwardCellState, fired] using h
    · have coordinate : s.phase - t.cellPhase s.cell = t.cellWidth := by
        rw [atEdge, t.cellPhase_step, add_sub_cancel_left]
      exact Or.inr ⟨t.cellWidth, by simpa [ForwardCellState, fired, coordinate] using h, fits⟩
  have zero : s.level t = 0 := by
    rcases expired with silent | ⟨_, known, ended⟩
    · simp [State.level, silent, Envelope.level]
    · simpa [State.level, known] using level_after_decay t ended
  change (if f (s.cell + 1) then _ else _)
  cases fired : f (s.cell + 1)
  · rcases expired with silent | ⟨p, known, ended⟩
    · exact Or.inl (by simp [forwardCell, fired, silent, planWaiting])
    · exact Or.inr ⟨p, by simp [forwardCell, fired, known, planWaiting], ended⟩
  · simp [forwardCell, fired, zero, atEdge]

/-- Finite traces use the same guarded transition relation as the sample
refinement theorem. Their signed direction and boundary order are explicit. -/
inductive AlignedTrace (t : Timing) (f : VoiceTick → Bool) (forward : Bool) :
    State → State → Prop
  | empty (s : State) : AlignedTrace t f forward s s
  | extend {start s next : State} {delta : ℝ} {up down : Bool}
      (prior : AlignedTrace t f forward start s)
      (step : SampleActions t f s delta up down next)
      (direction : if forward then 0 ≤ delta else delta ≤ 0) :
      AlignedTrace t f forward start next

theorem AlignedTrace.forward_cell {t : Timing} {f : VoiceTick → Bool} {start s : State}
    (trace : AlignedTrace t f true start s) (fits : t.decayEnd ≤ t.cellWidth)
    (initial : ForwardCellState t f start) : ForwardCellState t f s := by
  induction trace with
  | empty => exact initial
  | extend _ step direction ih =>
    simp only [↓reduceIte] at direction
    cases step with
    | stationary => exact ih
    | forward _ within => exact ih.tick within.1.le
    | backward _ within => exact False.elim (by have := within.1; linarith)
    | forwardEdge _ within arrives => exact (ih.tick within.1.le).cross fits arrives
    | backwardEdge _ _ within => exact False.elim (by have := within.1; linarith)

theorem AlignedTrace.backward_cell {t : Timing} {f : VoiceTick → Bool} {start s : State}
    (trace : AlignedTrace t f false start s) (fits : t.decayEnd ≤ t.cellWidth)
    (initial : start.envelope = replay t f start.cell start.phase) :
    s.envelope = replay t f s.cell s.phase := by
  induction trace with
  | empty => exact initial
  | @extend s _ _ _ _ _ step direction ih =>
    simp only [↓reduceIte, Bool.false_eq_true] at direction
    cases step with
    | stationary => exact ih
    | forward _ within => exact False.elim (by have := within.1; linarith)
    | backward delta within =>
      obtain ⟨cell, phase, envelope⟩ := s
      dsimp only at ih
      subst envelope
      exact replay_tick t f cell phase delta within.1.le fits
    | forwardEdge _ within _ => exact False.elim (by have := within.1; linarith)
    | backwardEdge delta departs _ =>
      obtain ⟨cell, phase, envelope⟩ := s
      dsimp only at ih departs
      subst envelope phase
      rw [replay_crossing]
      change _ = replay t f (cell - 1) (t.cellPhase cell - delta)
      have edge : cell - 1 + 1 = cell := sub_add_cancel cell 1
      simpa only [edge] using replay_entry_tick t f (cell - 1) delta fits

/-- The two traversals can have different sample counts or spacings. At any
common phase in the same cell their envelope levels agree. -/
theorem aligned_traces_same_phase {t : Timing} {f : VoiceTick → Bool}
    {forwardStart backwardStart forward backward : State}
    (fits : t.decayEnd ≤ t.cellWidth)
    (forwardTrace : AlignedTrace t f true forwardStart forward)
    (backwardTrace : AlignedTrace t f false backwardStart backward)
    (forwardInitial : ForwardCellState t f forwardStart)
    (backwardInitial : backwardStart.envelope = replay t f backwardStart.cell backwardStart.phase)
    (sameCell : forward.cell = backward.cell) (samePhase : forward.phase = backward.phase) :
    forward.level t = backward.level t := by
  have before := (forwardTrace.forward_cell fits forwardInitial).level
  have after := backwardTrace.backward_cell fits backwardInitial
  rw [before, sameCell, samePhase]
  simpa only [State.level, after] using (replay_level t f backward.cell backward.phase).symm

/-- A known coordinate can outlive several silent cells. To reverse from a
forward traversal, that coordinate still identifies its original trigger. -/
def TriggerHistory (t : Timing) (f : VoiceTick → Bool) (s : State) : Prop :=
  ∃ origin, origin ≤ s.cell ∧ f origin = true ∧
    (∀ cell, origin < cell → cell ≤ s.cell → f cell = false) ∧
    s.envelope = .known (s.phase - t.cellPhase origin)

private theorem Timing.cellPhase_mono (t : Timing) {a b : VoiceTick} (order : a ≤ b) :
    t.cellPhase a ≤ t.cellPhase b :=
  mul_le_mul_of_nonneg_right (by exact_mod_cast order) t.cellWidth_pos.le

private theorem TriggerHistory.forwardState {t : Timing} {f : VoiceTick → Bool} {s : State}
    (history : TriggerHistory t f s) (inCell : s.inCell t) (fits : t.decayEnd ≤ t.cellWidth) :
    ForwardCellState t f s := by
  obtain ⟨origin, before, fired, quiet, known⟩ := history
  cases h : f s.cell
  · have strict : origin < s.cell := lt_of_le_of_ne before (by
      intro same
      rw [same, h] at fired
      contradiction)
    have after := t.cellPhase_mono (Int.add_one_le_iff.mpr strict)
    rw [t.cellPhase_step] at after
    unfold ForwardCellState
    rw [h, if_neg Bool.false_ne_true]
    exact Or.inr ⟨_, known, by linarith [inCell.1]⟩
  · have same : origin = s.cell := le_antisymm before (by
      apply le_of_not_gt
      intro lt
      exact Bool.false_ne_true ((quiet s.cell lt le_rfl).symm.trans h))
    simpa only [ForwardCellState, h, ↓reduceIte, same] using known

private theorem TriggerHistory.tickForward {t : Timing} {f : VoiceTick → Bool} {s : State}
    (h : TriggerHistory t f s) (delta : ℝ) : TriggerHistory t f (forwardTick t s delta) := by
  obtain ⟨origin, before, fired, quiet, known⟩ := h
  refine ⟨origin, before, fired, quiet, ?_⟩
  simp [forwardTick, known]
  ring

private theorem TriggerHistory.tickBackward {t : Timing} {f : VoiceTick → Bool} {s : State}
    (h : TriggerHistory t f s) (delta : ℝ) : TriggerHistory t f (backwardTick t s delta) := by
  obtain ⟨origin, before, fired, quiet, known⟩ := h
  refine ⟨origin, before, fired, quiet, ?_⟩
  simp [backwardTick, known]
  ring

private theorem TriggerHistory.crossForward {t : Timing} {f : VoiceTick → Bool} {s : State}
    (h : TriggerHistory t f s) (fits : t.decayEnd ≤ t.cellWidth)
    (atEdge : s.phase = t.cellPhase (s.cell + 1)) : TriggerHistory t f (forwardCell t f s) := by
  obtain ⟨origin, before, fired, quiet, known⟩ := h
  cases hit : f (s.cell + 1)
  · refine ⟨origin, Int.le_add_one before, fired, ?_, ?_⟩
    · intro c later visited
      change c ≤ s.cell + 1 at visited
      by_cases same : c = s.cell + 1
      · simpa only [same] using hit
      · exact quiet c later (Int.le_of_lt_add_one (lt_of_le_of_ne visited same))
    · simp [forwardCell, hit, known, planWaiting]
  · have after := t.cellPhase_mono before
    have elapsed : t.decayEnd ≤ s.phase - t.cellPhase origin := by
      rw [atEdge, t.cellPhase_step]
      linarith
    have zero : s.level t = 0 := by
      simpa only [State.level, known] using level_after_decay t elapsed
    refine ⟨s.cell + 1, le_rfl, hit, ?_, ?_⟩
    · intro c later visited
      exact False.elim (not_lt_of_ge visited later)
    · simp [forwardCell, hit, zero, atEdge]

private theorem TriggerHistory.crossBackward {t : Timing} {f : VoiceTick → Bool} {s : State}
    (h : TriggerHistory t f s) (fits : t.decayEnd ≤ t.cellWidth)
    (atEdge : s.phase = t.cellPhase s.cell) {delta : ℝ} :
    let next := backwardTick t (backwardCell t f s) delta
    TriggerHistory t f next ∨ next.envelope = replay t f next.cell next.phase := by
  obtain ⟨origin, before, fired, quiet, known⟩ := h
  cases hit : f s.cell
  · have earlier : origin ≤ s.cell - 1 := by
      have ne : origin ≠ s.cell := by intro eq; rw [eq, hit] at fired; contradiction
      exact Int.le_sub_one_of_lt (lt_of_le_of_ne before ne)
    have remains : TriggerHistory t f (backwardCell t f s) :=
      ⟨origin, earlier, fired, fun c later visited => quiet c later (visited.trans (Int.sub_le_self _ (by decide))), by simp [backwardCell, hit, known, planWaiting]⟩
    exact Or.inl (remains.tickBackward delta)
  · have same : origin = s.cell := le_antisymm before (by
      apply le_of_not_gt
      intro lt
      exact Bool.false_ne_true ((quiet s.cell lt le_rfl).symm.trans hit))
    have env : s.envelope = .known 0 := by rw [known, same, atEdge, sub_self]
    have zero : (Envelope.known 0).level t = 0 := by
      simpa only [zero_div] using attack_level t 0 le_rfl zero_le_one
    have entered : backwardCell t f s = ⟨s.cell - 1, t.cellPhase s.cell, planIdle t f (s.cell - 1)⟩ := by
      simp [backwardCell, hit, env, atEdge, State.level, zero, undoTrigger]
    right
    rw [entered]
    change _ = replay t f (s.cell - 1) (t.cellPhase s.cell - delta)
    simpa only [sub_add_cancel] using replay_entry_tick t f (s.cell - 1) delta fits

theorem AlignedTrace.forward_history {t : Timing} {f : VoiceTick → Bool} {start s : State}
    (trace : AlignedTrace t f true start s) (fits : t.decayEnd ≤ t.cellWidth)
    (history : TriggerHistory t f start) : TriggerHistory t f s := by
  induction trace with
  | empty => exact history
  | extend _ step direction ih =>
    simp only [↓reduceIte] at direction
    cases step with
    | stationary => exact ih
    | forward _ _ => exact ih.tickForward _
    | backward _ within => exact False.elim (by have := within.1; linarith)
    | forwardEdge _ _ arrives => exact (ih.tickForward _).crossForward fits arrives
    | backwardEdge _ _ within => exact False.elim (by have := within.1; linarith)

theorem AlignedTrace.backward_history {t : Timing} {f : VoiceTick → Bool} {start s : State}
    (trace : AlignedTrace t f false start s) (fits : t.decayEnd ≤ t.cellWidth)
    (history : TriggerHistory t f start) :
    TriggerHistory t f s ∨ s.envelope = replay t f s.cell s.phase := by
  induction trace with
  | empty => exact Or.inl history
  | extend _ step direction ih =>
    rcases ih with known | replaying
    · simp only [Bool.false_eq_true, ↓reduceIte] at direction
      cases step with
      | stationary => exact Or.inl known
      | forward _ within => exact False.elim (by have := within.1; linarith)
      | backward delta _ => exact Or.inl (known.tickBackward delta)
      | forwardEdge _ within _ => exact False.elim (by have := within.1; linarith)
      | backwardEdge _ departs _ => exact known.crossBackward fits departs
    · exact Or.inr ((AlignedTrace.empty _ |>.extend step direction).backward_cell fits replaying)

theorem AlignedTrace.inCell {t : Timing} {f : VoiceTick → Bool} {start s : State} {forward : Bool}
    (trace : AlignedTrace t f forward start s) (initial : start.inCell t) : s.inCell t := by
  induction trace with
  | empty => exact initial
  | extend _ step _ ih =>
    cases step with
    | stationary => exact ih
    | forward _ within => exact forwardTick_inCell _ _ _ ih within
    | backward _ within => exact backwardTick_inCell _ _ _ ih within
    | forwardEdge _ _ arrives => exact forwardCell_inCell _ _ _ arrives
    | backwardEdge _ departs within =>
      exact backwardTick_inCell _ _ _ (backwardCell_inCell _ _ _ departs) within

private theorem cellLevel_atLower (t : Timing) (f : VoiceTick → Bool) (cell : VoiceTick) :
    cellLevel t f cell (t.cellPhase cell) = 0 := by
  have zero : (Envelope.known 0).level t = 0 := by
    simpa only [zero_div] using attack_level t 0 le_rfl zero_le_one
  simp [cellLevel, zero]

private theorem cellLevel_atUpper (t : Timing) (f : VoiceTick → Bool) (cell : VoiceTick)
    (fits : t.decayEnd ≤ t.cellWidth) : cellLevel t f cell (t.cellPhase (cell + 1)) = 0 := by
  simp [t.cellPhase_step, cellLevel, level_after_decay t fits]

private theorem cellLevel_same_phase (t : Timing) (f : VoiceTick → Bool)
    (fits : t.decayEnd ≤ t.cellWidth) (a b : State)
    (inA : a.inCell t) (inB : b.inCell t) (samePhase : a.phase = b.phase) :
    cellLevel t f a.cell a.phase = cellLevel t f b.cell b.phase := by
  have adjacent (a b : State) (order : a.cell < b.cell) (inA : a.inCell t) (inB : b.inCell t)
      (phase : a.phase = b.phase) : cellLevel t f a.cell a.phase = cellLevel t f b.cell b.phase := by
    have near := t.cellPhase_mono (Int.add_one_le_iff.mpr order)
    have upper : a.phase = t.cellPhase (a.cell + 1) :=
      le_antisymm inA.2 (near.trans (inB.1.trans_eq phase.symm))
    have lower : b.phase = t.cellPhase b.cell := le_antisymm
      ((phase.symm.trans upper).le.trans near) inB.1
    rw [upper, lower, cellLevel_atUpper t f a.cell fits, cellLevel_atLower]
  rcases lt_trichotomy a.cell b.cell with lt | eq | gt
  · exact adjacent a b lt inA inB samePhase
  · rw [eq, samePhase]
  · exact (adjacent b a gt inB inA samePhase.symm).symm

/-- A forward run may turn around with a known coordinate, even after several
silent cells. The backward run can then use that coordinate or enter recovery. -/
theorem aligned_round_trip_same_phase {t : Timing} {f : VoiceTick → Bool}
    {start forward turn backward : State}
    (fits : t.decayEnd ≤ t.cellWidth)
    (history : TriggerHistory t f start)
    (before : AlignedTrace t f true start forward)
    (toTurn : AlignedTrace t f true start turn)
    (after : AlignedTrace t f false turn backward)
    (initialInCell : start.inCell t) (samePhase : forward.phase = backward.phase) :
    forward.level t = backward.level t := by
  have inForward := before.inCell initialInCell
  have inBackward := after.inCell (toTurn.inCell initialInCell)
  rw [((before.forward_history fits history).forwardState inForward fits).level,
    cellLevel_same_phase t f fits forward backward inForward inBackward samePhase]
  rcases after.backward_history fits (toTurn.forward_history fits history) with known | replaying
  · exact ((known.forwardState inBackward fits).level).symm
  · simpa only [State.level, replaying] using (replay_level t f backward.cell backward.phase).symm

/-- Starting from a forward trigger with no earlier contribution establishes
the history needed by the round-trip theorem. -/
theorem triggerHistory_atTrigger {t : Timing} {f : VoiceTick → Bool} {s : State}
    (fired : f s.cell = true) (atEdge : s.phase = t.cellPhase s.cell)
    (attack : s.envelope = .known 0) : TriggerHistory t f s := by
  refine ⟨s.cell, le_rfl, fired, fun _ a b => False.elim (not_lt_of_ge b a), ?_⟩
  simpa only [atEdge, sub_self] using attack

end Nonagon.AHDReverse
