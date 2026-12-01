import DSP.Filters.SquiggleBoyQuadReverb.Frozen.Installed

namespace DSP.SquiggleBoyQuadReverb.Frozen

open Matrix
open scoped Matrix.Norms.L2Operator

noncomputable section

private theorem norm_lowResponse_le_one {a : ℝ} (ha : a ∈ Set.Ioo 0 1)
    {q : ℂ} (hq : ‖q‖ ≤ 1) : ‖lowResponse (a : ℂ) q‖ ≤ 1 := by
  let den := 1 + (2 * (a : ℂ) - 1) * q
  let num := (a : ℂ) * (1 + q)
  have hs : Complex.normSq q ≤ 1 := by
    rw [Complex.normSq_eq_norm_sq]
    simpa only [one_pow] using pow_le_pow_left₀ (norm_nonneg q) hq 2
  have he : Complex.normSq den - Complex.normSq num =
      (1 - a)^2 * Complex.normSq (1 - q) + 2 * a * (1 - a) * (1 - Complex.normSq q) := by
    norm_num [den, num, Complex.normSq_apply, Complex.mul_re, Complex.mul_im,
      Complex.add_re, Complex.add_im, Complex.sub_re, Complex.sub_im, Complex.ofReal_re,
      Complex.ofReal_im, Complex.one_re, Complex.one_im]
    ring
  have hsq : Complex.normSq num ≤ Complex.normSq den := by
    apply sub_nonneg.mp
    rw [he]
    have h1 : 0 ≤ 1 - a := sub_nonneg.mpr ha.2.le
    have hq' : 0 ≤ 1 - Complex.normSq q := sub_nonneg.mpr hs
    exact add_nonneg (mul_nonneg (sq_nonneg _) (Complex.normSq_nonneg _))
      (mul_nonneg (mul_nonneg (mul_nonneg (by norm_num) ha.1.le) h1) hq')
  change ‖num / den‖ ≤ 1
  rw [norm_div, div_le_one (norm_pos_iff.mpr (dampingDen_ne_zero ha hq))]
  rw [Complex.normSq_eq_norm_sq, Complex.normSq_eq_norm_sq] at hsq
  nlinarith [norm_nonneg num, norm_nonneg den]

private theorem norm_highResponse_le_one {a : ℝ} (ha : a ∈ Set.Ioo 0 1)
    {q : ℂ} (hq : ‖q‖ ≤ 1) : ‖highResponse (a : ℂ) q‖ ≤ 1 := by
  have hb : 1 - a ∈ Set.Ioo (0 : ℝ) 1 := ⟨by linarith [ha.2], by linarith [ha.1]⟩
  have hneg : ‖-q‖ ≤ 1 := by simpa only [norm_neg] using hq
  have he : highResponse (a : ℂ) q = lowResponse ((1 - a : ℝ) : ℂ) (-q) := by
    unfold highResponse lowResponse
    push_cast
    congr 1
    all_goals ring
  rw [he]
  exact norm_lowResponse_le_one hb hneg

theorem norm_dampingResponse_le_one {p : Spec ℝ} (hd : DampingInterior p)
    {q : ℂ} (hq : ‖q‖ ≤ 1) (i : Fin 4) : ‖dampingResponse p.complex q i‖ ≤ 1 := by
  change ‖lowResponse (p.lowAlpha i : ℂ) q * highResponse (p.highAlpha i : ℂ) q‖ ≤ 1
  rw [norm_mul]
  exact mul_le_one₀ (norm_lowResponse_le_one (hd.2 i) hq) (norm_nonneg _)
    (norm_highResponse_le_one (hd.1 i) hq)

/-- A uniform return bound on the punctured closed unit disk. The saved
wet-sample delay cancels the main tap's post-write advance before bounding
the product, so the estimate has no inverse-radius factor. -/
theorem norm_prepared_loopReturn_le (s : FrozenState) (hfit : MainDelayFits s.settings.delaySamples)
    (hd : DampingInterior (prepared s)) {q : ℂ} (hq : ‖q‖ ≤ 1) (hq0 : q ≠ 0) :
    ‖loopReturn (prepared s).complex q‖ ≤
      ‖(prepared s).complex.satGain‖ * ‖(prepared s).complex.feedback‖ := by
  obtain ⟨hfirst, hsecond, _⟩ := wanderingTaps_consecutive s
  let p := (prepared s).complex
  let out (i : Fin 4) := allPassResponse p.second q i * dampingResponse p q i *
    p.satGain i * allPassResponse p.first q i
  let M : QuadMatrix := LinearMap.toMatrix' mix
  have ho : ‖diagonal out‖ ≤ ‖p.satGain‖ := by
    rw [Matrix.l2_opNorm_diagonal, pi_norm_le_iff_of_nonneg (norm_nonneg _)]
    intro i
    calc
      ‖out i‖ = ‖allPassResponse p.second q i‖ * ‖dampingResponse p q i‖ *
          ‖p.satGain i‖ * ‖allPassResponse p.first q i‖ := by simp only [out, norm_mul]
      _ ≤ 1 * 1 * ‖p.satGain‖ * 1 := by
        gcongr
        · exact norm_allPassResponse_le_one (hsecond.norm_le_one_disk hq i)
        · exact norm_dampingResponse_le_one hd hq i
        · exact norm_le_pi_norm _ _
        · exact norm_allPassResponse_le_one (hfirst.norm_le_one_disk hq i)
      _ = _ := by simp
  have hm : ‖diagonal (tapResponse p.main q)‖ ≤ 1 := by
    rw [Matrix.l2_opNorm_diagonal, pi_norm_le_iff_of_nonneg zero_le_one]
    exact (prepared_main_consecutive s hfit).norm_le_one_disk hq
  have he : loopReturn p q = diagonal out * M * diagonal (tapResponse p.main q) *
      diagonal p.feedback := by
    change q • ((diagonal out * M * diagonal (q⁻¹ • tapResponse p.main q)) *
      diagonal p.feedback) = _
    rw [← smul_mul_assoc, ← mul_smul_comm, ← diagonal_smul, smul_smul,
      mul_inv_cancel₀ hq0, one_smul]
  change ‖loopReturn p q‖ ≤ ‖p.satGain‖ * ‖p.feedback‖
  rw [he]
  refine (norm_mul_le _ _).trans ?_
  rw [Matrix.l2_opNorm_diagonal]
  apply mul_le_mul_of_nonneg_right _ (norm_nonneg _)
  calc
    ‖diagonal out * M * diagonal (tapResponse p.main q)‖ ≤
        ‖diagonal out * M‖ * ‖diagonal (tapResponse p.main q)‖ := norm_mul_le _ _
    _ ≤ (‖p.satGain‖ * 1) * 1 := mul_le_mul
      ((norm_mul_le _ _).trans (mul_le_mul ho norm_mixMatrix.le (norm_nonneg _) (norm_nonneg _)))
      hm (norm_nonneg _) (by positivity)
    _ = _ := by simp

end

end DSP.SquiggleBoyQuadReverb.Frozen
