import DSP.VectorPhaseShaper.Analysis
import Mathlib.Analysis.Calculus.ContDiff.Deriv
import Mathlib.Analysis.Calculus.Deriv.Add
import Mathlib.Analysis.Calculus.Deriv.Mul
import Mathlib.Analysis.Calculus.Deriv.Pow
import Mathlib.Topology.Piecewise

open Set Filter
open scoped Topology
namespace DSP.VectorPhaseShaper

noncomputable section

private def splice (k : ℝ) (l r : ℝ → ℝ) : ℝ → ℝ := (Iio k).piecewise l r

private theorem hasDerivAt_splice {l r dl dr : ℝ → ℝ} (k x : ℝ)
    (hl : ∀ t, HasDerivAt l (dl t) t) (hr : ∀ t, HasDerivAt r (dr t) t)
    (hv : l k = r k) (hd : dl k = dr k) :
    HasDerivAt (splice k l r) (splice k dl dr x) x := by
  rcases lt_trichotomy x k with hx | rfl | hx
  · rw [show splice k dl dr x = dl x by simp [splice, hx]]
    exact (hl x).congr_of_eventuallyEq (by
      filter_upwards [gt_mem_nhds hx] with y hy using by simp [splice, hy])
  · have left : HasDerivWithinAt (splice x l r) (dr x) (Iio x) x := by
      rw [← hd]
      exact (hl x).hasDerivWithinAt.congr (by intro y hy; simp [splice, mem_Iio.mp hy])
        (by simpa [splice] using hv.symm)
    have right : HasDerivWithinAt (splice x l r) (dr x) (Ici x) x :=
      (hr x).hasDerivWithinAt.congr
        (by intro y hy; simp [splice, not_lt.mpr (mem_Ici.mp hy)]) (by simp [splice])
    have hunion : Iio x ∪ Ici x = univ := by rw [← compl_Iio, union_compl_self]
    simpa [hunion, splice] using left.union right
  · rw [show splice k dl dr x = dr x by simp [splice, hx.not_gt]]
    exact (hr x).congr_of_eventuallyEq (by
      filter_upwards [lt_mem_nhds hx] with y hy using by simp [splice, hy.not_gt])

private theorem contDiff_two_of_jets {f v a : ℝ → ℝ}
    (h₁ : ∀ x, HasDerivAt f (v x) x) (h₂ : ∀ x, HasDerivAt v (a x) x)
    (ha : Continuous a) : ContDiff ℝ 2 f := by
  change ContDiff ℝ (1 + 1) f
  rw [contDiff_succ_iff_deriv]
  refine ⟨fun x => (h₁ x).differentiableAt, by simp, ?_⟩
  rw [show deriv f = v from funext (fun x => (h₁ x).deriv), contDiff_one_iff_deriv]
  have hda : deriv v = a := funext (fun x => (h₂ x).deriv)
  rw [hda]
  exact ⟨fun x => (h₂ x).differentiableAt, ha⟩

private theorem hinge_contDiff_of {δ : ℝ} (hδ : 0 < δ) {p q : ℝ → ℝ}
    (hp : ∀ x, HasDerivAt (hingePolynomial δ) (p x) x) (hq : ∀ x, HasDerivAt p (q x) x)
    (hc : Continuous q)
    (origin : hingePolynomial δ (-δ) = 0) (finish : hingePolynomial δ δ = δ)
    (p0 : p (-δ) = 0) (p1 : p δ = 1) (q0 : q (-δ) = 0) (q1 : q δ = 0) :
    ContDiff ℝ 2 (roundedHinge δ) := by
  let f := splice (-δ) (fun _ => 0) (splice δ (hingePolynomial δ) id)
  let v := splice (-δ) (fun _ => 0) (splice δ p (fun _ => 1))
  let a := splice (-δ) (fun _ => 0) (splice δ q (fun _ => 0))
  have fEq : roundedHinge δ = f := rfl
  rw [fEq]
  apply contDiff_two_of_jets (v := v) (a := a)
  · intro x
    unfold f v
    exact hasDerivAt_splice _ _ (fun t => hasDerivAt_const t 0)
      (fun t => hasDerivAt_splice δ t hp (fun z => hasDerivAt_id z) finish p1)
      (by simpa [splice, show -δ < δ by linarith] using origin.symm)
      (by simpa [splice, show -δ < δ by linarith] using p0.symm)
  · intro x
    unfold v a
    exact hasDerivAt_splice _ _ (fun t => hasDerivAt_const t 0)
      (fun t => hasDerivAt_splice δ t hq (fun z => hasDerivAt_const z 1) p1 q1)
      (by simpa [splice, show -δ < δ by linarith] using p0.symm)
      (by simpa [splice, show -δ < δ by linarith] using q0.symm)
  · unfold a
    apply Continuous.piecewise
    · intro x hx
      rw [frontier_Iio, mem_singleton_iff] at hx
      subst x
      simpa [splice, show -δ < δ by linarith] using q0.symm
    · exact continuous_const
    · apply Continuous.piecewise
      · intro x hx
        rw [frontier_Iio, mem_singleton_iff] at hx
        simpa [hx] using q1
      · exact hc
      · exact continuous_const

