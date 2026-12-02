import DSP.AHD.PhaseModel

namespace DSP.AHD.CrossingError

open Analog MeasureTheory

noncomputable section

/-- Cumulative progress can differ by this much on any subinterval of the
comparison window, including intervals ending between sample phases. -/
def ProgressErrorOn (first second : Clock) (window : Set ℝ) (error : ℝ) : Prop :=
  ∀ p ∈ window, ∀ q ∈ window, |(first q - first p) - (second q - second p)| ≤ error

structure SpeedBounds (clock : Clock) (minimum maximum : ℝ) : Prop where
  lower : ∀ p q, minimum * |q - p| ≤ |clock q - clock p|
  upper : ∀ p q, |clock q - clock p| ≤ maximum * |q - p|

/-- A stage clock constructed from a continuous or sample-held rate has the
pointwise slope bounds of that rate in integrated form. -/
theorem speed_bounds_of_rate (rate : ℝ → ℝ)
    (integrable : ∀ p q, IntervalIntegrable rate volume p q)
    {minimum maximum : ℝ} (positive : 0 < minimum)
    (lower : ∀ q, minimum ≤ rate q) (upper : ∀ q, rate q ≤ maximum) :
    SpeedBounds (clockOfIntegrableRate rate integrable minimum positive lower) minimum maximum := by
  let clock := clockOfIntegrableRate rate integrable minimum positive lower
  have ordered (p q : ℝ) (pq : p ≤ q) :
      minimum * (q - p) ≤ clock q - clock p ∧ clock q - clock p ≤ maximum * (q - p) := by
    change minimum * (q - p) ≤ primitive rate q - primitive rate p ∧
      primitive rate q - primitive rate p ≤ maximum * (q - p)
    rw [primitive_sub_of_integrable rate integrable]
    constructor
    · simpa only [intervalIntegral.integral_const, smul_eq_mul, mul_comm] using
        intervalIntegral.integral_mono_on pq intervalIntegrable_const (integrable p q)
          (fun t _ => lower t)
    · simpa only [intervalIntegral.integral_const, smul_eq_mul, mul_comm] using
        intervalIntegral.integral_mono_on pq (integrable p q) intervalIntegrable_const
          (fun t _ => upper t)
  have absolute (p q : ℝ) : minimum * |q - p| ≤ |clock q - clock p| ∧
      |clock q - clock p| ≤ maximum * |q - p| := by
    rcases le_total p q with pq | qp
    · simpa only [abs_of_nonneg (sub_nonneg.mpr pq),
        abs_of_nonneg (sub_nonneg.mpr (clock.monotone pq))] using ordered p q pq
    · rw [abs_sub_comm q p, abs_sub_comm (clock q) (clock p)]
      simpa only [abs_of_nonneg (sub_nonneg.mpr qp),
        abs_of_nonneg (sub_nonneg.mpr (clock.monotone qp))] using ordered q p qp
  exact ⟨fun p q => (absolute p q).1, fun p q => (absolute p q).2⟩

theorem progress_error_of_rate_error {first second : ℝ → ℝ}
    (fi : ∀ p q, IntervalIntegrable first volume p q)
    (si : ∀ p q, IntervalIntegrable second volume p q)
    {fm sm lower upper error : ℝ} (fpos : 0 < fm) (spos : 0 < sm)
    (fl : ∀ q, fm ≤ first q) (sl : ∀ q, sm ≤ second q)
    (nonnegative : 0 ≤ error)
    (close : ∀ q ∈ Set.Icc lower upper, |first q - second q| ≤ error) :
    ProgressErrorOn (clockOfIntegrableRate first fi fm fpos fl)
      (clockOfIntegrableRate second si sm spos sl) (Set.Icc lower upper)
      (error * (upper - lower)) := by
  intro p hp q hq
  simp only [clockOfIntegrableRate_apply, primitive_sub_of_integrable _ fi,
    primitive_sub_of_integrable _ si, ← intervalIntegral.integral_sub (fi p q) (si p q)]
  have bound := intervalIntegral.norm_integral_le_of_norm_le_const
    (a := p) (b := q) (C := error) (f := fun t => first t - second t) (by
      intro t ht
      have lo : lower ≤ min p q := le_min hp.1 hq.1
      have hi : max p q ≤ upper := max_le hp.2 hq.2
      simpa only [Real.norm_eq_abs] using close t ⟨lo.trans ht.1.le, ht.2.trans hi⟩)
  have length : |q - p| ≤ upper - lower := abs_le.mpr
    ⟨by linarith [hp.2, hq.1], by linarith [hp.1, hq.2]⟩
  exact (by simpa only [Real.norm_eq_abs] using bound :
    |∫ t in p..q, first t - second t| ≤ error * |q - p|).trans
    (mul_le_mul_of_nonneg_left length nonnegative)

