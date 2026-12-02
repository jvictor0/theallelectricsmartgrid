import DSP.AHD.PhaseProgress

namespace DSP.AHD.Playback

noncomputable section

/-- Drop fields ignored by ordinary motion in the current stage. A
zero-length hold has no observable completed fraction. -/
def phaseMemory (settings : Settings ℝ) (core : AHD.Memory ℝ) : AHD.Memory ℝ :=
  { core with
    armed := AHD.isStage core.stage AHD.idle && core.armed
    position := if core.stage = AHD.hold ∧ settings.holdLoops * core.holdFactor = 0 then 0 else core.position
    idlePhase := if AHD.isStage core.stage AHD.idle && core.armed then core.idlePhase else 0 }

theorem phaseMemory_silent (settings : Settings ℝ) (core : AHD.Memory ℝ) :
    ((phaseMemory settings core).stage = AHD.idle ∧ (phaseMemory settings core).armed = false) ↔
      (core.stage = AHD.idle ∧ core.armed = false) := by
  by_cases atIdle : core.stage = AHD.idle <;> simp [phaseMemory, atIdle, AHD.isStage]

/-- The fields normalized for restore leave the live stage's phase coordinate unchanged. -/
theorem phaseMemory_phaseAt (settings : Settings ℝ) (timing : AHD.Travel ℝ) (core : AHD.Memory ℝ)
    (holdDuration : timing.holdPhase = settings.holdLoops * core.holdFactor)
    (valid : AHD.ValidCore core) (live : ¬ (core.stage = AHD.idle ∧ core.armed = false)) :
    AHD.phaseAt timing (phaseMemory settings core) = AHD.phaseAt timing core := by
  rcases valid.stage with attacking | holding | decaying | atIdle
  · simp [AHD.phaseAt, phaseMemory, attacking, (by decide : AHD.attack ≠ AHD.hold)]
  · by_cases zero : settings.holdLoops * core.holdFactor = 0 <;>
      simp [AHD.phaseAt, phaseMemory, holding, (by decide : AHD.hold ≠ AHD.attack), holdDuration, zero]
  · simp [AHD.phaseAt, phaseMemory, decaying, (by decide : AHD.decay ≠ AHD.attack),
      (by decide : AHD.decay ≠ AHD.hold)]
  · have armed : core.armed = true := by
      cases h : core.armed
      · exact False.elim (live ⟨atIdle, h⟩)
      · rfl
    simp [AHD.phaseAt, phaseMemory, atIdle, armed, AHD.isStage,
      (by decide : AHD.idle ≠ AHD.attack), (by decide : AHD.idle ≠ AHD.hold),
      (by decide : AHD.idle ≠ AHD.decay)]

structure ForwardVoice (voice : VoiceState ℝ) (settings : Settings ℝ) : Prop where
  ordinary : voice.recovery = none
  normalStage :
    voice.core.stage = AHD.attack ∨ voice.core.stage = AHD.hold ∨
      voice.core.stage = AHD.decay ∨ voice.core.stage = AHD.idle
  positionNonneg : 0 ≤ voice.core.position
  positionAtMostOne : voice.core.position ≤ 1
  idlePosition : voice.core.stage = AHD.idle → voice.core.position = 0
  idleAge : voice.core.stage = AHD.idle → 0 ≤ voice.core.idlePhase
  attackFloor : voice.core.stage = AHD.attack → voice.core.startOutput ≤ voice.core.position
  holdDuration : 0 ≤ settings.holdLoops * voice.core.holdFactor
  raw : voice.core.rawOutput = AHD.stageOutput voice.core

private theorem stage_eq (a b : AHD.Stage) (eq : a = b) : AHD.isStage a b = true :=
  (isStage_iff _ _).2 eq

private theorem stage_ne (a b : AHD.Stage) (ne : a ≠ b) : AHD.isStage a b = false :=
  Bool.eq_false_iff.mpr (mt (isStage_iff _ _).mp ne)