private def hingeCoordinate (δ x : ℝ) : ℝ := (x + δ) / (2 * δ)

private def hingeSlope (δ x : ℝ) : ℝ :=
  3 * hingeCoordinate δ x ^ 2 - 2 * hingeCoordinate δ x ^ 3

private def hingeCurvature (δ x : ℝ) : ℝ :=
  (6 * hingeCoordinate δ x - 6 * hingeCoordinate δ x ^ 2) / (2 * δ)

private theorem hasDerivAt_hingeCoordinate (δ x : ℝ) :
    HasDerivAt (hingeCoordinate δ) (1 / (2 * δ)) x :=
  ((hasDerivAt_id x).add_const δ).div_const (2 * δ)

private theorem hasDerivAt_hingePolynomial {δ : ℝ} (hδ : 0 < δ) (x : ℝ) :
    HasDerivAt (hingePolynomial δ) (hingeSlope δ x) x := by
  have hs := hasDerivAt_hingeCoordinate δ x
  have hp : HasDerivAt (hingePolynomial δ)
      (2 * δ * (3 * hingeCoordinate δ x ^ 2 * (1 / (2 * δ)) -
        4 * hingeCoordinate δ x ^ 3 * (1 / (2 * δ)) / 2)) x :=
    ((hs.pow 3).sub ((hs.pow 4).div_const 2)).const_mul (2 * δ)
  convert hp using 1
  unfold hingeSlope
  field_simp [hδ.ne']
  ring

private theorem hasDerivAt_hingeSlope (δ x : ℝ) :
    HasDerivAt (hingeSlope δ) (hingeCurvature δ x) x := by
  have hs := hasDerivAt_hingeCoordinate δ x
  have hp : HasDerivAt (hingeSlope δ)
      (3 * (2 * hingeCoordinate δ x ^ 1 * (1 / (2 * δ))) -
        2 * (3 * hingeCoordinate δ x ^ 2 * (1 / (2 * δ)))) x :=
    ((hs.pow 2).const_mul 3).sub ((hs.pow 3).const_mul 2)
  convert hp using 1
  unfold hingeCurvature
  simp only [div_eq_mul_inv]
  ring

/-- The rounded hinge is twice continuously differentiable for a positive half width. -/
theorem roundedHinge_contDiff {δ : ℝ} (hδ : 0 < δ) :
    ContDiff ℝ 2 (roundedHinge δ) := by
  have hs : Continuous (hingeCoordinate δ) :=
    (continuous_id.add continuous_const).div_const _
  have hc : Continuous (hingeCurvature δ) :=
    ((continuous_const.mul hs).sub (continuous_const.mul (hs.pow 2))).div_const _
  have hs0 : hingeCoordinate δ (-δ) = 0 := by simp [hingeCoordinate]
  have hs1 : hingeCoordinate δ δ = 1 := by
    rw [hingeCoordinate, ← two_mul, div_self (by positivity)]
  have hpoly (x : ℝ) :
      hingePolynomial δ x = 2 * δ * (hingeCoordinate δ x ^ 3 - hingeCoordinate δ x ^ 4 / 2) :=
    rfl
  apply hinge_contDiff_of hδ (hasDerivAt_hingePolynomial hδ) (hasDerivAt_hingeSlope δ) hc
  · simp [hpoly, hs0]
  · rw [hpoly, hs1]
    ring
  · simp [hingeSlope, hs0]
  · norm_num [hingeSlope, hs1]
  · simp [hingeCurvature, hs0]
  · norm_num [hingeCurvature, hs1]

end

end DSP.VectorPhaseShaper
