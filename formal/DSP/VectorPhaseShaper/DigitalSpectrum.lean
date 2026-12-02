import DSP.VectorPhaseShaper.AnalogSpectrum

/-! An exact Fourier wavetable evaluated on the discrete engine clock. The
analog sampling identity and the interpolation error use the same phase warp. -/

open Set MeasureTheory
open scoped BigOperators

namespace DSP.VectorPhaseShaper

open AdaptiveWaveTable.RealPlayback
open scoped AdaptiveWaveTable.RealPlayback

noncomputable section

/-- Discrete engine time with an exact Fourier table. The increment is in
turns per engine sample, and the current read includes that increment. -/
def digitalOscillator (bins : Finset ℤ) (amplitude : ℕ → ℤ → ℂ) (initial : ℝ)
    (increment height duty phaseMod : ℕ → ℝ) (n : ℕ) : ℂ :=
  fixedOscillator bins (amplitude n) (height n) (duty n)
    (clockTurns initial increment (n + 1) + phaseMod n)

/-- Integrate the continuous clock over each interval and sample the other
controls at the read time to obtain exactly the same ideal digital samples. -/
theorem digitalOscillator_eq_sampledAnalog (bins : Finset ℤ) (amplitude : ℤ → ℂ)
    (initial : ℝ) (frequency height duty phaseMod : ℝ → ℝ) (hc : Continuous frequency)
    (rate : ℝ) (increment : ℕ → ℝ)
    (hstep : ∀ n, increment n = ∫ t in (n : ℝ) / rate..((n + 1 : ℕ) : ℝ) / rate, frequency t)
    (n : ℕ) :
    digitalOscillator bins (fun _ => amplitude) initial increment
      (fun j => height (((j + 1 : ℕ) : ℝ) / rate))
      (fun j => duty (((j + 1 : ℕ) : ℝ) / rate))
      (fun j => phaseMod (((j + 1 : ℕ) : ℝ) / rate)) n =
        analogOscillator bins amplitude initial frequency height duty phaseMod (((n + 1 : ℕ) : ℝ) / rate) := by
  unfold digitalOscillator analogOscillator
  rw [clockTurns_eq_analogClock initial frequency hc rate increment hstep]

/-- Exact finite-window spectrum with arbitrary samplewise controls. Each
source harmonic is evaluated at the warped phase with the exact exponential. -/
theorem digitalOscillator_windowSpectrum (bins : Finset ℤ) (amplitude : ℕ → ℤ → ℂ) (initial : ℝ)
    (increment height duty phaseMod : ℕ → ℝ) (count : ℕ) (frequency : ℝ) :
    windowSpectrum (digitalOscillator bins amplitude initial increment height duty phaseMod) count frequency =
      -(∑ n ∈ Finset.range count, ∑ k ∈ bins, amplitude n k *
        tone ((k : ℝ) * (warp ⟨Int.fract (clockTurns initial increment (n + 1) + phaseMod n),
          height n, duty n⟩).phase - frequency * (n : ℝ))) := by
  unfold windowSpectrum
  rw [← Finset.sum_neg_distrib]
  apply Finset.sum_congr rfl
  intro n _
  rw [digitalOscillator, fixedOscillator_eq, waveform, neg_mul, Finset.sum_mul]
  congr 1
  apply Finset.sum_congr rfl
  intro k _
  rw [mul_assoc, sub_eq_add_neg, ← tone_add, neg_mul]

