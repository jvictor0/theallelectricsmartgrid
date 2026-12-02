import Mathlib.MeasureTheory.Integral.IntervalIntegral.FundThmCalculus
import Mathlib.Topology.Order.MonotoneContinuity

namespace DSP.AHD.Analog

noncomputable section

/-- An accumulating phase coordinate. Its inverse locates the phase at which
a stage has consumed a specified amount of progress. -/
abbrev Clock := ℝ ≃o ℝ

def primitive (rate : ℝ → ℝ) (q : ℝ) : ℝ :=
  ∫ t in 0..q, rate t

theorem primitive_sub_of_integrable (rate : ℝ → ℝ)
    (integrable : ∀ a b, IntervalIntegrable rate MeasureTheory.volume a b) (p q : ℝ) :
    primitive rate q - primitive rate p = ∫ t in p..q, rate t :=
  intervalIntegral.integral_interval_sub_left (integrable _ _) (integrable _ _)

theorem primitive_sub (rate : ℝ → ℝ) (continuous : Continuous rate) (p q : ℝ) :
    primitive rate q - primitive rate p = ∫ t in p..q, rate t :=
  primitive_sub_of_integrable rate continuous.intervalIntegrable p q

private theorem primitive_lower (rate : ℝ → ℝ)
    (integrable : ∀ a b, IntervalIntegrable rate MeasureTheory.volume a b)
    (lower : ℝ) (bounded : ∀ q, lower ≤ rate q) {p q : ℝ} (ordered : p ≤ q) :
    (q - p) * lower ≤ primitive rate q - primitive rate p := by
  rw [primitive_sub_of_integrable rate integrable]
  simpa only [intervalIntegral.integral_const, smul_eq_mul] using
    (intervalIntegral.integral_mono_on (μ := MeasureTheory.volume) ordered
      (continuous_const.intervalIntegrable p q)
      (integrable p q) (fun x _ => bounded x))

/-- Integrating a locally integrable rate bounded away from zero gives an
invertible progress coordinate, including for piecewise constant sample holds. -/
def clockOfIntegrableRate (rate : ℝ → ℝ)
    (integrable : ∀ a b, IntervalIntegrable rate MeasureTheory.volume a b)
    (lower : ℝ) (positive : 0 < lower) (bounded : ∀ q, lower ≤ rate q) : Clock := by
  apply StrictMono.orderIsoOfSurjective (primitive rate)
  · intro p q ordered
    have h := primitive_lower rate integrable lower bounded ordered.le
    have hpos := mul_pos (sub_pos.mpr ordered) positive
    linarith
  · intro target
    let radius := |target| / lower
    have nonnegative : 0 ≤ radius := div_nonneg (abs_nonneg _) positive.le
    have scaled : radius * lower = |target| := div_mul_cancel₀ _ positive.ne'
    have atZero : primitive rate 0 = 0 := by simp [primitive]
    have left := primitive_lower rate integrable lower bounded (neg_nonpos.mpr nonnegative)
    have right := primitive_lower rate integrable lower bounded nonnegative
    rw [atZero] at left right
    have lo : primitive rate (-radius) ≤ target := by
      nlinarith [neg_abs_le target]
    have hi : target ≤ primitive rate radius := by
      nlinarith [le_abs_self target]
    have cont := intervalIntegral.continuous_primitive integrable 0
    obtain ⟨q, _, eq⟩ := intermediate_value_Icc
      (show -radius ≤ radius by linarith) cont.continuousOn ⟨lo, hi⟩
    exact ⟨q, eq⟩

@[simp] theorem clockOfIntegrableRate_apply (rate : ℝ → ℝ)
    (integrable : ∀ a b, IntervalIntegrable rate MeasureTheory.volume a b)
    (lower : ℝ) (positive : 0 < lower) (bounded : ∀ q, lower ≤ rate q) (q : ℝ) :
    clockOfIntegrableRate rate integrable lower positive bounded q = primitive rate q := rfl

def clockOfRate (rate : ℝ → ℝ) (continuous : Continuous rate)
    (lower : ℝ) (positive : 0 < lower) (bounded : ∀ q, lower ≤ rate q) : Clock :=
  clockOfIntegrableRate rate continuous.intervalIntegrable lower positive bounded

@[simp] theorem clockOfRate_apply (rate : ℝ → ℝ) (continuous : Continuous rate)
    (lower : ℝ) (positive : 0 < lower) (bounded : ∀ q, lower ≤ rate q) (q : ℝ) :
    clockOfRate rate continuous lower positive bounded q = primitive rate q := rfl

theorem clockOfRate_sub (rate : ℝ → ℝ) (continuous : Continuous rate)
    (lower : ℝ) (positive : 0 < lower) (bounded : ∀ q, lower ≤ rate q) (p q : ℝ) :
    clockOfRate rate continuous lower positive bounded q -
      clockOfRate rate continuous lower positive bounded p = ∫ t in p..q, rate t :=
  primitive_sub rate continuous p q

def unit (value : ℝ) : ℝ := max 0 (min 1 value)

