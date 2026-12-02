import DSP.AHD.PhaseModulatedRewind
import DSP.AHD.RestoreProofs

namespace DSP.AHD.Analog

noncomputable section

open Playback

/-- The controls used in the integrated coordinate. The captured hold width
is carried in the existing core's hold factor. -/
def integratedSettings : Settings ℝ := ⟨1, 1, 1, 1⟩

def coreCoordinate (s : DSP.AHD.Memory ℝ) : ℝ :=
  phaseAt (integratedTiming s.holdFactor) s

/-- Recover the start phase by unwinding the stage integrals from the current
phase and progress. A skipped hold contributes zero to this reconstruction. -/
def Controls.recoverTrigger (c : Controls) (initial width q position : ℝ) : ℝ :=
  if position ≤ 1 then c.attack.symm (c.attack q - (position - initial))
  else
    let attackEnd :=
      if position ≤ 1 + width then c.hold.symm (c.hold q - (position - 1))
      else
        let holdEnd := c.decay.symm (c.decay q - (position - (1 + width)))
        c.hold.symm (c.hold holdEnd - width)
    c.attack.symm (c.attack attackEnd - (1 - initial))

theorem Controls.recoverTrigger_integratedPhase (c : Controls) (trigger initial width q : ℝ)
    (widthOK : 0 ≤ width) :
    c.recoverTrigger initial width q (c.integratedPhase trigger initial width q) = trigger := by
  let seg := c.segment trigger initial width
  have attackTotal : c.attack seg.attackEnd - c.attack trigger = 1 - initial :=
    c.attackEnd_progress trigger initial width
  have holdTotal : c.hold seg.holdEnd - c.hold seg.attackEnd = width :=
    c.holdEnd_progress trigger initial width
  have attackStart : c.attack.symm (c.attack seg.attackEnd - (1 - initial)) = trigger := by
    apply c.attack.injective
    rw [c.attack.apply_symm_apply]
    linarith only [attackTotal]
  change c.recoverTrigger initial width q
    (if q ≤ seg.attackEnd then initial + (c.attack q - c.attack trigger)
     else if q ≤ seg.holdEnd then 1 + (c.hold q - c.hold seg.attackEnd)
     else 1 + width + (c.decay q - c.decay seg.holdEnd)) = trigger
  by_cases attackSide : q ≤ seg.attackEnd
  · have before : initial + (c.attack q - c.attack trigger) ≤ 1 := by
      linarith only [attackTotal, c.attack.monotone attackSide]
    simp only [if_pos attackSide, Controls.recoverTrigger, if_pos before]
    apply c.attack.injective
    rw [c.attack.apply_symm_apply]
    ring
  · by_cases holdSide : q ≤ seg.holdEnd
    · have after : 1 < 1 + (c.hold q - c.hold seg.attackEnd) := by
        linarith only [c.hold.strictMono (lt_of_not_ge attackSide)]
      have before : 1 + (c.hold q - c.hold seg.attackEnd) ≤ 1 + width := by
        linarith only [holdTotal, c.hold.monotone holdSide]
      simp only [if_neg attackSide, if_pos holdSide, Controls.recoverTrigger,
        if_neg after.not_ge, if_pos before]
      rw [show c.hold q - (1 + (c.hold q - c.hold seg.attackEnd) - 1) =
        c.hold seg.attackEnd by ring, c.hold.symm_apply_apply]
      exact attackStart
    · have after : 1 + width < 1 + width + (c.decay q - c.decay seg.holdEnd) := by
        linarith only [c.decay.strictMono (lt_of_not_ge holdSide)]
      have pastAttack : 1 < 1 + width + (c.decay q - c.decay seg.holdEnd) := by
        linarith only [after, widthOK]
      simp only [if_neg attackSide, if_neg holdSide, Controls.recoverTrigger,
        if_neg pastAttack.not_ge, if_neg after.not_ge]
      rw [show c.decay q - (1 + width + (c.decay q - c.decay seg.holdEnd) - (1 + width)) =
        c.decay seg.holdEnd by ring, c.decay.symm_apply_apply]
      rw [show c.hold seg.holdEnd - width = c.hold seg.attackEnd by linarith only [holdTotal],
        c.hold.symm_apply_apply]
      exact attackStart

