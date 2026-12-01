import DSP.VectorPhaseShaper.HingeProofs
import DSP.VectorPhaseShaper.ModelAgreement
import DSP.Widening.Real
import Mathlib.Analysis.SpecialFunctions.Complex.Circle
import Mathlib.MeasureTheory.Integral.IntervalIntegral.Basic

/-! Fixed-control spectrum for a static, periodic wavetable with a finite
complex Fourier expansion. The projection is over one input phase cycle. -/

open Set MeasureTheory
open scoped BigOperators

namespace DSP.VectorPhaseShaper

noncomputable section

theorem realWarp_contDiff (height duty : ℝ) {halfWidth : ℝ} (h : 0 < halfWidth) :
    ContDiff ℝ 2 (realWarp height duty halfWidth) := by
  have hinge := roundedHinge_contDiff h
  have middle := hinge.comp (contDiff_id.sub (contDiff_const (c := duty)))
  have seam := hinge.comp (contDiff_id.sub (contDiff_const (c := (1 : ℝ))))
  unfold realWarp
  exact (contDiff_const.mul contDiff_id).add
    (contDiff_const.mul (((middle.sub hinge).add contDiff_id).sub seam))

theorem warp_contDiffOn (height duty : ℝ) (hd : 0 < duty) (h1 : duty < 1) :
    ContDiffOn ℝ 2 (fun x => (warp ⟨x, height, duty⟩).phase) (Icc 0 1) := by
  obtain ⟨positive, left, right⟩ := width_bounds hd h1
  exact (realWarp_contDiff height duty positive).contDiffOn.congr fun _ hx =>
    warpWithWidth_eq_realWarp hx positive left right

/-- With duty and elbow width fixed, height changes the unwrapped phase
affinely. Its height derivative is the difference between the two model
warps at heights one and zero. -/
theorem warp_hasDerivAt_height (x height duty : ℝ) (hx : x ∈ Icc 0 1)
    (hd : 0 < duty) (h1 : duty < 1) :
    HasDerivAt (fun v => (warp ⟨x, v, duty⟩).phase)
      (realWarp 1 duty (width duty) x - realWarp 0 duty (width duty) x) height := by
  obtain ⟨positive, left, right⟩ := width_bounds hd h1
  let base := realWarp 0 duty (width duty) x
  let delta := realWarp 1 duty (width duty) x - base
  have affine : (fun v => (warp ⟨x, v, duty⟩).phase) = fun v => base + v * delta := by
    funext v
    change warpWithWidth x v duty (width duty) = _
    rw [warpWithWidth_eq_realWarp hx positive left right]
    simp only [base, delta, realWarp, leftSlope, rightSlope]
    ring
  rw [affine]
  simpa only [id_eq, one_mul, delta] using ((hasDerivAt_id height).mul_const delta).const_add base

/-- One turn in the argument rotates the complex exponential once. -/
def tone (turn : ℝ) : ℂ := Complex.exp ((2 * Real.pi * turn : ℝ) * Complex.I)

private theorem tone_add (x y : ℝ) : tone (x + y) = tone x * tone y := by
  unfold tone
  rw [← Complex.exp_add]
  congr 1
  push_cast
  ring

private theorem tone_int (n : ℤ) : tone (n : ℝ) = 1 := by
  unfold tone
  convert Complex.exp_int_mul_two_pi_mul_I n using 2
  push_cast
  ring

/-- A finite complex spectrum for the frozen wavetable. The caller may supply
both positive and negative harmonics and the DC term. -/
def waveform (bins : Finset ℤ) (amplitude : ℤ → ℂ) (x : ℝ) : ℂ :=
  ∑ k ∈ bins, amplitude k * tone ((k : ℝ) * x)

theorem waveform_add_int (bins : Finset ℤ) (amplitude : ℤ → ℂ) (x : ℝ) (n : ℤ) :
    waveform bins amplitude (x + n) = waveform bins amplitude x := by
  unfold waveform
  apply Finset.sum_congr rfl
  intro k _
  rw [mul_add, tone_add, ← Int.cast_mul, tone_int, mul_one]

theorem waveform_fract (bins : Finset ℤ) (amplitude : ℤ → ℂ) (x : ℝ) :
    waveform bins amplitude (Int.fract x) = waveform bins amplitude x := by
  simpa [Int.fract, sub_eq_add_neg] using waveform_add_int bins amplitude x (-⌊x⌋)

