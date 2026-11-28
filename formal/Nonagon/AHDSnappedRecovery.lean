import Nonagon.AHDRecoveryProofs

noncomputable section

namespace Nonagon.AHDReverse

/-- Choose the lattice multiple using only the distances to the two endpoints
of the bracket. A snapped result can be kept as an integer. -/
def snapMultiple (lower : VoiceTick) (tolerance fromLower toUpper : ℝ) : Option VoiceTick :=
  if fromLower ≤ tolerance then some lower
  else if toUpper ≤ tolerance then some (lower + 1)
  else none

/-- Snap the duration to a lattice multiple within the phase tolerance.
For a tolerance below half a cell, the two endpoint bands are disjoint. -/
def snapDuration (t : Timing) (tolerance duration : ℝ) : ℝ :=
  let lowerTick := ⌊duration / t.cellWidth⌋
  let lower := t.cellPhase lowerTick
  let upper := t.cellPhase (lowerTick + 1)
  ((snapMultiple lowerTick tolerance (duration - lower) (upper - duration)).map t.cellPhase).getD
    duration

/-- Ownership is half-open in the direction of travel. -/
def ownsEndpoint (t : Timing) (cell : VoiceTick) (forward : Bool) (endpoint : ℝ) : Prop :=
  if forward then t.cellPhase cell ≤ endpoint ∧ endpoint < t.cellPhase (cell + 1)
  else t.cellPhase cell < endpoint ∧ endpoint ≤ t.cellPhase (cell + 1)

/-- Choose the source and schedule the endpoint using the same duration. -/
def snappedForecast (t : Timing) (hasForwardTrigger : VoiceTick → Bool) (cell : VoiceTick)
    (tolerance duration : ℝ) (forward : Bool) : Option ℝ :=
  forecast t hasForwardTrigger cell (snapDuration t tolerance duration) forward

/-- The near-silence policy for undoing an eligible forward trigger. -/
def undoWithTolerance (t : Timing) (hasForwardTrigger : VoiceTick → Bool) (cell : VoiceTick)
    (epsilon tolerance level : ℝ) : Envelope :=
  if level ≤ epsilon then
    .waitingIdle (snappedForecast t hasForwardTrigger cell tolerance t.decayEnd false)
  else if 1 ≤ level then
    .waitingHold (snappedForecast t hasForwardTrigger cell tolerance t.attackEnd false)
      (snappedForecast t hasForwardTrigger cell tolerance t.holdEnd true)
  else .known (t.holdEnd + (1 - level) / t.decayIncrement)

theorem undoWithTolerance_decay_iff (t : Timing) (hasForwardTrigger : VoiceTick → Bool)
    (cell : VoiceTick) (epsilon tolerance level : ℝ) :
    (∃ coordinate, undoWithTolerance t hasForwardTrigger cell epsilon tolerance level =
      .known coordinate) ↔ epsilon < level ∧ level < 1 := by
  unfold undoWithTolerance
  by_cases quiet : level ≤ epsilon
  · simp [quiet, not_lt_of_ge quiet]
  · by_cases plateau : 1 ≤ level
    · simp [quiet, plateau, not_lt_of_ge plateau]
    · simp [quiet, plateau, lt_of_not_ge quiet, lt_of_not_ge plateau]

/-- Conditional on being on the linear decay tail, a small measured level and
a duration error bound put the measured duration in the snap band. -/
theorem quietDecay_in_snap_band (t : Timing) (multiple : VoiceTick)
    (remaining measuredLevel measuredDuration epsilon levelError phaseError tolerance : ℝ)
    (remaining_nonneg : 0 ≤ remaining)
    (levelAccurate : |measuredLevel - t.decayIncrement * remaining| ≤ levelError)
    (quiet : measuredLevel ≤ epsilon)
    (durationAccurate : |measuredDuration - (t.cellPhase multiple + remaining)| ≤ phaseError)
    (budget : (epsilon + levelError) / t.decayIncrement + phaseError ≤ tolerance) :
    |measuredDuration - t.cellPhase multiple| ≤ tolerance := by
  have levelBound : t.decayIncrement * remaining ≤ epsilon + levelError := by
    linarith [(abs_le.mp levelAccurate).1]
  have phaseBound : remaining ≤ (epsilon + levelError) / t.decayIncrement :=
    (le_div_iff₀ t.decayIncrement_pos).2 (by rwa [mul_comm])
  rw [abs_le] at durationAccurate ⊢
  constructor <;> linarith [durationAccurate.1, durationAccurate.2]

