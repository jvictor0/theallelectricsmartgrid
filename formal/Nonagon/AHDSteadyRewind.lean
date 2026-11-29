import DSP.AHD.PhaseProgress
import DSP.AHD.RestoreProofs
import Nonagon.AHDTracePrefix

namespace Nonagon.AHDHistory

open DSP.AHD.Playback
open DSP.AHD (activeStage phaseAt stageOutput levelAtPhase travelFor TimingValid ValidCore)

noncomputable section

private def inputFor (t : SteadyTiming) (delta : ℝ) : DSP.AHD.Input ℝ :=
  ⟨delta, delta + 0, t.holdFactor, t.settings.attackIncrement, t.settings.holdLoops,
    t.settings.decayIncrement, t.settings.releaseFactor, false, false⟩

private def timingFor (t : SteadyTiming) (factor : ℝ) : DSP.AHD.Travel ℝ :=
  ⟨0, t.settings.attackIncrement, t.settings.holdLoops * factor, t.settings.decayIncrement⟩

def Silent (core : DSP.AHD.Memory ℝ) : Prop :=
  core.stage = DSP.AHD.idle ∧ core.armed = false

structure Geometry where
  holdFactor : ℝ
  startOutput : ℝ
  phase : ℝ

def geometry (t : SteadyTiming) (core : DSP.AHD.Memory ℝ) : Option Geometry := by
  classical
  exact if Silent core then none
    else some ⟨core.holdFactor, core.startOutput, phaseAt (timingFor t core.holdFactor) core⟩

private def Geometry.travel (amount : ℝ) (g : Geometry) : Geometry :=
  { g with phase := g.phase + amount }

structure Ordinary (voice : VoiceState ℝ) : Prop where
  valid : ValidCore voice.core
  raw : voice.core.rawOutput = stageOutput voice.core
  noRecovery : voice.recovery = none
  factorNonneg : 0 ≤ voice.core.holdFactor

private theorem Ordinary.forwardVoice (t : SteadyTiming) (voice : VoiceState ℝ)
    (ok : Ordinary voice) (holdNonneg : 0 ≤ t.settings.holdLoops) :
    ForwardVoice voice t.settings :=
  ⟨ok.noRecovery, ok.valid.stage, ok.valid.positionNonneg,
    ok.valid.positionAtMostOne, ok.valid.idlePosition, ok.valid.idleAge, ok.valid.attackFloor,
    mul_nonneg holdNonneg ok.factorNonneg, ok.raw⟩

private theorem active_or_armed (core : DSP.AHD.Memory ℝ) (valid : ValidCore core)
    (notSilent : ¬ Silent core) : activeStage core ∨ (core.stage = DSP.AHD.idle ∧ core.armed = true) := by
  rcases valid.stage with attack | hold | decay | idle
  · exact Or.inl (Or.inl attack)
  · exact Or.inl (Or.inr (Or.inl hold))
  · exact Or.inl (Or.inr (Or.inr decay))
  · cases h : core.armed
    · exact (notSilent ⟨idle, h⟩).elim
    · exact Or.inr ⟨idle, rfl⟩

private theorem motion_of_move (t : SteadyTiming) (delta : ℝ) (state : State)
    (ready : Ordinary state.voice) :
    let next := (integrate (inputFor t delta)).run state.voice.core
    (move t delta state).voice.core = next.2 ∧ (move t delta state).voice.recovery = none := by
  have stage : state.voice.core.stage ≠ DSP.AHD.release := by
    rcases ready.valid.stage with h | h | h | h <;> rw [h] <;> decide
  let phase := state.phase + delta
  let input := sample t phase delta 0 false false false false false
  have step := travel_ordinary integrate (input.phaseTravel phase delta) state.voice ready.noRecovery stage
  change ((travel integrate (input.phaseTravel phase delta)).run state.voice).2.core =
      ((integrate (inputFor t delta)).run state.voice.core).2 ∧
    ((travel integrate (input.phaseTravel phase delta)).run state.voice).2.recovery = none
  rw [step]
  exact ⟨rfl, ready.noRecovery⟩

private theorem run_bind {S A B : Type} (action : StateM S A)
    (next : A → StateM S B) (state : S) :
    (action >>= next).run state =
      (next (action.run state).1).run (action.run state).2 := rfl