theorem RepresentsPhase.recoverTrigger {c : Controls} {trigger initial width q : ℝ}
    {s : DSP.AHD.Memory ℝ} (aligned : RepresentsPhase c trigger initial width q s)
    (widthOK : 0 ≤ width) :
    c.recoverTrigger s.startOutput s.holdFactor q (coreCoordinate s) = trigger := by
  unfold coreCoordinate
  rw [aligned.start, aligned.holdWidth, aligned.position]
  exact c.recoverTrigger_integratedPhase trigger initial width q widthOK

/-- Invert the live coordinate when the origin and the stage clocks are known. -/
def Controls.phaseOfProgress (c : Controls) (trigger initial width position : ℝ) : ℝ :=
  let seg := c.segment trigger initial width
  if position ≤ 1 then c.attack.symm (c.attack trigger + (position - initial))
  else if position ≤ 1 + width then c.hold.symm (c.hold seg.attackEnd + (position - 1))
  else c.decay.symm (c.decay seg.holdEnd + (position - (1 + width)))

theorem Controls.phaseOfProgress_integratedPhase (c : Controls) (trigger initial width q : ℝ)
    (widthOK : 0 ≤ width) :
    c.phaseOfProgress trigger initial width (c.integratedPhase trigger initial width q) = q := by
  let seg := c.segment trigger initial width
  have attackTotal : c.attack seg.attackEnd - c.attack trigger = 1 - initial :=
    c.attackEnd_progress trigger initial width
  have holdTotal : c.hold seg.holdEnd - c.hold seg.attackEnd = width :=
    c.holdEnd_progress trigger initial width
  change c.phaseOfProgress trigger initial width
    (if q ≤ seg.attackEnd then initial + (c.attack q - c.attack trigger)
     else if q ≤ seg.holdEnd then 1 + (c.hold q - c.hold seg.attackEnd)
     else 1 + width + (c.decay q - c.decay seg.holdEnd)) = q
  by_cases attackSide : q ≤ seg.attackEnd
  · have before : initial + (c.attack q - c.attack trigger) ≤ 1 := by
      linarith only [attackTotal, c.attack.monotone attackSide]
    simp only [if_pos attackSide, Controls.phaseOfProgress, if_pos before]
    apply c.attack.injective
    rw [c.attack.apply_symm_apply]
    ring
  · by_cases holdSide : q ≤ seg.holdEnd
    · have after : 1 < 1 + (c.hold q - c.hold seg.attackEnd) := by
        linarith only [c.hold.strictMono (lt_of_not_ge attackSide)]
      have before : 1 + (c.hold q - c.hold seg.attackEnd) ≤ 1 + width := by
        linarith only [holdTotal, c.hold.monotone holdSide]
      simp only [if_neg attackSide, if_pos holdSide, Controls.phaseOfProgress,
        if_neg after.not_ge, if_pos before]
      change c.hold.symm (c.hold seg.attackEnd + (1 + (c.hold q - c.hold seg.attackEnd) - 1)) = q
      apply c.hold.injective
      rw [c.hold.apply_symm_apply]
      ring
    · have after : 1 + width < 1 + width + (c.decay q - c.decay seg.holdEnd) := by
        linarith only [c.decay.strictMono (lt_of_not_ge holdSide)]
      have pastAttack : 1 < 1 + width + (c.decay q - c.decay seg.holdEnd) := by
        linarith only [after, widthOK]
      simp only [if_neg attackSide, if_neg holdSide, Controls.phaseOfProgress,
        if_neg pastAttack.not_ge, if_neg after.not_ge]
      change c.decay.symm (c.decay seg.holdEnd +
        (1 + width + (c.decay q - c.decay seg.holdEnd) - (1 + width))) = q
      apply c.decay.injective
      rw [c.decay.apply_symm_apply]
      ring