private theorem duration_floor_iff (t : Timing) (tick : VoiceTick) (duration : ℝ) :
    ⌊duration / t.cellWidth⌋ = tick ↔
      t.cellPhase tick ≤ duration ∧ duration < t.cellPhase (tick + 1) := by
  rw [Int.floor_eq_iff, le_div_iff₀ t.cellWidth_pos, div_lt_iff₀ t.cellWidth_pos,
    t.cellPhase_step]
  simp [Timing.cellPhase, add_mul]

theorem snapDuration_on_grid (t : Timing) (multiple : VoiceTick) (tolerance duration : ℝ)
    (separated : 2 * tolerance < t.cellWidth)
    (near : |duration - t.cellPhase multiple| ≤ tolerance) :
    snapDuration t tolerance duration = t.cellPhase multiple := by
  obtain ⟨nearBelow, nearAbove⟩ := abs_le.mp near
  have previousStep : multiple - 1 + 1 = multiple := sub_add_cancel _ _
  have previousPhase : t.cellPhase (multiple - 1) + t.cellWidth = t.cellPhase multiple := by
    rw [← t.cellPhase_step, previousStep]
  by_cases above : t.cellPhase multiple ≤ duration
  · have floorEq : ⌊duration / t.cellWidth⌋ = multiple := by
      apply (duration_floor_iff t multiple duration).2
      refine ⟨above, ?_⟩
      rw [t.cellPhase_step]
      linarith [t.cellWidth_pos]
    simp [snapDuration, snapMultiple, floorEq, nearAbove]
  · have floorEq : ⌊duration / t.cellWidth⌋ = multiple - 1 := by
      apply (duration_floor_iff t (multiple - 1) duration).2
      rw [previousStep]
      exact ⟨by linarith [t.cellWidth_pos], lt_of_not_ge above⟩
    have lowerFar : ¬ duration - t.cellPhase (multiple - 1) ≤ tolerance := by
      intro lowerNear
      linarith
    have upperNear : t.cellPhase multiple - duration ≤ tolerance := by linarith
    simp [snapDuration, snapMultiple, floorEq, lowerFar, previousStep, upperNear]

theorem snapDuration_error_le (t : Timing) (tolerance duration : ℝ)
    (nonneg : 0 ≤ tolerance) : |snapDuration t tolerance duration - duration| ≤ tolerance := by
  let lowerTick := ⌊duration / t.cellWidth⌋
  have bounds := (duration_floor_iff t lowerTick duration).1 rfl
  by_cases lowerNear : duration - t.cellPhase lowerTick ≤ tolerance
  · simp [snapDuration, snapMultiple, lowerTick, lowerNear,
      abs_of_nonpos (sub_nonpos.mpr bounds.1)]
  · by_cases upperNear : t.cellPhase (lowerTick + 1) - duration ≤ tolerance
    · simp [snapDuration, snapMultiple, lowerTick, lowerNear, upperNear,
        abs_of_nonneg (sub_nonneg.mpr bounds.2.le)]
    · simpa [snapDuration, snapMultiple, lowerTick, lowerNear, upperNear] using nonneg