private theorem silent_motion (i : DSP.AHD.Input ℝ) (core : DSP.AHD.Memory ℝ) (silent : Silent core) :
    (integrate i).run core = (⟨⟩, core) := by
  have getCore : (get : StateM (DSP.AHD.Memory ℝ) (DSP.AHD.Memory ℝ)).run core = (core, core) := rfl
  simp only [integrate, DSP.AHD.advancePhase, run_bind, getCore,
    (isStage_iff _ _).mpr silent.1, silent.2, Bool.not_false, Bool.and_self, ↓reduceIte]
  rfl

private theorem timing_valid (t : SteadyTiming) (factor : ℝ)
    (hold : 0 ≤ t.settings.holdLoops) (factorOK : 0 ≤ factor) :
    TimingValid (timingFor t factor) :=
  ⟨t.attackPositive, mul_nonneg hold factorOK, t.decayPositive⟩

private theorem phase_at_le_floor (t : SteadyTiming) (core : DSP.AHD.Memory ℝ)
    (valid : ValidCore core) (holdNonneg : 0 ≤ t.settings.holdLoops) (factorNonneg : 0 ≤ core.holdFactor) :
    core.startOutput / t.settings.attackIncrement ≤ phaseAt (timingFor t core.holdFactor) core := by
  let shape := timingFor t core.holdFactor
  have h := (timing_valid t _ holdNonneg factorNonneg).hold_nonneg
  have bound : core.startOutput / t.settings.attackIncrement ≤ 1 / t.settings.attackIncrement :=
    div_le_div_of_nonneg_right valid.startAtMostOne t.attackPositive.le
  change _ ≤ phaseAt shape core
  rcases valid.stage with attack | hold | decay | idle
  · have pos := div_le_div_of_nonneg_right (valid.attackFloor attack) t.attackPositive.le
    simpa [phaseAt, attack, shape, timingFor] using pos
  · have age := mul_nonneg valid.positionNonneg h
    simp only [phaseAt, hold, (by decide : DSP.AHD.hold ≠ DSP.AHD.attack), ↓reduceIte]
    exact bound.trans (le_add_of_nonneg_right age)
  · have age := div_nonneg valid.positionNonneg t.decayPositive.le
    simp only [phaseAt, decay, (by decide : DSP.AHD.decay ≠ DSP.AHD.attack),
      (by decide : DSP.AHD.decay ≠ DSP.AHD.hold), ↓reduceIte]
    exact bound.trans ((le_add_of_nonneg_right h).trans (le_add_of_nonneg_right age))
  · have time := one_div_nonneg.mpr t.decayPositive.le
    simp only [phaseAt, idle, (by decide : DSP.AHD.idle ≠ DSP.AHD.attack),
      (by decide : DSP.AHD.idle ≠ DSP.AHD.hold), (by decide : DSP.AHD.idle ≠ DSP.AHD.decay), ↓reduceIte]
    exact bound.trans ((le_add_of_nonneg_right h).trans
      ((le_add_of_nonneg_right time).trans (le_add_of_nonneg_right (valid.idleAge idle))))

private theorem move_ready (t : SteadyTiming) (delta : ℝ) (state : State)
    (holdNonneg : 0 ≤ t.settings.holdLoops) (ready : Ordinary state.voice) :
    Ordinary (move t delta state).voice := by
  obtain ⟨core, recovery⟩ := motion_of_move t delta state ready
  have step := DSP.AHD.advancePhase_preserves (inputFor t delta) state.voice.core ready.valid
    t.attackPositive (mul_nonneg holdNonneg ready.factorNonneg) t.decayPositive
  change DSP.AHD.PreservesCore state.voice.core ((integrate (inputFor t delta)).run state.voice.core).2 ∧
    (state.voice.core.rawOutput = stageOutput state.voice.core →
      ((integrate (inputFor t delta)).run state.voice.core).2.rawOutput =
      stageOutput ((integrate (inputFor t delta)).run state.voice.core).2) at step
  rw [← core] at step
  exact ⟨step.1.1, step.2 ready.raw, recovery, step.1.2.1 ▸ ready.factorNonneg⟩

