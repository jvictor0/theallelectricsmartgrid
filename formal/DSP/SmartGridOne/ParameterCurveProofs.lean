import DSP.SmartGridOne.ParameterCurve
import DSP.SmartGridOne.TrackPitch
import DSP.SmartGridOne.Pan
import DSP.SmartGridOne.Sub
import DSP.SmartGridOne.Envelope
import DSP.Filters.DelayKernelsProofs
import DSP.Filters.Tuning.Proofs
import DSP.Wavefolder.Real
import Mathlib.Tactic.Linarith

namespace SmartGridOne.ParameterCurve

instance : ParameterOrder ℝ := ⟨(· ≤ ·)⟩

theorem exponential_range (start logRatio : ℝ) (hs : 0 ≤ start) (x : KnobValue ℝ) :
    min start (exponential start logRatio 1) ≤ exponential start logRatio x.val ∧
      exponential start logRatio x.val ≤ max start (exponential start logRatio 1) := by
  obtain ⟨hx0, hx1⟩ := x.property
  let rate := Real.log 2 * logRatio
  have value (t : ℝ) : exponential start logRatio t = Real.exp (rate * t) * start := by
    change Real.exp (Real.log 2 * (t * logRatio)) * start = _
    congr 2
    unfold rate
    ring
  rw [value, value]
  by_cases hr : 0 ≤ rate
  · have lo : 0 ≤ rate * x.val := mul_nonneg hr hx0
    have hi : rate * x.val ≤ rate * 1 := mul_le_mul_of_nonneg_left hx1 hr
    have boundLo := mul_le_mul_of_nonneg_right (Real.exp_le_exp.mpr lo) hs
    rw [Real.exp_zero, one_mul] at boundLo
    exact ⟨(min_le_left _ _).trans boundLo,
      (mul_le_mul_of_nonneg_right (Real.exp_le_exp.mpr hi) hs).trans (le_max_right _ _)⟩
  · have hr' : rate ≤ 0 := le_of_lt (lt_of_not_ge hr)
    have lo : rate * 1 ≤ rate * x.val := mul_le_mul_of_nonpos_left hx1 hr'
    have hi : rate * x.val ≤ 0 := mul_nonpos_of_nonpos_of_nonneg hr' hx0
    have boundHi := mul_le_mul_of_nonneg_right (Real.exp_le_exp.mpr hi) hs
    rw [Real.exp_zero, one_mul] at boundHi
    exact ⟨(min_le_right _ _).trans (mul_le_mul_of_nonneg_right (Real.exp_le_exp.mpr lo) hs),
      boundHi.trans (le_max_left _ _)⟩

theorem zeroed_range (logBase denominator : ℝ) (hl : 0 ≤ logBase) (hd : 0 < denominator)
    (x : KnobValue ℝ) :
    0 ≤ zeroedPrepared logBase denominator x.val ∧
      zeroedPrepared logBase denominator x.val ≤ zeroedPrepared logBase denominator 1 := by
  obtain ⟨hx0, hx1⟩ := x.property
  have hlog : 0 ≤ Real.log 2 := Real.log_nonneg (by norm_num)
  change 0 ≤ (Real.exp (Real.log 2 * (x.val * logBase)) - 1) / denominator ∧
    (Real.exp (Real.log 2 * (x.val * logBase)) - 1) / denominator ≤
      (Real.exp (Real.log 2 * (1 * logBase)) - 1) / denominator
  have lower := Real.exp_le_exp.mpr (mul_nonneg hlog (mul_nonneg hx0 hl))
  rw [Real.exp_zero] at lower
  have upper := Real.exp_le_exp.mpr (mul_le_mul_of_nonneg_left
    (mul_le_mul_of_nonneg_right hx1 hl) hlog)
  exact ⟨div_nonneg (sub_nonneg.mpr lower) hd.le, div_le_div_of_nonneg_right
    (sub_le_sub_right upper 1) hd.le⟩

end SmartGridOne.ParameterCurve

private theorem allLE_real (a b : ℝ) : DSP.TuningRange.allLE a b ↔ a ≤ b := by
  simp [DSP.TuningRange.allLE, DSP.LaneOps.anyDifferent, DSP.IfLess.ifLess]

