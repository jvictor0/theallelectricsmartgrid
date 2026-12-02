import DSP.DualWaveShapingVCO
import DSP.Filters.DelayKernelsProofs
import DSP.IfLess.Real
import DSP.Widening.Real

namespace DSP

noncomputable section

theorem BitRateReducer.stepExponent_bounds (amount : ℝ) (lo : 0 ≤ amount) (hi : amount ≤ 1) :
    -16 ≤ BitRateReducer.stepExponent amount ∧ BitRateReducer.stepExponent amount ≤ 1 := by
  let remaining := 1 - amount
  have hr : 0 ≤ remaining := sub_nonneg.mpr hi
  have hr' : remaining ≤ 1 := sub_le_self _ lo
  have hs := Real.sqrt_nonneg remaining
  have hs' : Real.sqrt remaining ≤ 1 := by simpa using Real.sqrt_le_sqrt hr'
  have lower : 0 ≤ remaining * remaining * remaining * Real.sqrt remaining := by positivity
  have upper : remaining * remaining * remaining * Real.sqrt remaining ≤ 1 := by
    calc
      remaining * remaining * remaining * Real.sqrt remaining ≤ (1 : ℝ) * 1 * 1 * 1 := by gcongr
      _ = 1 := by norm_num
  change -16 ≤ -(remaining * remaining * remaining * Real.sqrt remaining * 17 - 1) ∧
    -(remaining * remaining * remaining * Real.sqrt remaining * 17 - 1) ≤ 1
  exact ⟨by linarith, by linarith⟩

theorem BitRateReducer.process_bypass (state : BitRateReducer.State ℝ) (sample : ℝ)
    (inactive : state.amount ≤ 0) :
    (BitRateReducer.process sample).run state = (sample, state) := by
  simp [BitRateReducer.process, IfLess.ifLess, not_lt.mpr inactive]
  rfl

namespace DualWaveShapingVCO

theorem harmonicRatio_positive (frequency maxFreq : ℝ) (maximum : 0 < maxFreq) :
    0 < harmonicRatio frequency maxFreq := by
  change 0 < maxFreq / (if 0 < frequency then frequency else maxFreq)
  split <;> positivity

/-- Bounding the positive pitch ratio this way leaves headroom on both sides
of the native packed exp2 exponent range for every position of the knob. -/
theorem harmonicExponent_bounds (frequency maxFreq harmonics : ℝ) (maximum : 0 < maxFreq)
    (ratioLo : ((2 : ℝ) ^ 120)⁻¹ ≤ harmonicRatio frequency maxFreq)
    (ratioHi : harmonicRatio frequency maxFreq ≤ (2 : ℝ) ^ 120)
    (knobLo : 0 ≤ harmonics) (knobHi : harmonics ≤ 1) :
    |harmonicExponent frequency maxFreq harmonics| ≤ 120 := by
  have logTwo : 0 < Real.log 2 := Real.log_pos (by norm_num)
  have lo := Real.log_le_log (by positivity : 0 < ((2 : ℝ) ^ 120)⁻¹) ratioLo
  have hi := Real.log_le_log (harmonicRatio_positive frequency maxFreq maximum) ratioHi
  rw [Real.log_inv, Real.log_pow] at lo
  rw [Real.log_pow] at hi
  have logBound : |BinaryLog.log2 (harmonicRatio frequency maxFreq)| ≤ 120 := by
    rw [abs_le]
    change -120 ≤ Real.log (harmonicRatio frequency maxFreq) / Real.log 2 ∧
      Real.log (harmonicRatio frequency maxFreq) / Real.log 2 ≤ 120
    exact ⟨(le_div_iff₀ logTwo).mpr (by simpa [neg_mul] using lo),
      (div_le_iff₀ logTwo).mpr (by exact_mod_cast hi)⟩
  rw [harmonicExponent, abs_mul, abs_of_nonneg knobLo]
  calc
    _ ≤ 1 * |BinaryLog.log2 (harmonicRatio frequency maxFreq)| := by gcongr
    _ ≤ 120 := by simpa using logBound

