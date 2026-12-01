import DSP.VectorPhaseShaper
import DSP.FMA.Algebra
import DSP.IfLess.Real
import Mathlib.Analysis.Calculus.ContDiff.Operations
import Mathlib.Tactic.FieldSimp
import Mathlib.Tactic.Linarith
import Mathlib.Tactic.Ring

/-! The exact phase warp is a line plus three copies of the same rounded hinge
on the input cycle. This representation includes the seam and allows folding. -/

open Set

namespace DSP.VectorPhaseShaper

noncomputable section

def leftSlope (height duty : ℝ) : ℝ := height / duty

def rightSlope (height duty : ℝ) : ℝ := (1 - height) / (1 - duty)

/-- Integral of the cubic smoothstep over an elbow centered at zero. -/
def hingePolynomial (halfWidth x : ℝ) : ℝ :=
  let s := (x + halfWidth) / (2 * halfWidth)
  2 * halfWidth * (s ^ 3 - s ^ 4 / 2)

def roundedHinge (halfWidth x : ℝ) : ℝ :=
  if x < -halfWidth then 0
  else if x < halfWidth then hingePolynomial halfWidth x
  else x

/-- On one input cycle, the two seam pieces are translates of the same elbow.
The two slopes can have opposite signs. -/
def realWarp (height duty halfWidth x : ℝ) : ℝ :=
  let mL := leftSlope height duty
  let change := rightSlope height duty - mL
  mL * x + change *
    (roundedHinge halfWidth (x - duty) - roundedHinge halfWidth x + x -
      roundedHinge halfWidth (x - 1))

/-- The original Hermite evaluation with zero curvature at both endpoints. -/
private def hermiteElbow (a b yA mA yB mB x : ℝ) : ℝ :=
  let h := b - a
  let s := (x - a) / h
  let slope := h * mA
  let r1 := yB - (yA + slope)
  let r2 := h * mB - slope
  let c3 := r1 * 10 - r2 * 4
  let c4 := r2 * 7 - r1 * 15
  let c5 := r1 * 6 - r2 * 3
  FMA.fma s (FMA.fma (s * s) (FMA.fma s (FMA.fma s c5 c4) c3) slope) yA

/-- Symmetric ends cancel the fifth-degree Hermite coefficient. -/
theorem elbow_eq_quartic (center value left right halfWidth x : ℝ) (h : 0 < halfWidth) :
    hermiteElbow (center - halfWidth) (center + halfWidth)
      (value - left * halfWidth) left (value + right * halfWidth) right x =
    value + left * (x - center) + (right - left) * hingePolynomial halfWidth (x - center) := by
  simp only [hermiteElbow, hingePolynomial, fma_eq]
  have hb : center + halfWidth - (center - halfWidth) = 2 * halfWidth := by ring
  rw [hb]
  field_simp [h.ne']
  ring

/-- The executable quartic evaluates the same rounded hinge over the reals. -/
theorem quarticElbow_eq_hinge (anchor slope change δ x : ℝ) :
    quarticElbow anchor slope change δ x = anchor + slope * x + change * hingePolynomial δ x := by
  simp only [quarticElbow, hingePolynomial, fma_eq]
  rw [← two_mul]
  ring

/-- The original width rule leaves a nonzero straight segment on each side. -/
theorem width_bounds {duty : ℝ} (hd : 0 < duty) (h1 : duty < 1) :
    0 < width duty ∧ 2 * width duty < duty ∧ 2 * width duty < 1 - duty := by
  rw [show width duty = (if 1 - duty < duty then 1 - duty else duty) * (0.25 : ℝ) by rfl]
  split_ifs <;> exact ⟨by linarith, by linarith, by linarith⟩

end

end DSP.VectorPhaseShaper
