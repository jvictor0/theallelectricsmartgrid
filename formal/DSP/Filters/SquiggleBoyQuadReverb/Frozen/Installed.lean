import DSP.Filters.SquiggleBoyQuadReverb.Frozen.SmallSignal
import DSP.Filters.SquiggleBoyQuadReverb.Frozen.WanderBounds
import DSP.Filters.Tuning.Proofs

namespace DSP.SquiggleBoyQuadReverb.Frozen

open ResponseMeasurement
open scoped Matrix.Norms.L2Operator

noncomputable section

/-- The positive damping controls delivered by the native app producer.
The upper cutoff limit is applied by the Lean tuner itself. -/
def PositiveDampingControls (spec : Runtime.Spec (Lanes ℝ)) : Prop :=
  ∀ i, 0 < spec.dampingBase i ∧ 0 < spec.dampingWidth i

/-- Both installed integrator gains are interior to the one-pole stability interval. -/
def DampingInterior (p : Spec ℝ) : Prop :=
  (∀ i, p.highAlpha i ∈ Set.Ioo 0 1) ∧ (∀ i, p.lowAlpha i ∈ Set.Ioo 0 1)

private theorem clippedCutoff_valid {x : ℝ} (hx : 0 < x) :
    Tuning.ValidCutoff (minValue 0.499 x) := by
  change 0 < (if x < 0.499 then x else 0.499) ∧
    (if x < 0.499 then x else 0.499) < 1 / 2
  by_cases h : x < 0.499
  · simp only [if_pos h]
    exact ⟨hx, h.trans (by norm_num)⟩
  · simp only [if_neg h]
    norm_num

private theorem tptGain_interior (f : ℝ) (hf : Tuning.ValidCutoff f) :
    Trig.tanPi f / (1 + Trig.tanPi f) ∈ Set.Ioo (0 : ℝ) 1 := by
  change Tuning.warp f / (1 + Tuning.warp f) ∈ Set.Ioo (0 : ℝ) 1
  have hg := Tuning.warp_pos f hf
  have hd : 0 < 1 + Tuning.warp f := by positivity
  exact ⟨div_pos hg hd, (div_lt_one hd).mpr (by linarith)⟩

/-- The generated tuner installs the producer delay verbatim, and computes
both damping gains via the exact tangent at the capped cutoffs. The generated
initializers end in the same tuner. This theorem uses the real interpretation
of the shared tuner; the native tangent lookup is a separate numerical contract. -/
theorem prepared_tune (s : FrozenState) (spec : Runtime.Spec (Lanes ℝ))
    (hpos : PositiveDampingControls spec) :
    let next := ((Runtime.tune spec).run s).2
    next.settings = ⟨spec.delaySamples, spec.feedback, spec.saturatorGain⟩ ∧
      DampingInterior (prepared next) := by
  refine ⟨rfl, ⟨?_, ?_⟩⟩
  · intro i
    let f := minValue (0.499 : ℝ) (spec.dampingBase i)
    change Trig.tanPi f / (1 + Trig.tanPi f) ∈ Set.Ioo (0 : ℝ) 1
    exact tptGain_interior f (clippedCutoff_valid (hpos i).1)
  · intro i
    let f := minValue (0.499 : ℝ) (spec.dampingBase i * spec.dampingWidth i)
    change Trig.tanPi f / (1 + Trig.tanPi f) ∈ Set.Ioo (0 : ℝ) 1
    exact tptGain_interior f (clippedCutoff_valid (mul_pos (hpos i).1 (hpos i).2))

theorem histories_tune (s : FrozenState) (spec : Runtime.Spec (Lanes ℝ)) :
    histories ((Runtime.tune spec).run s).2 = histories s := rfl

private theorem allPassDen_ne_zero {z : ℂ} (hz : ‖z‖ ≤ 1) :
    1 - allPassGain * z ≠ 0 := by
  have hg : ‖(allPassGain : ℂ)‖ < 1 := by
    have hc : (allPassGain : ℂ) = ((allPassGain : ℝ) : ℂ) := by norm_num [allPassGain]
    rw [hc, Complex.norm_real, Real.norm_eq_abs]
    norm_num [allPassGain]
  have hm : ‖(allPassGain : ℂ) * z‖ < 1 := by
    rw [norm_mul]
    exact (mul_le_of_le_one_right (norm_nonneg _) hz).trans_lt hg
  intro h
  rw [← sub_eq_zero.mp h, norm_one] at hm
  exact (lt_irrefl _) hm

