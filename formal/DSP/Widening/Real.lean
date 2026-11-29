import DSP.Widening
import Mathlib.Algebra.Order.Archimedean.Real.Basic
import Mathlib.Algebra.Order.Floor.Ring
import Mathlib.Data.Real.Basic

namespace DSP

@[reducible] instance : Widening ℝ := ⟨ℝ, id, id⟩

@[reducible] noncomputable instance : LaneOps ℝ where
  Scalar := ℝ
  splat := id
  splatNat n := n
  anyDifferent a b := by
    classical
    exact decide (a ≠ b)
  abs := abs
  floor x := (⌊x⌋ : ℝ)

end DSP
