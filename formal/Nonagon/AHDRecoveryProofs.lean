import Nonagon.AHDOneCell

noncomputable section

namespace Nonagon.AHDReverse

open DSP.AHD

/-- Mathematical trigger oracle for the accepted grid and routing of a single voice. -/
def routedOracle {S : Type} [SelectorMath S] (config : NonagonConfig S)
    (routing : TriggerConfig) (voice : Voice) (cell : VoiceTick) : Bool :=
  forwardFiresAt config routing voice (cell * (voiceCellWidth config (trioOf voice)).toInt)

private theorem forQuery_eq {tick : Int} (fits : ClockTick.Fits arpHistory tick) :
    ClockTick.forQuery tick = ⟨tick, fits⟩ := by
  apply Subtype.ext
  change max (-(2 ^ 63 : Int) + (arpHistory : Int)) (min (2 ^ 63 - 1) tick) = tick
  have hi : tick ≤ 2 ^ 63 - 1 := by have := fits.2; omega
  rw [min_eq_right hi, max_eq_right fits.1]

theorem routedOracle_at {S : Type} [SelectorMath S] (config : NonagonConfig S)
    (routing : TriggerConfig) (voice : Voice) (cell : VoiceTick) (source : ClockTick (arpHistory + 1))
    (aligned : source.val = cell * (voiceCellWidth config (trioOf voice)).toInt) :
    (forwardTriggersAt config routing source.predecessor (source.weaken (Nat.le_succ _))).fires voice =
      routedOracle config routing voice cell := by
  unfold routedOracle forwardFiresAt
  rw [← aligned]
  rw [show ClockTick.forQuery source.val = source.weaken (Nat.le_succ _) from forQuery_eq _,
    show ClockTick.forQuery (source.val - 1) = source.predecessor from forQuery_eq _]

private theorem source_routed {S : Type} [SelectorMath S] (config : NonagonConfig S)
    (routing : TriggerConfig) (voice : Voice) (anchor offset : VoiceTick)
    (crossing : VoiceCellCrossing)
    (aligned : crossing.tick.val = anchor * (voiceCellWidth config (trioOf voice)).toInt)
    (source : ClockTick (arpHistory + 1))
    (found : recoverySource crossing (voiceCellWidth config (trioOf voice)) offset = some source) :
    (forwardTriggersAt config routing source.predecessor (source.weaken (Nat.le_succ _))).fires voice =
      routedOracle config routing voice (anchor + offset) := by
  have tick := recoverySource_tick _ _ _ _ found
  rw [aligned, ← add_mul] at tick
  exact routedOracle_at config routing voice (anchor + offset) source tick

/-- Recovery uses the same lattice trigger and signed endpoint as the Veil
forecast. The clock domain is needed only if the packet lacks a cached answer. -/
theorem recoveryEndpoint_matches {S : Type} [SelectorMath S] (input : AHDRecoveryInput ℝ S)
    (t : Timing) (anchor offset : VoiceTick) (observed : ℝ)
    (aligned : input.crossing.tick.val =
      anchor * (voiceCellWidth input.config (trioOf input.voice)).toInt)
    (width : phaseAtTick input.config.time (voiceCellWidth input.config (trioOf input.voice)).toInt =
      t.cellWidth)
    (located : recoveryOffset input.crossing.direction input.forward t.cellWidth input.duration = some offset)
    (cached : (if input.crossing.direction == .backward && offset == -1 then
      input.enteredCellTrigger else none) =
      some (routedOracle input.config input.routing input.voice (anchor + offset)) ∨
      ((if input.crossing.direction == .backward && offset == -1 then
        input.enteredCellTrigger else none) = none ∧
        ∃ source, recoverySource input.crossing (voiceCellWidth input.config (trioOf input.voice))
          offset = some source)) :
    (recoveryEndpoint input).map (· + (phaseAtTick input.config.time input.crossing.tick.val - observed)) =
      relativeForecast t (routedOracle input.config input.routing input.voice)
        (anchor + if input.crossing.direction == .forward then 0 else -1) observed
        input.forward input.duration := by
  have boundary : phaseAtTick input.config.time input.crossing.tick.val = t.cellPhase anchor := by
    rw [aligned, Timing.cellPhase, ← width]
    simp only [phaseAtTick, Int.cast_mul]
    ring
  have selected := relativeCandidate t anchor input.crossing.direction input.forward
    input.duration offset located
  have endpoint : recoveryEndpoint input =
      if routedOracle input.config input.routing input.voice (anchor + offset) then
        some ((offset : ℝ) * t.cellWidth + input.duration) else none := by
    dsimp only [recoveryEndpoint]
    rw [width, located]
    dsimp only [Bind.bind, Option.bind]
    rcases cached with hit | ⟨miss, source, found⟩
    · rw [hit]
    · rw [miss, found]
      dsimp only [Bind.bind, Option.bind]
      rw [source_routed _ _ _ _ _ _ aligned _ found]
  dsimp only [relativeForecast, forecast] at *
  rw [endpoint, selected, boundary]
  split
  · simp only [Option.map_some, Timing.cellPhase, Int.cast_add]
    congr 1
    ring
  · rfl