@[simp] private theorem idle_val : AHD.idle.val = 0 := rfl
@[simp] private theorem attack_val : AHD.attack.val = 1 := rfl
@[simp] private theorem hold_val : AHD.hold.val = 2 := rfl
@[simp] private theorem decay_val : AHD.decay.val = 3 := rfl
@[simp] private theorem release_val : AHD.release.val = 4 := rfl
@[simp] private theorem idleTag_val : idleTag.val = 0 := rfl
@[simp] private theorem attackTag_val : attackTag.val = 1 := rfl
@[simp] private theorem holdTag_val : holdTag.val = 2 := rfl
@[simp] private theorem decayTag_val : decayTag.val = 3 := rfl
@[simp] private theorem releaseTag_val : releaseTag.val = 4 := rfl
@[simp] private theorem decayToHoldTag_val : decayToHoldTag.val = 6 := rfl
@[simp] private theorem silentTag_val : silentTag.val = 7 := rfl

/-- At a matched boundary, the saved stage and current level recover the
original progress. The inactive idle counter is excluded from the comparison. -/
theorem restore_observation (settings : Settings ℝ) (phase : ℝ) (prior current : VoiceState ℝ)
    (valid : ForwardVoice prior settings) (sameLevel : current.core.rawOutput = prior.core.rawOutput) :
    let restored := restore settings (observe prior settings phase).recorded phase current
    phaseMemory settings restored.core = phaseMemory settings prior.core ∧ restored.recovery = none := by
  rcases valid.normalStage with sa | sh | sd | si
  · have raw : prior.core.rawOutput = prior.core.position := by
      simpa [AHD.stageOutput, stage_eq _ _ sa] using valid.raw
    simp [restore, observe, Observation.recorded, phaseMemory, isTag, valid.ordinary, sa,
      sameLevel, raw, not_lt_of_ge (valid.attackFloor sa), AHD.isStage,
      (by decide : AHD.attack ≠ AHD.hold)]
  · have na := stage_ne _ _ (sh.trans_ne (by decide : AHD.hold ≠ AHD.attack))
    have hh := stage_eq _ _ sh
    have raw : prior.core.rawOutput = 1 := by simpa [AHD.stageOutput, na, hh] using valid.raw
    have age : phase - (phase - prior.core.position * (settings.holdLoops * prior.core.holdFactor)) =
        prior.core.position * (settings.holdLoops * prior.core.holdFactor) := by ring
    by_cases durationPos : 0 < settings.holdLoops * prior.core.holdFactor
    · have progress : prior.core.position * (settings.holdLoops * prior.core.holdFactor) /
          (settings.holdLoops * prior.core.holdFactor) = prior.core.position :=
        mul_div_cancel_right₀ _ durationPos.ne'
      simp [restore, observe, Observation.recorded, phaseMemory, isTag, valid.ordinary, sh,
        sameLevel, raw, AHD.isStage, holdAt,
        durationPos, durationPos.ne', age, progress, unitLevel, nonnegative,
        not_lt_of_ge valid.positionNonneg, not_lt_of_ge valid.positionAtMostOne]
    · have zero : settings.holdLoops * prior.core.holdFactor = 0 :=
        le_antisymm (le_of_not_gt durationPos) valid.holdDuration
      simp [restore, observe, Observation.recorded, phaseMemory, isTag, valid.ordinary, sh,
        sameLevel, raw, AHD.isStage, holdAt, zero]
  · have ni := stage_ne _ _ (sd.trans_ne (by decide : AHD.decay ≠ AHD.idle))
    have na := stage_ne _ _ (sd.trans_ne (by decide : AHD.decay ≠ AHD.attack))
    have nh := stage_ne _ _ (sd.trans_ne (by decide : AHD.decay ≠ AHD.hold))
    have dd := stage_eq _ _ sd
    have raw : prior.core.rawOutput = 1 - prior.core.position := by
      simpa [AHD.stageOutput, na, nh, dd] using valid.raw
    have tag :
        (⟨prior.core.stage.val, Nat.lt_trans prior.core.stage.isLt (by decide)⟩ : Stage) =
          decayTag := by
      apply Fin.ext
      change prior.core.stage.val = decayTag.val
      exact congrArg Fin.val sd
    have entry : (observe prior settings phase).recorded =
        ⟨decayTag, 0, prior.core.holdFactor, prior.core.startOutput⟩ := by
      simp [observe, Observation.recorded, valid.ordinary, ni, nh, tag]
    simp [entry, restore, phaseMemory, isTag, sd,
      sameLevel, raw, AHD.isStage, (by decide : AHD.decay ≠ AHD.hold)]
  · have na := stage_ne _ _ (si.trans_ne (by decide : AHD.idle ≠ AHD.attack))
    have nh := stage_ne _ _ (si.trans_ne (by decide : AHD.idle ≠ AHD.hold))
    have nd := stage_ne _ _ (si.trans_ne (by decide : AHD.idle ≠ AHD.decay))
    have raw : prior.core.rawOutput = 0 := by simpa [AHD.stageOutput, na, nh, nd] using valid.raw
    have age : phase - (phase - prior.core.idlePhase) = prior.core.idlePhase := by ring
    cases armed : prior.core.armed <;>
      simp [restore, observe, Observation.recorded, phaseMemory, isTag, valid.ordinary, si,
        sameLevel, raw, armed, AHD.isStage, idleAt, nonnegative, age,
        not_lt_of_ge (valid.idleAge si), valid.idlePosition si, (by decide : AHD.idle ≠ AHD.hold)]