/-- At a frozen morph position, interpolate the complex coefficients of the
two wavetables with the same weight as their time-domain values. -/
theorem waveform_morph (bins : Finset ℤ) (left right : ℤ → ℂ) (blend x : ℝ) :
    waveform bins (fun k => (1 - (blend : ℂ)) * left k + (blend : ℂ) * right k) x =
      (1 - (blend : ℂ)) * waveform bins left x + (blend : ℂ) * waveform bins right x := by
  simp only [waveform, add_mul, mul_assoc, Finset.sum_add_distrib, Finset.mul_sum]

/-- Over the reals the executable full-turn guard is redundant. The guard is
still needed by the floating implementation where the subtraction can round
to one. -/
theorem readPhase_exact (input : ReadPhaseInput ℝ) :
    (readPhase input).phase =
      Int.fract ((warp ⟨Int.fract (input.phase + input.phaseMod), input.height,
        (input.duty - 0.5) * input.dutyScale + 0.5⟩).phase) := by
  let u := (warp ⟨Int.fract (input.phase + input.phaseMod), input.height,
    (input.duty - 0.5) * input.dutyScale + 0.5⟩).phase
  change (if Int.fract u < 1 then Int.fract u else 0) = Int.fract u
  rw [if_pos (Int.fract_lt_one u)]

theorem readPhase_bounds (input : ReadPhaseInput ℝ) :
    (readPhase input).phase ∈ Ico 0 1 := by
  rw [readPhase_exact]
  exact ⟨Int.fract_nonneg _, Int.fract_lt_one _⟩

theorem readPhase_sampleIndex_bound (input : ReadPhaseInput ℝ) :
    Nat.floor ((readPhase input).phase * 1024) < 1024 := by
  obtain ⟨lower, upper⟩ := readPhase_bounds input
  rw [Nat.floor_lt (by positivity : 0 ≤ (readPhase input).phase * 1024)]
  norm_num
  linarith

/-- Integral cutoffs can be compared with the truncated nonnegative budget.
The fractional budget is still used for the blend. -/
theorem harmonicBudget_floor_compares (budget : ℝ) (cutoff : Nat) (h : 0 ≤ budget) :
    ((cutoff : ℝ) ≤ budget ↔ cutoff ≤ Nat.floor budget) ∧
    (budget < (cutoff : ℝ) ↔ Nat.floor budget < cutoff) :=
  ⟨(Nat.le_floor_iff h).symm, (Nat.floor_lt h).symm⟩

/-- Positive frequency narrows even the endpoint knob values into the domain
where both piecewise-linear phase slopes have nonzero denominators. -/
theorem effectiveDuty_bounds (input : DutyScaleInput ℝ) (duty : ℝ)
    (hf : 0 < input.frequency) (hc : 0 < input.scalePerFrequency) (hd : duty ∈ Icc 0 1) :
    (duty - 0.5) * (prepareDutyScale input).scale + 0.5 ∈ Ioo 0 1 := by
  let scale := (prepareDutyScale input).scale
  have hs : 0 ≤ scale ∧ scale < 1 := by
    simp only [scale, prepareDutyScale, IfLess.ifLess]
    split_ifs <;> exact ⟨by linarith, by linarith [mul_pos hf hc]⟩
  have low := mul_le_mul_of_nonneg_right (show -0.5 ≤ duty - 0.5 by linarith [hd.1]) hs.1
  have high := mul_le_mul_of_nonneg_right (show duty - 0.5 ≤ 0.5 by linarith [hd.2]) hs.1
  change 0 < (duty - 0.5) * scale + 0.5 ∧ (duty - 0.5) * scale + 0.5 < 1
  exact ⟨by linarith [hs.2], by linarith [hs.2]⟩

/-- Exact-real oscillator with effective controls frozen. Frequency converts
time to input phase; the coefficient below is in that phase coordinate. -/
def fixedOscillator (bins : Finset ℤ) (amplitude : ℤ → ℂ) (height duty x : ℝ) : ℂ :=
  -waveform bins amplitude (readPhase ⟨x, 0, height, duty, 1⟩).phase

private theorem fixedOscillator_eq (bins : Finset ℤ) (amplitude : ℤ → ℂ)
    (height duty x : ℝ) :
    fixedOscillator bins amplitude height duty x =
      -waveform bins amplitude (warp ⟨Int.fract x, height, duty⟩).phase := by
  rw [fixedOscillator, readPhase_exact, waveform_fract]
  simp

theorem fixedOscillator_periodic (bins : Finset ℤ) (amplitude : ℤ → ℂ) (height duty : ℝ) :
    Function.Periodic (fixedOscillator bins amplitude height duty) 1 := by
  intro x
  rw [fixedOscillator_eq, fixedOscillator_eq, Int.fract_add_one]