/-- Stage clocks and an inverse for the trigger phase. The origin can be
global phase or the envelope's own trigger. -/
structure PhaseLaw where
  controls : ℝ → ℝ → Controls
  origin : ℝ → ℝ
  recoverTrigger : ℝ → ℝ → ℝ → ℝ → ℝ
  recovers : ∀ trigger initial width q, 0 ≤ width →
    recoverTrigger initial width q ((controls initial width).integratedPhase
      (trigger - origin trigger) initial width (q - origin trigger)) = trigger

def PhaseLaw.localPhase (law : PhaseLaw) (trigger q : ℝ) : ℝ :=
  q - law.origin trigger

def Controls.phaseLaw (c : Controls) : PhaseLaw where
  controls := fun _ _ => c
  origin := fun _ => 0
  recoverTrigger := c.recoverTrigger
  recovers := fun trigger initial width q widthOK => by
    simpa only [sub_zero] using c.recoverTrigger_integratedPhase trigger initial width q widthOK

/-- When a clock starts at the trigger, its inverse gives elapsed phase.
Subtracting that from the current global phase recovers the trigger. -/
def PhaseLaw.relative (controls : ℝ → ℝ → Controls) : PhaseLaw where
  controls := controls
  origin := id
  recoverTrigger := fun initial width q position =>
    q - (controls initial width).phaseOfProgress 0 initial width position
  recovers := fun trigger initial width q widthOK => by
    change q - (controls initial width).phaseOfProgress 0 initial width
      ((controls initial width).integratedPhase (trigger - trigger) initial width (q - trigger)) = trigger
    rw [sub_self, (controls initial width).phaseOfProgress_integratedPhase _ _ _ _ widthOK]
    ring

theorem PhaseLaw.recoverCoreTrigger {law : PhaseLaw} {trigger initial width q : ℝ}
    {s : DSP.AHD.Memory ℝ} (aligned : RepresentsPhase (law.controls initial width)
      (law.localPhase trigger trigger) initial width (law.localPhase trigger q) s)
    (widthOK : 0 ≤ width) :
    law.recoverTrigger s.startOutput s.holdFactor q (coreCoordinate s) = trigger := by
  unfold coreCoordinate
  rw [aligned.start, aligned.holdWidth, aligned.position]
  exact law.recovers trigger initial width q widthOK

private def Feedback.withHoldDuration (f : Feedback) (duration : ℝ) : Feedback :=
  { f with
    holdPhase := fun _ => max 0 duration
    holdNonnegative := le_max_left _ _ }

/-- Self-modulated rates depend on the incoming level and phase since the
trigger. The hold width passed to the integrated core is the duration at
level one, including the captured cell-width factor. -/
def Feedback.phaseLaw (f : Feedback) : PhaseLaw :=
  PhaseLaw.relative (fun initial duration => (f.withHoldDuration duration).phaseControls initial)

theorem Feedback.phaseLaw_level (f : Feedback) {initial factor q : ℝ}
    (initialOK : initial ∈ Set.Icc 0 1) (factorOK : 0 ≤ factor) (afterTrigger : 0 ≤ q) :
    let width := factor * f.holdPhase 1
    ((f.phaseLaw.controls initial width).segment 0 initial width).level
        (f.phaseLaw.controls initial width) q = (f.withHoldWidth factor).level initial q := by
  let width := factor * f.holdPhase 1
  change (((f.withHoldDuration width).phaseControls initial).segment 0 initial width).level
    ((f.withHoldDuration width).phaseControls initial) q = (f.withHoldWidth factor).level initial q
  have duration : (f.withHoldDuration width).holdPhase 1 = width :=
    max_eq_right (mul_nonneg factorOK f.holdNonnegative)
  have scaled : (f.withHoldWidth factor).holdPhase 1 = width :=
    congrArg (· * f.holdPhase 1) (max_eq_right factorOK)
  calc
    _ = (f.withHoldDuration width).level initial q := by
      simpa only [duration] using (f.withHoldDuration width).phaseControls_level initialOK afterTrigger
    _ = (f.withHoldWidth factor).level initial q := by
      rw [Feedback.level, Feedback.level, Feedback.fall, Feedback.fall, Feedback.holdEnd,
        Feedback.holdEnd, duration, scaled]
      rfl