/-- Two endpoint-held approximations of a phase function can be used in the
crossing estimate. The tags can come from different sample grids. -/
theorem sampled_rate_error {rate first second : ℝ → ℝ} {lo hi h₁ h₂ : ℝ} {L : NNReal}
    (lip : LipschitzOnWith L rate (Set.Icc lo hi))
    (sample₁ : ∀ q ∈ Set.Icc lo hi, ∃ tag ∈ Set.Icc lo hi, |tag - q| ≤ h₁ ∧ first q = rate tag)
    (sample₂ : ∀ q ∈ Set.Icc lo hi, ∃ tag ∈ Set.Icc lo hi, |tag - q| ≤ h₂ ∧ second q = rate tag) :
    ∀ q ∈ Set.Icc lo hi, |first q - second q| ≤ (L : ℝ) * (h₁ + h₂) := by
  intro q inWindow
  obtain ⟨p₁, mem₁, close₁, value₁⟩ := sample₁ q inWindow
  obtain ⟨p₂, mem₂, close₂, value₂⟩ := sample₂ q inWindow
  have distance : |p₁ - p₂| ≤ h₁ + h₂ := by
    calc
      |p₁ - p₂| = |(p₁ - q) + -(p₂ - q)| := by congr 1; ring
      _ ≤ _ := (abs_add_le _ _).trans (by rw [abs_neg]; exact add_le_add close₁ close₂)
  rw [value₁, value₂]
  exact (by simpa only [Real.dist_eq] using lip.dist_le_mul p₁ mem₁ p₂ mem₂ :
    |rate p₁ - rate p₂| ≤ (L : ℝ) * |p₁ - p₂|).trans
    (mul_le_mul_of_nonneg_left distance L.coe_nonneg)

/-- An endpoint-held rate contributes exactly the rectangle update on any
subinterval of its sample, including the fraction left after a stage crossing.
The value at either endpoint has zero weight in the integral. -/
theorem sample_cell_progress {rate : ℝ → ℝ}
    (integrable : ∀ p q, IntervalIntegrable rate volume p q)
    {minimum p q sampled : ℝ} (positive : 0 < minimum) (lower : ∀ t, minimum ≤ rate t)
    (held : Set.EqOn rate (fun _ => sampled) (Set.uIoo p q)) :
    clockOfIntegrableRate rate integrable minimum positive lower q -
      clockOfIntegrableRate rate integrable minimum positive lower p = (q - p) * sampled := by
  rw [clockOfIntegrableRate_apply, clockOfIntegrableRate_apply,
    primitive_sub_of_integrable rate integrable, intervalIntegral.integral_congr_uIoo held,
    intervalIntegral.integral_const, smul_eq_mul]

theorem sampled_clock_error {rate first second : ℝ → ℝ}
    (fi : ∀ p q, IntervalIntegrable first volume p q)
    (si : ∀ p q, IntervalIntegrable second volume p q)
    {fm sm lo hi h₁ h₂ : ℝ} {L : NNReal} (fpos : 0 < fm) (spos : 0 < sm)
    (fl : ∀ q, fm ≤ first q) (sl : ∀ q, sm ≤ second q) (meshes : 0 ≤ h₁ + h₂)
    (lip : LipschitzOnWith L rate (Set.Icc lo hi))
    (sample₁ : ∀ q ∈ Set.Icc lo hi, ∃ tag ∈ Set.Icc lo hi, |tag - q| ≤ h₁ ∧ first q = rate tag)
    (sample₂ : ∀ q ∈ Set.Icc lo hi, ∃ tag ∈ Set.Icc lo hi, |tag - q| ≤ h₂ ∧ second q = rate tag) :
    ProgressErrorOn (clockOfIntegrableRate first fi fm fpos fl)
      (clockOfIntegrableRate second si sm spos sl) (Set.Icc lo hi)
      ((L : ℝ) * (h₁ + h₂) * (hi - lo)) :=
  progress_error_of_rate_error fi si fpos spos fl sl (mul_nonneg L.coe_nonneg meshes)
    (sampled_rate_error lip sample₁ sample₂)

