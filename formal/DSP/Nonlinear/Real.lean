import DSP.Nonlinear
import DSP.FMA.Algebra
import DSP.IfLess.Real
import DSP.Transcendental.Real
import DSP.UnitPhase
import Mathlib.Analysis.Complex.Trigonometric
import Mathlib.Analysis.SpecialFunctions.Sqrt

namespace DSP

noncomputable instance : Tanh ℝ := ⟨Real.tanh⟩
noncomputable instance : SquareRoot ℝ := ⟨Real.sqrt⟩
noncomputable instance : SatSin ℝ := ⟨SatSin.curve⟩
instance : UnitPhaseBounds ℝ := ⟨fun phase => 0 ≤ phase ∧ phase ≤ 1, fun value => -1 ≤ value ∧ value ≤ 1⟩
noncomputable instance : UnitTrig ℝ where
  sin2pi x := Trig.sin2pi x.val
  cos2pi x := Trig.cos2pi x.val
  cosPi x := Trig.cos2pi (x.val * 0.5)
  satNegCosPi x := SatSin.sin2pi (x.val * 0.5 - 0.25)

@[simp] theorem tanh_real (x : ℝ) : Tanh.tanh x = Real.tanh x := rfl
@[simp] theorem sqrt_real (x : ℝ) : SquareRoot.sqrt x = Real.sqrt x := rfl

end DSP
