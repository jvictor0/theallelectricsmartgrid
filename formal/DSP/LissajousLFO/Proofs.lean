import DSP.LissajousLFO
import DSP.Filters.DelayKernelsProofs
import DSP.Transcendental.Real
import Mathlib.Tactic.Linarith

namespace DSP.LissajousLFO

theorem fractionalPart_bounds (phase : ℝ) :
    0 ≤ fractionalPart phase ∧ fractionalPart phase < 1 := by
  change 0 ≤ phase - (⌊phase⌋ : ℤ) ∧ phase - (⌊phase⌋ : ℤ) < 1
  exact ⟨sub_nonneg.mpr (Int.floor_le phase), by linarith [Int.lt_floor_add_one phase]⟩

/-- Positive multipliers give a nonzero divisor in the packed selection and
a valid sine phase in either branch. -/
theorem cycle_bounds (phase multiplier : ℝ) (positive : 0 < multiplier) :
    0 ≤ (cycle phase multiplier).phase ∧ (cycle phase multiplier).phase < 1 ∧
    0 < (cycle phase multiplier).amplitude ∧ (cycle phase multiplier).amplitude ≤ 1 := by
  let scaled := fractionalPart phase * multiplier
  let whole := DelayMath.floor multiplier
  have scaled_lt : scaled < multiplier := by
    simpa [scaled] using mul_lt_mul_of_pos_right (fractionalPart_bounds phase).2 positive
  have eval : cycle phase multiplier =
      if whole < scaled then ⟨(scaled - whole) / (multiplier - whole), multiplier - whole⟩
      else ⟨fractionalPart scaled, 1⟩ := by
    let amplitude := if whole < scaled then multiplier - whole else 1
    change (⟨if whole < scaled then (scaled - whole) / amplitude else fractionalPart scaled,
      amplitude⟩ : Cycle ℝ) = _
    by_cases h : whole < scaled <;> simp [amplitude, h]
  rw [eval]
  by_cases h : whole < scaled
  · simp only [if_pos h]
    have amplitude_pos : 0 < multiplier - whole := by linarith
    exact ⟨div_nonneg (sub_nonneg.mpr h.le) amplitude_pos.le,
      (div_lt_one amplitude_pos).mpr (by linarith), amplitude_pos,
      (fractionalPart_bounds multiplier).2.le⟩
  · simp only [if_neg h]
    exact ⟨(fractionalPart_bounds scaled).1, (fractionalPart_bounds scaled).2, zero_lt_one, le_rfl⟩

theorem evaluate_bounds (controls : Controls ℝ) (phase : ℝ) :
    |(evaluate controls phase).x| < 1 ∧ |(evaluate controls phase).y| < 1 := by
  simp only [evaluate, axis, tanh_real]
  exact ⟨Real.abs_tanh_lt_one _, Real.abs_tanh_lt_one _⟩

theorem advance_phase_bounds (clock : Clock ℝ) (increment : ℝ)
    (phase_mem : 0 ≤ clock.phase ∧ clock.phase < 1)
    (increment_mem : 0 ≤ increment ∧ increment < 1) :
    let next := ((advance increment).run clock).2.phase
    0 ≤ next ∧ next < 1 := by
  obtain ⟨phase_nonneg, phase_lt⟩ := phase_mem
  obtain ⟨increment_nonneg, increment_lt⟩ := increment_mem
  let sum := clock.phase + increment
  change 0 ≤ (if 1 ≤ sum then sum - 1 else sum) ∧ (if 1 ≤ sum then sum - 1 else sum) < 1
  have sum_nonneg : 0 ≤ sum := by dsimp [sum]; linarith
  have sum_lt : sum < 2 := by dsimp [sum]; linarith
  by_cases wraps : 1 ≤ sum
  · simp only [if_pos wraps]
    constructor <;> linarith
  · simp only [if_neg wraps]
    exact ⟨sum_nonneg, lt_of_not_ge wraps⟩

end DSP.LissajousLFO