private theorem crossing_error {first second : Clock} {window : Set ℝ}
    {p₁ p₂ q₁ q₂ target₁ target₂ error anchorError minimum : ℝ}
    (progress : ProgressErrorOn first second window error)
    (pIn : p₁ ∈ window) (qIn : q₁ ∈ window)
    (anchor : |second p₁ - second p₂| ≤ anchorError)
    (end₁ : first q₁ - first p₁ = target₁) (end₂ : second q₂ - second p₂ = target₂)
    (lower : minimum * |q₁ - q₂| ≤ |second q₁ - second q₂|) (positive : 0 < minimum) :
    |q₁ - q₂| ≤ (error + anchorError + |target₁ - target₂|) / minimum := by
  apply (le_div_iff₀ positive).mpr
  rw [mul_comm]
  refine lower.trans ?_
  have atEnd := progress p₁ pIn q₁ qIn
  rw [end₁, abs_sub_comm] at atEnd
  rw [show second q₁ - second q₂ =
    ((second q₁ - second p₁) - target₁) + (second p₁ - second p₂) + (target₁ - target₂) by
    linarith]
  exact (abs_add_le _ _).trans (add_le_add ((abs_add_le _ _).trans (add_le_add atEnd anchor)) le_rfl)

structure EnvelopeError (first second : Controls) (window : Set ℝ) where
  attackProgress : ℝ
  holdProgress : ℝ
  decayProgress : ℝ
  attackMin : ℝ
  attackMax : ℝ
  holdMin : ℝ
  holdMax : ℝ
  decayMin : ℝ
  decayMax : ℝ
  attack : ProgressErrorOn first.attack second.attack window attackProgress
  hold : ProgressErrorOn first.hold second.hold window holdProgress
  decay : ProgressErrorOn first.decay second.decay window decayProgress
  attackSpeed : SpeedBounds second.attack attackMin attackMax
  holdSpeed : SpeedBounds second.hold holdMin holdMax
  decaySpeed : SpeedBounds second.decay decayMin decayMax
  attackPositive : 0 < attackMin
  holdPositive : 0 < holdMin
  decayPositive : 0 < decayMin

private theorem SpeedBounds.upper_nonnegative {clock : Clock} {lo hi : ℝ}
    (speed : SpeedBounds clock lo hi) : 0 ≤ hi := by
  have bound := speed.upper 0 1
  simp only [sub_zero, abs_one, mul_one] at bound
  exact (abs_nonneg _).trans bound

def EnvelopeError.attackPhase {first second : Controls} {window : Set ℝ}
    (error : EnvelopeError first second window) (initialError : ℝ) : ℝ :=
  (error.attackProgress + initialError) / error.attackMin

def EnvelopeError.holdPhase {first second : Controls} {window : Set ℝ}
    (error : EnvelopeError first second window) (initialError : ℝ) : ℝ :=
  (error.holdProgress + error.holdMax * error.attackPhase initialError) / error.holdMin

def EnvelopeError.decayPhase {first second : Controls} {window : Set ℝ}
    (error : EnvelopeError first second window) (initialError : ℝ) : ℝ :=
  (error.decayProgress + error.decayMax * error.holdPhase initialError) / error.decayMin

theorem attack_end_error {first second : Controls} {window : Set ℝ}
    (error : EnvelopeError first second window) (q x y width : ℝ)
    (start : q ∈ window) (ends : (first.segment q x width).attackEnd ∈ window) :
    |(first.segment q x width).attackEnd - (second.segment q y width).attackEnd| ≤
      error.attackPhase |x - y| := by
  have bound := crossing_error error.attack start ends (show |second.attack q - second.attack q| ≤ 0 by simp)
    (first.attackEnd_progress q x width) (second.attackEnd_progress q y width)
    (error.attackSpeed.lower _ _) error.attackPositive
  rw [show 1 - x - (1 - y) = -(x - y) by ring, abs_neg, add_zero] at bound
  exact bound