theorem dampingDen_ne_zero {a : ℝ} (ha : a ∈ Set.Ioo 0 1)
    {q : ℂ} (hq : ‖q‖ ≤ 1) : 1 + (2 * (a : ℂ) - 1) * q ≠ 0 := by
  have hc : ‖2 * (a : ℂ) - 1‖ < 1 := by
    rw [← show ((2 * a - 1 : ℝ) : ℂ) = 2 * (a : ℂ) - 1 by push_cast; rfl,
      Complex.norm_real, Real.norm_eq_abs, abs_lt]
    exact ⟨by linarith [ha.1], by linarith [ha.2]⟩
  have hm : ‖(2 * (a : ℂ) - 1) * q‖ < 1 := by
    rw [norm_mul]
    exact (mul_le_of_le_one_right (norm_nonneg _) hq).trans_lt hc
  intro h
  rw [show (2 * (a : ℂ) - 1) * q = -1 by linear_combination h, norm_neg, norm_one] at hm
  exact (lt_irrefl _) hm

/-- The installed all-pass and damping blocks have no poles at the measured
frequency. The main tap is an FIR and needs no denominator premise. -/
theorem prepared_blockDenominators (s : FrozenState) {q : ℂ} (hq : ‖q‖ ≤ 1)
    (hd : DampingInterior (prepared s)) : BlockDenominators (prepared s).complex q := by
  obtain ⟨hfirst, hsecond, hintro⟩ := wanderingTaps_consecutive s
  exact ⟨fun j i => allPassDen_ne_zero ((hintro j).norm_le_one_disk hq i),
    fun i => allPassDen_ne_zero (hfirst.norm_le_one_disk hq i),
    fun i => allPassDen_ne_zero (hsecond.norm_le_one_disk hq i),
    fun i => dampingDen_ne_zero (hd.1 i) hq,
    fun i => dampingDen_ne_zero (hd.2 i) hq⟩

theorem prepared_returnDen_isUnit (s : FrozenState) {q : ℂ} (hq : ‖q‖ = 1)
    (hfit : MainDelayFits s.settings.delaySamples) (hloop : loopBound s q < 1) :
    IsUnit (returnDen (prepared s).complex q).det := by
  obtain ⟨hfirst, hsecond, hintro⟩ := wanderingTaps_consecutive s
  let p := (prepared s).complex
  have hb := transfer_bounds_of_passive_taps p q
    hq (norm_nonneg (dampingResponse p q)) norm_mixMatrix.le
    ((prepared_main_consecutive s hfit).norm_le_one hq)
    (hfirst.norm_le_one hq) (hsecond.norm_le_one hq)
    (fun j => (hintro j).norm_le_one hq) (norm_le_pi_norm (dampingResponse p q))
  exact returnDen_isUnit_det_of_norm_lt_one p q (hb.2.1.trans_lt hloop)

private theorem norm_delayFrequency (theta : Phase) : ‖(fourier 1 theta : ℂ)⁻¹‖ = 1 := by
  have hz : ‖(fourier 1 theta : ℂ)‖ = 1 := Circle.norm_coe _
  rw [norm_inv, hz, inv_one]

/-- Exact frozen response from installed controls. Frequency-local return
contraction suffices for the modal solve. The tangent gauge accounts for
convergence of the driven state from rest. -/
theorem hasSmallSignalResponse_of_installed (s : FrozenState) (rest : histories s = 0)
    (i j : Fin 4) (theta : Phase)
    (hfreq : star (fourier 1 theta) * star (fourier 1 theta) ≠ 1)
    (gauge : StabilityGauge (LocalDynamics.statePart (columnTangent (prepared s) j)).toLinearMap)
    (hfit : MainDelayFits s.settings.delaySamples) (hd : DampingInterior (prepared s))
    (hloop : loopBound s (fourier 1 theta)⁻¹ < 1) :
    HasSmallSignalResponse (fourier 1 theta)
      (fun amplitude n => (Processor.run processor
        (fun k => (amplitude * ((fourier 1 theta)^k).re) • basisLane j) s n) i)
      (transfer (prepared s).complex (fourier 1 theta)⁻¹ i j) :=
  hasSmallSignalResponse s rest i j theta hfreq gauge
    (prepared_blockDenominators s (norm_delayFrequency theta).le hd)
    (prepared_returnDen_isUnit s (norm_delayFrequency theta) hfit hloop)

end

end DSP.SquiggleBoyQuadReverb.Frozen