/-- Per-lane contract at `DualWaveShapingVCOGeneric::Process`. The track pitch
slew supplies `baseFreq` (zero is also the startup value), the encoder mappings
supply offset, detune and harmonic controls, and the phase shaper supplies the
fixed normalized read ceiling. These conservative bounds are checked at the
native handoff in debug builds. Positive frequencies and the divided ratio
have headroom inside the normal binary32 range. -/
structure HarmonicInputBounds (input : Input ℝ) : Prop where
  baseFreq : input.baseFreq = 0 ∨ input.baseFreq ∈ Set.Icc ((2 : ℝ) ^ 96)⁻¹ (2 ^ 96)
  offsetFreqFactor : input.offsetFreqFactor ∈ Set.Icc (1 / 2) 8
  detune : input.detune ∈ Set.Icc (1 / 2) 2
  maxFreq : input.maxFreq ∈ Set.Icc (1 / 32) 1
  firstHarmonics : input.first.harmonics ∈ Set.Icc 0 1
  secondHarmonics : input.second.harmonics ∈ Set.Icc 0 1

private def OscillatorFrequencyInRange (frequency : ℝ) : Prop :=
  frequency = 0 ∨ frequency ∈ Set.Icc ((2 : ℝ) ^ 100)⁻¹ (2 ^ 100)

private theorem oscillatorFrequencies_inRange (input : Input ℝ) (bounds : HarmonicInputBounds input) :
    OscillatorFrequencyInRange input.firstFrequency ∧ OscillatorFrequencyInRange input.secondFrequency := by
  rcases bounds.baseFreq with stopped | ⟨baseLo, baseHi⟩
  · exact ⟨Or.inl (by simp [Input.firstFrequency, stopped]),
      Or.inl (by simp [Input.secondFrequency, stopped])⟩
  have basePositive : 0 ≤ input.baseFreq := le_trans (by positivity) baseLo
  have detunePositive : 0 < input.detune := lt_of_lt_of_le (by norm_num) bounds.detune.1
  refine ⟨Or.inr ⟨?_, ?_⟩, Or.inr ⟨?_, ?_⟩⟩
  · change ((2 : ℝ) ^ 100)⁻¹ ≤ input.baseFreq * input.detune
    calc
      _ ≤ ((2 : ℝ) ^ 96)⁻¹ * (1 / 2) := by norm_num
      _ ≤ _ := mul_le_mul baseLo bounds.detune.1 (by norm_num) basePositive
  · change input.baseFreq * input.detune ≤ (2 : ℝ) ^ 100
    calc
      _ ≤ (2 : ℝ) ^ 96 * 2 := mul_le_mul baseHi bounds.detune.2 detunePositive.le (by positivity)
      _ ≤ _ := by norm_num
  · change ((2 : ℝ) ^ 100)⁻¹ ≤ input.baseFreq * input.offsetFreqFactor / input.detune
    apply (le_div_iff₀ detunePositive).2
    calc
      _ ≤ ((2 : ℝ) ^ 100)⁻¹ * 2 := mul_le_mul_of_nonneg_left bounds.detune.2 (by positivity)
      _ ≤ ((2 : ℝ) ^ 96)⁻¹ * (1 / 2) := by norm_num
      _ ≤ _ := mul_le_mul baseLo bounds.offsetFreqFactor.1 (by norm_num) basePositive
  · change input.baseFreq * input.offsetFreqFactor / input.detune ≤ (2 : ℝ) ^ 100
    apply (div_le_iff₀ detunePositive).2
    have offsetNonnegative : 0 ≤ input.offsetFreqFactor := le_trans (by norm_num) bounds.offsetFreqFactor.1
    calc
      _ ≤ (2 : ℝ) ^ 96 * 8 := mul_le_mul baseHi bounds.offsetFreqFactor.2 offsetNonnegative (by positivity)
      _ ≤ (2 : ℝ) ^ 100 * (1 / 2) := by norm_num
      _ ≤ _ := mul_le_mul_of_nonneg_left bounds.detune.1 (by positivity)

