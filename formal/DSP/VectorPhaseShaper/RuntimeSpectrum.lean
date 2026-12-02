import DSP.VectorPhaseShaper.RuntimeAgreement
import Mathlib.MeasureTheory.Function.Floor
import Mathlib.MeasureTheory.Function.SpecialFunctions.Basic
import Mathlib.MeasureTheory.Integral.IntervalIntegral.Periodic

/-! Spectral projections of the exported oscillator with the actual linear
interpolation of the adaptive sample grid. -/

open Set MeasureTheory
open scoped BigOperators

namespace DSP.VectorPhaseShaper

open AdaptiveWaveTable.RealPlayback
open scoped AdaptiveWaveTable.RealPlayback

noncomputable section

variable {lanes : Nat}

/-- Phase of a stored knot in the periodic 1024-sample table. -/
def knotPhase (i : AdaptiveWaveTable.Sample) : ℝ := (i.val : ℝ) / 1024

/-- A source Fourier mode evaluated by the same first-order interpolation
as the table reader, including its wrap across the last sample. -/
def interpolatedTone (k : ℤ) (phase : ℝ) : ℂ :=
  let r : ℂ := fraction phase
  (1 - r) * tone ((k : ℝ) * knotPhase (cell phase)) +
    r * tone ((k : ℝ) * knotPhase (AdaptiveWaveTable.nextSample (cell phase)))

/-- The Fourier coefficients describe the grid knots. Interpolating each
source mode gives their exact contribution between the knots. -/
theorem interpolate_eq_modes (samples : AdaptiveWaveTable.Sample → ℝ)
    (bins : Finset ℤ) (amplitude : ℤ → ℂ)
    (grid : ∀ i, (samples i : ℂ) = waveform bins amplitude (knotPhase i)) (phase : ℝ) :
    (interpolate samples phase : ℂ) = ∑ k ∈ bins, amplitude k * interpolatedTone k phase := by
  have h : (interpolate samples phase : ℂ) =
      (1 - (fraction phase : ℂ)) * (samples (cell phase) : ℂ) +
        (fraction phase : ℂ) * (samples (AdaptiveWaveTable.nextSample (cell phase)) : ℂ) := by
    simp [interpolate, lerp, Complex.ofReal_add, Complex.ofReal_mul, Complex.ofReal_sub]
    ring
  rw [h, grid, grid]
  simp only [waveform, Finset.mul_sum, ← Finset.sum_add_distrib]
  apply Finset.sum_congr rfl
  intro k _
  unfold interpolatedTone
  ring

private theorem norm_tone (x : ℝ) : ‖tone x‖ = 1 := by
  exact Complex.norm_exp_ofReal_mul_I (2 * Real.pi * x)

private theorem measurable_tone : Measurable tone := by
  have h : Continuous tone := by unfold tone; fun_prop
  exact h.measurable

private theorem measurable_knotRead (samples : AdaptiveWaveTable.Sample → ℂ) :
    Measurable (fun x => samples (cell x)) := by
  let bounded (n : ℕ) : AdaptiveWaveTable.Sample := ⟨n % 1024, Nat.mod_lt _ (by decide)⟩
  have hfloor : Measurable (fun x : ℝ => ⌊Int.fract x * 1024⌋₊) :=
    (measurable_fract.mul_const 1024).nat_floor
  have h := (measurable_of_countable (samples ∘ bounded)).comp hfloor
  have eq : (fun x => samples (bounded (cell x).val)) = fun x => samples (cell x) := by
    funext x
    exact congrArg samples (Fin.ext (Nat.mod_eq_of_lt (cell x).isLt))
  rw [← eq]
  exact h

private theorem measurable_interpolatedTone (k : ℤ) : Measurable (interpolatedTone k) := by
  have hr : Measurable (fun x => (fraction x : ℂ)) :=
    Complex.measurable_ofReal.comp (measurable_fract.mul_const 1024).fract
  exact ((measurable_const.sub hr).mul
    (measurable_knotRead fun i => tone ((k : ℝ) * knotPhase i))).add
      (hr.mul (measurable_knotRead fun i => tone ((k : ℝ) * knotPhase (AdaptiveWaveTable.nextSample i))))

private theorem norm_interpolatedTone (k : ℤ) (phase : ℝ) : ‖interpolatedTone k phase‖ ≤ 1 := by
  have h₀ : 0 ≤ fraction phase := Int.fract_nonneg _
  have h₁ : fraction phase ≤ 1 := (Int.fract_lt_one _).le
  unfold interpolatedTone
  refine (norm_add_le _ _).trans_eq ?_
  simp only [norm_mul, norm_tone, mul_one, ← Complex.ofReal_one, ← Complex.ofReal_sub,
    Complex.norm_real, Real.norm_eq_abs]
  rw [abs_of_nonneg (sub_nonneg.mpr h₁), abs_of_nonneg h₀]
  ring

