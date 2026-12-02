import DSP.AHD.PhaseModel
import Mathlib.Analysis.Calculus.Deriv.Inverse

namespace DSP.AHD.Analog

noncomputable section

/-- Attack or decay rate after applying the instantaneous modulation route to
a raw level. An extension outside the unit interval can keep the end rates. -/
structure FeedbackRate where
  value : ℝ → ℝ
  continuous : Continuous value
  positive : ∀ y, 0 < value y
  ceiling : ℝ
  bounded : ∀ y, value y ≤ ceiling

theorem FeedbackRate.ceiling_pos (r : FeedbackRate) : 0 < r.ceiling :=
  (r.positive 0).trans_le (r.bounded 0)

theorem FeedbackRate.continuous_reciprocal (r : FeedbackRate) :
    Continuous fun y => (r.value y)⁻¹ :=
  r.continuous.inv₀ (fun y => (r.positive y).ne')

/-- The integral of reciprocal rate maps a level to the phase needed to
reach it. Inversion solves the corresponding autonomous ramp. -/
def FeedbackRate.clock (r : FeedbackRate) : Clock :=
  clockOfRate (fun y => (r.value y)⁻¹) r.continuous_reciprocal
    r.ceiling⁻¹ (inv_pos.mpr r.ceiling_pos)
    (fun y => inv_anti₀ (r.positive y) (r.bounded y))

theorem FeedbackRate.clock_deriv (r : FeedbackRate) (y : ℝ) :
    HasDerivAt r.clock (r.value y)⁻¹ y := by
  change HasDerivAt (primitive (fun u => (r.value u)⁻¹)) _ _
  exact intervalIntegral.integral_hasDerivAt_right
    (r.continuous_reciprocal.intervalIntegrable _ _)
    r.continuous_reciprocal.stronglyMeasurable.stronglyMeasurableAtFilter
    r.continuous_reciprocal.continuousAt

theorem FeedbackRate.inverse_deriv (r : FeedbackRate) (q : ℝ) :
    HasDerivAt r.clock.symm (r.value (r.clock.symm q)) q := by
  simpa only [inv_inv] using
    HasDerivAt.of_local_left_inverse
      (r.clock.symm.continuous.continuousAt (x := q))
      (r.clock_deriv (r.clock.symm q))
      (inv_ne_zero (r.positive _).ne')
      (Filter.Eventually.of_forall r.clock.apply_symm_apply)

structure Feedback where
  attack : FeedbackRate
  holdPhase : ℝ → ℝ
  decay : FeedbackRate
  holdNonnegative : 0 ≤ holdPhase 1

/-- Apply the cell width captured by this retrigger to the hold setting. -/
def Feedback.withHoldWidth (f : Feedback) (width : ℝ) : Feedback :=
  { f with
    holdPhase := fun y => max 0 width * f.holdPhase y
    holdNonnegative := mul_nonneg (le_max_left _ _) f.holdNonnegative }

def Feedback.attackEnd (f : Feedback) (initial : ℝ) : ℝ :=
  f.attack.clock 1 - f.attack.clock initial

def Feedback.holdEnd (f : Feedback) (initial : ℝ) : ℝ :=
  f.attackEnd initial + f.holdPhase 1

def Feedback.decayEnd (f : Feedback) (initial : ℝ) : ℝ :=
  f.holdEnd initial + (f.decay.clock 1 - f.decay.clock 0)

def Feedback.rise (f : Feedback) (initial q : ℝ) : ℝ :=
  f.attack.clock.symm (f.attack.clock initial + q)

def Feedback.fall (f : Feedback) (initial q : ℝ) : ℝ :=
  f.decay.clock.symm (f.decay.clock 1 - (q - f.holdEnd initial))

/-- Phase is measured from the trigger. Both ramps are extended through their
endpoints to express the waveform by continuous min and max operations. -/
def Feedback.level (f : Feedback) (initial q : ℝ) : ℝ :=
  unit (min (f.rise initial q) (f.fall initial q))

theorem Feedback.level_mem (f : Feedback) (initial q : ℝ) :
    f.level initial q ∈ Set.Icc 0 1 := unit_mem _

private theorem rise_at_most_one (f : Feedback) (initial q : ℝ)
    (before : q ≤ f.attackEnd initial) : f.rise initial q ≤ 1 := by
  apply f.attack.clock.symm_apply_le.mpr
  unfold Feedback.attackEnd at before
  linarith

private theorem rise_at_least_one (f : Feedback) (initial q : ℝ)
    (after : f.attackEnd initial ≤ q) : 1 ≤ f.rise initial q := by
  apply f.attack.clock.le_symm_apply.mpr
  unfold Feedback.attackEnd at after
  linarith

private theorem fall_at_least_one (f : Feedback) (initial q : ℝ)
    (before : q ≤ f.holdEnd initial) : 1 ≤ f.fall initial q :=
  f.decay.clock.le_symm_apply.mpr (by linarith)

private theorem fall_at_most_one (f : Feedback) (initial q : ℝ)
    (after : f.holdEnd initial ≤ q) : f.fall initial q ≤ 1 :=
  f.decay.clock.symm_apply_le.mpr (by linarith)

private theorem attack_le_hold (f : Feedback) (initial : ℝ) :
    f.attackEnd initial ≤ f.holdEnd initial := by
  simp [Feedback.holdEnd, f.holdNonnegative]

theorem Feedback.level_attack (f : Feedback) (initial q : ℝ) (nonnegative : 0 ≤ initial)
    (after : 0 ≤ q) (before : q ≤ f.attackEnd initial) :
    f.level initial q = f.rise initial q := by
  have hi := rise_at_most_one f initial q before
  have lo : 0 ≤ f.rise initial q :=
    nonnegative.trans (f.attack.clock.le_symm_apply.mpr (by linarith))
  rw [Feedback.level, min_eq_left (hi.trans (fall_at_least_one f initial q
    (before.trans (attack_le_hold f initial)))), unit_eq lo hi]

theorem Feedback.level_hold (f : Feedback) (initial q : ℝ)
    (after : f.attackEnd initial ≤ q) (before : q ≤ f.holdEnd initial) :
    f.level initial q = 1 := by
  unfold Feedback.level unit
  rw [min_eq_left (le_min (rise_at_least_one f initial q after)
    (fall_at_least_one f initial q before)), max_eq_right zero_le_one]

theorem Feedback.level_decay (f : Feedback) (initial q : ℝ)
    (after : f.holdEnd initial ≤ q) (before : q ≤ f.decayEnd initial) :
    f.level initial q = f.fall initial q := by
  have hi := fall_at_most_one f initial q after
  have lo : 0 ≤ f.fall initial q := f.decay.clock.le_symm_apply.mpr (by
    unfold Feedback.decayEnd at before
    linarith)
  rw [Feedback.level, min_eq_right (hi.trans (rise_at_least_one f initial q
    ((attack_le_hold f initial).trans after))), unit_eq lo hi]

theorem Feedback.level_idle (f : Feedback) (initial q : ℝ)
    (after : f.decayEnd initial ≤ q) : f.level initial q = 0 := by
  have fall : f.fall initial q ≤ 0 := f.decay.clock.symm_apply_le.mpr (by
    unfold Feedback.decayEnd at after
    linarith)
  exact max_eq_left ((min_le_right _ _).trans ((min_le_right _ _).trans fall))

theorem Feedback.level_initial (f : Feedback) {initial : ℝ} (bounded : initial ∈ Set.Icc 0 1) :
    f.level initial 0 = initial := by
  have before : 0 ≤ f.attackEnd initial :=
    sub_nonneg.mpr (f.attack.clock.monotone bounded.2)
  rw [f.level_attack initial 0 bounded.1 le_rfl before]
  simp [Feedback.rise]

theorem Feedback.level_attack_deriv (f : Feedback) (initial q : ℝ) (nonnegative : 0 ≤ initial)
    (after : 0 < q) (before : q < f.attackEnd initial) :
    HasDerivAt (f.level initial) (f.attack.value (f.level initial q)) q := by
  have rise : HasDerivAt (f.rise initial) (f.attack.value (f.rise initial q) * 1) q :=
    (f.attack.inverse_deriv (f.attack.clock initial + q)).comp q
      ((hasDerivAt_id q).const_add (f.attack.clock initial))
  have localEq : f.rise initial =ᶠ[nhds q] f.level initial := by
    filter_upwards [Ioo_mem_nhds after before] with p hp
    exact (f.level_attack initial p nonnegative hp.1.le hp.2.le).symm
  rw [f.level_attack initial q nonnegative after.le before.le]
  rw [mul_one] at rise
  exact rise.congr_of_eventuallyEq localEq.symm

theorem Feedback.level_decay_deriv (f : Feedback) (initial q : ℝ)
    (after : f.holdEnd initial < q) (before : q < f.decayEnd initial) :
    HasDerivAt (f.level initial) (-f.decay.value (f.level initial q)) q := by
  have fall : HasDerivAt (f.fall initial) (f.decay.value (f.fall initial q) * (-1)) q :=
    (f.decay.inverse_deriv (f.decay.clock 1 - (q - f.holdEnd initial))).comp q
      (((hasDerivAt_id q).sub_const (f.holdEnd initial)).const_sub (f.decay.clock 1))
  have localEq : f.fall initial =ᶠ[nhds q] f.level initial := by
    filter_upwards [Ioo_mem_nhds after before] with p hp
    exact (f.level_decay initial p hp.1.le hp.2.le).symm
  rw [f.level_decay initial q after.le before.le]
  rw [mul_neg_one] at fall
  exact fall.congr_of_eventuallyEq localEq.symm

/-- The waveform itself supplies the rate used at its current level. Hold
uses its value at level one throughout the plateau. -/
structure SelfConsistent (f : Feedback) (initial : ℝ) (wave : ℝ → ℝ) : Prop where
  continuous : Continuous wave
  starts : wave 0 = initial
  bounded : ∀ q, wave q ∈ Set.Icc 0 1
  attack : ∀ q, 0 < q → q < f.attackEnd initial →
    HasDerivAt wave (f.attack.value (wave q)) q
  hold : ∀ q, f.attackEnd initial ≤ q → q ≤ f.holdEnd initial →
    wave q = 1 ∧ f.holdEnd initial - f.attackEnd initial = f.holdPhase (wave q)
  decay : ∀ q, f.holdEnd initial < q → q < f.decayEnd initial →
    HasDerivAt wave (-f.decay.value (wave q)) q
  idle : ∀ q, f.decayEnd initial ≤ q → wave q = 0

theorem Feedback.level_continuous (f : Feedback) : Continuous (fun p : ℝ × ℝ => f.level p.1 p.2) := by
  have attack : Continuous fun y => f.attack.clock y := f.attack.clock.continuous
  have ar := f.attack.clock.symm.continuous
  have dr := f.decay.clock.symm.continuous
  unfold Feedback.level Feedback.rise Feedback.fall Feedback.holdEnd Feedback.attackEnd unit
  fun_prop

theorem Feedback.selfConsistent (f : Feedback) {initial : ℝ} (bounded : initial ∈ Set.Icc 0 1) :
    SelfConsistent f initial (f.level initial) := by
  have pair : Continuous (fun q : ℝ => (initial, q)) := continuous_const.prodMk continuous_id
  have continuous : Continuous (f.level initial) := by
    change Continuous ((fun p : ℝ × ℝ => f.level p.1 p.2) ∘ fun q : ℝ => (initial, q))
    exact Continuous.comp (f.level_continuous) pair
  refine ⟨continuous,
    f.level_initial bounded, f.level_mem initial, ?_, ?_, f.level_decay_deriv initial, f.level_idle initial⟩
  · exact fun q after before => f.level_attack_deriv initial q bounded.1 after before
  · intro q after before
    have atHold := f.level_hold initial q after before
    exact ⟨atHold, by simp [Feedback.holdEnd, atHold]⟩

theorem Feedback.self_modulation_exists (f : Feedback) {initial : ℝ}
    (bounded : initial ∈ Set.Icc 0 1) : ∃ wave, SelfConsistent f initial wave :=
  ⟨f.level initial, f.selfConsistent bounded⟩

/-- The signed progress clocks of the feedback solution. The ramp formulas
extend past their active stages so the clocks are invertible on all reals.
Hold uses ordinary phase and lasts for the hold setting at level one. -/
def Feedback.phaseControls (f : Feedback) (initial : ℝ) : Controls where
  attack := by
    have monotone : StrictMono (f.rise initial) := fun _ _ h =>
      f.attack.clock.symm.strictMono (add_lt_add_right h (f.attack.clock initial))
    refine StrictMono.orderIsoOfSurjective (f.rise initial) monotone ?_
    intro y
    refine ⟨f.attack.clock y - f.attack.clock initial, ?_⟩
    unfold Feedback.rise
    rw [show f.attack.clock initial + (f.attack.clock y - f.attack.clock initial) =
      f.attack.clock y by ring, f.attack.clock.symm_apply_apply]
  hold := OrderIso.refl ℝ
  decay := by
    have monotone : StrictMono (fun q => 1 - f.fall initial q) := by
      intro p q h
      have shifted : f.decay.clock 1 - (q - f.holdEnd initial) <
          f.decay.clock 1 - (p - f.holdEnd initial) := by linarith
      exact sub_lt_sub_left (f.decay.clock.symm.strictMono shifted) 1
    refine StrictMono.orderIsoOfSurjective (fun q => 1 - f.fall initial q) monotone ?_
    intro y
    refine ⟨f.holdEnd initial + (f.decay.clock 1 - f.decay.clock (1 - y)), ?_⟩
    change 1 - f.fall initial _ = y
    unfold Feedback.fall
    rw [show f.decay.clock 1 - (f.holdEnd initial +
        (f.decay.clock 1 - f.decay.clock (1 - y)) - f.holdEnd initial) =
      f.decay.clock (1 - y) by ring, f.decay.clock.symm_apply_apply]
    ring

private theorem Feedback.phaseControls_attack_apply (f : Feedback) (initial q : ℝ) :
    (f.phaseControls initial).attack q = f.rise initial q := rfl

private theorem Feedback.phaseControls_decay_apply (f : Feedback) (initial q : ℝ) :
    (f.phaseControls initial).decay q = 1 - f.fall initial q := rfl

/-- During attack the progress clock integrates the rate selected by the
current envelope level. -/
theorem Feedback.phaseControls_attack_deriv (f : Feedback) (initial q : ℝ)
    (initialOK : 0 ≤ initial) (during : 0 < q ∧ q < f.attackEnd initial) :
    HasDerivAt (f.phaseControls initial).attack (f.attack.value (f.level initial q)) q := by
  apply (f.level_attack_deriv initial q initialOK during.1 during.2).congr_of_eventuallyEq
  filter_upwards [Ioo_mem_nhds during.1 during.2] with p hp
  exact (f.phaseControls_attack_apply initial p).trans
    (f.level_attack initial p initialOK hp.1.le hp.2.le).symm

/-- The decay clock integrates positive progress while the raw level falls. -/
theorem Feedback.phaseControls_decay_deriv (f : Feedback) (initial q : ℝ)
    (during : f.holdEnd initial < q ∧ q < f.decayEnd initial) :
    HasDerivAt (f.phaseControls initial).decay (f.decay.value (f.level initial q)) q := by
  have progress := (f.level_decay_deriv initial q during.1 during.2).const_sub (1 : ℝ)
  rw [neg_neg] at progress
  apply progress.congr_of_eventuallyEq
  filter_upwards [Ioo_mem_nhds during.1 during.2] with p hp
  rw [f.phaseControls_decay_apply, f.level_decay initial p hp.1.le hp.2.le]

private theorem Feedback.level_from_clocks (f : Feedback) (c : Controls) {initial q : ℝ}
    (initialOK : initial ∈ Set.Icc 0 1) (afterTrigger : 0 ≤ q)
    (attackClock : ∀ p, c.attack p = f.rise initial p)
    (holdClock : ∀ p, c.hold p = p)
    (decayClock : ∀ p, c.decay p = 1 - f.fall initial p) :
    (c.segment 0 initial (f.holdPhase 1)).level c q = f.level initial q := by
  let s := c.segment 0 initial (f.holdPhase 1)
  have atStart : c.attack 0 = initial := by rw [attackClock]; simp [Feedback.rise]
  have peak : c.attack (f.attackEnd initial) = 1 := by
    rw [attackClock]
    unfold Feedback.rise Feedback.attackEnd
    rw [show f.attack.clock initial + (f.attack.clock 1 - f.attack.clock initial) =
      f.attack.clock 1 by ring, f.attack.clock.symm_apply_apply]
  have attackEnd : s.attackEnd = f.attackEnd initial := by
    have progress : c.attack s.attackEnd - c.attack 0 = 1 - initial :=
      c.attackEnd_progress 0 initial (f.holdPhase 1)
    apply c.attack.injective
    linarith only [progress, atStart, peak]
  have holdEnd : s.holdEnd = f.holdEnd initial := by
    have progress : c.hold s.holdEnd - c.hold s.attackEnd = f.holdPhase 1 :=
      c.holdEnd_progress 0 initial (f.holdPhase 1)
    simp only [holdClock, attackEnd] at progress
    unfold Feedback.holdEnd
    linarith only [progress]
  change s.level c q = f.level initial q
  by_cases duringAttack : q ≤ s.attackEnd
  · have atLevel := c.attack_level 0 initial (f.holdPhase 1) q initialOK.1 afterTrigger duringAttack
    change s.level c q = initial + (c.attack q - c.attack 0) at atLevel
    rw [atLevel, atStart, attackClock, f.level_attack initial q initialOK.1 afterTrigger
      (attackEnd ▸ duringAttack)]
    ring
  · have afterAttack : f.attackEnd initial ≤ q := attackEnd ▸ le_of_not_ge duringAttack
    by_cases duringHold : q ≤ s.holdEnd
    · rw [s.hold_level c q (lt_of_not_ge duringAttack) duringHold,
        f.level_hold initial q afterAttack (holdEnd ▸ duringHold)]
    · have afterHold : f.holdEnd initial ≤ q := holdEnd ▸ le_of_not_ge duringHold
      have decayStart : c.decay (f.holdEnd initial) = 0 := by
        rw [decayClock]
        simp [Feedback.fall]
      rw [Segment.level, if_neg duringAttack, if_neg duringHold, holdEnd, decayStart, sub_zero,
        decayClock, Feedback.level, min_eq_right ((fall_at_most_one f initial q afterHold).trans
          (rise_at_least_one f initial q afterAttack))]
      congr 1
      ring

/-- The general phase-derived envelope uses the feedback solution's attack
and decay clocks and its hold duration at the plateau. -/
theorem Feedback.phaseControls_level (f : Feedback) {initial q : ℝ}
    (initialOK : initial ∈ Set.Icc 0 1) (afterTrigger : 0 ≤ q) :
    ((f.phaseControls initial).segment 0 initial (f.holdPhase 1)).level
      (f.phaseControls initial) q = f.level initial q :=
  f.level_from_clocks (f.phaseControls initial) initialOK afterTrigger
    (f.phaseControls_attack_apply initial) (fun _ => rfl) (f.phaseControls_decay_apply initial)

end
end DSP.AHD.Analog
