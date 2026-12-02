import DSP.AHD.IntegratorProofs
import Mathlib.Algebra.Order.Archimedean.Real.Basic

namespace DSP.AHD.ReversalError

noncomputable section

private def attackSample (delta rate : ℝ) (s : Memory ℝ) : Memory ℝ :=
  ((advance id ⟨delta, rate, 1, 1⟩).run s).2

private theorem attackSample_eq (delta rate : ℝ) (s : Memory ℝ) (stage : s.stage = attack)
    (positive : 0 < rate) (lo : 0 < s.position + delta * rate)
    (hi : s.position + delta * rate < 1) (floor : s.startOutput ≤ s.position + delta * rate) :
    attackSample delta rate s =
      { s with position := s.position + delta * rate, rawOutput := s.position + delta * rate } := by
  let t : Travel ℝ := ⟨delta, rate, 1, 1⟩
  have stepped := advance_interior t s (fun _ => zero_lt_one)
    (by simpa [Travel.positionRate, stage, t] using positive)
    (by simpa [Travel.positionRate, stage, t] using And.intro lo hi)
    (fun _ => floor)
  simpa [attackSample, t, Travel.positionRate, stage, stageOutput, isStage] using stepped

/-- Apply the arriving rate at the high endpoint on the way out and at the
low endpoint on the way back. Each trip ends at its original global phase. -/
def roundTrip (step lowRate highRate : ℝ) (s : Memory ℝ) : Memory ℝ :=
  attackSample (-step) lowRate (attackSample step highRate s)

theorem roundTrip_drift (step lowRate highRate : ℝ) (s : Memory ℝ)
    (stage : s.stage = attack) (stepPositive : 0 < step)
    (ratePositive : 0 < lowRate) (rising : lowRate < highRate)
    (initial : 0 ≤ s.position) (floor : s.startOutput ≤ s.position)
    (inside : s.position + step * highRate < 1) :
    roundTrip step lowRate highRate s =
      { s with position := s.position + step * (highRate - lowRate),
               rawOutput := s.position + step * (highRate - lowRate) } := by
  have highPos := ratePositive.trans rising
  have highMove := mul_pos stepPositive highPos
  have lowMove := mul_pos stepPositive ratePositive
  have drift := mul_pos stepPositive (sub_pos.mpr rising)
  have forward := attackSample_eq step highRate s stage highPos (by linarith)
    inside (by linarith)
  rw [roundTrip, forward]
  have back := attackSample_eq (-step) lowRate
    { s with position := s.position + step * highRate, rawOutput := s.position + step * highRate }
    stage ratePositive (by simp; nlinarith) (by simp; nlinarith) (by simp; nlinarith)
  rw [back]
  congr 1 <;> ring

