import DSP.VectorPhaseShaper.RuntimeSpectrum
import Mathlib.Algebra.Field.GeomSum
import Mathlib.MeasureTheory.Integral.IntervalIntegral.FundThmCalculus
import Mathlib.Topology.Algebra.InfiniteSum.Ring

/-! The continuous clock, its sampled recurrence, and folding a reconstructed
Fourier spectrum onto coherent DFT bins. The reconstruction hypothesis refers
to the output waveform after phase shaping. -/

open Set MeasureTheory
open scoped BigOperators

namespace DSP.VectorPhaseShaper

open AdaptiveWaveTable.RealPlayback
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

/-- A shift of an integer multiple of the sampling rate preserves every
sample of a complex tone, even outside a coherent DFT block. -/
theorem sampledTone_eq_alias (f rate : ℝ) (hr : rate ≠ 0) (multiple : ℤ) (sample : ℕ) :
    tone ((f + (multiple : ℝ) * rate) * ((sample : ℝ) / rate)) =
      tone (f * ((sample : ℝ) / rate)) := by
  rw [show (f + (multiple : ℝ) * rate) * ((sample : ℝ) / rate) =
    f * ((sample : ℝ) / rate) + ((multiple * (sample : ℤ) : ℤ) : ℝ) by
      push_cast
      field_simp
    , tone_add, tone_int, mul_one]

private theorem tone_nat_mul (n : ℕ) (x : ℝ) : tone ((n : ℝ) * x) = tone x ^ n := by
  induction n with
  | zero => simp [tone]
  | succ n ih => rw [Nat.cast_succ, add_mul, one_mul, tone_add, ih, pow_succ]

private theorem normalizedToneSum (count : ℕ) (hc : 0 < count) (d : ℤ) :
    ((count : ℂ)⁻¹ * ∑ j ∈ Finset.range count, tone ((j : ℝ) * ((d : ℝ) / count))) =
      if (count : ℤ) ∣ d then 1 else 0 := by
  have hn : (count : ℝ) ≠ 0 := by exact_mod_cast hc.ne'
  have hnC : (count : ℂ) ≠ 0 := by exact_mod_cast hc.ne'
  by_cases hd : (count : ℤ) ∣ d
  · obtain ⟨m, hm⟩ := hd
    have ht : (d : ℝ) / count = (m : ℝ) := by
      apply (div_eq_iff hn).mpr
      exact_mod_cast hm.trans (mul_comm _ _)
    rw [if_pos ⟨m, hm⟩, ht]
    simp [tone_nat_mul, tone_int, hnC]
  · have hne : tone ((d : ℝ) / count) ≠ 1 := by
      intro ht
      have he : Circle.exp (2 * Real.pi * ((d : ℝ) / count)) = 1 := Subtype.ext ht
      obtain ⟨m, hm⟩ := Circle.exp_eq_one.mp he
      have hπ : 2 * Real.pi ≠ 0 := by positivity
      have hturn : (d : ℝ) / count = (m : ℝ) := by
        apply mul_left_cancel₀ hπ
        simpa only [mul_comm (m : ℝ)] using hm
      apply hd
      refine ⟨m, ?_⟩
      have hp := (div_eq_iff hn).mp hturn
      exact_mod_cast hp.trans (mul_comm _ _)
    have hp : tone ((d : ℝ) / count) ^ count = 1 := by
      rw [← tone_nat_mul]
      convert tone_int d using 1
      field_simp
    simp only [if_neg hd, tone_nat_mul]
    rw [geom_sum_eq hne, hp, sub_self, zero_div, mul_zero]

/-- A coherent block advances by `turns / count` carrier turns per sample.
`phase` is the carrier position of the first read. The bin is normalized by
the block length. -/
def coherentBin (profile : ℝ → ℂ) (count : ℕ) (turns bin : ℤ) (phase : ℝ) : ℂ :=
  (count : ℂ)⁻¹ * ∑ j ∈ Finset.range count,
    profile (phase + (j : ℝ) * ((turns : ℝ) / count)) * tone (-(bin : ℝ) * (j : ℝ) / count)

private theorem coherentBin_mode (count : ℕ) (hc : 0 < count) (turns bin k : ℤ) (phase : ℝ) (a : ℂ) :
    coherentBin (fun x => a * tone ((k : ℝ) * x)) count turns bin phase =
      if (count : ℤ) ∣ (turns * k - bin) then a * tone ((k : ℝ) * phase) else 0 := by
  have he (j : ℕ) :
      a * tone ((k : ℝ) * (phase + (j : ℝ) * ((turns : ℝ) / count))) *
        tone (-(bin : ℝ) * (j : ℝ) / count) =
        (a * tone ((k : ℝ) * phase)) * tone ((j : ℝ) * (((turns * k - bin : ℤ) : ℝ) / count)) := by
    rw [mul_assoc, ← tone_add, mul_assoc, ← tone_add]
    congr 2
    push_cast
    ring
  unfold coherentBin
  simp_rw [he, ← Finset.mul_sum]
  rw [mul_left_comm, normalizedToneSum count hc]
  split <;> simp_all

/-- Sampling a reconstructed Fourier series folds its complex coefficients
into residue classes. A harmonic `k` contributes to bin `b` when
`turns * k ≡ b` modulo the block length. -/
theorem coherentBin_eq_aliases (profile : ℝ → ℂ) (amplitude : ℤ → ℂ)
    (series : ∀ x, HasSum (fun k : ℤ => amplitude k * tone ((k : ℝ) * x)) (profile x))
    (count : ℕ) (hc : 0 < count) (turns bin : ℤ) (phase : ℝ) :
    coherentBin profile count turns bin phase =
      ∑' k : ℤ, if (count : ℤ) ∣ (turns * k - bin) then amplitude k * tone ((k : ℝ) * phase) else 0 := by
  have term (j : ℕ) :
      HasSum (fun k : ℤ => amplitude k * tone ((k : ℝ) *
        (phase + (j : ℝ) * ((turns : ℝ) / count))) * tone (-(bin : ℝ) * (j : ℝ) / count))
        (profile (phase + (j : ℝ) * ((turns : ℝ) / count)) * tone (-(bin : ℝ) * (j : ℝ) / count)) :=
    (series _).mul_right _
  have total : HasSum (fun k : ℤ => coherentBin (fun x => amplitude k * tone ((k : ℝ) * x))
      count turns bin phase) (coherentBin profile count turns bin phase) :=
    (hasSum_sum (s := Finset.range count) (fun j _ => term j)).mul_left ((count : ℂ)⁻¹)
  simpa only [coherentBin_mode count hc] using total.tsum_eq.symm

/-- The coherent DFT of ideal samples from a frozen exact-Fourier oscillator
is the fold of its analog harmonic coefficients. The reconstruction uses
the shaped output coefficients, which may have infinitely many harmonics. -/
theorem analog_fixed_coherentSpectrum (bins : Finset ℤ) (table : ℤ → ℂ)
    (height duty initial rate : ℝ) (hr : rate ≠ 0)
    (count : ℕ) (hc : 0 < count) (turns bin : ℤ)
    (series : ∀ x,
      HasSum (fun k : ℤ => coefficient (fixedOscillator bins table height duty) k * tone ((k : ℝ) * x))
        (fixedOscillator bins table height duty x)) :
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
    (amplitude : ℤ → ℂ) (series : ∀ x, HasSum (fun k : ℤ => amplitude k * tone ((k : ℝ) * x))
      (sampleAtPhase state input lane x : ℂ)) :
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
