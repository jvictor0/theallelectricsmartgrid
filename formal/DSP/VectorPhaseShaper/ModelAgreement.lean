import DSP.VectorPhaseShaper.Analysis
import Mathlib.Tactic.LinearCombination
import Mathlib.Tactic.Positivity

open Set

namespace DSP.VectorPhaseShaper

private theorem hingePolynomial_neg_width {δ : ℝ} :
    hingePolynomial δ (-δ) = 0 := by
  simp [hingePolynomial]

private theorem hingePolynomial_width {δ : ℝ} (hδ : 0 < δ) :
    hingePolynomial δ δ = δ := by
  have hs : (δ + δ) / (2 * δ) = 1 := by
    rw [← two_mul]
    exact div_self (by positivity)
  rw [hingePolynomial, hs]
  ring

private theorem roundedHinge_eq_zero {δ t : ℝ} (hδ : 0 < δ) (ht : t ≤ -δ) :
    roundedHinge δ t = 0 := by
  rcases ht.lt_or_eq with ht | rfl
  · simp [roundedHinge, ht]
  · simp [roundedHinge, show -δ < δ by linarith, hingePolynomial_neg_width]

private theorem roundedHinge_eq_polynomial {δ t : ℝ} (hδ : 0 < δ)
    (ha : -δ ≤ t) (hb : t ≤ δ) : roundedHinge δ t = hingePolynomial δ t := by
  rcases hb.lt_or_eq with hb | rfl
  · simp [roundedHinge, not_lt_of_ge ha, hb]
  · simp [roundedHinge, not_lt_of_ge ha, hingePolynomial_width hδ]

private theorem roundedHinge_eq_self {δ t : ℝ} (hδ : 0 < δ) (ht : δ ≤ t) :
    roundedHinge δ t = t := by
  simp [roundedHinge, show ¬ t < -δ by linarith, not_lt_of_ge ht]

/-- The emitter's branch structure agrees with the sum of rounded hinges on one
input cycle, including all shared endpoints. -/
theorem warpWithWidth_eq_realWarp {x height duty δ : ℝ} (hx : x ∈ Icc (0 : ℝ) 1)
    (hδ : 0 < δ) (hl : 2 * δ < duty) (hr : 2 * δ < 1 - duty) :
    warpWithWidth x height duty δ = realWarp height duty δ x := by
  have hd : 0 < duty := by linarith
  have h1 : 0 < 1 - duty := by linarith
  let mL := leftSlope height duty
  let mR := rightSlope height duty
  have hmL : mL * duty = height := div_mul_cancel₀ _ hd.ne'
  have hmR : mR * (1 - duty) = 1 - height := div_mul_cancel₀ _ h1.ne'
  have hright : mL * x + (mR - mL) * (x - duty) = height + mR * (x - duty) := by
    linear_combination hmL
  have hend : height + mR * (x - duty) = 1 + mR * (x - 1) := by
    linear_combination hmR
  have hseam (t : ℝ) :
      quarticElbow 0 mR (-(mR - mL)) δ t =
        mR * t + (mL - mR) * hingePolynomial δ t := by
    rw [quarticElbow_eq_hinge]
    ring
  rcases le_or_gt x δ with hleft | hleft
  · have hmid : ¬ duty + δ < x := by linarith
    simp only [warpWithWidth, IfLess.ifLess, hmid, not_lt_of_ge hleft, if_false]
    change quarticElbow 0 mR (-(mR - mL)) δ x = _
    rw [hseam]
    change _ = mL * x + (mR - mL) *
      (roundedHinge δ (x - duty) - roundedHinge δ x + x - roundedHinge δ (x - 1))
    rw [roundedHinge_eq_zero hδ (show x - duty ≤ -δ by linarith),
      roundedHinge_eq_polynomial hδ (show -δ ≤ x by linarith [hx.1]) hleft,
      roundedHinge_eq_zero hδ (show x - 1 ≤ -δ by linarith)]
    ring
  · rcases lt_or_ge x (duty - δ) with hmidLeft | hmidLeft
    · simp only [warpWithWidth, IfLess.ifLess, hleft, hmidLeft, if_true]
      change mL * x = mL * x + (mR - mL) *
        (roundedHinge δ (x - duty) - roundedHinge δ x + x - roundedHinge δ (x - 1))
      rw [roundedHinge_eq_zero hδ (show x - duty ≤ -δ by linarith),
        roundedHinge_eq_self hδ hleft.le,
        roundedHinge_eq_zero hδ (show x - 1 ≤ -δ by linarith)]
      ring
    · rcases le_or_gt x (duty + δ) with hmidRight | hmidRight
      · simp only [warpWithWidth, IfLess.ifLess, hleft, not_lt_of_ge hmidLeft,
          not_lt_of_ge hmidRight, if_true, if_false]
        change quarticElbow height mL (mR - mL) δ (x - duty) = _
        rw [quarticElbow_eq_hinge]
        change height + mL * (x - duty) + (mR - mL) * hingePolynomial δ (x - duty) =
          mL * x + (mR - mL) *
            (roundedHinge δ (x - duty) - roundedHinge δ x + x - roundedHinge δ (x - 1))
        rw [roundedHinge_eq_polynomial hδ (show -δ ≤ x - duty by linarith)
            (show x - duty ≤ δ by linarith),
          roundedHinge_eq_self hδ hleft.le,
          roundedHinge_eq_zero hδ (show x - 1 ≤ -δ by linarith)]
        linear_combination -hmL
      · rcases lt_or_ge x (1 - δ) with hrightA | hrightA
        · simp only [warpWithWidth, IfLess.ifLess, hleft, hmidRight, hrightA,
            not_lt_of_ge hmidLeft, if_true, if_false]
          change height + mR * (x - duty) = mL * x + (mR - mL) *
            (roundedHinge δ (x - duty) - roundedHinge δ x + x - roundedHinge δ (x - 1))
          rw [roundedHinge_eq_self hδ (show δ ≤ x - duty by linarith),
            roundedHinge_eq_self hδ hleft.le,
            roundedHinge_eq_zero hδ (show x - 1 ≤ -δ by linarith)]
          rw [← hright]
          ring
        · have hshift : ¬ δ < x - 1 := by linarith [hx.2]
          simp only [warpWithWidth, IfLess.ifLess, hleft, hmidRight, hshift,
            not_lt_of_ge hmidLeft, not_lt_of_ge hrightA, if_true, if_false]
          change quarticElbow 0 mR (-(mR - mL)) δ (x - 1) + 1 =
            mL * x + (mR - mL) *
              (roundedHinge δ (x - duty) - roundedHinge δ x + x - roundedHinge δ (x - 1))
          rw [hseam, roundedHinge_eq_self hδ (show δ ≤ x - duty by linarith),
            roundedHinge_eq_self hδ hleft.le,
            roundedHinge_eq_polynomial hδ (show -δ ≤ x - 1 by linarith)
              (show x - 1 ≤ δ by linarith [hx.2])]
          linear_combination -hright - hend

end DSP.VectorPhaseShaper
