import DSP.SubOscillator
import DSP.Wavefolder.Real
import Mathlib.Tactic.Linarith
import Mathlib.Tactic.NormNum

namespace DSP.SubOscillator

noncomputable section

local instance : IfLess (WideType ℝ) := inferInstanceAs (IfLess ℝ)
local instance : Add (WideType ℝ) := inferInstanceAs (Add ℝ)
local instance : Sub (WideType ℝ) := inferInstanceAs (Sub ℝ)
local instance : Mul (WideType ℝ) := inferInstanceAs (Mul ℝ)

/-- The native track advances a nonnegative phase with a finite increment.
With phase below one, a crossing can only divide by a positive increment. -/
theorem wrap_frequency_pos {phase frequency : ℝ} (hPhase : phase < 1)
    (hCrossed : IfLess.ifLess (phase + frequency) 1 (0 : ℝ) 1 ≠ 0) : 0 < frequency := by
  change (if phase + frequency < 1 then 0 else 1) ≠ (0 : ℝ) at hCrossed
  by_contra! h
  exact hCrossed (if_pos (by linarith))

/-- The sub uses the small-omega branch at the engine rate. The coefficient
stays within the convex interpolation range for either slew direction. -/
theorem slewAlpha_mem {omega : ℝ} (h0 : 0 ≤ omega) (h1 : omega ≤ 0.05) :
    0 ≤ slewAlpha omega ∧ slewAlpha omega ≤ 1 := by
  unfold slewAlpha
  set p := -0.041666666666666667 * omega + (0.16666666666666667 : ℝ) with hp
  have hp0 : 0 ≤ p := by rw [hp]; linarith
  have hp1 : p ≤ 1 := by rw [hp]; linarith
  have hq0 : -0.5 ≤ p * omega - 0.5 := by linarith [mul_nonneg hp0 h0]
  have hq1 : p * omega - 0.5 ≤ 0 := by linarith [mul_le_mul_of_nonneg_right hp1 h0]
  have hr0 : 0 ≤ (p * omega - 0.5) * omega + 1 := by
    linarith [mul_le_mul_of_nonneg_right hq0 h0]
  have hr1 : (p * omega - 0.5) * omega + 1 ≤ 1 := by
    linarith [mul_nonpos_of_nonpos_of_nonneg hq1 h0]
  exact ⟨mul_nonneg h0 hr0, by linarith [mul_le_mul_of_nonneg_left hr1 h0]⟩

theorem slewEnvelope_mem {previous target rise fall : ℝ}
    (hp : 0 ≤ previous ∧ previous ≤ 1) (ht : 0 ≤ target ∧ target ≤ 1)
    (hr : 0 ≤ rise ∧ rise ≤ 1) (hf : 0 ≤ fall ∧ fall ≤ 1) :
    0 ≤ slewEnvelope previous target rise fall ∧ slewEnvelope previous target rise fall ≤ 1 := by
  have bounded (a : ℝ) (ha : 0 ≤ a ∧ a ≤ 1) :
      0 ≤ previous + a * (target - previous) ∧ previous + a * (target - previous) ≤ 1 := by
    constructor <;> nlinarith [mul_nonneg (sub_nonneg.mpr ha.2) hp.1, mul_nonneg ha.1 ht.1,
      mul_le_mul_of_nonneg_left hp.2 (sub_nonneg.mpr ha.2), mul_le_mul_of_nonneg_left ht.2 ha.1]
  change 0 ≤ previous + (if previous < target then rise else fall) * (target - previous) ∧
    previous + (if previous < target then rise else fall) * (target - previous) ≤ 1
  by_cases h : previous < target
  · simpa only [if_pos h] using bounded rise hr
  · simpa only [if_neg h] using bounded fall hf

/-- The exported step gives the same wavefolder state as processing the raw
sine, and the scope sees that output multiplied by the updated envelope. -/
theorem process_shapes_before_envelope (input : Input ℝ) (state : State ℝ) :
    let mix := Wavefolder.shapeMix input.shape
    let fundamental := Wavefolder.exactFundamental input.drive mix
    let shaped := (Wavefolder.processWith Real.sin mix input.sine input.gain fundamental).run state.wavefolder
    let next := (processWith Real.sin mix fundamental input).run state
    next.2.wavefolder = shaped.2 ∧ next.1.modulation = shaped.1 * next.2.envelope :=
  ⟨rfl, rfl⟩

end

end DSP.SubOscillator