private theorem phaseMemory_coordinate (s : DSP.AHD.Memory ℝ) (valid : ValidCore s)
    (live : ¬ (s.stage = idle ∧ s.armed = false)) :
    coreCoordinate (phaseMemory integratedSettings s) = coreCoordinate s :=
  phaseMemory_phaseAt integratedSettings (integratedTiming s.holdFactor) s
    (by simp [integratedTiming, integratedSettings]) valid live

/-- With the level at the saved edge recovered, the existing observation and
restore recover the old analog coordinate. This also covers armed idle and
the aliased representation of a zero-length hold. -/
theorem restoreObservation_represents_at {c : Controls} {trigger initial width phase : ℝ}
    {prior current : VoiceState ℝ} (aligned : RepresentsPhase c trigger initial width phase prior.core)
    (ordinary : prior.recovery = none) (widthOK : 0 ≤ width)
    (sameLevel : current.core.rawOutput = prior.core.rawOutput) (edge : ℝ) :
    let restored := restore integratedSettings (observe prior integratedSettings edge).recorded edge current
    RepresentsPhase c trigger initial width phase restored.core ∧ restored.recovery = none := by
  let next := restore integratedSettings (observe prior integratedSettings edge).recorded edge current
  have ready : ForwardVoice prior integratedSettings :=
    ⟨ordinary, aligned.valid.stage, aligned.valid.positionNonneg, aligned.valid.positionAtMostOne,
      aligned.valid.idlePosition, aligned.valid.idleAge, aligned.valid.attackFloor,
      by simpa [integratedSettings, aligned.holdWidth] using widthOK, aligned.raw⟩
  have fields := restore_observation integratedSettings edge prior current ready sameLevel
  have validity := restore_observation_valid integratedSettings edge prior current aligned.valid ready sameLevel
  have live : ¬ (next.core.stage = idle ∧ next.core.armed = false) := by
    intro silent
    have preserved := (phaseMemory_silent integratedSettings next.core).2 silent
    rw [fields.1] at preserved
    exact aligned.live ((phaseMemory_silent integratedSettings prior.core).1 preserved)
  have start : next.core.startOutput = initial :=
    (congrArg DSP.AHD.Memory.startOutput fields.1).trans aligned.start
  have widthEqual : next.core.holdFactor = width :=
    (congrArg DSP.AHD.Memory.holdFactor fields.1).trans aligned.holdWidth
  have coordinate : coreCoordinate next.core = coreCoordinate prior.core := by
    rw [← phaseMemory_coordinate next.core validity.1 live, fields.1,
      phaseMemory_coordinate prior.core aligned.valid aligned.live]
  have position : phaseAt (integratedTiming width) next.core = c.integratedPhase trigger initial width phase := by
    simpa only [coreCoordinate, widthEqual, aligned.holdWidth, aligned.position] using coordinate
  exact ⟨⟨validity.1, live, start, widthEqual, position, validity.2⟩, fields.2⟩

theorem restoreObservation_represents {c : Controls} {trigger initial width phase : ℝ}
    {prior current : VoiceState ℝ} (aligned : RepresentsPhase c trigger initial width phase prior.core)
    (ordinary : prior.recovery = none) (widthOK : 0 ≤ width)
    (sameLevel : current.core.rawOutput = prior.core.rawOutput) :
    let restored := restore integratedSettings (observe prior integratedSettings phase).recorded phase current
    RepresentsPhase c trigger initial width phase restored.core ∧ restored.recovery = none :=
  restoreObservation_represents_at aligned ordinary widthOK sameLevel phase

end
end DSP.AHD.Analog