/-- In a coherent fixed-control block the ideal digital bins are the aliased
analog coefficients, including the phase advance before the first read. -/
theorem digital_fixed_coherentSpectrum (bins : Finset ℤ) (table : ℤ → ℂ)
    (height duty initial : ℝ) (count : ℕ) (hc : 0 < count) (turns bin : ℤ)
    (series : ∀ x,
      HasSum (fun k : ℤ => coefficient (fixedOscillator bins table height duty) k * tone ((k : ℝ) * x))
        (fixedOscillator bins table height duty x)) :
    (count : ℂ)⁻¹ * windowSpectrum (digitalOscillator bins (fun _ => table) initial
      (fun _ => (turns : ℝ) / count) (fun _ => height) (fun _ => duty) (fun _ => 0))
      count ((bin : ℝ) / count) =
      ∑' k : ℤ, if (count : ℤ) ∣ (turns * k - bin)
        then coefficient (fixedOscillator bins table height duty) k *
          tone ((k : ℝ) * (initial + (turns : ℝ) / count)) else 0 := by
  have step_eq (n : ℕ) : (turns : ℝ) / count =
      ∫ _ in (n : ℝ) / 1..((n + 1 : ℕ) : ℝ) / 1, (turns : ℝ) / count := by
    simp [intervalIntegral.integral_const, Nat.cast_succ, smul_eq_mul]
  have samples : digitalOscillator bins (fun _ => table) initial
      (fun _ => (turns : ℝ) / count) (fun _ => height) (fun _ => duty) (fun _ => 0) =
      fun j => analogOscillator bins table initial (fun _ => 1 * ((turns : ℝ) / count))
        (fun _ => height) (fun _ => duty) (fun _ => 0) (((j + 1 : ℕ) : ℝ) / 1) := by
    funext j
    simpa only [one_mul] using digitalOscillator_eq_sampledAnalog bins table initial
      (fun _ => (turns : ℝ) / count) (fun _ => height) (fun _ => duty) (fun _ => 0)
      continuous_const 1 (fun _ => (turns : ℝ) / count) step_eq j
  rw [samples]
  exact analog_fixed_coherentSpectrum bins table height duty initial 1 one_ne_zero count hc turns bin series

/-- With matching table knots, the exact-real implementation and the ideal
digital oscillator use the same per-sample phase and mapped controls. Their
difference is exactly the linear interpolation error of the source modes. -/
theorem runtime_sub_digitalOscillator {lanes : ℕ} (state : State (Lanes lanes) lanes)
    (input : ℕ → Input (Lanes lanes)) (h : ControlsAgree state.controls) (lane : Fin lanes)
    (hphase : state.clock.phase lane ∈ Ico (0 : ℝ) 1) (hf : ∀ n, 0 ≤ (input n).frequency lane)
    (bins : Finset ℤ) (amplitude : ℕ → ℤ → ℂ)
    (grid : ∀ n i, (playbackKnots state.banks (input n) lane i : ℂ) = waveform bins (amplitude n) (knotPhase i))
    (n : ℕ) :
    let increment := fun j => (input j).frequency lane
    let phase := phaseWarp (input n) lane (clockTurns (state.clock.phase lane) increment (n + 1))
    ((runtimeProcessor.run input state n).sample lane : ℂ) -
      digitalOscillator bins amplitude (state.clock.phase lane) increment
        (fun j => (mappedControls (input j).knobs).v lane)
        (fun j => effectiveDuty (input j) lane) (fun j => (input j).phaseMod lane) n =
      ∑ k ∈ bins, amplitude n k * (tone ((k : ℝ) * phase) - interpolatedTone k phase) := by
  dsimp only
  rw [runtime_sample state input h lane hphase hf, digitalOscillator, fixedOscillator_eq]
  let phase := phaseWarp (input n) lane
    (clockTurns (state.clock.phase lane) (fun j => (input j).frequency lane) (n + 1))
  change ((-interpolate (playbackKnots state.banks (input n) lane) phase : ℝ) : ℂ) -
    -waveform bins (amplitude n) phase =
      ∑ k ∈ bins, amplitude n k * (tone ((k : ℝ) * phase) - interpolatedTone k phase)
  rw [Complex.ofReal_neg, interpolate_eq_modes _ bins (amplitude n) (grid n), waveform,
    sub_neg_eq_add, add_comm, ← sub_eq_add_neg, ← Finset.sum_sub_distrib]
  apply Finset.sum_congr rfl
  intro k _
  rw [mul_sub]

end

end DSP.VectorPhaseShaper