private theorem move_geometry (t : SteadyTiming) (delta : ℝ) (state : State)
    (holdNonneg : 0 ≤ t.settings.holdLoops) (ready : Ordinary state.voice)
    (allowed : ∀ g, geometry t state.voice.core = some g →
      g.startOutput / t.settings.attackIncrement ≤ g.phase + delta) :
    geometry t (move t delta state).voice.core =
      (geometry t state.voice.core).map (Geometry.travel delta) := by
  obtain ⟨core, _⟩ := motion_of_move t delta state ready
  rw [core]
  by_cases idle : Silent state.voice.core
  · rw [silent_motion _ _ idle]
    simp [geometry, idle]
  · let i := inputFor t delta
    let next := (integrate i).run state.voice.core
    have spec := DSP.AHD.advancePhase_preserves i state.voice.core ready.valid
      t.attackPositive (mul_nonneg holdNonneg ready.factorNonneg) t.decayPositive
    change DSP.AHD.PreservesCore state.voice.core next.2 ∧ _ at spec
    have nextActive : ¬ Silent next.2 := fun h => idle (spec.1.2.2.2 h)
    have fac := spec.1.2.1
    have first := spec.1.2.2.1
    have floor := allowed
      ⟨state.voice.core.holdFactor, state.voice.core.startOutput,
        phaseAt (timingFor t state.voice.core.holdFactor) state.voice.core⟩
      (by simp only [geometry, idle, if_false])
    have timing : TimingValid (travelFor state.voice.core i) :=
      ⟨t.attackPositive, mul_nonneg holdNonneg ready.factorNonneg, t.decayPositive⟩
    have phase := DSP.AHD.integrated_phase i state.voice.core timing ready.valid
      (active_or_armed _ ready.valid idle) floor
    change phaseAt (timingFor t state.voice.core.holdFactor) next.2 =
      phaseAt (timingFor t state.voice.core.holdFactor) state.voice.core + delta at phase
    change geometry t next.2 = _
    simp [geometry, idle, nextActive, fac, first, phase, Geometry.travel]

private def levelOf (t : SteadyTiming) : Option Geometry → ℝ
  | none => 0
  | some frame => levelAtPhase (timingFor t frame.holdFactor) frame.phase

private theorem level_geometry (t : SteadyTiming) (voice : VoiceState ℝ)
    (holdNonneg : 0 ≤ t.settings.holdLoops) (ready : Ordinary voice) :
    voice.core.rawOutput = levelOf t (geometry t voice.core) := by
  by_cases s : Silent voice.core
  · simp [geometry, s, levelOf, ready.raw, stageOutput, s.1, DSP.AHD.isStage]
  · have formula := DSP.AHD.stageOutput_eq_levelAtPhase (timingFor t voice.core.holdFactor) voice.core
      (timing_valid t _ holdNonneg ready.factorNonneg) ready.valid.positionNonneg
      ready.valid.positionAtMostOne ready.valid.idleAge
      (by rcases ready.valid.stage with h | h | h | h
          · exact Or.inl (Or.inl h)
          · exact Or.inl (Or.inr (Or.inl h))
          · exact Or.inl (Or.inr (Or.inr h))
          · exact Or.inr h)
    simpa [geometry, s, levelOf, ready.raw] using formula

private theorem geometry_floor (t : SteadyTiming) (voice : VoiceState ℝ) (g : Geometry)
    (hold : 0 ≤ t.settings.holdLoops) (ready : Ordinary voice)
    (present : geometry t voice.core = some g) :
    g.startOutput / t.settings.attackIncrement ≤ g.phase := by
  by_cases silent : Silent voice.core
  · simp [geometry, silent] at present
  · simp only [geometry, silent, if_false, Option.some.injEq] at present
    rw [← present]
    exact phase_at_le_floor t voice.core ready.valid hold ready.factorNonneg

private theorem ordinary_initial : Ordinary initial.voice := by
  refine ⟨?_, rfl, rfl, zero_le_one⟩
  refine ⟨le_refl _, zero_le_one, le_refl _, zero_le_one, ?_,
    Or.inr (Or.inr (Or.inr rfl)), fun _ => rfl, fun _ => le_refl _⟩
  exact fun h => False.elim ((by decide : DSP.AHD.idle ≠ DSP.AHD.attack) h)