private theorem restoreStorage (settings : Settings ℝ) (entry : RecordedStage ℝ) (phase : ℝ)
    (current : VoiceState ℝ) :
    let next := (restore settings entry phase current).core
    (next.stage = AHD.hold → settings.holdLoops * next.holdFactor = 0 → next.position = 0) ∧
      (next.stage = AHD.idle → next.armed = false → next.idlePhase = 0) := by
  unfold restore
  dsimp only
  split
  · simp [(by decide : AHD.attack ≠ AHD.hold), (by decide : AHD.attack ≠ AHD.idle)]
  · split
    · simp [(by decide : AHD.decay ≠ AHD.hold), (by decide : AHD.decay ≠ AHD.idle)]
    · split
      · simp [(by decide : AHD.release ≠ AHD.hold), (by decide : AHD.release ≠ AHD.idle)]
      · split
        · split
          · constructor
            · intro _ zero
              change settings.holdLoops * entry.holdFactor = 0 at zero
              simp [holdAt, zero]
            · intro idle _
              exact False.elim ((by decide : AHD.hold ≠ AHD.idle) idle)
          · simp [(by decide : AHD.decay ≠ AHD.hold), (by decide : AHD.decay ≠ AHD.idle)]
        · split
          · constructor
            · intro hold _
              exact False.elim ((by decide : AHD.idle ≠ AHD.hold) hold)
            · intro _ armed
              change (isTag entry.stage idleTag || isTag entry.stage attackToIdleTag) = false at armed
              simp only [idleAt, armed, Bool.false_eq_true, ↓reduceIte]
          · simp [(by decide : AHD.attack ≠ AHD.hold), (by decide : AHD.attack ≠ AHD.idle)]

private theorem stageOutput_phaseMemory (settings : Settings ℝ) (core : AHD.Memory ℝ) :
    AHD.stageOutput (phaseMemory settings core) = AHD.stageOutput core := by
  by_cases zero : core.stage = AHD.hold ∧ settings.holdLoops * core.holdFactor = 0
  · simp [AHD.stageOutput, phaseMemory, zero.1, AHD.isStage]
  · simp only [AHD.stageOutput, phaseMemory, if_neg zero]