theorem unit_mem (value : ℝ) : unit value ∈ Set.Icc 0 1 :=
  ⟨le_max_left _ _, max_le zero_le_one (min_le_left _ _)⟩

theorem unit_eq {value : ℝ} (lo : 0 ≤ value) (hi : value ≤ 1) :
    unit value = value := by
  rw [unit, min_eq_right hi, max_eq_right lo]

structure Controls where
  attack : Clock
  hold : Clock
  decay : Clock

/-- An envelope between retriggers, with the pre-trigger level carried into
attack. The hold clock integrates inverse hold loops. Its target difference is
the cell width captured by this trigger. A zero width skips hold. -/
structure Segment where
  trigger : ℝ
  initial : ℝ
  attackEnd : ℝ
  holdEnd : ℝ

def Controls.segment (c : Controls) (q y width : ℝ) : Segment :=
  let attackEnd := c.attack.symm (c.attack q + (1 - y))
  ⟨q, y, attackEnd, c.hold.symm (c.hold attackEnd + width)⟩

def Segment.decayEnd (s : Segment) (c : Controls) : ℝ :=
  c.decay.symm (c.decay s.holdEnd + 1)

theorem Segment.holdEnd_le_decayEnd (s : Segment) (c : Controls) : s.holdEnd ≤ s.decayEnd c :=
  c.decay.le_symm_apply.mpr (by linarith)

@[simp] theorem Segment.decayEnd_progress (s : Segment) (c : Controls) :
    c.decay (s.decayEnd c) - c.decay s.holdEnd = 1 := by
  simp [Segment.decayEnd]

@[simp] theorem Controls.attackEnd_progress (c : Controls) (q y width : ℝ) :
    c.attack (c.segment q y width).attackEnd - c.attack q = 1 - y := by
  simp [Controls.segment]

@[simp] theorem Controls.holdEnd_progress (c : Controls) (q y width : ℝ) :
    c.hold (c.segment q y width).holdEnd - c.hold (c.segment q y width).attackEnd = width := by
  simp [Controls.segment]

theorem Controls.segment_ordered (c : Controls) (q y width : ℝ)
    (level : y ≤ 1) (widthNonnegative : 0 ≤ width) :
    q ≤ (c.segment q y width).attackEnd ∧
      (c.segment q y width).attackEnd ≤ (c.segment q y width).holdEnd := by
  constructor
  · exact c.attack.le_symm_apply.mpr (by linarith)
  · change _ ≤ c.hold.symm (c.hold (c.segment q y width).attackEnd + width)
    exact c.hold.le_symm_apply.mpr (by linarith)

def Segment.level (s : Segment) (c : Controls) (q : ℝ) : ℝ :=
  if q ≤ s.attackEnd then unit (s.initial + (c.attack q - c.attack s.trigger))
  else if q ≤ s.holdEnd then 1
  else unit (1 - (c.decay q - c.decay s.holdEnd))

theorem Segment.level_mem (s : Segment) (c : Controls) (q : ℝ) :
    s.level c q ∈ Set.Icc 0 1 := by
  unfold Segment.level
  split
  · exact unit_mem _
  · split
    · exact ⟨zero_le_one, le_rfl⟩
    · exact unit_mem _

theorem Controls.level_at_trigger (c : Controls) (q y width : ℝ)
    (level : y ∈ Set.Icc 0 1) :
    (c.segment q y width).level c q = y := by
  have before : q ≤ (c.segment q y width).attackEnd :=
    c.attack.le_symm_apply.mpr (by linarith [level.2])
  rw [Segment.level, if_pos before]
  simpa [Controls.segment] using unit_eq level.1 level.2

theorem Controls.attack_level (c : Controls) (q y width atPhase : ℝ)
    (level : 0 ≤ y) (start : q ≤ atPhase)
    (before : atPhase ≤ (c.segment q y width).attackEnd) :
    (c.segment q y width).level c atPhase = y + (c.attack atPhase - c.attack q) := by
  rw [Segment.level, if_pos before]
  change unit (y + (c.attack atPhase - c.attack q)) = _
  apply unit_eq
  · linarith [c.attack.monotone start]
  · have bound := c.attack.monotone before
    rw [show c.attack (c.segment q y width).attackEnd = c.attack q + (1 - y) by
      simp [Controls.segment]] at bound
    linarith

theorem Segment.hold_level (s : Segment) (c : Controls) (q : ℝ)
    (afterAttack : s.attackEnd < q) (beforeDecay : q ≤ s.holdEnd) :
    s.level c q = 1 := by
  simp [Segment.level, not_le.mpr afterAttack, beforeDecay]

theorem Segment.decay_level (s : Segment) (c : Controls) (q : ℝ)
    (ordered : s.attackEnd ≤ s.holdEnd) (during : s.holdEnd < q)
    (beforeIdle : c.decay q - c.decay s.holdEnd ≤ 1) :
    s.level c q = 1 - (c.decay q - c.decay s.holdEnd) := by
  simp only [Segment.level, not_le.mpr (ordered.trans_lt during), not_le.mpr during, if_false]
  exact unit_eq (by linarith) (by linarith [c.decay.monotone during.le])

end
end DSP.AHD.Analog