/-- A quotient perturbation of at most half a cell can change which side of
the grid multiple the floor sees. Its result is still adjacent to the multiple. -/
theorem roundedFloor_brackets_snap_multiple (t : Timing) (multiple : VoiceTick)
    (tolerance duration measuredQuotient : ℝ)
    (separated : 2 * tolerance < t.cellWidth)
    (near : |duration - t.cellPhase multiple| ≤ tolerance)
    (quotientAccurate : |measuredQuotient - duration / t.cellWidth| ≤ 1 / 2) :
    ⌊measuredQuotient⌋ = multiple - 1 ∨ ⌊measuredQuotient⌋ = multiple := by
  obtain ⟨below, above⟩ := abs_le.mp near
  have durationLower : (multiple : ℝ) - 1 / 2 < duration / t.cellWidth := by
    apply (lt_div_iff₀ t.cellWidth_pos).2
    rw [sub_mul]
    change t.cellPhase multiple - (1 / 2) * t.cellWidth < duration
    linarith
  have durationUpper : duration / t.cellWidth < (multiple : ℝ) + 1 / 2 := by
    apply (div_lt_iff₀ t.cellWidth_pos).2
    rw [add_mul]
    change duration < t.cellPhase multiple + (1 / 2) * t.cellWidth
    linarith
  have lower : multiple - 1 ≤ ⌊measuredQuotient⌋ := by
    apply Int.le_floor.mpr
    push_cast
    linarith [(abs_le.mp quotientAccurate).1]
  have upper : ⌊measuredQuotient⌋ < multiple + 1 := by
    apply Int.floor_lt.mpr
    push_cast
    linarith [(abs_le.mp quotientAccurate).2]
  by_cases atMultiple : ⌊measuredQuotient⌋ = multiple
  · exact Or.inr atMultiple
  · have belowMultiple := lt_of_le_of_ne (Int.lt_add_one_iff.mp upper) atMultiple
    exact Or.inl (le_antisymm (Int.le_sub_one_of_lt belowMultiple) lower)

/-- The checked bounds absorb ambiguity in the floor and in either measured
distance. Both possible brackets select the same integer before any lookup. -/
theorem snapMultiple_robust (t : Timing) (multiple : VoiceTick)
    (tolerance duration measuredQuotient band distanceError fromLower toUpper : ℝ)
    (separated : 2 * tolerance < t.cellWidth)
    (near : |duration - t.cellPhase multiple| ≤ band)
    (budget : band + distanceError ≤ tolerance)
    (quotientAccurate : |measuredQuotient - duration / t.cellWidth| ≤ 1 / 2)
    (lowerAccurate : |fromLower - (duration - t.cellPhase ⌊measuredQuotient⌋)| ≤ distanceError)
    (upperAccurate : |toUpper - (t.cellPhase (⌊measuredQuotient⌋ + 1) - duration)| ≤ distanceError) :
    snapMultiple ⌊measuredQuotient⌋ tolerance fromLower toUpper = some multiple := by
  have nonneg : 0 ≤ distanceError := (abs_nonneg _).trans lowerAccurate
  have close : |duration - t.cellPhase multiple| ≤ tolerance := by linarith
  obtain ⟨below, above⟩ := abs_le.mp near
  rcases roundedFloor_brackets_snap_multiple t multiple tolerance duration measuredQuotient
    separated close quotientAccurate with previous | current
  · rw [previous] at lowerAccurate upperAccurate ⊢
    rw [sub_add_cancel] at upperAccurate
    have previousPhase : t.cellPhase (multiple - 1) + t.cellWidth = t.cellPhase multiple := by
      rw [← t.cellPhase_step, sub_add_cancel]
    have lowerFar : ¬ fromLower ≤ tolerance := by
      intro lowerNear
      linarith [(abs_le.mp lowerAccurate).1]
    have upperNear : toUpper ≤ tolerance := by linarith [(abs_le.mp upperAccurate).2]
    simp [snapMultiple, lowerFar, upperNear]
  · rw [current] at lowerAccurate ⊢
    have lowerNear : fromLower ≤ tolerance := by linarith [(abs_le.mp lowerAccurate).2]
    simp [snapMultiple, lowerNear]

theorem forecastSource_owns_iff (t : Timing) (cell : VoiceTick) (duration : ℝ)
    (forward : Bool) (source : VoiceTick) :
    forecastSource t cell duration forward = source ↔
      ownsEndpoint t cell forward (t.cellPhase source + duration) := by
  cases forward
  · simp only [forecastSource, ownsEndpoint, Bool.false_eq_true, if_false]
    rw [Int.floor_eq_iff, le_div_iff₀ t.cellWidth_pos, div_lt_iff₀ t.cellWidth_pos,
      add_mul, one_mul, t.cellPhase_step]
    change
      (t.cellPhase source ≤ t.cellPhase cell + t.cellWidth - duration ∧
        t.cellPhase cell + t.cellWidth - duration < t.cellPhase source + t.cellWidth) ↔
      _
    constructor <;> intro ⟨first, second⟩ <;> constructor <;> linarith
  · simp only [forecastSource, ownsEndpoint, if_true]
    rw [Int.ceil_eq_iff, lt_div_iff₀ t.cellWidth_pos, div_le_iff₀ t.cellWidth_pos,
      sub_mul, one_mul, t.cellPhase_step]
    change
      (t.cellPhase source - t.cellWidth < t.cellPhase cell - duration ∧
        t.cellPhase cell - duration ≤ t.cellPhase source) ↔
      _
    constructor <;> intro ⟨first, second⟩ <;> constructor <;> linarith

