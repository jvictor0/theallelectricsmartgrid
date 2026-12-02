import DSP.SpectralModel.Synthesis
import Mathlib.Analysis.SpecialFunctions.Log.Basic
import Mathlib.Tactic.FieldSimp
import Mathlib.Tactic.Linarith

namespace DSP.SpectralModel

theorem slew_bounds {current target alpha : ℝ} (h₀ : 0 ≤ alpha) (h₁ : alpha ≤ 1) :
    min current target ≤ slew current target alpha ∧ slew current target alpha ≤ max current target := by
  unfold slew
  rcases le_total current target with h | h
  · rw [min_eq_left h, max_eq_right h]
    have up := mul_nonneg h₀ (sub_nonneg.mpr h)
    have rest := mul_nonneg (sub_nonneg.mpr h₁) (sub_nonneg.mpr h)
    constructor <;> linarith
  · rw [min_eq_right h, max_eq_left h]
    have down := mul_nonneg h₀ (sub_nonneg.mpr h)
    have rest := mul_nonneg (sub_nonneg.mpr h₁) (sub_nonneg.mpr h)
    constructor <;> linarith

theorem tapBin_position {center : Int} {tap : Fin 17} {bin : Bin}
    (picked : tapBin center tap = some bin) :
    0 < (bin.val : Int) ∧ (bin.val : Int) < 2048 ∧
      (bin.val : Int) = center + (tap.val : Int) - 8 := by
  unfold tapBin at picked
  dsimp only at picked
  split at picked <;> try contradiction
  split at picked
  next low =>
    split at picked
    next high =>
      change 0 < center + (tap.val : Int) - 8 at low
      change center + (tap.val : Int) - 8 < 2048 at high
      cases picked
      let k := center + (tap.val : Int) - 8
      change 0 < (k.toNat : Int) ∧ (k.toNat : Int) < 2048 ∧ (k.toNat : Int) = k
      rw [Int.toNat_of_nonneg low.le]
      exact ⟨low, high, rfl⟩
    next => contradiction
  next => contradiction

theorem feedback_zero (current target : ℝ) :
    geometricFeedback Real.log Real.exp current target 0 = current := by
  simp [geometricFeedback]

theorem feedback_full {current target : ℝ} (currentPositive : 0 < current) (targetPositive : 0 < target) :
    geometricFeedback Real.log Real.exp current target 1 = target := by
  simp only [geometricFeedback, one_mul, Real.exp_log (div_pos targetPositive currentPositive)]
  field_simp [ne_of_gt currentPositive]

theorem feedback_attenuates {current target amount : ℝ}
    (currentPositive : 0 < current) (targetPositive : 0 < target)
    (reduced : target ≤ current) (nonnegative : 0 ≤ amount) :
    geometricFeedback Real.log Real.exp current target amount ≤ current := by
  have logNonpositive : Real.log (target / current) ≤ 0 :=
    Real.log_nonpos (div_pos targetPositive currentPositive).le
      ((div_le_iff₀ currentPositive).mpr (by simpa using reduced))
  have factor : Real.exp (amount * Real.log (target / current)) ≤ 1 := by
    rw [← Real.exp_zero]
    exact Real.exp_le_exp.mpr (mul_nonpos_of_nonneg_of_nonpos nonnegative logNonpositive)
  exact mul_le_of_le_one_right currentPositive.le factor

end DSP.SpectralModel