namespace SmartGridOne.TrackPitch

open DSP

/-- The largest allowed startup cutoff leaves room for a full twelve-octave sweep. -/
theorem validMinimum_real (minimum : ℝ) (nonnegative : 0 ≤ minimum) (small : minimum ≤ 1 / 8192) :
    ValidMinimum minimum := by
  have logBound : (cutoffLogRatio ℝ) ≤ 12 := by norm_num [cutoffLogRatio]
  have twoLog : 0 ≤ Real.log 2 := Real.log_nonneg (by norm_num)
  have maxExp : Real.exp (Real.log 2 * 12) = 4096 := by
    rw [mul_comm, show (12 : ℝ) = ((12 : ℕ) : ℝ) by norm_num, Real.exp_nat_mul,
      Real.exp_log (by norm_num : (0 : ℝ) < 2)]
    norm_num
  have rate : Real.exp (Real.log 2 * cutoffLogRatio ℝ) ≤ 4096 :=
    maxExp ▸ Real.exp_le_exp.mpr (mul_le_mul_of_nonneg_left logBound twoLog)
  refine ⟨nonnegative, ?_⟩
  change minimum ≤ 0.5 / (if 1 < Real.exp _ then _ else 1)
  split
  · exact (le_div_iff₀ (Real.exp_pos _)).2 <| calc
      _ ≤ (1 / 8192 : ℝ) * 4096 := mul_le_mul small rate (Real.exp_pos _).le (by norm_num)
      _ = 0.5 := by norm_num
  · linarith

end SmartGridOne.TrackPitch

namespace SmartGridOne.Pan

theorem radiusRange_real (knob : KnobValue ℝ) : RadiusRange (radiusCurve knob.val) := by
  have bound := ParameterCurve.zeroed_range (4 : ℝ) 15 (by norm_num) (by norm_num) knob
  have full : ParameterCurve.zeroedPrepared (4 : ℝ) 15 1 = 1 := by
    change (Real.exp (Real.log 2 * (1 * 4)) - 1) / 15 = 1
    have exponent : Real.log 2 * (1 * 4) = ((4 : ℕ) : ℝ) * Real.log 2 := by norm_num [mul_comm]
    rw [exponent, Real.exp_nat_mul, Real.exp_log (by norm_num : (0 : ℝ) < 2)]
    norm_num
  rw [full] at bound
  unfold RadiusRange radiusCurve
  rw [show (16 : ℝ) - 1 = 15 by norm_num, allLE_real, allLE_real]
  constructor <;> linarith [bound.1, bound.2]

end SmartGridOne.Pan

namespace SmartGridOne.Sub

noncomputable local instance : DSP.DelayBuffer.SampleIndex ℝ := ⟨Nat.cast, Nat.floor⟩

theorem driveRange_real (knob : KnobValue ℝ) : DriveRange (driveCurve knob.val) := by
  have bound := ParameterCurve.exponential_range (0.125 : ℝ) 6 (by norm_num) knob
  have full : ParameterCurve.exponential (0.125 : ℝ) 6 1 = 8 := by
    change Real.exp (Real.log 2 * (1 * 6)) * 0.125 = 8
    have exponent : Real.log 2 * (1 * 6) = ((6 : ℕ) : ℝ) * Real.log 2 := by norm_num [mul_comm]
    rw [exponent, Real.exp_nat_mul, Real.exp_log (by norm_num : (0 : ℝ) < 2)]
    norm_num
  rw [full] at bound
  rw [min_eq_left (by norm_num : (0.125 : ℝ) ≤ 8), max_eq_right (by norm_num : (0.125 : ℝ) ≤ 8)] at bound
  unfold DriveRange driveCurve
  rw [allLE_real, allLE_real]
  exact bound

theorem shapeValid_real {lanes : Nat} (fits : lanes ≤ 8) (shape : KnobValue (Fin lanes → ℝ)) :
    shapeValid shape.val :=
  ⟨fun drive => DSP.Wavefolder.normalized_lookup_bounds drive.val shape.val drive.property shape.property, fits⟩

end SmartGridOne.Sub
