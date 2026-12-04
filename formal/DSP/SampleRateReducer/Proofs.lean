import DSP.SampleRateReducer
import DSP.Filters.DelayKernelsProofs
import DSP.Widening.Real

namespace DSP.SampleRateReducer

theorem process_bypass (input : Input ℝ) (state : State ℝ) (valid : Rate.Valid ⟨input.freq⟩)
    (freq : 1 ≤ input.freq) (phase : state.phase < 1) :
    (process input valid).run state = (input.sample, { state with freq := input.freq }) := by
  change (processConfigured input.sample).run { state with freq := input.freq } = _
  simp [processConfigured, IfLess.ifLess, not_lt.mpr freq, phase]
  rfl

theorem process_hold (input : Input ℝ) (state : State ℝ) (valid : Rate.Valid ⟨input.freq⟩)
    (freq : input.freq < 1) (phase : state.phase + input.freq < 1) :
    (process input valid).run state = (state.output, ⟨state.phase + input.freq, state.output, input.freq⟩) := by
  change (processConfigured input.sample).run { state with freq := input.freq } = _
  simp [processConfigured, IfLess.ifLess, freq, phase]
  rfl

theorem process_capture (input : Input ℝ) (state : State ℝ) (valid : Rate.Valid ⟨input.freq⟩)
    (freq : input.freq < 1) (crossed : 1 ≤ state.phase + input.freq)
    (phase : state.phase + input.freq < 2) :
    (process input valid).run state = (input.sample, ⟨state.phase + input.freq - 1, input.sample, input.freq⟩) := by
  have wrap : ⌊state.phase + input.freq⌋ = (1 : ℤ) := by
    rw [Int.floor_eq_iff]
    simpa [one_add_one_eq_two] using And.intro crossed phase
  change (processConfigured input.sample).run { state with freq := input.freq } = _
  simp [processConfigured, IfLess.ifLess, freq, not_lt.mpr crossed, DelayMath.floor]
  rw [Int.fract, wrap, Int.cast_one]
  rfl

end DSP.SampleRateReducer
