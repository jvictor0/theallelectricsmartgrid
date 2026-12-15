import DSP.WhiteNoise
import Mathlib.Data.Real.Basic
import Mathlib.Tactic.Linarith
import Mathlib.Tactic.Positivity

namespace DSP.WhiteNoise

@[reducible] noncomputable scoped instance : Word32Lanes ℝ :=
  Word32Lanes.scalar fun n => (n : ℝ)

private theorem low16_bounds (bits : BitVec 32) :
    0 ≤ ((bits &&& 65535).toNat : ℝ) ∧ ((bits &&& 65535).toNat : ℝ) ≤ 65535 := by
  refine ⟨by positivity, ?_⟩
  exact_mod_cast (show (bits &&& 65535).toNat ≤ 65535 by
    rw [BitVec.toNat_and]
    exact Nat.and_le_right)

private theorem high16_bounds (bits : BitVec 32) :
    0 ≤ ((bits.ushiftRight 16).toNat : ℝ) ∧ ((bits.ushiftRight 16).toNat : ℝ) ≤ 65535 := by
  have upper : (bits.ushiftRight 16).toNat < 65536 := BitVec.toNat_ushiftRight_lt bits 16 (by decide)
  exact ⟨Nat.cast_nonneg _, by exact_mod_cast Nat.le_of_lt_succ upper⟩

theorem uniformValue_bounds (bits : BitVec 32) :
    0 ≤ uniformValue (R := ℝ) bits ∧ uniformValue (R := ℝ) bits < 1 := by
  have bound : (bits.ushiftRight 8).toNat < 16777216 := BitVec.toNat_ushiftRight_lt bits 8 (by decide)
  have upper : ((bits.ushiftRight 8).toNat : ℝ) < 16777216 := by exact_mod_cast bound
  change (0 : ℝ) ≤ ((bits.ushiftRight 8).toNat : ℝ) * (1 / 16777216) ∧
    ((bits.ushiftRight 8).toNat : ℝ) * (1 / 16777216) < 1
  exact ⟨mul_nonneg (Nat.cast_nonneg _) (by norm_num), by linarith⟩

/-- A conservative peak bound with exact real arithmetic and the exported
decimal scale. No distributional assumptions about the two words are needed. -/
theorem generate_bounds (state : State (BitVec 32)) :
    let sample := ((generate (R := ℝ) ⟨⟩).run state).1;
    -(231 / 200 : ℝ) ≤ sample ∧ sample ≤ 231 / 200 := by
  let first : BitVec 32 := advance (R := ℝ) state.bits
  let second : BitVec 32 := advance (R := ℝ) first
  let sum : ℝ := ((first &&& 65535).toNat : ℝ) + ((first.ushiftRight 16).toNat : ℝ) +
    ((second &&& 65535).toNat : ℝ) + ((second.ushiftRight 16).toNat : ℝ)
  obtain ⟨a, b⟩ := low16_bounds first
  obtain ⟨c, d⟩ := high16_bounds first
  obtain ⟨e, f⟩ := low16_bounds second
  obtain ⟨g, h⟩ := high16_bounds second
  have lower : 0 ≤ sum := by dsimp only [sum]; linarith only [a, c, e, g]
  have upper : sum ≤ 262140 := by dsimp only [sum]; linarith only [b, d, f, h]
  let value := (sum - 131070) * ((1 / 65536 / 3) * (1.7320508075688772 : ℝ))
  change -(231 / 200) ≤ value ∧ value ≤ 231 / 200
  dsimp only [value]
  norm_num1
  exact ⟨by linarith only [lower], by linarith only [upper]⟩

end DSP.WhiteNoise