/-- For the queries made by a one-cell envelope, the forecast can only
read the start of the entered cell. The forward hold query has a strictly
shorter duration because decay still follows hold. -/
theorem recoveryOffset_oneCell (t : Timing) (entered : CellDirection) (forward : Bool)
    (duration : ℝ) (positive : 0 < duration) (fits : duration ≤ t.cellWidth)
    (strict : forward = true → duration < t.cellWidth) :
    recoveryOffset entered forward t.cellWidth duration =
      some (if entered == .forward then 0 else -1) := by
  have dp := div_pos positive t.cellWidth_pos
  have dh := (div_le_one t.cellWidth_pos).mpr fits
  have ds : forward = true → duration / t.cellWidth < 1 :=
    fun h => (div_lt_one t.cellWidth_pos).mpr (strict h)
  have ff : (CellDirection.forward == CellDirection.forward) = true := by decide
  have bf : (CellDirection.backward == CellDirection.forward) = false := by decide
  cases entered <;> cases forward
  · have h : ⌊1 - duration / t.cellWidth⌋ = 0 := Int.floor_eq_iff.mpr (by norm_num; constructor <;> linarith)
    simpa only [recoveryOffset, SelectorMath.floorInt, ff, Bool.false_eq_true, ↓reduceIte, Nat.cast_zero,
      Nat.cast_one, zero_add, Option.some.injEq] using h
  · have h : ⌊duration / t.cellWidth⌋ = 0 := Int.floor_eq_iff.mpr (by norm_num; exact ⟨dp.le, ds rfl⟩)
    simp only [recoveryOffset, SelectorMath.floorInt, ff, ↓reduceIte, Nat.cast_zero, zero_sub, neg_neg, h]
    split
    · rfl
    · rename_i no
      exact False.elim (no (by decide))
  · have h : ⌊-(duration / t.cellWidth)⌋ = -1 := Int.floor_eq_iff.mpr (by norm_num; constructor <;> linarith)
    simpa only [recoveryOffset, SelectorMath.floorInt, bf, Bool.false_eq_true, ↓reduceIte,
      Nat.cast_one, neg_add_cancel, zero_sub, Option.some.injEq] using h
  · have h : ⌊1 + duration / t.cellWidth⌋ = 1 := Int.floor_eq_iff.mpr (by norm_num; constructor <;> linarith [ds rfl])
    have aux : -(-(1 : ℝ) - duration / t.cellWidth) = 1 + duration / t.cellWidth := by ring
    simp only [recoveryOffset, SelectorMath.floorInt, bf, Bool.false_eq_true, ↓reduceIte,
      Nat.cast_one, aux, h]
    split
    · rfl
    · rename_i no
      exact False.elim (no (by decide))

/-- An aligned one-cell query needs only the entered cell's boundary. For a
reverse crossing the batched packet has already routed that boundary. -/
theorem recoveryEndpoint_oneCell {S : Type} [SelectorMath S] (input : AHDRecoveryInput ℝ S)
    (t : Timing) (anchor : VoiceTick) (observed : ℝ)
    (aligned : input.crossing.tick.val =
      anchor * (voiceCellWidth input.config (trioOf input.voice)).toInt)
    (width : phaseAtTick input.config.time (voiceCellWidth input.config (trioOf input.voice)).toInt =
      t.cellWidth)
    (positive : 0 < input.duration) (fits : input.duration ≤ t.cellWidth)
    (strict : input.forward = true → input.duration < t.cellWidth)
    (room : input.crossing.direction = .forward → ClockTick.Fits (arpHistory + 1) input.crossing.tick.val)
    (cached : input.crossing.direction = .backward → input.enteredCellTrigger =
      some (routedOracle input.config input.routing input.voice (anchor - 1))) :
    (recoveryEndpoint input).map (· + (phaseAtTick input.config.time input.crossing.tick.val - observed)) =
      relativeForecast t (routedOracle input.config input.routing input.voice)
        (anchor + if input.crossing.direction == .forward then 0 else -1) observed
        input.forward input.duration := by
  apply recoveryEndpoint_matches input t anchor _ observed aligned width
    (recoveryOffset_oneCell t _ _ _ positive fits strict)
  cases dir : input.crossing.direction
  · right
    constructor
    · rfl
    · change ∃ source, recoverySource input.crossing (voiceCellWidth input.config (trioOf input.voice))
        0 = some source
      apply recoverySource_exists
      · exact le_refl 0
      · rw [zero_mul]; decide
      · simpa only [zero_mul, add_zero] using room dir
  · left
    exact cached dir

end Nonagon.AHDReverse
