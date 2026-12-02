import DSP.AHD.PhaseProgress

namespace DSP.AHD

private theorem run_bind {S A B : Type} (action : StateM S A)
    (next : A → StateM S B) (state : S) :
    (action >>= next).run state =
      (next (action.run state).1).run (action.run state).2 := rfl

private theorem run_get {S : Type} (state : S) :
    (get : StateM S S).run state = (state, state) := rfl

/-- The effective derivative of stage position with respect to global phase. -/
noncomputable def Travel.positionRate (t : Travel ℝ) (stage : Stage) : ℝ :=
  if stage = attack then t.attackIncrement
  else if stage = hold then 1 / t.holdPhase else t.decayIncrement

/-- An interior step consumes all its travel and keeps the stage and its
anchors. The enclosing integrator then publishes the new level. -/
theorem advanceOne_interior (t : Travel ℝ) (s : Memory ℝ) (delta : ℝ)
    (holdPositive : s.stage = hold → 0 < t.holdPhase)
    (ratePositive : 0 < t.positionRate s.stage)
    (inside : 0 < s.position + delta * t.positionRate s.stage ∧
      s.position + delta * t.positionRate s.stage < 1)
    (floor : s.stage = attack → s.startOutput ≤ s.position + delta * t.attackIncrement) :
    (advanceOne t delta).run s =
      (.done 0, { s with position := s.position + delta * t.positionRate s.stage }) := by
  simp only [Travel.positionRate] at ratePositive inside ⊢
  by_cases zero : delta = 0
  · simp [zero, advanceOne, atMost]
  have moving : (atMost delta 0 && atMost 0 delta) = false := by
    by_cases sign : delta ≤ 0
    · have neg : ¬ 0 ≤ delta := fun pos => zero (le_antisymm sign pos)
      simp [atMost, sign, neg]
    · simp [atMost, sign]
  have test (stage : Stage) : isStage s.stage stage = true ↔ s.stage = stage := by
    simp [isStage, Fin.ext_iff]
  have nonzeroHold : (isStage s.stage hold && atMost t.holdPhase 0) = false := by
    by_cases holds : s.stage = hold
    · simp [atMost, not_le.mpr (holdPositive holds)]
    · have noHold := Bool.eq_false_iff.mpr fun eq => holds ((test hold).mp eq)
      simp [noHold]
  simp only [advanceOne, moving, Bool.false_eq_true, ↓reduceIte, run_bind, run_get,
    nonzeroHold, test]
  by_cases forward : 0 < delta
  · simp [below, forward, not_le.mpr ratePositive, inside.2, -one_div, -mul_ite]
  · by_cases attacks : s.stage = attack
    · simp [below, forward, attacks, isStage,
        not_le.mpr (by simpa [attacks] using ratePositive : 0 < t.attackIncrement),
        not_lt.mpr (floor attacks)]
    · simp only [attacks, if_false] at ratePositive inside
      simp [test, below, forward, attacks, not_le.mpr ratePositive, inside.1, -one_div, -mul_ite]

/-- On a sample entirely inside a stage, the shared AHD integrator adds
signed phase travel times the sampled rate. -/
theorem advanceOne_position (t : Travel ℝ) (s : Memory ℝ) (delta : ℝ)
    (holdPositive : s.stage = hold → 0 < t.holdPhase)
    (ratePositive : 0 < t.positionRate s.stage)
    (inside : 0 < s.position + delta * t.positionRate s.stage ∧
      s.position + delta * t.positionRate s.stage < 1)
    (floor : s.stage = attack → s.startOutput ≤ s.position + delta * t.attackIncrement) :
    ((advanceOne t delta).run s).2.position = s.position + delta * t.positionRate s.stage :=
  congrArg (fun result => result.2.position)
    (advanceOne_interior t s delta holdPositive ratePositive inside floor)

/-- The full integrator publishes the stage output after a single interior update. -/
theorem advance_interior (t : Travel ℝ) (s : Memory ℝ)
    (holdPositive : s.stage = hold → 0 < t.holdPhase)
    (ratePositive : 0 < t.positionRate s.stage)
    (inside : 0 < s.position + t.delta * t.positionRate s.stage ∧
      s.position + t.delta * t.positionRate s.stage < 1)
    (floor : s.stage = attack → s.startOutput ≤ s.position + t.delta * t.attackIncrement) :
    let next := { s with position := s.position + t.delta * t.positionRate s.stage }
    ((advance id t).run s).2 = { next with rawOutput := stageOutput next } := by
  have updated := advanceOne_interior t s t.delta holdPositive ratePositive inside floor
  simp only [advance, DSP.foldUntilM, run_bind, updated]
  rfl

/-- Ordinary phase playback uses the same interior update with the sampled
settings and the hold factor captured by the current envelope. -/
theorem advancePhase_interior (i : Input ℝ) (s : Memory ℝ) (active : activeStage s)
    (holdPositive : s.stage = hold → 0 < (travelFor s i).holdPhase)
    (ratePositive : 0 < (travelFor s i).positionRate s.stage)
    (inside : 0 < s.position + i.deltaPhase * (travelFor s i).positionRate s.stage ∧
      s.position + i.deltaPhase * (travelFor s i).positionRate s.stage < 1)
    (floor : s.stage = attack → s.startOutput ≤ s.position + i.deltaPhase * i.attackIncrement) :
    let next := { s with position := s.position + i.deltaPhase * (travelFor s i).positionRate s.stage }
    ((advancePhase (advance id) i).run s).2 = { next with rawOutput := stageOutput next } := by
  have notIdle : isStage s.stage idle = false := by
    rcases active with stage | stage | stage <;> simp [stage, isStage]
  simp only [advancePhase, run_bind, run_get, notIdle, Bool.false_and, Bool.false_eq_true, ↓reduceIte]
  exact advance_interior (travelFor s i) s holdPositive ratePositive inside floor

end DSP.AHD