private theorem forward_ready (t : SteadyTiming) (step : Step) (state : State)
    (hold : 0 ≤ t.settings.holdLoops) (width : 0 ≤ t.holdFactor) (ready : Ordinary state.voice) :
    Ordinary (forward t step state).voice := by
  cases step with
  | travel amount => exact move_ready t amount.val state hold ready
  | crossing triggered =>
    cases triggered
    · exact ⟨ready.valid, ready.raw, ready.noRecovery, ready.factorNonneg⟩
    · have lvl := ready.raw
      have bounded : 0 ≤ state.voice.core.rawOutput ∧ state.voice.core.rawOutput ≤ 1 := by
        rw [lvl]
        rcases ready.valid.stage with h | h | h | h
        · simpa [stageOutput, h, DSP.AHD.isStage] using
            And.intro ready.valid.positionNonneg ready.valid.positionAtMostOne
        · simp [stageOutput, h, DSP.AHD.isStage]
        · simp [stageOutput, h, DSP.AHD.isStage, ready.valid.positionNonneg, ready.valid.positionAtMostOne]
        · simp [stageOutput, h, DSP.AHD.isStage]
      let voice : VoiceState ℝ :=
        { state.voice with
          core := { state.voice.core with
            stage := DSP.AHD.attack
            position := state.voice.core.rawOutput
            startOutput := state.voice.core.rawOutput
            holdFactor := t.holdFactor
            armed := false }
          recovery := none }
      change Ordinary voice
      refine ⟨?_, rfl, rfl, width⟩
      refine ⟨bounded.1, bounded.2, bounded.1, bounded.2, fun _ => le_refl _, Or.inl rfl, ?_, ?_⟩
      · exact fun h => False.elim ((by decide : DSP.AHD.attack ≠ DSP.AHD.idle) h)
      · exact fun h => False.elim ((by decide : DSP.AHD.attack ≠ DSP.AHD.idle) h)

private theorem move_undo_geometry (t : SteadyTiming) (amount : ℝ) (a b : State)
    (nonnegative : 0 ≤ amount) (hold : 0 ≤ t.settings.holdLoops)
    (readyA : Ordinary a.voice) (readyB : Ordinary b.voice)
    (same : geometry t (move t amount a).voice.core = geometry t b.voice.core) :
    geometry t a.voice.core = geometry t (move t (-amount) b).voice.core := by
  have advance := move_geometry t amount a hold readyA (fun g p =>
    (geometry_floor t a.voice g hold readyA p).trans (le_add_of_nonneg_right nonnegative))
  have relates := advance.symm.trans same
  have canReverse (g : Geometry) (present : geometry t b.voice.core = some g) :
      g.startOutput / t.settings.attackIncrement ≤ g.phase + -amount := by
    cases pre : geometry t a.voice.core with
    | none => simp [pre, present] at relates
    | some f =>
      rw [pre, present, Option.map_some, Option.some.injEq] at relates
      rw [← relates]
      simpa [Geometry.travel, add_assoc] using geometry_floor t a.voice f hold readyA pre
  have retreat := move_geometry t (-amount) b hold readyB canReverse
  rw [retreat, ← relates]
  cases pre : geometry t a.voice.core <;> simp [Geometry.travel, add_assoc]

private theorem phaseMemory_geometry (t : SteadyTiming) (core : DSP.AHD.Memory ℝ)
    (ordinary : ValidCore core) :
    geometry t (phaseMemory t.settings core) = geometry t core := by
  by_cases idle : core.stage = DSP.AHD.idle
  · cases armed : core.armed <;>
      simp [geometry, Silent, phaseMemory, idle, armed, DSP.AHD.isStage, phaseAt,
        (by decide : DSP.AHD.idle ≠ DSP.AHD.attack), (by decide : DSP.AHD.idle ≠ DSP.AHD.hold),
        (by decide : DSP.AHD.idle ≠ DSP.AHD.decay)]
  · by_cases holds : core.stage = DSP.AHD.hold
    · by_cases zero : t.settings.holdLoops * core.holdFactor = 0 <;>
        simp [geometry, Silent, phaseMemory, holds, zero, DSP.AHD.isStage, phaseAt, timingFor,
          (by decide : DSP.AHD.hold ≠ DSP.AHD.attack), (by decide : DSP.AHD.hold ≠ DSP.AHD.idle)]
    · by_cases attack : core.stage = DSP.AHD.attack
      · simp [geometry, Silent, phaseMemory, attack, DSP.AHD.isStage, phaseAt,
          (by decide : DSP.AHD.attack ≠ DSP.AHD.idle), (by decide : DSP.AHD.attack ≠ DSP.AHD.hold)]
      · by_cases decay : core.stage = DSP.AHD.decay
        · simp [geometry, Silent, phaseMemory, decay, DSP.AHD.isStage, phaseAt,
            (by decide : DSP.AHD.decay ≠ DSP.AHD.idle), (by decide : DSP.AHD.decay ≠ DSP.AHD.hold),
            (by decide : DSP.AHD.decay ≠ DSP.AHD.attack)]
        · exact False.elim (ordinary.stage.elim attack (fun h => h.elim holds (fun h => h.elim decay idle)))