private theorem mode_integrable (g : ℝ → ℝ) (hg : Measurable g) (n k : ℤ) :
    IntervalIntegrable (fun x => interpolatedTone k (g x) * tone (-((n : ℝ) * x))) volume 0 1 := by
  have hm := ((measurable_interpolatedTone k).comp hg).mul
    (measurable_tone.comp ((measurable_const.mul measurable_id :
      Measurable (fun x : ℝ => (n : ℝ) * x)).neg))
  apply (intervalIntegrable_iff_integrableOn_Ioc_of_le zero_le_one).mpr
  exact IntegrableOn.of_bound measure_Ioc_lt_top hm.aestronglyMeasurable 1 (Filter.Eventually.of_forall fun x => by
    simpa [norm_mul, norm_tone] using norm_interpolatedTone k (g x))

private theorem coefficient_interpolate (samples : AdaptiveWaveTable.Sample → ℝ)
    (bins : Finset ℤ) (amplitude : ℤ → ℂ)
    (grid : ∀ i, (samples i : ℂ) = waveform bins amplitude (knotPhase i))
    (g : ℝ → ℝ) (hg : Measurable g) (n : ℤ) :
    coefficient (fun x => -(interpolate samples (g x) : ℂ)) n =
      -(∑ k ∈ bins, amplitude k * coefficient (fun x => interpolatedTone k (g x)) n) := by
  unfold coefficient
  simp only [neg_mul, intervalIntegral.integral_neg]
  congr 1
  calc
    _ = ∫ x in (0 : ℝ)..1, ∑ k ∈ bins,
        amplitude k * (interpolatedTone k (g x) * tone (-((n : ℝ) * x))) := by
      apply intervalIntegral.integral_congr
      intro x _
      dsimp only
      rw [interpolate_eq_modes samples bins amplitude grid, Finset.sum_mul]
      simp only [mul_assoc]
    _ = _ := by
      rw [intervalIntegral.integral_finsetSum (fun k _ => (mode_integrable g hg n k).const_mul _)]
      simp only [intervalIntegral.integral_const_mul]

private theorem measurable_phaseWarp (input : Input (Lanes lanes)) (lane : Fin lanes)
    (hd : effectiveDuty input lane ∈ Ioo (0 : ℝ) 1) :
    Measurable (phaseWarp input lane) := by
  let duty := effectiveDuty input lane
  let v := (mappedControls input.knobs).v lane
  obtain ⟨hp, hl, hr⟩ := width_bounds hd.1 hd.2
  have h := (realWarp_contDiff v duty hp).continuous.measurable.comp
    ((measurable_id.add_const (input.phaseMod lane)).fract)
  convert h using 1
  funext x
  exact warpWithWidth_eq_realWarp ⟨Int.fract_nonneg _, (Int.fract_lt_one _).le⟩ hp hl hr

/-- The exact coefficient at harmonic `n` of the frozen exported oscillator.
Frequency determines both the effective duty and the selected table weights. -/
theorem runtime_fixedSpectrum (state : State (Lanes lanes) lanes) (input : Input (Lanes lanes))
    (h : ControlsAgree state.controls) (lane : Fin lanes) (hf : 0 ≤ input.frequency lane)
    (hd : effectiveDuty input lane ∈ Ioo (0 : ℝ) 1)
    (bins : Finset ℤ) (amplitude : ℤ → ℂ)
    (grid : ∀ i, (playbackKnots state.banks input lane i : ℂ) = waveform bins amplitude (knotPhase i))
    (n : ℤ) :
    coefficient (fun x => (sampleAtPhase state input lane x : ℂ)) n =
      -(∑ k ∈ bins, amplitude k * coefficient (fun x => interpolatedTone k (phaseWarp input lane x)) n) := by
  simp_rw [sampleAtPhase_eq state input h lane hf, phaseWaveform, Complex.ofReal_neg]
  exact coefficient_interpolate _ bins amplitude grid _ (measurable_phaseWarp input lane hd) n

/-- Unnormalized finite-window Fourier projection at a frequency in turns
per engine sample. -/
def windowSpectrum (signal : ℕ → ℂ) (count : ℕ) (frequency : ℝ) : ℂ :=
  ∑ t ∈ Finset.range count, signal t * tone (-frequency * (t : ℝ))