theorem restore_observation_valid (settings : Settings ℝ) (phase : ℝ)
    (prior current : VoiceState ℝ) (valid : AHD.ValidCore prior.core)
    (prepared : ForwardVoice prior settings) (sameLevel : current.core.rawOutput = prior.core.rawOutput) :
    let restored := restore settings (observe prior settings phase).recorded phase current
    AHD.ValidCore restored.core ∧ restored.core.rawOutput = AHD.stageOutput restored.core := by
  let next := (restore settings (observe prior settings phase).recorded phase current).core
  change AHD.ValidCore next ∧ next.rawOutput = AHD.stageOutput next
  have equal : phaseMemory settings next = phaseMemory settings prior.core :=
    (restore_observation settings phase prior current prepared sameLevel).1
  have storage := restoreStorage settings (observe prior settings phase).recorded phase current
  have stage : next.stage = prior.core.stage := by
    have field := congrArg AHD.Memory.stage equal
    exact field
  have start : next.startOutput = prior.core.startOutput := by
    have field := congrArg AHD.Memory.startOutput equal
    exact field
  have raw : next.rawOutput = prior.core.rawOutput := by
    have field := congrArg AHD.Memory.rawOutput equal
    exact field
  have positionNorm : next.position = (phaseMemory settings next).position := by
    by_cases zero : next.stage = AHD.hold ∧ settings.holdLoops * next.holdFactor = 0
    · simpa only [phaseMemory, if_pos zero] using storage.1 zero.1 zero.2
    · simp only [phaseMemory, if_neg zero]
  have position : next.position = (phaseMemory settings prior.core).position :=
    positionNorm.trans (congrArg AHD.Memory.position equal)
  have positionOriginal (notHold : prior.core.stage ≠ AHD.hold) :
      next.position = prior.core.position := by
    simpa [phaseMemory, notHold] using position
  have age (atIdle : next.stage = AHD.idle) : 0 ≤ next.idlePhase := by
    cases armed : next.armed with
    | false =>
      rw [storage.2 atIdle armed]
    | true =>
      have idleFlag : AHD.isStage next.stage AHD.idle = true := (isStage_iff _ _).2 atIdle
      have ageEqual : next.idlePhase = (phaseMemory settings prior.core).idlePhase := by
        simpa [phaseMemory, idleFlag, armed] using congrArg AHD.Memory.idlePhase equal
      have priorIdle := stage.symm.trans atIdle
      have priorFlag : AHD.isStage prior.core.stage AHD.idle = true := (isStage_iff _ _).2 priorIdle
      rw [ageEqual]
      cases priorArmed : prior.core.armed <;>
        simp [phaseMemory, priorFlag, priorArmed, valid.idleAge priorIdle]
  refine ⟨⟨?_, ?_, ?_, ?_, ?_, ?_, ?_, age⟩, ?_⟩
  · rw [position]
    simp only [phaseMemory]
    split
    · exact le_refl 0
    · exact valid.positionNonneg
  · rw [position]
    simp only [phaseMemory]
    split
    · exact zero_le_one
    · exact valid.positionAtMostOne
  · rw [start]
    exact valid.startNonneg
  · rw [start]
    exact valid.startAtMostOne
  · intro attack
    have priorAttack := stage.symm.trans attack
    rw [start, positionOriginal (priorAttack.trans_ne (by decide : AHD.attack ≠ AHD.hold))]
    exact valid.attackFloor priorAttack
  · rw [stage]
    exact valid.stage
  · intro idle
    have priorIdle := stage.symm.trans idle
    rw [positionOriginal (priorIdle.trans_ne (by decide : AHD.idle ≠ AHD.hold))]
    exact valid.idlePosition priorIdle
  · rw [raw, prepared.raw, ← stageOutput_phaseMemory settings prior.core, ← equal,
      stageOutput_phaseMemory]


end
end DSP.AHD.Playback