theorem hold_end_error {first second : Controls} {window : Set ℝ}
    (error : EnvelopeError first second window) (q x y width : ℝ)
    (start : q ∈ window) (attackIn : (first.segment q x width).attackEnd ∈ window)
    (holdIn : (first.segment q x width).holdEnd ∈ window) :
    |(first.segment q x width).holdEnd - (second.segment q y width).holdEnd| ≤
      error.holdPhase |x - y| := by
  have shift := attack_end_error error q x y width start attackIn
  have anchor := (error.holdSpeed.upper _ _).trans
    (mul_le_mul_of_nonneg_left shift error.holdSpeed.upper_nonnegative)
  have bound := crossing_error error.hold attackIn holdIn anchor
    (first.holdEnd_progress q x width) (second.holdEnd_progress q y width)
    (error.holdSpeed.lower _ _) error.holdPositive
  simpa only [EnvelopeError.holdPhase, sub_self, abs_zero, add_zero] using bound

theorem decay_end_error {first second : Controls} {window : Set ℝ}
    (error : EnvelopeError first second window) (q x y width : ℝ)
    (start : q ∈ window) (attackIn : (first.segment q x width).attackEnd ∈ window)
    (holdIn : (first.segment q x width).holdEnd ∈ window)
    (decayIn : Segment.decayEnd (first.segment q x width) first ∈ window) :
    |Segment.decayEnd (first.segment q x width) first -
      Segment.decayEnd (second.segment q y width) second| ≤ error.decayPhase |x - y| := by
  have shift := hold_end_error error q x y width start attackIn holdIn
  have anchor := (error.decaySpeed.upper _ _).trans
    (mul_le_mul_of_nonneg_left shift error.decaySpeed.upper_nonnegative)
  have bound := crossing_error error.decay holdIn decayIn anchor
    (Segment.decayEnd_progress _ first) (Segment.decayEnd_progress _ second) (error.decaySpeed.lower _ _) error.decayPositive
  simpa only [EnvelopeError.decayPhase, sub_self, abs_zero, add_zero] using bound

private theorem level_as_min (c : Controls) (q x width atPhase : ℝ) (xUnit : x ≤ 1) (widthOK : 0 ≤ width) :
    (c.segment q x width).level c atPhase =
      unit (min (x + (c.attack atPhase - c.attack q))
        (1 - (c.decay atPhase - c.decay (c.segment q x width).holdEnd))) := by
  let s := c.segment q x width
  change s.level c atPhase =
    unit (min (x + (c.attack atPhase - c.attack q)) (1 - (c.decay atPhase - c.decay s.holdEnd)))
  have ordered : s.attackEnd ≤ s.holdEnd := (c.segment_ordered q x width xUnit widthOK).2
  have peak : c.attack s.attackEnd - c.attack q = 1 - x := c.attackEnd_progress q x width
  unfold Segment.level
  change (if atPhase ≤ s.attackEnd then unit (x + (c.attack atPhase - c.attack q))
    else if atPhase ≤ s.holdEnd then 1 else unit (1 - (c.decay atPhase - c.decay s.holdEnd))) = _
  split
  · rename_i before
    have rising : x + (c.attack atPhase - c.attack q) ≤ 1 := by
      linarith [c.attack.monotone before]
    have decay : 1 ≤ 1 - (c.decay atPhase - c.decay s.holdEnd) := by
      linarith [c.decay.monotone (before.trans ordered)]
    rw [min_eq_left (rising.trans decay)]
  · rename_i after
    have rising : 1 ≤ x + (c.attack atPhase - c.attack q) := by
      linarith [c.attack.monotone (le_of_not_ge after)]
    split
    · rename_i before
      have decay : 1 ≤ 1 - (c.decay atPhase - c.decay s.holdEnd) := by
        linarith [c.decay.monotone before]
      simp [unit, min_eq_left (le_min rising decay)]
    · rename_i afterHold
      have decay : 1 - (c.decay atPhase - c.decay s.holdEnd) ≤ 1 := by
        linarith [c.decay.monotone (le_of_not_ge afterHold)]
      rw [min_eq_right (decay.trans rising)]