/-- Endpoint sampling adds the same drift on every completed trip while the
upper endpoint still lies inside attack. -/
theorem repeated_drift (step lowRate highRate : ℝ) (s : Memory ℝ)
    (stage : s.stage = attack) (stepPositive : 0 < step)
    (ratePositive : 0 < lowRate) (rising : lowRate < highRate)
    (initial : 0 ≤ s.position) (floor : s.startOutput ≤ s.position)
    (raw : s.rawOutput = s.position) (n : ℕ)
    (inside : s.position + (n : ℝ) * (step * (highRate - lowRate)) + step * highRate < 1) :
    (roundTrip step lowRate highRate)^[n] s =
      { s with position := s.position + (n : ℝ) * (step * (highRate - lowRate)),
               rawOutput := s.position + (n : ℝ) * (step * (highRate - lowRate)) } := by
  have driftPos := mul_pos stepPositive (sub_pos.mpr rising)
  induction n with
  | zero =>
    simpa using (show s = { s with position := s.position, rawOutput := s.position } by
      cases s
      simp_all)
  | succ n ih =>
    have driftNonneg := mul_nonneg (Nat.cast_nonneg n) driftPos.le
    push_cast at inside ⊢
    have earlier : s.position + (n : ℝ) * (step * (highRate - lowRate)) + step * highRate < 1 := by
      nlinarith
    rw [Function.iterate_succ_apply', ih earlier]
    have next := roundTrip_drift step lowRate highRate
      { s with position := s.position + (n : ℝ) * (step * (highRate - lowRate)),
               rawOutput := s.position + (n : ℝ) * (step * (highRate - lowRate)) }
      stage stepPositive ratePositive rising
      (by dsimp; linarith) (by dsimp; linarith) earlier
    rw [next]
    congr 1 <;> ring

def startingAttack : Memory ℝ := ⟨attack, 0, 0, 0, 1, 0, false⟩

theorem affine_repeated_drift {step base slope : ℝ} (stepPositive : 0 < step)
    (basePositive : 0 < base) (slopePositive : 0 < slope) (n : ℕ)
    (inside : (n : ℝ) * slope * step^2 + step * (base + slope * step) < 1) :
    ((roundTrip step base (base + slope * step))^[n] startingAttack).rawOutput =
      (n : ℝ) * slope * step^2 := by
  have rising : base < base + slope * step := by linarith [mul_pos slopePositive stepPositive]
  have fit : startingAttack.position + (n : ℝ) * (step * (base + slope * step - base)) +
      step * (base + slope * step) < 1 := by
    convert inside using 1
    simp only [startingAttack]
    ring
  rw [repeated_drift step base (base + slope * step) startingAttack rfl stepPositive basePositive
    rising le_rfl le_rfl rfl n fit]
  change 0 + (n : ℝ) * (step * (base + slope * step - base)) = _
  ring

/-- The affine rate `a(q) = 1 + q` on `[0, h]` has unit phase slope.
An out-and-back trip under signed exact integration has zero net progress.
Here the endpoint-sampled shared AHD integrator instead approaches full
scale, with arbitrarily small phase steps and no intervening stage change. -/
theorem affine_reversal_near_full_scale (ε : ℝ) (positive : 0 < ε) :
    ∃ h : ℝ, 0 < h ∧ h < ε ∧ ∃ n : ℕ,
      1 - ε < ((roundTrip h 1 (1 + h))^[n] startingAttack).rawOutput ∧
      ((roundTrip h 1 (1 + h))^[n] startingAttack).stage = attack := by
  obtain ⟨k, hk⟩ := exists_nat_gt (4 / ε)
  let d := (k : ℝ) + 2
  let h := 1 / d
  have kNonneg : 0 ≤ (k : ℝ) := Nat.cast_nonneg _
  have dPos : 0 < d := by dsimp [d]; linarith
  have hPos : 0 < h := one_div_pos.mpr dPos
  have scaled : h * d = 1 := (div_mul_cancel₀ _ dPos.ne')
  have big : 4 < (k : ℝ) * ε := (div_lt_iff₀ positive).mp hk
  have small : 4 * h < ε := by
    by_contra! bad
    have impossible := mul_le_mul_of_nonneg_right bad dPos.le
    rw [mul_assoc, scaled, mul_one] at impossible
    dsimp [d] at impossible
    nlinarith
  have inside : (k : ℝ)^2 * h^2 + h * (1 + h) < 1 := by
    dsimp [h, d]
    field_simp
    nlinarith
  have outputLarge : 1 - ε < (k : ℝ)^2 * h^2 := by
    have near : 1 - 4 * h ≤ (k : ℝ)^2 * h^2 := by
      have aligned : (k : ℝ) * h = 1 - 2 * h := by dsimp [d] at scaled; nlinarith
      calc
        _ ≤ (1 - 2 * h)^2 := by nlinarith [sq_nonneg (2 * h)]
        _ = _ := by rw [← aligned, mul_pow]
    linarith
  have run := repeated_drift h 1 (1 + h) startingAttack rfl hPos (by norm_num)
    (by linarith) le_rfl le_rfl rfl (k * k) (by
      change 0 + ((k * k : ℕ) : ℝ) * (h * (1 + h - 1)) + h * (1 + h) < 1
      push_cast
      convert inside using 1
      ring)
  refine ⟨h, hPos, by linarith, k * k, ?_, ?_⟩
  · rw [run]
    change 1 - ε < 0 + ((k * k : ℕ) : ℝ) * (h * (1 + h - 1))
    push_cast
    convert outputLarge using 1
    ring
  · rw [run]
    rfl

end
end DSP.AHD.ReversalError