/-- One forecast depends only on the oracle answer at its selected tick. -/
theorem snappedForecast_congr_at_source (t : Timing) (first second : VoiceTick → Bool)
    (cell : VoiceTick) (tolerance duration : ℝ) (forward : Bool)
    (agrees : first (forecastSource t cell (snapDuration t tolerance duration) forward) =
      second (forecastSource t cell (snapDuration t tolerance duration) forward)) :
    snappedForecast t first cell tolerance duration forward =
      snappedForecast t second cell tolerance duration forward := by
  simp only [snappedForecast, forecast, agrees]

/-- The oracle can only contribute the unique source of an endpoint in this cell. -/
theorem snappedForecast_spec (t : Timing) (fires : VoiceTick → Bool) (cell : VoiceTick)
    (tolerance duration endpoint : ℝ) (forward : Bool) :
    snappedForecast t fires cell tolerance duration forward = some endpoint ↔
      ∃ source, ownsEndpoint t cell forward (t.cellPhase source + snapDuration t tolerance duration) ∧
        fires source = true ∧ endpoint = t.cellPhase source + snapDuration t tolerance duration := by
  let snapped := snapDuration t tolerance duration
  let source := forecastSource t cell snapped forward
  change (if fires source then some (t.cellPhase source + snapped) else none) = some endpoint ↔
    ∃ tick, ownsEndpoint t cell forward (t.cellPhase tick + snapped) ∧
      fires tick = true ∧ endpoint = t.cellPhase tick + snapped
  constructor
  · intro found
    by_cases hit : fires source = true
    · have phase : t.cellPhase source + snapped = endpoint := by simpa [hit] using found
      exact ⟨source, (forecastSource_owns_iff t cell snapped forward source).mp rfl, hit, phase.symm⟩
    · simp [hit] at found
  · rintro ⟨tick, owned, hit, phase⟩
    have selected : source = tick := (forecastSource_owns_iff t cell snapped forward tick).mpr owned
    simp [selected, hit, phase]

private theorem cellPhase_sub_add (t : Timing) (edge multiple : VoiceTick) :
    t.cellPhase (edge - multiple) + t.cellPhase multiple = t.cellPhase edge := by
  simp only [Timing.cellPhase, Int.cast_sub]
  ring

/-- The two sides of the snap band use the same lattice source and schedule
the endpoint at the edge where travel enters the cell. -/
theorem snappedForecast_on_grid (t : Timing) (fires : VoiceTick → Bool)
    (cell multiple : VoiceTick) (tolerance duration : ℝ) (forward : Bool)
    (separated : 2 * tolerance < t.cellWidth)
    (near : |duration - t.cellPhase multiple| ≤ tolerance) :
    let edge := if forward then cell else cell + 1
    snappedForecast t fires cell tolerance duration forward =
      if fires (edge - multiple) then some (t.cellPhase edge) else none := by
  have selected : forecastSource t cell (t.cellPhase multiple) forward =
      (if forward then cell else cell + 1) - multiple := by
    apply (forecastSource_owns_iff _ _ _ _ _).2
    rw [cellPhase_sub_add]
    cases forward
    · change t.cellPhase cell < t.cellPhase (cell + 1) ∧
        t.cellPhase (cell + 1) ≤ t.cellPhase (cell + 1)
      exact ⟨by rw [t.cellPhase_step]; linarith [t.cellWidth_pos], le_rfl⟩
    · change t.cellPhase cell ≤ t.cellPhase cell ∧ t.cellPhase cell < t.cellPhase (cell + 1)
      exact ⟨le_rfl, by rw [t.cellPhase_step]; linarith [t.cellWidth_pos]⟩
  simp only [snappedForecast, snapDuration_on_grid _ _ _ _ separated near, forecast, selected,
    cellPhase_sub_add]