theorem fixedOscillator_period_at_frequency (bins : Finset ℤ) (amplitude : ℤ → ℂ)
    (height duty phase frequency : ℝ) (hf : 0 < frequency) :
    Function.Periodic
      (fun time => fixedOscillator bins amplitude height duty (frequency * time + phase))
      (1 / frequency) := by
  intro time
  have shift : frequency * (time + 1 / frequency) + phase = (frequency * time + phase) + 1 := by
    field_simp [hf.ne']
    ring
  simpa only [shift] using
    fixedOscillator_periodic bins amplitude height duty (frequency * time + phase)

def coefficient (f : ℝ → ℂ) (n : ℤ) : ℂ :=
  ∫ x in (0 : ℝ)..1, f x * tone (-(n : ℝ) * x)

/-- Transfer from source harmonic k to output harmonic n. This integral uses
the input phase and stays valid even when the warp reverses direction. -/
def transfer (g : ℝ → ℝ) (n k : ℤ) : ℂ :=
  ∫ x in (0 : ℝ)..1, tone ((k : ℝ) * g x - (n : ℝ) * x)

theorem norm_transfer_le_one (g : ℝ → ℝ) (n k : ℤ) : ‖transfer g n k‖ ≤ 1 := by
  unfold transfer
  simpa using intervalIntegral.norm_integral_le_of_norm_le_const
    (a := 0) (b := 1) (C := 1) (f := fun x => tone ((k : ℝ) * g x - (n : ℝ) * x))
    (fun x _ => (Complex.norm_exp_ofReal_mul_I (2 * Real.pi * ((k : ℝ) * g x - (n : ℝ) * x))).le)

private theorem coefficient_comp (bins : Finset ℤ) (amplitude : ℤ → ℂ) (g : ℝ → ℝ) (n : ℤ)
    (continuous : ContinuousOn g (Icc (0 : ℝ) 1)) :
    coefficient (fun x => -waveform bins amplitude (g x)) n =
      -(∑ k ∈ bins, amplitude k * transfer g n k) := by
  have continuousTone : Continuous tone := by unfold tone; fun_prop
  have integrable (k : ℤ) :
      IntervalIntegrable (fun x => tone ((k : ℝ) * g x - (n : ℝ) * x)) volume 0 1 :=
    ContinuousOn.intervalIntegrable_of_Icc zero_le_one
      (continuousTone.comp_continuousOn
        ((continuousOn_const.mul continuous).sub (continuousOn_const.mul continuousOn_id)))
  unfold coefficient transfer
  simp only [neg_mul, intervalIntegral.integral_neg]
  congr 1
  calc
    _ = ∫ x in (0 : ℝ)..1, ∑ k ∈ bins,
          amplitude k * tone ((k : ℝ) * g x - (n : ℝ) * x) := by
      apply intervalIntegral.integral_congr
      intro x _
      simp only [waveform, Finset.sum_mul]
      apply Finset.sum_congr rfl
      intro k _
      rw [mul_assoc, ← tone_add]
      simp only [sub_eq_add_neg]
    _ = _ := by
      rw [intervalIntegral.integral_finsetSum (fun k _ => (integrable k).const_mul (amplitude k))]
      simp only [intervalIntegral.integral_const_mul]

/-- The fixed oscillator's n-th coefficient is the sum of the contributions
of the frozen wavetable's Fourier bins through the actual Lean phase warp. -/
theorem fixedSpectrum (bins : Finset ℤ) (amplitude : ℤ → ℂ)
    (height duty : ℝ) (hd : 0 < duty) (h1 : duty < 1) (n : ℤ) :
    coefficient (fixedOscillator bins amplitude height duty) n =
      -(∑ k ∈ bins, amplitude k * transfer (fun x => (warp ⟨x, height, duty⟩).phase) n k) := by
  let g := fun x => (warp ⟨x, height, duty⟩).phase
  calc
    _ = coefficient (fun x => -waveform bins amplitude (g x)) n := by
      unfold coefficient
      apply intervalIntegral.integral_congr_Ioo_of_le zero_le_one
      intro x hx
      have hfloor : ⌊x⌋ = 0 := Int.floor_eq_zero_iff.mpr ⟨hx.1.le, hx.2⟩
      have hfract : Int.fract x = x := by simp [Int.fract, hfloor]
      simp only [fixedOscillator_eq, hfract, g]
    _ = _ := coefficient_comp bins amplitude g n (warp_contDiffOn height duty hd h1).continuousOn

end

end DSP.VectorPhaseShaper