/-- Exact spectral projection of the actual sample stream under arbitrary
time-varying height, duty, phase modulation, and frequency. The grid spectrum
may be supplied per sample, or held frozen across the window. -/
theorem runtime_modulatedSpectrum (state : State (Lanes lanes) lanes) (input : ℕ → Input (Lanes lanes))
    (h : ControlsAgree state.controls) (lane : Fin lanes) (hphase : state.clock.phase lane ∈ Ico (0 : ℝ) 1)
    (hf : ∀ t, 0 ≤ (input t).frequency lane) (bins : Finset ℤ) (amplitude : ℕ → ℤ → ℂ)
    (grid : ∀ t i, (playbackKnots state.banks (input t) lane i : ℂ) = waveform bins (amplitude t) (knotPhase i))
    (count : ℕ) (frequency : ℝ) :
    windowSpectrum (fun t => ((runtimeProcessor.run input state t).sample lane : ℂ)) count frequency =
      -(∑ t ∈ Finset.range count, ∑ k ∈ bins, amplitude t k *
        (interpolatedTone k (phaseWarp (input t) lane (clockTurns (state.clock.phase lane)
          (fun i => (input i).frequency lane) (t + 1))) * tone (-frequency * (t : ℝ)))) := by
  unfold windowSpectrum
  rw [← Finset.sum_neg_distrib]
  apply Finset.sum_congr rfl
  intro t _
  dsimp only
  rw [runtime_sample state input h lane hphase hf]
  simp only [phaseWaveform, Complex.ofReal_neg]
  rw [interpolate_eq_modes _ bins (amplitude t) (grid t), neg_mul, Finset.sum_mul]
  simp only [mul_assoc]

private theorem coefficient_shift (signal : ℝ → ℂ) (h : Function.Periodic signal 1)
    (shift : ℝ) (n : ℤ) :
    coefficient (fun x => signal (x + shift)) n =
      coefficient signal n * tone ((n : ℝ) * shift) := by
  let kernel := fun x : ℝ => signal x * tone (-(n : ℝ) * x)
  have hk : Function.Periodic kernel 1 := by
    intro x
    change signal (x + 1) * tone (-(n : ℝ) * (x + 1)) = _
    rw [h x, mul_add, mul_one, tone_add, ← Int.cast_neg, tone_int, mul_one]
    simp only [kernel, Int.cast_neg]
  unfold coefficient
  calc
    _ = ∫ x in (0 : ℝ)..1, kernel (x + shift) * tone ((n : ℝ) * shift) := by
      apply intervalIntegral.integral_congr
      intro x _
      dsimp only [kernel]
      rw [mul_assoc, ← tone_add]
      congr 2
      ring
    _ = (∫ x in shift..shift + 1, kernel x) * tone ((n : ℝ) * shift) := by
      rw [intervalIntegral.integral_mul_const, intervalIntegral.integral_comp_add_right, zero_add, add_comm 1 shift]
    _ = _ := by rw [hk.intervalIntegral_add_eq shift 0, zero_add]

/-- The phase profile obtained by running the exported step is one-turn
periodic even when the chosen effective warp folds. -/
theorem runtime_phase_periodic (state : State (Lanes lanes) lanes) (input : Input (Lanes lanes))
    (h : ControlsAgree state.controls) (lane : Fin lanes) (hf : 0 ≤ input.frequency lane) :
    Function.Periodic (fun x => (sampleAtPhase state input lane x : ℂ)) 1 := by
  intro x
  simp only [sampleAtPhase_eq state input h lane hf, phaseWaveform, phaseWarp]
  rw [show x + 1 + input.phaseMod lane = x + input.phaseMod lane + 1 by ring, Int.fract_add_one]

/-- With fixed height, duty and table, phase-only modulation multiplies each
carrier coefficient by the corresponding coefficient of its modulation
phasor. The outer projection is over one modulation cycle. -/
theorem runtime_phaseMod_sideband (state : State (Lanes lanes) lanes) (input : Input (Lanes lanes))
    (h : ControlsAgree state.controls) (lane : Fin lanes) (hf : 0 ≤ input.frequency lane)
    (modulation : ℝ → Lanes lanes) (n m : ℤ) :
    coefficient (fun z => coefficient (fun x =>
      (sampleAtPhase state {input with phaseMod := input.phaseMod + modulation z} lane x : ℂ)) n) m =
      coefficient (fun x => (sampleAtPhase state input lane x : ℂ)) n *
        coefficient (fun z => tone ((n : ℝ) * modulation z lane)) m := by
  let signal := fun x => (sampleAtPhase state input lane x : ℂ)
  have shift (z : ℝ) : (fun x =>
      (sampleAtPhase state {input with phaseMod := input.phaseMod + modulation z} lane x : ℂ)) =
        fun x => signal (x + modulation z lane) := by
    funext x
    dsimp only [signal]
    rw [sampleAtPhase_eq state {input with phaseMod := input.phaseMod + modulation z} h lane hf,
      sampleAtPhase_eq state input h lane hf]
    unfold phaseWaveform phaseWarp
    rw [show x + (input.phaseMod + modulation z) lane =
      x + modulation z lane + input.phaseMod lane by simp only [Pi.add_apply]; ring]
    rfl
  simp_rw [shift, coefficient_shift signal (runtime_phase_periodic state input h lane hf)]
  unfold coefficient
  simp only [mul_assoc, intervalIntegral.integral_const_mul, signal]

end
end DSP.VectorPhaseShaper