/-- Exact unsnapped recovery distinguishes durations arbitrarily close to
either side of a lattice multiple. -/
theorem unsnapped_reverse_sources_straddle (t : Timing) (cell multiple : VoiceTick)
    (delta : ℝ) (positive : 0 < delta) (fits : delta < t.cellWidth) :
    forecastSource t cell (t.cellPhase multiple - delta) false = cell + 1 - multiple ∧
      forecastSource t cell (t.cellPhase multiple + delta) false = cell - multiple := by
  have next := t.cellPhase_step cell
  constructor
  · apply (forecastSource_owns_iff _ _ _ _ _).2
    change t.cellPhase cell < t.cellPhase (cell + 1 - multiple) + (t.cellPhase multiple - delta) ∧
      t.cellPhase (cell + 1 - multiple) + (t.cellPhase multiple - delta) ≤ t.cellPhase (cell + 1)
    constructor <;> linarith [cellPhase_sub_add t (cell + 1) multiple]
  · apply (forecastSource_owns_iff _ _ _ _ _).2
    change t.cellPhase cell < t.cellPhase (cell - multiple) + (t.cellPhase multiple + delta) ∧
      t.cellPhase (cell - multiple) + (t.cellPhase multiple + delta) ≤ t.cellPhase (cell + 1)
    constructor <;> linarith [cellPhase_sub_add t cell multiple]

/-- When the quiet level came from a decay tail, the error budgets select one
prior trigger and schedule its decay end at the reverse crossing. -/
theorem quietDecay_reverse_uses_one_source (t : Timing) (fires : VoiceTick → Bool)
    (cell multiple : VoiceTick) (remaining measuredLevel epsilon levelError phaseError tolerance : ℝ)
    (remaining_nonneg : 0 ≤ remaining)
    (levelAccurate : |measuredLevel - t.decayIncrement * remaining| ≤ levelError)
    (quiet : measuredLevel ≤ epsilon)
    (durationAccurate : |t.decayEnd - (t.cellPhase multiple + remaining)| ≤ phaseError)
    (budget : (epsilon + levelError) / t.decayIncrement + phaseError ≤ tolerance)
    (separated : 2 * tolerance < t.cellWidth) :
    undoWithTolerance t fires cell epsilon tolerance measuredLevel =
      .waitingIdle (if fires (cell + 1 - multiple) then some (t.cellPhase (cell + 1)) else none) := by
  have near := quietDecay_in_snap_band t multiple remaining measuredLevel t.decayEnd epsilon
    levelError phaseError tolerance remaining_nonneg levelAccurate quiet durationAccurate budget
  rw [undoWithTolerance, if_pos quiet, snappedForecast_on_grid t fires cell multiple tolerance
    t.decayEnd false separated near]
  simp only [Bool.false_eq_true, if_false]

/-- If the reverse duration snaps to one cell, the existing recovery code can
use the entered cell's cached routed answer and returns a boundary at offset 0. -/
theorem recoveryEndpoint_uses_cache_at_snapped_width {S : Type} [SelectorMath S]
    (input : AHDRecoveryInput ℝ S) (t : Timing) (tolerance : ℝ) (fires : Bool)
    (backward : input.crossing.direction = .backward) (reverse : input.forward = false)
    (width : phaseAtTick input.config.time (voiceCellWidth input.config (trioOf input.voice)).toInt =
      t.cellWidth)
    (snapped : snapDuration t tolerance input.duration = t.cellWidth)
    (cached : input.enteredCellTrigger = some fires) :
    recoveryEndpoint { input with duration := snapDuration t tolerance input.duration } =
      if fires then some 0 else none := by
  have located : recoveryOffset .backward false t.cellWidth t.cellWidth = some (-1) := by
    simpa using recoveryOffset_oneCell t .backward false t.cellWidth t.cellWidth_pos le_rfl
      (by intro impossible; cases impossible)
  cases fires <;> simp [recoveryEndpoint, backward, reverse, width, snapped, located, cached]

end Nonagon.AHDReverse
