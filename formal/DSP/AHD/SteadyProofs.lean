import DSP.AHD.HistoryProofs
import Mathlib.Data.Real.Basic
import Mathlib.Tactic.Linarith
import Mathlib.Tactic.Ring

namespace DSP.AHD.Playback

noncomputable section

@[simp] private theorem idleTag_val : idleTag.val = 0 := rfl
@[simp] private theorem attackTag_val : attackTag.val = 1 := rfl
@[simp] private theorem holdTag_val : holdTag.val = 2 := rfl
@[simp] private theorem decayTag_val : decayTag.val = 3 := rfl
@[simp] private theorem releaseTag_val : releaseTag.val = 4 := rfl
@[simp] private theorem attackToIdleTag_val : attackToIdleTag.val = 5 := rfl
@[simp] private theorem decayToHoldTag_val : decayToHoldTag.val = 6 := rfl

structure SteadyTiming where
  settings : Settings ℝ
  holdFactor : ℝ
  attackPositive : 0 < settings.attackIncrement
  decayPositive : 0 < settings.decayIncrement

def integrate := AHD.advancePhase (AHD.advance (id : ℝ → ℝ))

private theorem run_bind {S A B : Type} (action : StateM S A)
    (next : A → StateM S B) (state : S) :
    (action >>= next).run state =
      (next (action.run state).1).run (action.run state).2 := rfl

private theorem run_get {S : Type} (state : S) :
    (get : StateM S S).run state = (state, state) := rfl

theorem isStage_iff (a b : AHD.Stage) : AHD.isStage a b = true ↔ a = b := by
  simp [AHD.isStage, Fin.ext_iff]

/-- With no recovery pending, phase travel uses the existing integrator
verbatim. This result is independent of rates and holds for both signs. -/
theorem travel_ordinary (step : AHD.Input ℝ → StateM (AHD.Memory ℝ) PUnit)
    (leg : PhaseTravel ℝ) (voice : VoiceState ℝ)
    (ordinary : voice.recovery = none) (notRelease : voice.core.stage ≠ AHD.release) :
    (travel step leg).run voice = (runIntegrator step leg.input).run voice := by
  have active : AHD.isStage voice.core.stage AHD.release = false :=
    Bool.eq_false_iff.mpr (mt (isStage_iff _ _).mp notRelease)
  simp only [travel, run_bind, run_get, active, ordinary, Bool.false_eq_true, ↓reduceIte]

/-- Taking a history record never changes the level. Neither does restoring a
stage from a bounded current level, including entry into a recovery ramp. -/
theorem restore_level (settings : Settings ℝ) (entry : RecordedStage ℝ)
    (phase : ℝ) (voice : VoiceState ℝ)
    (lo : 0 ≤ voice.core.rawOutput) (hi : voice.core.rawOutput ≤ 1) :
    (restore settings entry phase voice).core.rawOutput = voice.core.rawOutput := by
  unfold restore
  dsimp only
  split
  · rfl
  · split
    · rfl
    · split
      · rfl
      · split
        · split
          next full =>
            exact le_antisymm full hi
          next => rfl
        · split
          next empty =>
            exact le_antisymm lo empty
          next => rfl

/-- Matching history records restore the active stage without inferring the
slope from the level. At ordinary attack the clamp is unchanged whenever the
restored level is within the original attack. -/
theorem restore_attack (settings : Settings ℝ) (entry : RecordedStage ℝ)
    (phase : ℝ) (voice : VoiceState ℝ) (stage : entry.stage = attackTag)
    (floor : entry.startOutput ≤ voice.core.rawOutput) :
    let restored := restore settings entry phase voice
    restored.core.stage = AHD.attack ∧
      restored.core.position = voice.core.rawOutput ∧
      restored.core.startOutput = entry.startOutput ∧ restored.recovery = none := by
  simp [restore, stage, isTag, not_lt_of_ge floor]

theorem restore_decay (settings : Settings ℝ) (entry : RecordedStage ℝ)
    (phase : ℝ) (voice : VoiceState ℝ) (stage : entry.stage = decayTag) :
    let restored := restore settings entry phase voice
    restored.core.stage = AHD.decay ∧
      restored.core.position = 1 - voice.core.rawOutput ∧ restored.recovery = none := by
  simp [restore, stage, isTag]

theorem restore_hold (settings : Settings ℝ) (entry : RecordedStage ℝ)
    (phase : ℝ) (voice : VoiceState ℝ) (stage : entry.stage = holdTag)
    (level : voice.core.rawOutput = 1)
    (duration : 0 < settings.holdLoops * entry.holdFactor)
    (lo : entry.anchor ≤ phase) (hi : phase - entry.anchor ≤ settings.holdLoops * entry.holdFactor) :
    let restored := restore settings entry phase voice
    restored.core.stage = AHD.hold ∧ restored.recovery = none ∧
      restored.core.position = (phase - entry.anchor) / (settings.holdLoops * entry.holdFactor) := by
  have low : ¬ (phase - entry.anchor) / (settings.holdLoops * entry.holdFactor) < 0 :=
    not_lt_of_ge (div_nonneg (sub_nonneg.mpr lo) duration.le)
  have high : (phase - entry.anchor) / (settings.holdLoops * entry.holdFactor) ≤ 1 :=
    (div_le_iff₀ duration).mpr (by simpa using hi)
  simp [restore, stage, isTag, level, holdAt, duration, unitLevel, nonnegative, low, not_lt_of_ge high]

theorem restore_idle (settings : Settings ℝ) (entry : RecordedStage ℝ)
    (phase : ℝ) (voice : VoiceState ℝ) (stage : entry.stage = idleTag)
    (level : voice.core.rawOutput = 0) (lo : entry.anchor ≤ phase) :
    let restored := restore settings entry phase voice
    restored.core.stage = AHD.idle ∧ restored.core.armed = true ∧ restored.recovery = none ∧
      restored.core.idlePhase = phase - entry.anchor := by
  simp [restore, stage, isTag, level, idleAt, nonnegative, not_lt_of_ge (sub_nonneg.mpr lo)]

end
end DSP.AHD.Playback