private theorem min_error {x₁ x₂ y₁ y₂ bound : ℝ} (x : |x₁ - x₂| ≤ bound)
    (y : |y₁ - y₂| ≤ bound) : |min x₁ y₁ - min x₂ y₂| ≤ bound := by
  obtain ⟨xlo, xhi⟩ := abs_le.mp x
  obtain ⟨ylo, yhi⟩ := abs_le.mp y
  have left := min_le_min (show x₂ - bound ≤ x₁ by linarith) (show y₂ - bound ≤ y₁ by linarith)
  have right := min_le_min (show x₁ ≤ x₂ + bound by linarith) (show y₁ ≤ y₂ + bound by linarith)
  rw [min_sub_sub_right] at left
  rw [min_add_add_right] at right
  exact abs_le.mpr ⟨by linarith, by linarith⟩

/-- The trajectories may occupy different stages at the query. The estimate
compares their raw levels, including during a shifted hold or decay onset. -/
theorem stage_crossing_level_error {first second : Controls} {window : Set ℝ}
    (error : EnvelopeError first second window) (q x y width atPhase : ℝ)
    (xUnit : x ≤ 1) (yUnit : y ≤ 1) (widthOK : 0 ≤ width)
    (start : q ∈ window) (attackIn : (first.segment q x width).attackEnd ∈ window)
    (holdIn : (first.segment q x width).holdEnd ∈ window) (query : atPhase ∈ window) :
    |(first.segment q x width).level first atPhase -
      (second.segment q y width).level second atPhase| ≤
      max (|x - y| + error.attackProgress)
        (error.decayProgress + error.decayMax * error.holdPhase |x - y|) := by
  rw [level_as_min first q x width atPhase xUnit widthOK,
    level_as_min second q y width atPhase yUnit widthOK]
  have rise := error.attack q start atPhase query
  have shift := hold_end_error error q x y width start attackIn holdIn
  have decay := error.decay (first.segment q x width).holdEnd holdIn atPhase query
  have anchor := (error.decaySpeed.upper (second.segment q y width).holdEnd
    (first.segment q x width).holdEnd).trans
    (mul_le_mul_of_nonneg_left shift error.decaySpeed.upper_nonnegative)
  have riseBound :
      |(x + (first.attack atPhase - first.attack q)) -
        (y + (second.attack atPhase - second.attack q))| ≤ |x - y| + error.attackProgress := by
    rw [show x + (first.attack atPhase - first.attack q) -
      (y + (second.attack atPhase - second.attack q)) =
      (x - y) + ((first.attack atPhase - first.attack q) -
        (second.attack atPhase - second.attack q)) by ring]
    exact (abs_add_le _ _).trans (add_le_add le_rfl rise)
  have decayBound :
      |(1 - (first.decay atPhase - first.decay (first.segment q x width).holdEnd)) -
        (1 - (second.decay atPhase - second.decay (second.segment q y width).holdEnd))| ≤
      error.decayProgress + error.decayMax * error.holdPhase |x - y| := by
    rw [abs_sub_comm]
    rw [show 1 - (second.decay atPhase - second.decay (second.segment q y width).holdEnd) -
      (1 - (first.decay atPhase - first.decay (first.segment q x width).holdEnd)) =
      ((first.decay atPhase - first.decay (first.segment q x width).holdEnd) -
        (second.decay atPhase - second.decay (first.segment q x width).holdEnd)) +
      (second.decay (second.segment q y width).holdEnd -
        second.decay (first.segment q x width).holdEnd) by ring]
    exact (abs_add_le _ _).trans (add_le_add decay (by rwa [abs_sub_comm] at anchor))
  have realId : LipschitzWith 1 (id : ℝ → ℝ) := LipschitzWith.id
  have unitLip : LipschitzWith 1 unit := by
    change LipschitzWith 1 (fun x : ℝ => max 0 (min 1 x))
    exact (realId.const_min 1).const_max 0
  exact (by simpa only [Real.dist_eq, NNReal.coe_one, one_mul] using unitLip.dist_le_mul _ _ :
    |unit _ - unit _| ≤ |_ - _|).trans (min_error
      (riseBound.trans (le_max_left _ _)) (decayBound.trans (le_max_right _ _)))

end
end DSP.AHD.CrossingError