private theorem harmonicRatio_inRange (frequency maxFreq : ℝ)
    (frequencyBounds : OscillatorFrequencyInRange frequency) (maxBounds : maxFreq ∈ Set.Icc (1 / 32) 1) :
    harmonicRatio frequency maxFreq ∈ Set.Icc ((2 : ℝ) ^ 120)⁻¹ (2 ^ 120) := by
  have maxPositive : 0 < maxFreq := lt_of_lt_of_le (by norm_num) maxBounds.1
  rcases frequencyBounds with stopped | ⟨freqLo, freqHi⟩
  · rw [stopped]
    change maxFreq / (if (0 : ℝ) < 0 then 0 else maxFreq) ∈ Set.Icc ((2 : ℝ) ^ 120)⁻¹ (2 ^ 120)
    simp only [lt_self_iff_false, if_false, div_self maxPositive.ne', Set.mem_Icc]
    norm_num
  · have freqPositive : 0 < frequency := lt_of_lt_of_le (by positivity) freqLo
    change maxFreq / (if 0 < frequency then frequency else maxFreq) ∈ Set.Icc ((2 : ℝ) ^ 120)⁻¹ (2 ^ 120)
    rw [if_pos freqPositive]
    refine ⟨(le_div_iff₀ freqPositive).2 ?_, (div_le_iff₀ freqPositive).2 ?_⟩
    · calc
        _ ≤ ((2 : ℝ) ^ 120)⁻¹ * (2 ^ 100) := mul_le_mul_of_nonneg_left freqHi (by positivity)
        _ ≤ 1 / 32 := by norm_num
        _ ≤ _ := maxBounds.1
    · calc
        _ ≤ 1 := maxBounds.2
        _ ≤ (2 : ℝ) ^ 120 * ((2 : ℝ) ^ 100)⁻¹ := by norm_num
        _ ≤ _ := mul_le_mul_of_nonneg_left freqLo (by positivity)

/-- Both harmonic budgets sent by `step` use exp2 arguments with headroom
under the per-lane export input contract. -/
theorem step_harmonicExponents_bounds (input : Input ℝ) (bounds : HarmonicInputBounds input) :
    |harmonicExponent input.firstFrequency input.maxFreq input.first.harmonics| ≤ 120 ∧
      |harmonicExponent input.secondFrequency input.maxFreq input.second.harmonics| ≤ 120 := by
  have maximum : 0 < input.maxFreq := lt_of_lt_of_le (by norm_num) bounds.maxFreq.1
  obtain ⟨firstFreq, secondFreq⟩ := oscillatorFrequencies_inRange input bounds
  have first := harmonicRatio_inRange input.firstFrequency input.maxFreq firstFreq bounds.maxFreq
  have second := harmonicRatio_inRange input.secondFrequency input.maxFreq secondFreq bounds.maxFreq
  exact ⟨harmonicExponent_bounds _ _ _ maximum first.1 first.2 bounds.firstHarmonics.1 bounds.firstHarmonics.2,
    harmonicExponent_bounds _ _ _ maximum second.1 second.2 bounds.secondHarmonics.1 bounds.secondHarmonics.2⟩

theorem harmonicLimit_stopped (maxFreq harmonics : ℝ) : harmonicLimit 0 maxFreq harmonics = 0 := by
  simp [harmonicLimit]

/-- The positive-frequency case is the geometric interpolation used at the
wavetable read. This identifies the exact interpretation of the exported math. -/
theorem harmonicLimit_geometric (frequency maxFreq harmonics : ℝ) (playing : 0 < frequency) :
    harmonicLimit frequency maxFreq harmonics =
      Real.exp (harmonics * Real.log (maxFreq / frequency)) * frequency := by
  have logTwo : Real.log 2 ≠ 0 := ne_of_gt (Real.log_pos (by norm_num))
  change Real.exp (Real.log 2 * (harmonics *
    (Real.log (maxFreq / (if 0 < frequency then frequency else maxFreq)) / Real.log 2))) * frequency = _
  rw [if_pos playing]
  congr 2
  field_simp

end DualWaveShapingVCO
end
end DSP
