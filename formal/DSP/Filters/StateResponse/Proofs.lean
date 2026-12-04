import DSP.Filters.StateResponse
import DSP.Response.Proofs
import Mathlib.Tactic.LinearCombination

noncomputable section
namespace DSP

private theorem response_scale (nr ni dr di scale : ℝ) (h : scale ≠ 0) :
    Response.ratio (Response.normSquared (scale * nr) (scale * ni))
        (Response.normSquared (scale * dr) (scale * di)) =
      Response.ratio (Response.normSquared nr ni) (Response.normSquared dr di) := by
  simp only [Response.normSquared, fma_eq]
  rw [Response.ratio_eq _ _ (add_nonneg (mul_self_nonneg _) (mul_self_nonneg _)),
    Response.ratio_eq _ _ (add_nonneg (mul_self_nonneg _) (mul_self_nonneg _))]
  rw [show scale * nr * (scale * nr) + scale * ni * (scale * ni) =
      scale^2 * (nr * nr + ni * ni) by ring,
    show scale * dr * (scale * dr) + scale * di * (scale * di) =
      scale^2 * (dr * dr + di * di) by ring,
    mul_div_mul_left _ _ (pow_ne_zero 2 h)]

theorem OnePoleTPTLowPass.Runtime.magnitudeSquared_eq_ideal (g : ℝ) (f : ResponseFrequency ℝ)
    (h : 1 + g ≠ 0) :
    Snapshot.magnitudeSquared ⟨g / (1 + g)⟩ f =
      OnePoleTPTLowPass.Snapshot.magnitudeSquared ⟨g⟩ f := by
  have complement : 1 - g / (1 + g) = (1 + g)⁻¹ := by field_simp; ring
  simp only [Snapshot.magnitudeSquared, OnePoleTPTLowPass.Snapshot.magnitudeSquared, complement]
  have scale := response_scale (g * f.cosHalf) 0 (g * f.cosHalf) f.sinHalf (1 + g)⁻¹ (inv_ne_zero h)
  simp only [mul_zero, Response.normSquared, fma_eq, add_zero] at scale ⊢
  convert scale using 2 <;> ring

theorem OnePoleTPTHighPass.Runtime.magnitudeSquared_eq_ideal (g : ℝ) (f : ResponseFrequency ℝ)
    (h : 1 + g ≠ 0) :
    highPassMagnitudeSquared ⟨g / (1 + g)⟩ f =
      OnePoleTPTHighPass.Snapshot.magnitudeSquared ⟨g⟩ f := by
  have complement : 1 - g / (1 + g) = (1 + g)⁻¹ := by field_simp; ring
  simp only [highPassMagnitudeSquared, OnePoleTPTHighPass.Snapshot.magnitudeSquared, complement]
  have scale := response_scale f.sinHalf 0 (g * f.cosHalf) f.sinHalf (1 + g)⁻¹ (inv_ne_zero h)
  simp only [mul_zero, Response.normSquared, fma_eq, add_zero] at scale ⊢
  convert scale using 2
  ring

/-- Exact tuning makes the installed-coefficient formula reduce to the
established warped-gain response. The executable also admits rounded aᵢ. -/
theorem TPTSVF.Runtime.Snapshot.weighted_eq_ideal (s : Snapshot ℝ) (g low band high : ℝ)
    (f : ResponseFrequency ℝ) (h1 : s.a1 * (1 + g * (g + s.k)) = 1)
    (h2 : s.a2 = g * s.a1) (h3 : s.a3 = g * s.a2) :
    s.weightedMagnitudeSquared low band high f =
      TPTSVF.Snapshot.weightedMagnitudeSquared ⟨g, s.k⟩ low band high f := by
  have hNonzero : s.a1 ≠ 0 := by
    intro h
    rw [h, zero_mul] at h1
    exact zero_ne_one h1
  have residual : s.a1 * s.a3 + -(s.a2 * s.a2) = 0 := by rw [h3, h2]; ring
  have dc : (1 - s.a1) * s.a3 + s.a2 * s.a2 = s.a3 := by
    linear_combination -residual
  have nyquist : s.a1 * (1 - s.a3) + s.a2 * s.a2 = s.a1 := by
    linear_combination -residual
  have damping : 1 - s.a1 - s.a3 = s.k * s.a2 := by
    rw [h3, h2]
    linear_combination -h1
  have middle : (1 - s.a1) * (1 - s.a3) + s.a1 * s.a3 - (s.a2 * s.a2 + s.a2 * s.a2) =
      s.k * s.a2 := by
    linear_combination damping + 2 * residual
  simp only [Snapshot.weightedMagnitudeSquared, TPTSVF.Snapshot.weightedMagnitudeSquared,
    Snapshot.prepareResponse, TPTSVF.Runtime.PreparedResponse.evaluate,
    fma_eq, residual, dc, nyquist, middle, sub_self, mul_zero, zero_add, add_zero]
  rw [h3, h2]
  convert response_scale (low * (g * f.cosHalf * (g * f.cosHalf)) - high * (f.sinHalf * f.sinHalf))
    (band * (g * f.cosHalf * f.sinHalf))
    (g * f.cosHalf * (g * f.cosHalf) - f.sinHalf * f.sinHalf)
    (s.k * (g * f.cosHalf * f.sinHalf)) s.a1 hNonzero using 2 <;>
      simp only [Response.normSquared, fma_eq] <;> ring

end DSP
