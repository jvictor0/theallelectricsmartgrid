import DSP.VectorPhaseShaper.RuntimeSpectrum
import Mathlib.MeasureTheory.Integral.IntervalIntegral.FundThmCalculus

/-! The continuous clock, its sampled recurrence, and folding a reconstructed
Fourier spectrum onto coherent DFT bins. The reconstruction hypothesis refers
to the output waveform after phase shaping. -/

open Set MeasureTheory
open scoped BigOperators

namespace DSP.VectorPhaseShaper

open AdaptiveWaveTable.RealPlayback DSP.Analysis.Fourier
open scoped AdaptiveWaveTable.RealPlayback

noncomputable section

/-- Unwrapped phase in turns from a frequency in turns per second. -/
def analogClock (initial : ℝ) (frequency : ℝ → ℝ) (time : ℝ) : ℝ :=
  initial + ∫ t in (0 : ℝ)..time, frequency t

theorem analogClock_hasDerivAt (initial : ℝ) (frequency : ℝ → ℝ) (hc : Continuous frequency) (t : ℝ) :
    HasDerivAt (analogClock initial frequency) (frequency t) t :=
  ((hc.integral_hasStrictDerivAt 0 t).hasDerivAt).const_add initial

theorem analogClock_const (initial frequency time : ℝ) :
    analogClock initial (fun _ => frequency) time = initial + time * frequency := by
  simp [analogClock, intervalIntegral.integral_const, smul_eq_mul]

/-- Continuous-time VPS with an exact finite Fourier wavetable. The height,
effective duty and phase modulation can all vary continuously in time. -/
def analogOscillator (bins : Finset ℤ) (amplitude : ℤ → ℂ) (initial : ℝ)
    (frequency height duty phaseMod : ℝ → ℝ) (time : ℝ) : ℂ :=
  fixedOscillator bins amplitude (height time) (duty time)
    (analogClock initial frequency time + phaseMod time)

/-- The exact digital increment is the integral of analog frequency over the
engine interval. A constant frequency gives the familiar frequency/rate ratio. -/
theorem clockTurns_eq_analogClock (initial : ℝ) (frequency : ℝ → ℝ) (hc : Continuous frequency)
    (rate : ℝ) (increment : ℕ → ℝ)
    (hstep : ∀ n, increment n = ∫ t in (n : ℝ) / rate..((n + 1 : ℕ) : ℝ) / rate, frequency t)
    (n : ℕ) :
    clockTurns initial increment n = analogClock initial frequency ((n : ℝ) / rate) := by
  induction n with
  | zero => simp [clockTurns, analogClock]
  | succ n ih =>
    rw [clockTurns, ih, hstep, analogClock, analogClock, add_assoc]
    rw [intervalIntegral.integral_add_adjacent_intervals
      (hc.intervalIntegrable _ _) (hc.intervalIntegrable _ _)]

/-- The engine stream samples the analog clock at the end of each interval,
with that sample's warped phase and actual interpolated table. -/
theorem runtime_sample_on_analogClock {lanes : Nat} (state : State (Lanes lanes) lanes)
    (input : ℕ → Input (Lanes lanes)) (h : ControlsAgree state.controls) (lane : Fin lanes)
    (hphase : state.clock.phase lane ∈ Ico (0 : ℝ) 1) (hf : ∀ n, 0 ≤ (input n).frequency lane)
    (frequency : ℝ → ℝ) (hc : Continuous frequency) (rate : ℝ)
    (hstep : ∀ n, (input n).frequency lane =
      ∫ t in (n : ℝ) / rate..((n + 1 : ℕ) : ℝ) / rate, frequency t) (n : ℕ) :
    (runtimeProcessor.run input state n).sample lane =
      phaseWaveform state.banks (input n) lane
        (analogClock (state.clock.phase lane) frequency ((n + 1 : ℕ) / rate)) := by
  rw [runtime_sample state input h lane hphase hf,
    clockTurns_eq_analogClock _ frequency hc rate _ hstep]

/-- The coherent DFT of ideal samples from a frozen exact-Fourier oscillator
is the fold of its analog harmonic coefficients. The reconstruction uses
the shaped output coefficients, which may have infinitely many harmonics. -/
theorem analog_fixed_coherentSpectrum (bins : Finset ℤ) (table : ℤ → ℂ)
    (height duty initial rate : ℝ) (hr : rate ≠ 0)
    (count : ℕ) (hc : 0 < count) (turns bin : ℤ)
    (series : Reconstructs (coefficient (fixedOscillator bins table height duty))
      (fixedOscillator bins table height duty)) :
    (count : ℂ)⁻¹ * windowSpectrum
      (fun j => analogOscillator bins table initial (fun _ => rate * ((turns : ℝ) / count))
        (fun _ => height) (fun _ => duty) (fun _ => 0) ((j + 1 : ℕ) / rate))
      count ((bin : ℝ) / count) =
      ∑' k : ℤ, if (count : ℤ) ∣ (turns * k - bin)
        then coefficient (fixedOscillator bins table height duty) k *
          tone ((k : ℝ) * (initial + (turns : ℝ) / count)) else 0 := by
  rw [← coherentBin_eq_aliases _ _ series count hc turns bin]
  unfold windowSpectrum coherentBin
  congr 1
  apply Finset.sum_congr rfl
  intro j _
  simp only [analogOscillator, analogClock_const, add_zero]
  have phase_eq : initial + (((j + 1 : ℕ) : ℝ) / rate) * (rate * ((turns : ℝ) / count)) =
      initial + (turns : ℝ) / count + (j : ℝ) * ((turns : ℝ) / count) := by
    rw [Nat.cast_succ]
    field_simp
    ring
  rw [phase_eq]
  congr 2
  ring

/-- In a coherent fixed-control block, the exported interpolating reader's
digital coefficients fold the coefficients of its continuous phase profile.
The initial phase is advanced once before the first read. -/
theorem runtime_coherentSpectrum {lanes : Nat} (state : State (Lanes lanes) lanes)
    (input : Input (Lanes lanes)) (h : ControlsAgree state.controls) (lane : Fin lanes)
    (hphase : state.clock.phase lane ∈ Ico (0 : ℝ) 1) (hf : 0 ≤ input.frequency lane)
    (count : ℕ) (hc : 0 < count) (turns bin : ℤ) (hfreq : input.frequency lane = (turns : ℝ) / count)
    (amplitude : ℤ → ℂ) (series : Reconstructs amplitude (fun x => (sampleAtPhase state input lane x : ℂ))) :
    (count : ℂ)⁻¹ *
      windowSpectrum (fun j => ((runtimeProcessor.run (fun _ => input) state j).sample lane : ℂ))
        count ((bin : ℝ) / count) =
      ∑' k : ℤ, if (count : ℤ) ∣ (turns * k - bin)
        then amplitude k * tone ((k : ℝ) * (state.clock.phase lane + input.frequency lane)) else 0 := by
  rw [← coherentBin_eq_aliases _ amplitude series count hc turns bin]
  unfold windowSpectrum coherentBin
  congr 1
  apply Finset.sum_congr rfl
  intro j _
  dsimp only
  rw [runtime_fixedSample state input h lane hphase hf]
  have phase_eq : state.clock.phase lane + ((j + 1 : ℕ) : ℝ) * input.frequency lane =
      state.clock.phase lane + input.frequency lane + (j : ℝ) * ((turns : ℝ) / count) := by
    rw [hfreq, Nat.cast_succ]
    ring
  rw [phase_eq]
  congr 2
  ring

end

end DSP.VectorPhaseShaper