/-- The tape retains the observation accepted at each forward trigger and
the final state's complete prefix. Grid and capacity policy determine this
premise independently of the envelope integrator. -/
def Retained (t : SteadyTiming) (tape : List (Observation ℝ)) (a : State) : List Step → Prop
  | [] => HistoryPrefix tape a
  | .travel amount :: rest => Retained t tape (forward t (.travel amount) a) rest
  | .crossing triggered :: rest =>
    (triggered = true → (tape.filter (fun o => decide (o.phase ≤ a.phase))).head? =
      some (observe a.voice t.settings a.phase)) ∧
      Retained t tape (forward t (.crossing triggered) a) rest

private structure Matched (t : SteadyTiming) (tape : List (Observation ℝ)) (a b : State) : Prop where
  readyA : Ordinary a.voice
  readyB : Ordinary b.voice
  samePhase : a.phase = b.phase
  sameGeometry : geometry t a.voice.core = geometry t b.voice.core
  records : HistoryPrefix tape b

private theorem Matched.level (t : SteadyTiming) (tape : List (Observation ℝ)) (a b : State)
    (hold : 0 ≤ t.settings.holdLoops) (same : Matched t tape a b) :
    a.voice.core.rawOutput = b.voice.core.rawOutput := by
  rw [level_geometry t a.voice hold same.readyA, same.sameGeometry, ← level_geometry t b.voice hold same.readyB]

private theorem undo_matched (t : SteadyTiming) (tape : List (Observation ℝ))
    (hold : 0 ≤ t.settings.holdLoops) (a b : State) (step : Step) (rest : List Step)
    (ready : Ordinary a.voice) (retained : Retained t tape a (step :: rest))
    (matched : Matched t tape (forward t step a) b) :
    Matched t tape a (backward t step b) := by
  have kept := backward_preserves_prefix tape t step b matched.records
  cases step with
  | travel amount =>
    have forwardPhase : a.phase + amount.val = b.phase := matched.samePhase
    refine ⟨ready, move_ready t _ b hold matched.readyB, ?_, ?_, kept⟩
    · change a.phase = b.phase + -amount.val
      linarith
    · exact move_undo_geometry t amount.val a b amount.property hold ready matched.readyB matched.sameGeometry
  | crossing triggered =>
    cases triggered
    · refine ⟨ready, ⟨matched.readyB.valid, matched.readyB.raw, matched.readyB.noRecovery,
        matched.readyB.factorNonneg⟩, matched.samePhase, matched.sameGeometry, kept⟩
    · have samePhase : a.phase = b.phase := matched.samePhase
      have raw : (forward t (.crossing true) a).voice.core.rawOutput = b.voice.core.rawOutput :=
        matched.level t tape _ b hold
      have sameLevel : b.voice.core.rawOutput = a.voice.core.rawOutput := raw.symm
      let observation := observe a.voice t.settings a.phase
      have headEq : (crossedHistory b).head? = some observation := by
        unfold crossedHistory turnaround
        exact (congrArg List.head? (matched.records b.phase (le_refl _))).trans (by
          rw [← samePhase]
          exact retained.1 rfl)
      let saved := restore t.settings observation.recorded a.phase b.voice
      have restored : (backward t (.crossing true) b).voice = saved := by
        cases hs : crossedHistory b with
        | nil => simp [hs] at headEq
        | cons entry rest =>
          have selected : entry = observation := by simpa [hs] using headEq
          simp [backward, hs, ← samePhase, selected, saved]
      have core := congrArg VoiceState.core restored
      have recovery := congrArg VoiceState.recovery restored
      have prepared := ready.forwardVoice t a.voice hold
      have fields := restore_observation t.settings a.phase a.voice b.voice prepared sameLevel
      have valid := restore_observation_valid t.settings a.phase a.voice b.voice ready.valid prepared sameLevel
      have factor : saved.core.holdFactor = a.voice.core.holdFactor := by
        have same := congrArg DSP.AHD.Memory.holdFactor fields.1
        exact same
      refine ⟨ready, ⟨?_, ?_, ?_, ?_⟩, samePhase, ?_, kept⟩
      · rw [core]
        exact valid.1
      · rw [core]
        exact valid.2
      · rw [recovery]
        exact fields.2
      · rw [core, factor]
        exact ready.factorNonneg
      · change phaseMemory t.settings saved.core = phaseMemory t.settings a.voice.core ∧ _ at fields
        rw [core, ← phaseMemory_geometry t saved.core valid.1, fields.1,
          phaseMemory_geometry t a.voice.core ready.valid]

