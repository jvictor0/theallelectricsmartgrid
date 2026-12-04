import DSP.Processor.Simulation
import Mathlib.Algebra.Field.GeomSum
import Mathlib.Analysis.SpecialFunctions.Complex.Circle
import Mathlib.MeasureTheory.Integral.IntervalIntegral.Basic
import Mathlib.Topology.Algebra.InfiniteSum.Ring

/-! Fourier synthesis and observations shared by processor models.
Phase is in turns. Periodic coefficients use one turn, and sampled windows
use a frequency in turns per sample. -/

open scoped BigOperators

namespace DSP.Analysis.Fourier

noncomputable section

/-- One turn in the argument rotates the complex exponential once. -/
def tone (turn : ℝ) : ℂ := Complex.exp ((2 * Real.pi * turn : ℝ) * Complex.I)

theorem tone_add (x y : ℝ) : tone (x + y) = tone x * tone y := by
  unfold tone
  rw [← Complex.exp_add]
  congr 1
  push_cast
  ring

theorem tone_int (n : ℤ) : tone (n : ℝ) = 1 := by
  unfold tone
  convert Complex.exp_int_mul_two_pi_mul_I n using 2
  push_cast
  ring

/-- Synthesize a periodic waveform from a finite complex spectrum. The bins
may include positive and negative harmonics and the DC term. -/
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

/-- A fixed blend of spectra gives the same blend of their waveforms. -/
theorem waveform_morph (bins : Finset ℤ) (left right : ℤ → ℂ) (blend x : ℝ) :
    waveform bins (fun k => (1 - (blend : ℂ)) * left k + (blend : ℂ) * right k) x =
      (1 - (blend : ℂ)) * waveform bins left x + (blend : ℂ) * waveform bins right x := by
  simp only [waveform, add_mul, mul_assoc, Finset.sum_add_distrib, Finset.mul_sum]

/-- The full Fourier series converges to the given profile at every phase. -/
def Reconstructs (amplitude : ℤ → ℂ) (profile : ℝ → ℂ) : Prop :=
  ∀ x, HasSum (fun k : ℤ => amplitude k * tone ((k : ℝ) * x)) (profile x)

/-- The harmonic coefficient of a unit-period profile. -/
def coefficient (f : ℝ → ℂ) (n : ℤ) : ℂ :=
  ∫ x in (0 : ℝ)..1, f x * tone (-(n : ℝ) * x)

/-- Unnormalized finite-window Fourier projection at a frequency in turns
per sample. -/
def windowSpectrum (signal : ℕ → ℂ) (count : ℕ) (frequency : ℝ) : ℂ :=
  ∑ t ∈ Finset.range count, signal t * tone (-frequency * (t : ℝ))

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
    (series : Reconstructs amplitude profile)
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

theorem norm_windowSpectrum_sub_le (a b : ℕ → ℂ) (count : ℕ) (frequency : ℝ) :
    ‖windowSpectrum a count frequency - windowSpectrum b count frequency‖ ≤
      ∑ t ∈ Finset.range count, ‖a t - b t‖ := by
  simp only [windowSpectrum, ← Finset.sum_sub_distrib, ← sub_mul]
  exact (norm_sum_le _ _).trans_eq (Finset.sum_congr rfl fun t _ => by
    rw [norm_mul, tone, Complex.norm_exp_ofReal_mul_I, mul_one])

/-- A samplewise simulation with matching observations also gives matching
finite spectra of the processor runs. -/
theorem windowSpectrum_run_simulationBetween {S T I J O P : Type}
    {p : DSP.Processor S I O} {q : DSP.Processor T J P}
    {states : S → T → Prop} {inputs : I → J → Prop}
    {observeP : O → ℂ} {observeQ : P → ℂ}
    (h : Processor.SimulationBetween p q states inputs (fun a b => observeP a = observeQ b))
    (u : ℕ → I) (v : ℕ → J) (hinput : ∀ n, inputs (u n) (v n))
    (s : S) (t : T) (hinit : states s t) (count : ℕ) (frequency : ℝ) :
    windowSpectrum (fun n => observeP (p.run u s n)) count frequency =
      windowSpectrum (fun n => observeQ (q.run v t n)) count frequency := by
  have agreement : (fun n => observeP (p.run u s n)) = fun n => observeQ (q.run v t n) :=
    funext (Processor.run_simulationBetween h u v hinput s t hinit)
  rw [agreement]

end

end DSP.Analysis.Fourier