private theorem rewind_replays (t : SteadyTiming) (tape : List (Observation ℝ))
    (hold : 0 ≤ t.settings.holdLoops) (width : 0 ≤ t.holdFactor) :
    ∀ (a : State) (steps : List Step), Ordinary a.voice → Retained t tape a steps →
      let last := steps.foldl (fun state step => forward t step state) a
      let rewind := steps.foldr (backward t) last
      let levels := (steps.scanl (fun state step => forward t step state) a).map (·.voice.core.rawOutput)
      let rewoundLevels := (steps.reverse.scanl (fun state step => backward t step state) last).map
        (·.voice.core.rawOutput)
      Matched t tape a rewind ∧ rewoundLevels = levels.reverse := by
  intro a steps
  induction steps generalizing a with
  | nil =>
    intro ready history
    exact ⟨⟨ready, ready, rfl, rfl, history⟩, rfl⟩
  | cons step rest ih =>
    intro ready history
    have last : Retained t tape (forward t step a) rest := by
      cases step
      · exact history
      · exact history.2
    obtain ⟨matched, levels⟩ := ih (forward t step a) (forward_ready t step a hold width ready) last
    have undone := undo_matched t tape hold a _ step rest ready history matched
    constructor
    · exact undone
    · simp only [List.foldl_cons, List.scanl_cons, List.reverse_cons, List.scanl_append,
        List.map_append, List.map_cons]
      rw [← levels]
      simp [undone.level t tape a _ hold, List.foldl_reverse]

/-- Replaying a retained, steady forward trace backward gives the same level
at every corresponding phase. The two directions can assign an exact stage
endpoint to different stages while producing the same level. -/
theorem rewind_replays_levels (t : SteadyTiming) (tape : List (Observation ℝ))
    (hold : 0 ≤ t.settings.holdLoops) (width : 0 ≤ t.holdFactor)
    (a : State) (steps : List Step) (ready : Ordinary a.voice) (history : Retained t tape a steps) :
    let last := steps.foldl (fun state step => forward t step state) a
    let levels := (steps.scanl (fun state step => forward t step state) a).map (·.voice.core.rawOutput)
    let rewoundLevels := (steps.reverse.scanl (fun state step => backward t step state) last).map
      (·.voice.core.rawOutput)
    rewoundLevels = levels.reverse :=
  (rewind_replays t tape hold width a steps ready history).2

/-- An initially silent, steady envelope has the full rewind property
whenever the tape contains each accepted forward trigger's observation. -/
theorem rewind_from_start (t : SteadyTiming) (tape : List (Observation ℝ))
    (hold : 0 ≤ t.settings.holdLoops) (width : 0 ≤ t.holdFactor)
    (steps : List Step) (history : Retained t tape initial steps) :
    let last := steps.foldl (fun state step => forward t step state) initial
    let levels := (steps.scanl (fun state step => forward t step state) initial).map (·.voice.core.rawOutput)
    let rewoundLevels := (steps.reverse.scanl (fun state step => backward t step state) last).map
      (·.voice.core.rawOutput)
    rewoundLevels = levels.reverse :=
  rewind_replays_levels t tape hold width initial steps ordinary_initial history

end
end Nonagon.AHDHistory
