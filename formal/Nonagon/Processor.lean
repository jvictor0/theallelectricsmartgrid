import DSP.AHD
import DSP.Codegen.Index
import DSP.StateFocus
import Nonagon.LogicMatrix
import Nonagon.Trigger
import Mathlib.Data.Rat.Floor
import Mathlib.Tactic.Linarith

namespace Nonagon

open DSP.AHD (Control Events PhaseDeltas)
open DSP.Codegen

structure NonagonSettings (R : Type) where
  matrix : LogicMatrixConfig
  arp : ArpConfig R
  routing : TriggerConfig
  octaveOffset : Voice → Int

structure TickSpan (history : Nat := 0) where
  previous : ClockTick history
  current : ClockTick history

/-- A reverse cell boundary can be one period away, and its arp can look back further. -/
abbrev TimeConfig.history (time : TimeConfig) : Nat :=
  (time.period globalLoop).val + arpHistory

structure TimeChange where
  time : TimeConfig
  currentTick : ClockTick time.history
  /-- The earlier position in the same accepted grid. A refresh or stop can omit it. -/
  previousTick : Option (ClockTick time.history)

def TimeChange.travel (change : TimeChange) : Option (TickSpan change.time.history) :=
  change.previousTick.map fun previous => ⟨previous, change.currentTick⟩

def TimeChange.ticked (change : TimeChange) (loop : Loop) : Bool :=
  let period := change.time.period loop
  change.previousTick.any fun previous =>
    DSP.Codegen.Index.floorDiv previous.val period.toInt period.toInt_pos !=
      DSP.Codegen.Index.floorDiv change.currentTick.val period.toInt period.toInt_pos

/-- Startup enters tick zero. The sample's phase delta is supplied separately. -/
def TimeChange.startup (time : TimeConfig) : TimeChange :=
  have bound := (time.period globalLoop).property.2
  have room : (time.history : Int) < 2 ^ 63 := by
    unfold TimeConfig.history arpHistory at *
    omega
  ⟨time, ⟨0, ⟨by change -(2 ^ 63 : Int) + (time.history : Int) ≤ 0; omega, by decide⟩⟩,
    some ⟨-1, ⟨by change -(2 ^ 63 : Int) + (time.history : Int) ≤ -1; omega, by decide⟩⟩⟩

/-- Startup presents the same tick-zero boundary to every loop on the accepted grid. -/
theorem TimeChange.startup_spec (time : TimeConfig) :
    (startup time).travel.map (fun span => (span.previous.val, span.current.val)) = some (-1, 0) ∧
      ∀ loop, (startup time).ticked loop = true := by
  refine ⟨rfl, ?_⟩
  intro loop
  have beforeZero := (Int.ediv_lt_iff_lt_mul (time.period loop).toInt_pos).mpr
    (by simp : (-1 : Int) < 0 * _)
  simp [startup, ticked, DSP.Codegen.Index.floorDiv, ne_of_lt beforeZero]

structure Turnaround (R : Type) where
  phase : R
  /-- A crossing on the last backward sample already took that trio's cutoff. -/
  previousCrossing : Trio → Bool

def Turnaround.forTrio {R : Type} (turnaround : Turnaround R) (trio : Trio) : Option R :=
  if turnaround.previousCrossing trio then none else some turnaround.phase

structure SampleTime (R : Type) where
  modulatedPhase : R
  deltas : PhaseDeltas R
  transportRunning : Bool
  /-- The clock may still run while an open gate keeps it alive after transport stops. -/
  clockRunning : Bool
  started : Bool := false
  turnaround : Option (Turnaround R) := none

structure HalfCellGate (R : Type) where
  start : R
  endExclusive : R
  deriving DecidableEq

abbrev GateBounds (R : Type) := Voice → Option (HalfCellGate R)

def HalfCellGate.contains {R : Type} [LE R] [LT R] [DecidableLE R] [DecidableLT R]
    (gate : HalfCellGate R) (phase : R) : Bool :=
  decide (gate.start ≤ phase ∧ phase < gate.endExclusive)

def phaseAtTick {R : Type} [IntCast R] [NatCast R] [Div R] (time : TimeConfig) (tick : GlobalTick) : R :=
  (tick : R) / ((time.period globalLoop).val : R)

structure VoiceNote (R : Type) where
  pitch : SectionWithValue (Pitch R)
  octave : Int

def VoiceNote.voltsPerOctave {R : Type} [IntCast R] [Add R] (note : VoiceNote R) : R :=
  note.pitch.value.volts + (note.octave : R)

def VoiceNote.logCorrect (note : VoiceNote ℝ) : Prop :=
  note.pitch.value.fractionOctaves = note.pitch.value.fraction.log2

theorem VoiceNote.voltsPerOctave_logCorrect (note : VoiceNote ℝ) (correct : note.logCorrect) :
    note.voltsPerOctave = Real.log ((2 : ℝ) ^ (note.pitch.value.octave + note.octave) *
      ((note.pitch.value.fraction.numerator : ℝ) / note.pitch.value.fraction.denominator)) / Real.log 2 := by
  let shifted := { note.pitch.value with octave := note.pitch.value.octave + note.octave }
  rw [← Pitch.volts_eq_log2 shifted correct]
  simp [voltsPerOctave, Pitch.volts, shifted, Int.cast_add, add_right_comm]

def VoiceNote.timbre {R : Type} (note : VoiceNote R) (axis : Fin 3) : Rat :=
  let entry := note.pitch.selectedSection
  ((entry.high axis).toNat : Rat) / ((entry.total axis).toNat : Rat)

structure NonagonState (R S : Type) where
  logic : LogicMatrixConfig × HarmonicSheaf (PitchProduct S 6)
  heldNote : Voice → VoiceNote S
  gateBounds : GateBounds R
  preGateBounds : GateBounds R

inductive CellDirection where
  | forward | backward
  deriving DecidableEq

/-- The crossed boundary in the accepted grid. Kept on the Nonagon side of the AHD query. -/
structure VoiceCellCrossing (history : Nat := 0) where
  tick : ClockTick (history + 1)
  direction : CellDirection

/-- A crossing is strictly after the lower endpoint, so its predecessor fits. -/
def ClockTick.predecessor {history : Nat} (tick : ClockTick (history + 1)) : ClockTick history :=
  let one := Index.ofNat 1 (by
    change Index.Fits (1 : Int)
    unfold Index.Fits
    decide)
  have lower : -(2 ^ 63 : Int) + (history : Int) + 1 ≤ tick.val := by
    have same : -(2 ^ 63 : Int) + (history : Int) + 1 =
        -(2 ^ 63 : Int) + ((history + 1 : Nat) : Int) := by omega
    exact same.trans_le tick.property.1
  have room : ClockTick.Fits history (tick.val - 1) :=
    ⟨le_sub_iff_add_le.mpr lower, (Int.sub_le_self _ (by decide)).trans_lt tick.property.2⟩
  have native : Index.Fits (tick.val - one) :=
    ⟨(show -(2 ^ 63 : Int) ≤ -(2 ^ 63 : Int) + (history : Int) by omega).trans room.1,
      room.2⟩
  ⟨Index.sub tick.val one native, room⟩

structure SampleCrossing (R : Type) where
  phase : R
  direction : CellDirection

structure NonagonChange (R : Type) where
  noteStarted : Voice → Bool
  crossings : Trio → Option (SampleCrossing R)
  started : Bool

structure SampleControls (R : Type) where
  gate : Voice → Bool
  preGate : Voice → Bool
  ahd : Trio → Control R 3
  phase : R
  transportRunning : Bool

structure ProcessOutput (R : Type) where
  change : Option (NonagonChange R)
  controls : SampleControls R

def init {R S : Type} [SelectorMath S] [IntervalLog S] (matrix : LogicMatrixConfig) : NonagonState R S :=
  { logic := (matrix, evaluateSheaf matrix)
    heldNote := fun _ => ⟨⟨.empty, .unison⟩, 0⟩
    gateBounds := fun _ => none
    preGateBounds := fun _ => none }

def NonagonState.evaluationConfig {R S : Type} (state : NonagonState R S)
    (settings : NonagonSettings S) (time : TimeConfig) : NonagonConfig S :=
  ⟨time, settings.arp, state.logic.2⟩

private theorem forwardBoundaryBounds {history : Nat} (travel : TickSpan history) {w : Int} (positive : 0 < w)
    (forward : travel.previous.val / w < travel.current.val / w) :
    travel.previous.val < travel.current.val / w * w ∧ travel.current.val / w * w ≤ travel.current.val := by
  have low : travel.previous.val < (travel.previous.val / w + 1) * w :=
    (Int.ediv_lt_iff_lt_mul positive).mp (by omega)
  have ordered := Int.mul_le_mul_of_nonneg_right (Int.add_one_le_iff.mpr forward) positive.le
  exact ⟨low.trans_le ordered, Int.ediv_mul_le travel.current.val positive.ne'⟩

private theorem backwardBoundaryBounds {history : Nat} (travel : TickSpan history) {w : Int} (positive : 0 < w)
    (backward : travel.current.val / w < travel.previous.val / w) :
    travel.current.val < (travel.current.val / w + 1) * w ∧ (travel.current.val / w + 1) * w ≤ travel.previous.val := by
  have low : travel.current.val < (travel.current.val / w + 1) * w :=
    (Int.ediv_lt_iff_lt_mul positive).mp (by omega)
  have ordered := Int.mul_le_mul_of_nonneg_right (Int.add_one_le_iff.mpr backward) positive.le
  exact ⟨low, ordered.trans (Int.ediv_mul_le travel.previous.val positive.ne')⟩

private theorem crossingCell_fits {cell w : Int} (positive : 0 < w)
    (productFits : DSP.Codegen.Index.Fits (cell * w)) : DSP.Codegen.Index.Fits cell := by
  have oneLe : 1 ≤ w := by omega
  unfold DSP.Codegen.Index.Fits at *
  by_cases nonnegative : 0 ≤ cell
  · have leProduct : cell ≤ cell * w := by
      simpa using Int.mul_le_mul_of_nonneg_left oneLe nonnegative
    exact ⟨by omega, leProduct.trans_lt productFits.2⟩
  · have productLe : cell * w ≤ cell := by
      simpa using Int.mul_le_mul_of_nonpos_left (by omega : cell ≤ 0) oneLe
    exact ⟨productFits.1.trans productLe, by omega⟩

/-- Returns the boundary entering the destination cell. The crossed tick lies
between the accepted endpoints, so it fits the same signed range. -/
def voiceCellCrossing {history : Nat} (width : PeriodTicks) (travel : TickSpan history) :
    Option (VoiceCellCrossing history) :=
  let w := width.toInt
  let previous := DSP.Codegen.Index.floorDiv travel.previous.val w width.toInt_pos
  let current := DSP.Codegen.Index.floorDiv travel.current.val w width.toInt_pos
  if forward : previous < current then
    have bounds := forwardBoundaryBounds travel width.toInt_pos forward
    have lower := travel.previous.property.1
    have upper := bounds.2.trans_lt travel.current.property.2
    have historyFits : -(2 ^ 63 : Int) + ((history + 1 : Nat) : Int) ≤ current * w := by
      calc
        _ = -(2 ^ 63 : Int) + (history : Int) + 1 := by omega
        _ ≤ travel.previous.val + 1 := Int.add_le_add_right lower 1
        _ ≤ current * w := Int.add_one_le_iff.mpr bounds.1
    have fits : DSP.Codegen.Index.Fits (current * w) :=
      ⟨by omega, upper⟩
    some ⟨⟨DSP.Codegen.Index.mul current w fits, ⟨historyFits, upper⟩⟩, .forward⟩
  else if backward : current < previous then
    have bounds := backwardBoundaryBounds travel width.toInt_pos backward
    have lower := travel.current.property.1
    have upper := bounds.2.trans_lt travel.previous.property.2
    have historyFits : -(2 ^ 63 : Int) + ((history + 1 : Nat) : Int) ≤ (current + 1) * w := by
      calc
        _ = -(2 ^ 63 : Int) + (history : Int) + 1 := by omega
        _ ≤ travel.current.val + 1 := Int.add_le_add_right lower 1
        _ ≤ (current + 1) * w := Int.add_one_le_iff.mpr bounds.1
    have fits : DSP.Codegen.Index.Fits ((current + 1) * w) :=
      ⟨by omega, upper⟩
    let one := DSP.Codegen.Index.ofNat 1 (by
      change DSP.Codegen.Index.Fits (1 : Int)
      unfold DSP.Codegen.Index.Fits
      decide)
    let adjacent := DSP.Codegen.Index.add current one (crossingCell_fits width.toInt_pos fits)
    some ⟨⟨DSP.Codegen.Index.mul adjacent w fits, ⟨historyFits, upper⟩⟩, .backward⟩
  else none

section ClockGeometry

variable {R : Type} [Field R] [LinearOrder R] [FloorRing R]

def tickAtPhase (time : TimeConfig) (phase : R) : Int :=
  Int.floor (phase * ((time.period globalLoop).val : R))

/-- Convert both phase endpoints with the accepted grid, including on a rebase. -/
def TimeChange.betweenPhases (time : TimeConfig) (previous current : R)
    (previousFits : ClockTick.Fits time.history (tickAtPhase time previous))
    (currentFits : ClockTick.Fits time.history (tickAtPhase time current)) : TimeChange :=
  ⟨time, ⟨tickAtPhase time current, currentFits⟩,
    some ⟨tickAtPhase time previous, previousFits⟩⟩

/-- Clock contract for ordinary travel and topology changes. The accepted grid
determines both endpoints and each loop's phase-based crossing decision. -/
def TimeChange.MatchesAcceptedGrid (change : TimeChange) (accepted : TimeConfig)
    (previous current : R) : Prop :=
  let ticks : R := (accepted.period globalLoop).val
  change.time = accepted ∧
    change.previousTick.map Subtype.val = some (Int.floor (previous * ticks)) ∧
    change.currentTick.val = Int.floor (current * ticks) ∧
    ∀ loop,
      let width := phaseAtTick accepted ((accepted.period loop).val : Int)
      change.ticked loop = true ↔ Int.floor (previous / width) ≠ Int.floor (current / width)

theorem TimeChange.betweenPhases_spec [IsStrictOrderedRing R] (accepted : TimeConfig)
    (previous current : R)
    (previousFits : ClockTick.Fits accepted.history (tickAtPhase accepted previous))
    (currentFits : ClockTick.Fits accepted.history (tickAtPhase accepted current)) :
    (betweenPhases accepted previous current previousFits currentFits).MatchesAcceptedGrid
      accepted previous current := by
  refine ⟨rfl, rfl, rfl, ?_⟩
  intro loop
  simp [betweenPhases, tickAtPhase, ticked, PeriodTicks.toInt, DSP.Codegen.Index.ofNat,
    DSP.Codegen.Index.floorDiv, phaseAtTick, div_div_eq_mul_div, Int.floor_div_natCast]

/-- The phase bound is relative to the grid common to the whole sequencer. -/
def smallPhaseStep (time : TimeConfig) (deltaPhase : R) : Prop :=
  |deltaPhase| < phaseAtTick time (time.globalCellWidth.val : Int) / 8

private theorem phaseStep_cell_distance [IsStrictOrderedRing R] (width previous current : R)
    (positive : 0 < width) (step : |current - previous| < width / 8) :
    |Int.floor (current / width) - Int.floor (previous / width)| ≤ 1 := by
  have near : -(width / 8) < current - previous ∧ current - previous < width / 8 := abs_lt.mp step
  have atMost (p q : R) (diff : p - q < width / 8) :
      Int.floor (p / width) ≤ Int.floor (q / width) + 1 := by
    have divided : p / width < q / width + 1 := by
      apply (div_lt_iff₀ positive).mpr
      rw [add_mul, div_mul_cancel₀ _ positive.ne', one_mul]
      linarith
    simpa only [Int.floor_add_one] using Int.floor_mono divided.le
  have forward := atMost current previous near.2
  have backward := atMost previous current (by linarith [near.1])
  exact abs_le.mpr ⟨by omega, by omega⟩

theorem smallPhaseStep_cell_distance [IsStrictOrderedRing R] (time : TimeConfig)
    (previous current : R) (step : smallPhaseStep time (current - previous)) :
    let width : Int := time.globalCellWidth.val
    |tickAtPhase time current / width - tickAtPhase time previous / width| ≤ 1 := by
  let width : R := phaseAtTick time (time.globalCellWidth.val : Int)
  have width_pos : 0 < width := by
    exact div_pos (by exact_mod_cast time.globalCellWidth.property.1)
      (by exact_mod_cast (time.period globalLoop).property.1)
  have distance := phaseStep_cell_distance width previous current width_pos step
  simpa only [tickAtPhase, width, phaseAtTick, Int.cast_natCast,
    div_div_eq_mul_div, Int.floor_div_natCast] using distance

theorem smallPhaseStep_voice_distance [IsStrictOrderedRing R] {S : Type}
    (config : NonagonConfig S) (trio : Trio) (previous current : R)
    (step : smallPhaseStep config.time (current - previous)) :
    let width := (voiceCellWidth config trio).toInt
    |tickAtPhase config.time current / width - tickAtPhase config.time previous / width| ≤ 1 := by
  let w := voiceCellWidth config trio
  let width : R := phaseAtTick config.time w.toInt
  have bound : config.time.globalCellWidth.val ≤ w.val :=
    Nat.le_of_dvd w.property.1 (globalCellWidth_dvd_voiceCellWidth config trio)
  have period : 0 < ((config.time.period globalLoop).val : R) := by
    exact_mod_cast (config.time.period globalLoop).property.1
  have positive : 0 < width := by
    apply div_pos _ period
    exact_mod_cast w.toInt_pos
  have larger : phaseAtTick config.time (config.time.globalCellWidth.val : Int) ≤ width := by
    apply div_le_div_of_nonneg_right _ period.le
    change ((config.time.globalCellWidth.val : Int) : R) ≤ ((w.val : Int) : R)
    exact_mod_cast bound
  have small := lt_of_lt_of_le step (div_le_div_of_nonneg_right larger (by norm_num : (0 : R) ≤ 8))
  have close := phaseStep_cell_distance width previous current positive small
  have widthAt : width = (w.val : R) / ((config.time.period globalLoop).val : R) := by
    change ((w.val : Int) : R) / _ = _
    rw [Int.cast_natCast]
  rw [widthAt] at close
  change |tickAtPhase config.time current / (w.val : Int) -
    tickAtPhase config.time previous / (w.val : Int)| ≤ 1
  simpa only [tickAtPhase, div_div_eq_mul_div, Int.floor_div_natCast] using close

private theorem voiceCellCrossing_spec {history : Nat} (width : PeriodTicks) (travel : TickSpan history)
    (edge : VoiceCellCrossing history) (crossed : voiceCellCrossing width travel = some edge) :
    min travel.previous.val travel.current.val < edge.tick.val ∧
      edge.tick.val ≤ max travel.previous.val travel.current.val ∧
      (width.val : Int) ∣ edge.tick.val := by
  dsimp only [voiceCellCrossing] at crossed
  split at crossed
  · rename_i forward
    obtain rfl := (Option.some.inj crossed).symm
    obtain ⟨low, high⟩ := forwardBoundaryBounds travel width.toInt_pos forward
    rw [min_eq_left (low.le.trans high), max_eq_right (low.le.trans high)]
    exact ⟨low, high, dvd_mul_left _ _⟩
  · split at crossed
    · rename_i backward
      obtain rfl := (Option.some.inj crossed).symm
      obtain ⟨low, high⟩ := backwardBoundaryBounds travel width.toInt_pos backward
      rw [min_eq_right (low.le.trans high), max_eq_left (low.le.trans high)]
      exact ⟨low, high, dvd_mul_left _ _⟩
    · contradiction

/-- Under the common phase bound, any trio crossings belong to one musical tick. -/
theorem smallPhaseStep_crossings_agree [IsStrictOrderedRing R] {P : Type} {history : Nat}
    (config : NonagonConfig P) (previous current : R) (travel : TickSpan history)
    (previousAt : travel.previous.val = tickAtPhase config.time previous)
    (currentAt : travel.current.val = tickAtPhase config.time current)
    (step : smallPhaseStep config.time (current - previous)) (first second : Trio)
    (firstEdge secondEdge : VoiceCellCrossing history)
    (firstCrossed : voiceCellCrossing (voiceCellWidth config first) travel = some firstEdge)
    (secondCrossed : voiceCellCrossing (voiceCellWidth config second) travel = some secondEdge) :
    firstEdge.tick = secondEdge.tick := by
  apply Subtype.ext
  let w : Int := config.time.globalCellWidth.val
  have wpos : 0 < w := by
    change 0 < (config.time.globalCellWidth.val : Int)
    exact_mod_cast config.time.globalCellWidth.property.1
  have distance : |travel.current.val / w - travel.previous.val / w| ≤ 1 := by
    rw [previousAt, currentAt]
    exact smallPhaseStep_cell_distance config.time previous current step
  have locate (trio : Trio) (edge : VoiceCellCrossing history)
      (crossed : voiceCellCrossing (voiceCellWidth config trio) travel = some edge) :
      min travel.previous.val travel.current.val / w < edge.tick.val / w ∧
        edge.tick.val / w ≤ max travel.previous.val travel.current.val / w ∧ w ∣ edge.tick.val := by
    obtain ⟨low, high, aligned⟩ := voiceCellCrossing_spec _ _ _ crossed
    have common : w ∣ edge.tick.val := (Int.ofNat_dvd.mpr
      (globalCellWidth_dvd_voiceCellWidth config trio)).trans aligned
    refine ⟨?_, Int.ediv_le_ediv wpos high, common⟩
    apply (Int.ediv_lt_iff_lt_mul wpos).mpr
    simpa only [Int.ediv_mul_cancel common] using low
  obtain ⟨firstLo, firstHi, firstAligned⟩ := locate first firstEdge firstCrossed
  obtain ⟨secondLo, secondHi, secondAligned⟩ := locate second secondEdge secondCrossed
  have unique (lo hi a b : Int) (span : hi ≤ lo + 1) (aLo : lo < a) (aHi : a ≤ hi)
      (bLo : lo < b) (bHi : b ≤ hi) : a = b := by omega
  have equal : firstEdge.tick.val / w = secondEdge.tick.val / w := by
    rcases le_total travel.previous.val travel.current.val with forward | backward
    · simp only [min_eq_left forward, max_eq_right forward] at firstLo firstHi secondLo secondHi
      have span := sub_le_iff_le_add.mp (abs_le.mp distance).2
      exact unique _ _ _ _ (span.trans_eq (add_comm _ _)) firstLo firstHi secondLo secondHi
    · simp only [min_eq_right backward, max_eq_left backward] at firstLo firstHi secondLo secondHi
      rw [abs_sub_comm] at distance
      have span := sub_le_iff_le_add.mp (abs_le.mp distance).2
      exact unique _ _ _ _ (span.trans_eq (add_comm _ _)) firstLo firstHi secondLo secondHi
  calc
    firstEdge.tick.val = (firstEdge.tick.val / w) * w := (Int.ediv_mul_cancel firstAligned).symm
    _ = (secondEdge.tick.val / w) * w := by rw [equal]
    _ = secondEdge.tick.val := Int.ediv_mul_cancel secondAligned

end ClockGeometry

/-- A crossing's direction reports the ordering of the accepted tick pair. -/
private theorem voiceCellCrossing_direction {history : Nat} (width : PeriodTicks)
    (travel : TickSpan history) (edge : VoiceCellCrossing history)
    (crossed : voiceCellCrossing width travel = some edge) :
    (edge.direction = .forward ↔ travel.previous.val < travel.current.val) := by
  dsimp only [voiceCellCrossing] at crossed
  split at crossed
  · rename_i moves
    obtain rfl := (Option.some.inj crossed).symm
    obtain ⟨lo, hi⟩ := forwardBoundaryBounds travel width.toInt_pos moves
    simp [lo.trans_le hi]
  · split at crossed
    · rename_i moves
      obtain rfl := (Option.some.inj crossed).symm
      obtain ⟨lo, hi⟩ := backwardBoundaryBounds travel width.toInt_pos moves
      simp [not_lt_of_gt (lo.trans_le hi)]
    · contradiction

/-- If a crossed sample endpoint is exactly on the voice lattice, the
crossing carries that endpoint's tick in either direction. -/
theorem voiceCellCrossing_atEndpoint {history : Nat} (width : PeriodTicks)
    (travel : TickSpan history) (edge : VoiceCellCrossing history)
    (crossed : voiceCellCrossing width travel = some edge)
    (distance : |travel.current.val / width.toInt - travel.previous.val / width.toInt| ≤ 1)
    (cell : Int) (aligned :
      (if edge.direction == .forward then travel.current.val else travel.previous.val) =
        cell * width.toInt) : edge.tick.val = cell * width.toInt := by
  let w := width.toInt
  have positive : 0 < w := width.toInt_pos
  dsimp only [voiceCellCrossing] at crossed
  split at crossed
  · rename_i forward
    obtain rfl := (Option.some.inj crossed).symm
    change travel.current.val = cell * w at aligned
    change travel.current.val / w * w = cell * w
    rw [aligned, Int.mul_ediv_cancel _ positive.ne']
  · split at crossed
    · rename_i backward
      obtain rfl := (Option.some.inj crossed).symm
      change travel.previous.val = cell * w at aligned
      change (travel.current.val / w + 1) * w = cell * w
      have back : travel.current.val / w < travel.previous.val / w := backward
      have span : -1 ≤ travel.current.val / w - travel.previous.val / w :=
        (abs_le.mp distance).1
      have next : travel.current.val / w + 1 = travel.previous.val / w := by
        exact le_antisymm (Int.add_one_le_iff.mpr back) (by linarith only [span])
      rw [next, aligned, Int.mul_ediv_cancel _ positive.ne']
    · contradiction

/-- On one common-grid crossing the sampled endpoints route exactly like the
two adjacent global ticks used by the recovery oracle. -/
private theorem forwardBoundary_routing {R : Type} [SelectorMath R]
    (config : NonagonConfig R) (routing : TriggerConfig) (change : TimeChange)
    (grid : change.time = config.time) (travel : TickSpan change.time.history)
    (travelAt : change.travel = some travel)
    (room : travel.current.val / config.time.globalCellWidth.toInt -
      travel.previous.val / config.time.globalCellWidth.toInt ≤ 1)
    (trio : Trio) (edge : VoiceCellCrossing change.time.history)
    (crossed : voiceCellCrossing (voiceCellWidth config trio) travel = some edge)
    (forward : edge.direction = .forward) :
    let tick := edge.tick.weaken (reserve := arpHistory + 1)
      (Nat.add_le_add_right (Nat.le_add_left ..) 1)
    processTriggers routing (triggerInputAtTicks config true change.ticked
      (travel.previous.weaken (Nat.le_add_left ..)) (travel.current.weaken (Nat.le_add_left ..))) =
      forwardTriggersAt config routing tick.predecessor (tick.weaken (Nat.le_succ _)) := by
  let w := config.time.globalCellWidth.toInt
  let e := edge.tick.val
  let tick := edge.tick.weaken (reserve := arpHistory + 1)
    (Nat.add_le_add_right (Nat.le_add_left ..) 1)
  have pos : 0 < w := config.time.globalCellWidth.toInt_pos
  have order := (voiceCellCrossing_direction _ _ _ crossed).mp forward
  obtain ⟨lo, hi, align⟩ := voiceCellCrossing_spec _ _ _ crossed
  rw [min_eq_left order.le] at lo
  rw [max_eq_right order.le] at hi
  have dvd : w ∣ e := (Int.ofNat_dvd.mpr
    (globalCellWidth_dvd_voiceCellWidth config trio)).trans align
  have aligned : e / w * w = e := Int.ediv_mul_cancel dvd
  have low : travel.previous.val / w < e / w := by
    apply (Int.ediv_lt_iff_lt_mul pos).mpr
    exact aligned.symm ▸ lo
  have high : e / w ≤ travel.current.val / w := Int.ediv_le_ediv pos hi
  have span : travel.current.val / w - travel.previous.val / w ≤ 1 := room
  have lowInc := Int.add_one_le_iff.mpr low
  have before : travel.previous.val / w = e / w - 1 := by linarith only [lowInc, high, span]
  have after : travel.current.val / w = e / w := by linarith only [lowInc, high, span]
  have pred : (e - 1) / w = e / w - 1 := by
    apply le_antisymm
    · have h : (e - 1) / w < e / w := (Int.ediv_lt_iff_lt_mul pos).mpr (by rw [aligned]; omega)
      exact Int.le_sub_one_of_lt h
    · apply (Int.le_ediv_iff_mul_le pos).mpr
      rw [sub_mul, one_mul, aligned]
      omega
  have extend (x y : Int) (h : x / w = y / w) (loop : Loop) :
      x / (config.time.period loop).toInt = y / (config.time.period loop).toInt := by
    have d : w ∣ (config.time.period loop).toInt :=
      Int.ofNat_dvd.mpr (config.time.globalCellWidth_dvd_period loop)
    obtain ⟨n, hn⟩ := d
    rw [hn, ← Int.ediv_ediv_of_nonneg pos.le, ← Int.ediv_ediv_of_nonneg pos.le, h]
  have tickMask : change.ticked = tickedAtBoundary config.time (tick.weaken (Nat.le_succ _)) := by
    unfold TimeChange.travel at travelAt
    cases old : change.previousTick
    · simp [old] at travelAt
    · rename_i prev
      rw [old] at travelAt
      have same := (Option.some.inj travelAt)
      have samePrev : prev = travel.previous := congrArg TickSpan.previous same
      have sameCurr : change.currentTick = travel.current := congrArg TickSpan.current same
      funext loop
      simp only [TimeChange.ticked, old, Option.any_some, Index.floorDiv, grid, samePrev, sameCurr,
        tickedAtBoundary]
      let p := (config.time.period loop).toInt
      change (travel.previous.val / p != travel.current.val / p) = (e % p == 0)
      rw [extend _ _ (before.trans pred.symm) loop, extend _ _ after loop]
      have euclid := Int.emod_add_ediv_mul e p
      have ppos : 0 < p := (config.time.period loop).toInt_pos
      have rem := Int.emod_nonneg e ppos.ne'
      by_cases yes : e % p = 0
      · rw [yes, zero_add] at euclid
        have less : (e - 1) / p < e / p := (Int.ediv_lt_iff_lt_mul ppos).mpr
          (calc e - 1 < e := sub_lt_self _ zero_lt_one
                _ = e / p * p := euclid.symm)
        simpa only [show (config.time.period loop).toInt = p from rfl, yes, beq_self_eq_true,
          bne_iff_ne] using less.ne
      · have remPos : 0 < e % p := lt_of_le_of_ne rem (Ne.symm yes)
        have remOne := Int.add_one_le_iff.mpr remPos
        have equal : (e - 1) / p = e / p :=
          le_antisymm (Int.ediv_le_ediv ppos (sub_le_self _ zero_le_one))
            ((Int.le_ediv_iff_mul_le ppos).mpr (by linarith only [euclid, remOne]))
        simp only [show (config.time.period loop).toInt = p from rfl, equal, bne_self_eq_false,
          beq_eq_false_iff_ne.mpr yes]
  unfold forwardTriggersAt
  rw [tickMask]
  congr 1
  exact triggerInputAtTicks_eq_of_div _ _ _ _ _ _ _
    (fun loop => extend _ _ (before.trans pred.symm) loop) (fun loop => extend _ _ after loop)

private def noteAt {R : Type} (settings : NonagonSettings R) (voice : Voice) (point : VoicePoint R) :
    VoiceNote R :=
  ⟨point.pitch, settings.octaveOffset voice⟩

private def forwardNotes {R : Type} [SelectorMath R]
    (config : NonagonConfig R) (settings : NonagonSettings R)
    (change : TimeChange) (travel : TickSpan change.time.history)
    (crossings : Trio → Option (VoiceCellCrossing change.time.history)) :
    Vector (Option (VoiceNote R)) 9 × Vector Bool 9 :=
  let previous := voicePointsAt config (travel.previous.weaken (Nat.le_add_left ..))
  let current := voicePointsAt config (travel.current.weaken (Nat.le_add_left ..))
  let input := triggerInputFromVoicePoints config true change.ticked previous.get current.get
  let routed := processTriggers settings.routing input
  let notes := Vector.ofFn fun voice =>
    if routed.fires voice && (crossings (trioOf voice)).isSome then
      let source := routed.sourceVoice voice
      some (noteAt settings voice (current.get source))
    else none
  (notes, Vector.ofFn routed.arms)

private theorem forwardNotes_logCorrect (config : NonagonConfig ℝ) (settings : NonagonSettings ℝ)
    (change : TimeChange) (travel : TickSpan change.time.history)
    (crossings : Trio → Option (VoiceCellCrossing change.time.history))
    (correct : ∀ i, (config.harmonic.entries.get i).value.logCorrect)
    (voice : Voice) (note : VoiceNote ℝ)
    (present : (forwardNotes config settings change travel crossings).1.get voice = some note) :
    note.logCorrect := by
  have getOfFn {A : Type} {n : Nat} (f : Fin n → A) (i : Fin n) : (Vector.ofFn f).get i = f i :=
    Vector.getElem_ofFn i.isLt
  simp only [forwardNotes, getOfFn] at present
  split at present
  · rw [← Option.some.inj present]
    exact voicePointsAt_logCorrect config correct _ _
  · contradiction

def VoiceCellCrossing.previousCellTick {history reserve : Nat} (crossing : VoiceCellCrossing history)
    (width : PeriodTicks) (covered : width.val + reserve ≤ history) : ClockTick (reserve + 1) :=
  have enough : -(2 ^ 63 : Int) + ((reserve + 1 : Nat) : Int) ≤ crossing.tick.val - width.toInt := by
    have h := crossing.tick.property.1
    change -(2 ^ 63 : Int) + ((reserve + 1 : Nat) : Int) ≤ crossing.tick.val - (width.val : Int)
    omega
  have upper : crossing.tick.val - width.toInt < 2 ^ 63 :=
    (Int.sub_le_self _ width.toInt_pos.le).trans_lt crossing.tick.property.2
  have fits : Index.Fits (crossing.tick.val - width.toInt) := ⟨by omega, upper⟩
  ⟨Index.sub crossing.tick.val width.toInt fits, ⟨enough, upper⟩⟩

/-- Map each tick to its first occurrence and evaluate only those representatives. -/
private def evaluateTicksOnce {n history : Nat} {A : Type}
    (ticks : Vector (Option (ClockTick history)) n)
    (evaluate : Fin n → ClockTick history → Option A) :
    Vector (Fin n) n × Vector (Option A) n :=
  let first := Vector.ofFn fun slot =>
    match ticks.get slot with
    | none => slot
    | some tick =>
      Fin.foldl n (fun best candidate =>
        if candidate.val < best.val &&
            (ticks.get candidate).any (fun other => other.val == tick.val) then candidate
        else best) slot
  let values := Vector.ofFn fun slot =>
    if (first.get slot).val == slot.val then (ticks.get slot).bind (evaluate slot) else none
  (first, values)

private theorem evaluateTicksOnce_sound {n history : Nat} {A : Type}
    (ticks : Vector (Option (ClockTick history)) n)
    (evaluate : Fin n → ClockTick history → Option A) (P : A → Prop)
    (sound : ∀ i tick value, evaluate i tick = some value → P value)
    (i : Fin n) (value : A) (present : (evaluateTicksOnce ticks evaluate).2.get i = some value) :
    P value := by
  have getOfFn {B : Type} {k : Nat} (f : Fin k → B) (j : Fin k) : (Vector.ofFn f).get j = f j :=
    Vector.getElem_ofFn j.isLt
  let source := (evaluateTicksOnce ticks evaluate).1.get i
  have atSlot : (evaluateTicksOnce ticks evaluate).2.get i =
      if source.val == i.val then (ticks.get i).bind (evaluate i) else none := getOfFn _ _
  rw [atSlot] at present
  by_cases same : (source.val == i.val) = true
  · rw [if_pos same] at present
    obtain ⟨tick, _, evaluated⟩ := Option.bind_eq_some_iff.mp present
    exact sound i tick value evaluated
  · rw [if_neg same] at present
    contradiction

private theorem tickMatches_iff {history : Nat} (value : Option (ClockTick history))
    (tick : ClockTick history) :
    value.any (fun other => other.val == tick.val) = true ↔ value = some tick := by
  cases value with
  | none => simp
  | some other => simp [Subtype.ext_iff]

private theorem tickRepresentativeFold_min {n history : Nat}
    (ticks : Vector (Option (ClockTick history)) n) (tick : ClockTick history)
    (k : Nat) (index : Fin k → Fin n) (slot : Fin n) (present : ticks.get slot = some tick) :
    let best := Fin.foldl k (fun best i =>
      if (index i).val < best.val &&
          (ticks.get (index i)).any (fun other => other.val == tick.val) then index i
      else best) slot
    ticks.get best = some tick ∧ best.val ≤ slot.val ∧
      ∀ i, ticks.get (index i) = some tick → best.val ≤ (index i).val := by
  induction k with
  | zero =>
    simp only [Fin.foldl_zero]
    exact ⟨present, Nat.le_refl _, fun i => Fin.elim0 i⟩
  | succ k ih =>
    let step := fun (best : Fin n) (i : Fin (k + 1)) =>
      if (index i).val < best.val &&
          (ticks.get (index i)).any (fun other => other.val == tick.val) then index i
      else best
    let best := Fin.foldl k (fun best i => step best i.castSucc) slot
    let last := index (Fin.last k)
    have h := ih (index ∘ Fin.castSucc)
    change ticks.get best = some tick ∧ best.val ≤ slot.val ∧
      ∀ i : Fin k, ticks.get (index i.castSucc) = some tick →
        best.val ≤ (index i.castSucc).val at h
    change let result := Fin.foldl (k + 1) step slot
      ticks.get result = some tick ∧ result.val ≤ slot.val ∧
        ∀ i, ticks.get (index i) = some tick → result.val ≤ (index i).val
    rw [Fin.foldl_succ_last]
    change let result := if last.val < best.val &&
        (ticks.get last).any (fun other => other.val == tick.val) then last else best
      ticks.get result = some tick ∧ result.val ≤ slot.val ∧
        ∀ i, ticks.get (index i) = some tick → result.val ≤ (index i).val
    by_cases update : last.val < best.val ∧ ticks.get last = some tick
    · have branch : (decide (last.val < best.val) &&
          (ticks.get last).any (fun other => other.val == tick.val)) = true := by
        simp [update.1, (tickMatches_iff _ _).mpr update.2]
      simp only [branch, ↓reduceIte]
      refine ⟨update.2, Nat.le_trans (Nat.le_of_lt update.1) h.2.1, ?_⟩
      intro i
      refine Fin.lastCases (fun _ => Nat.le_refl last.val) (fun j hj => ?_) i
      exact Nat.le_trans (Nat.le_of_lt update.1) (h.2.2 j hj)
    · have branch : (decide (last.val < best.val) &&
          (ticks.get last).any (fun other => other.val == tick.val)) = false := by
        cases eq : (ticks.get last).any (fun other => other.val == tick.val) with
        | false => simp
        | true =>
          have notLt : ¬last.val < best.val := fun lt =>
            update ⟨lt, (tickMatches_iff _ _).mp eq⟩
          simp [notLt]
      simp only [branch, Bool.false_eq_true, ↓reduceIte]
      refine ⟨h.1, h.2.1, ?_⟩
      intro i
      refine Fin.lastCases (fun hl => ?_) h.2.2 i
      exact Nat.le_of_not_gt (fun lt => update ⟨lt, hl⟩)

private theorem evaluateTicksOnce_representative {n history : Nat} {A : Type}
    (ticks : Vector (Option (ClockTick history)) n)
    (evaluate : Fin n → ClockTick history → Option A)
    (slot : Fin n) (tick : ClockTick history) (present : ticks.get slot = some tick) :
    let rep := (evaluateTicksOnce ticks evaluate).1.get slot
    ticks.get rep = some tick ∧ (evaluateTicksOnce ticks evaluate).1.get rep = rep := by
  let first := (evaluateTicksOnce ticks evaluate).1
  have foldAt (i : Fin n) (hi : ticks.get i = some tick) :
      first.get i = Fin.foldl n (fun best candidate =>
        if candidate.val < best.val &&
            (ticks.get candidate).any (fun (other : ClockTick history) => other.val == tick.val) then candidate
        else best) i := by
    let pick := fun (j : Fin n) =>
      match ticks.get j with
      | none => j
      | some tick => Fin.foldl n (fun best candidate =>
          if candidate.val < best.val &&
              (ticks.get candidate).any (fun (other : ClockTick history) => other.val == tick.val) then candidate
          else best) j
    change (Vector.ofFn pick).get i = _
    rw [show (Vector.ofFn pick).get i = pick i from Vector.getElem_ofFn i.isLt]
    simp only [pick, hi]
  let rep := first.get slot
  have minAt (i : Fin n) (hi : ticks.get i = some tick) :
      ticks.get (first.get i) = some tick ∧ (first.get i).val ≤ i.val ∧
        ∀ j, ticks.get j = some tick → (first.get i).val ≤ j.val := by
    rw [foldAt i hi]
    exact tickRepresentativeFold_min ticks tick n id i hi
  have hrep : ticks.get rep = some tick := (minAt slot present).1
  have h := minAt rep hrep
  exact ⟨hrep, Fin.ext (Nat.le_antisymm h.2.1 ((minAt slot present).2.2 _ h.1))⟩


private theorem evaluateTicksOnce_get {n history : Nat} {A : Type}
    (ticks : Vector (Option (ClockTick history)) n)
    (evaluate : Fin n → ClockTick history → Option A) (canonical : ClockTick history → Option A)
    (agrees : ∀ slot tick, ticks.get slot = some tick → evaluate slot tick = canonical tick)
    (slot : Fin n) (tick : ClockTick history) (present : ticks.get slot = some tick) :
    (evaluateTicksOnce ticks evaluate).2.get ((evaluateTicksOnce ticks evaluate).1.get slot) =
      canonical tick := by
  let rep := (evaluateTicksOnce ticks evaluate).1.get slot
  have h := evaluateTicksOnce_representative ticks evaluate slot tick present
  change ticks.get rep = some tick ∧ (evaluateTicksOnce ticks evaluate).1.get rep = rep at h
  change (Vector.ofFn fun i =>
    if ((evaluateTicksOnce ticks evaluate).1.get i).val == i.val then
      (ticks.get i).bind (evaluate i) else none).get rep = _
  rw [show (Vector.ofFn (fun i =>
    if ((evaluateTicksOnce ticks evaluate).1.get i).val == i.val then
      (ticks.get i).bind (evaluate i) else none)).get rep = _ from Vector.getElem_ofFn rep.isLt]
  simp only [h.2, beq_self_eq_true, ↓reduceIte, h.1, Option.bind_some,
    agrees rep tick h.1]

private def reverseBoundarySlot (trio : Trio) (entered : Bool) : Fin 6 :=
  let offset := if entered then 3 else 0
  have h : offset ≤ 3 := by unfold offset; split <;> decide
  have ht := trio.isLt
  let index := Index.addNat offset trio.val (by omega)
  ⟨index, by unfold index Index.addNat; omega⟩

private def boundaryEndpointSlot (boundary : Fin 6) (current : Bool) : Fin 12 :=
  let offset := if current then 1 else 0
  have h : offset ≤ 1 := by unfold offset; split <;> decide
  have hb := boundary.isLt
  let first := Index.mulNat 2 boundary.val (by omega)
  have hf : first < 11 := by unfold first Index.mulNat; omega
  let index := Index.addNat first offset (by omega)
  ⟨index, by unfold index Index.addNat; omega⟩

private def backwardChange {R : Type} [SelectorMath R]
    (config : NonagonConfig R) (settings : NonagonSettings R)
    (widths : Vector PeriodTicks 3)
    (widthBound : ∀ trio, (widths.get trio).val ≤ (config.time.period globalLoop).val)
    (crossings : Vector (Option (VoiceCellCrossing config.time.history)) 3) :
    Vector (Option (VoiceNote R)) 9 × Vector (Option (GlobalTick × TriggerOutput)) 3 :=
  -- The crossed boundary controls the held note. The entered cell's start controls its gate.
  let boundaries : Vector (Option (ClockTick (arpHistory + 1))) 6 := Vector.ofFn fun slot => do
    let trio : Trio := ⟨Index.modNat slot.val 3 (by decide), Nat.mod_lt _ (by decide)⟩
    let crossing ← crossings.get trio
    if slot.val < 3 then
      some (crossing.tick.weaken (Nat.add_le_add_right (Nat.le_add_left ..) 1))
    else if crossing.direction == CellDirection.backward then
      some (crossing.previousCellTick (widths.get trio) (Nat.add_le_add_right (widthBound trio) _))
    else none
  let endpoints : Vector (Option (ClockTick arpHistory)) 12 := Vector.ofFn fun slot =>
    let boundary : Fin 6 := ⟨Index.divNat slot.val 2 (by decide), by unfold Index.divNat; have := slot.isLt; omega⟩
    (boundaries.get boundary).map fun tick =>
      if Index.modNat slot.val 2 (by decide) == 0 then tick.predecessor else tick.weaken (Nat.le_succ _)
  let (pointSlots, points) := evaluateTicksOnce endpoints fun _ tick => some (voicePointsAt config tick)
  let pointsAt := fun slot current => points.get (pointSlots.get (boundaryEndpointSlot slot current))
  let (triggerSlots, triggers) := evaluateTicksOnce boundaries fun slot tick => do
    let previous ← pointsAt slot false
    let current ← pointsAt slot true
    let ticked := tickedAtBoundary config.time (tick.weaken (Nat.le_succ _))
    let input := triggerInputFromVoicePoints config true ticked previous.get current.get
    some (processTriggers settings.routing input)
  let routed := fun slot => triggers.get (triggerSlots.get slot)
  let notes := Vector.ofFn fun voice => do
    let slot := reverseBoundarySlot (trioOf voice) false
    let output ← routed slot
    if output.fires voice then
      let source := output.sourceVoice voice
      let previous ← pointsAt slot false
      some (noteAt settings voice (previous.get source))
    else none
  let gates := Vector.ofFn fun trio => do
    let slot := reverseBoundarySlot trio true
    let tick ← boundaries.get slot
    let output ← routed slot
    some (tick.val, output)
  (notes, gates)

private theorem backwardChange_logCorrect (config : NonagonConfig ℝ) (settings : NonagonSettings ℝ)
    (widths : Vector PeriodTicks 3)
    (covered : ∀ trio, (widths.get trio).val ≤ (config.time.period globalLoop).val)
    (crossings : Vector (Option (VoiceCellCrossing config.time.history)) 3)
    (correct : ∀ i, (config.harmonic.entries.get i).value.logCorrect)
    (voice : Voice) (note : VoiceNote ℝ)
    (present : (backwardChange config settings widths covered crossings).1.get voice = some note) :
    note.logCorrect := by
  have getOfFn {A : Type} {n : Nat} (f : Fin n → A) (i : Fin n) : (Vector.ofFn f).get i = f i :=
    Vector.getElem_ofFn i.isLt
  have sound (ticks : Vector (Option (ClockTick arpHistory)) 12) (slot : Fin 12)
      (points : Vector (VoicePoint ℝ) 9)
      (found : (evaluateTicksOnce ticks (fun _ tick => some (voicePointsAt config tick))).2.get slot =
        some points) (source : Voice) :
      let pitch := (points.get source).pitch.value
      pitch.fractionOctaves = pitch.fraction.log2 := by
    apply evaluateTicksOnce_sound ticks (fun _ tick => some (voicePointsAt config tick)) _ _ _ _ found
    intro _ tick value equal
    rw [← Option.some.inj equal]
    exact voicePointsAt_logCorrect config correct tick source
  simp only [backwardChange, getOfFn, Bind.bind] at present
  obtain ⟨output, _, foundNote⟩ := Option.bind_eq_some_iff.mp present
  by_cases fires : output.fires voice = true
  · simp only [fires, ↓reduceIte] at foundNote
    obtain ⟨previous, foundPoints, noteEq⟩ := Option.bind_eq_some_iff.mp foundNote
    rw [← Option.some.inj noteEq]
    exact sound _ _ previous foundPoints _
  · simp [fires] at foundNote

/-- Sharing trigger and pitch calculations by tick preserves both routed
decisions, even when multiple trios cross the same boundary. -/
private theorem backwardChange_spec {R : Type} [SelectorMath R]
    (config : NonagonConfig R) (settings : NonagonSettings R)
    (widths : Vector PeriodTicks 3)
    (widthBound : ∀ trio, (widths.get trio).val ≤ (config.time.period globalLoop).val)
    (crossings : Vector (Option (VoiceCellCrossing config.time.history)) 3)
    (voice : Voice) (edge : VoiceCellCrossing config.time.history)
    (crossed : crossings.get (trioOf voice) = some edge)
    (direction : edge.direction = .backward) :
    let tick := edge.tick.weaken (reserve := arpHistory + 1)
      (Nat.add_le_add_right (Nat.le_add_left ..) 1)
    let entered := edge.previousCellTick (widths.get (trioOf voice))
      (Nat.add_le_add_right (widthBound (trioOf voice)) _)
    let actual := backwardChange config settings widths widthBound crossings
    (actual.1.get voice).isSome =
      (forwardTriggersAt config settings.routing tick.predecessor
        (tick.weaken (Nat.le_succ _))).fires voice ∧
      actual.2.get (trioOf voice) = some (entered.val,
        forwardTriggersAt config settings.routing entered.predecessor
          (entered.weaken (Nat.le_succ _))) := by
  let tick := edge.tick.weaken (reserve := arpHistory + 1)
    (Nat.add_le_add_right (Nat.le_add_left ..) 1)
  let entered := edge.previousCellTick (widths.get (trioOf voice))
    (Nat.add_le_add_right (widthBound (trioOf voice)) _)
  let boundaries : Vector (Option (ClockTick (arpHistory + 1))) 6 := Vector.ofFn fun slot => do
    let trio : Trio := ⟨Index.modNat slot.val 3 (by decide), Nat.mod_lt _ (by decide)⟩
    let crossing ← crossings.get trio
    if slot.val < 3 then
      some (crossing.tick.weaken (Nat.add_le_add_right (Nat.le_add_left ..) 1))
    else if crossing.direction == CellDirection.backward then
      some (crossing.previousCellTick (widths.get trio) (Nat.add_le_add_right (widthBound trio) _))
    else none
  let endpoints : Vector (Option (ClockTick arpHistory)) 12 := Vector.ofFn fun slot =>
    let boundary : Fin 6 := ⟨Index.divNat slot.val 2 (by decide), by unfold Index.divNat; have := slot.isLt; omega⟩
    (boundaries.get boundary).map fun tick =>
      if Index.modNat slot.val 2 (by decide) == 0 then tick.predecessor else tick.weaken (Nat.le_succ _)
  let evaluatePoint := fun (_ : Fin 12) tick => some (voicePointsAt config tick)
  let pts := evaluateTicksOnce endpoints evaluatePoint
  let pointsAt := fun slot current => pts.2.get (pts.1.get (boundaryEndpointSlot slot current))
  let evaluateTrigger := fun slot (tick : ClockTick (arpHistory + 1)) => do
    let previous ← pointsAt slot false
    let current ← pointsAt slot true
    let ticked := tickedAtBoundary config.time (tick.weaken (Nat.le_succ _))
    let input := triggerInputFromVoicePoints config true ticked previous.get current.get
    some (processTriggers settings.routing input)
  let routing := evaluateTicksOnce boundaries evaluateTrigger
  let routed := fun slot => routing.2.get (routing.1.get slot)
  let notes := Vector.ofFn fun voice => do
    let slot := reverseBoundarySlot (trioOf voice) false
    let output ← routed slot
    if output.fires voice then
      let source := output.sourceVoice voice
      let previous ← pointsAt slot false
      some (noteAt settings voice (previous.get source))
    else none
  let gates := Vector.ofFn fun trio => do
    let slot := reverseBoundarySlot trio true
    let tick ← boundaries.get slot
    let output ← routed slot
    some (tick.val, output)
  have boundaryAt (slot : Fin 6) : boundaries.get slot = (do
      let trio : Trio := ⟨Index.modNat slot.val 3 (by decide), Nat.mod_lt _ (by decide)⟩
      let crossing ← crossings.get trio
      if slot.val < 3 then
        some (crossing.tick.weaken (Nat.add_le_add_right (Nat.le_add_left ..) 1))
      else if crossing.direction == CellDirection.backward then
        some (crossing.previousCellTick (widths.get trio) (Nat.add_le_add_right (widthBound trio) _))
      else none) := Vector.getElem_ofFn slot.isLt
  have boundarySlot (current : Bool) :
      boundaries.get (reverseBoundarySlot (trioOf voice) current) =
        some (if current then entered else tick) := by
    rw [boundaryAt]
    cases current <;>
      simp [reverseBoundarySlot, Index.addNat, Index.modNat, Nat.mod_eq_of_lt (trioOf voice).isLt,
        Bind.bind, Option.bind, crossed, direction, tick, entered]
  have endpointAt (slot : Fin 6) (current : Bool) (edge : ClockTick (arpHistory + 1))
      (present : boundaries.get slot = some edge) :
      endpoints.get (boundaryEndpointSlot slot current) =
        some (if current then edge.weaken (Nat.le_succ _) else edge.predecessor) := by
    let i := boundaryEndpointSlot slot current
    change endpoints.get i = _
    have base : i.val / 2 = slot.val := by
      cases current
      · change (2 * slot.val + 0) / 2 = slot.val
        omega
      · change (2 * slot.val + 1) / 2 = slot.val
        omega
    have odd : (i.val % 2 == 0) = !current := by
      cases current <;> change ((2 * slot.val + _) % 2 == 0) = _ <;> simp
    have slotEq : (⟨i.val / 2, by have := i.isLt; omega⟩ : Fin 6) = slot := Fin.ext base
    rw [show endpoints.get i = (boundaries.get ⟨i.val / 2, by have := i.isLt; omega⟩).map
        (fun tick => if i.val % 2 == 0 then tick.predecessor else tick.weaken (Nat.le_succ _))
      from Vector.getElem_ofFn i.isLt, slotEq, present, odd]
    cases current <;> rfl
  have pointAt (slot : Fin 6) (current : Bool) (edge : ClockTick (arpHistory + 1))
      (present : boundaries.get slot = some edge) :
      pointsAt slot current =
        some (voicePointsAt config (if current then edge.weaken (Nat.le_succ _) else edge.predecessor)) :=
    evaluateTicksOnce_get endpoints evaluatePoint (fun tick => some (voicePointsAt config tick))
      (fun _ _ _ => rfl) _ _ (endpointAt slot current edge present)
  have routedAt (slot : Fin 6) (edge : ClockTick (arpHistory + 1))
      (present : boundaries.get slot = some edge) :
      routed slot = some (forwardTriggersAt config settings.routing edge.predecessor
        (edge.weaken (Nat.le_succ _))) := by
    apply evaluateTicksOnce_get boundaries evaluateTrigger _ _ slot edge present
    intro slot tick present
    dsimp only [evaluateTrigger]
    rw [pointAt slot false tick present, pointAt slot true tick present]
    rfl
  change (notes.get voice).isSome =
      (forwardTriggersAt config settings.routing tick.predecessor (tick.weaken (Nat.le_succ _))).fires voice ∧
    gates.get (trioOf voice) = some (entered.val,
      forwardTriggersAt config settings.routing entered.predecessor (entered.weaken (Nat.le_succ _)))
  constructor
  · rw [show notes.get voice = (do
        let slot := reverseBoundarySlot (trioOf voice) false
        let output ← routed slot
        if output.fires voice then
          let source := output.sourceVoice voice
          let previous ← pointsAt slot false
          some (noteAt settings voice (previous.get source))
        else none) from Vector.getElem_ofFn voice.isLt]
    have present : boundaries.get (reverseBoundarySlot (trioOf voice) false) = some tick :=
      boundarySlot false
    dsimp only
    rw [routedAt _ _ present, pointAt _ false _ present]
    simp only [Bind.bind, Option.bind]
    cases (forwardTriggersAt config settings.routing tick.predecessor
      (tick.weaken (Nat.le_succ _))).fires voice <;> rfl
  · rw [show gates.get (trioOf voice) = (do
        let slot := reverseBoundarySlot (trioOf voice) true
        let tick ← boundaries.get slot
        let output ← routed slot
        some (tick.val, output)) from Vector.getElem_ofFn (trioOf voice).isLt]
    have present : boundaries.get (reverseBoundarySlot (trioOf voice) true) = some entered :=
      boundarySlot true
    dsimp only
    rw [present, routedAt _ _ present]
    rfl

private def halfCellGate {R : Type} [IntCast R] [NatCast R] [Add R] [Div R] [OfNat R 2]
    (time : TimeConfig) (width : PeriodTicks) (tick : GlobalTick) :
    HalfCellGate R :=
  let start := phaseAtTick time tick
  ⟨start, start + phaseAtTick time width.toInt / 2⟩

/-- Accept settings and publish the events belonging to this sample. -/
private def processChange {R S : Type} [SelectorMath S] [IntervalLog S]
    [IntCast R] [NatCast R] [Add R] [Sub R] [Div R] [OfNat R 0] [OfNat R 1] [OfNat R 2]
    (settings : NonagonSettings S) (change : TimeChange) (sample : SampleTime R) :
    StateM (NonagonState R S) (NonagonChange R × (Trio → Events R 3)) := do
  DSP.focus (·.logic) (fun s logic => { s with logic })
    (updateConfig settings.matrix sample.transportRunning change.ticked)
  let state ← get
  let config := state.evaluationConfig settings change.time
  let widths := Vector.ofFn (voiceCellWidth config)
  let crossings := Vector.ofFn fun trio =>
    if sample.clockRunning then change.travel.bind (voiceCellCrossing (widths.get trio)) else none
  let forward := change.travel.any fun travel => travel.previous.val < travel.current.val
  let noForward := Vector.ofFn (n := 9) fun _ => false
  let noBackward := Vector.ofFn (n := 3) fun _ => none
  let noUpdates := (Vector.ofFn fun _ => none, noForward, noBackward)
  let (updates, forwardArms, backwardsGateSource) :=
    if sample.transportRunning && sample.clockRunning then
      match change.travel with
      | none => noUpdates
      | some travel =>
        if forward then
          let result := forwardNotes config settings change travel crossings.get
          (result.1, result.2, noBackward)
        else
          let result := backwardChange config settings widths (fun trio => by
            have widthAt : widths.get trio = voiceCellWidth config trio :=
              Vector.getElem_ofFn trio.isLt
            rw [widthAt]
            exact config.time.cellWidth_le_globalPeriod _) crossings
          (result.1, noForward, result.2)
    else noUpdates
  let bounds := Vector.ofFn fun (voice : Voice) =>
    let trio := trioOf voice
    if !sample.clockRunning then none
    else match backwardsGateSource.get trio with
    | some (tick, routed) =>
      if routed.fires voice then some (halfCellGate config.time (widths.get trio) tick) else none
    | none =>
      if forward && (updates.get voice).isSome then
        (crossings.get trio).map fun edge =>
          halfCellGate config.time (widths.get trio) edge.tick.val
      else if sample.started then none else state.gateBounds voice
  let preBounds := Vector.ofFn fun (voice : Voice) =>
    let trio := trioOf voice
    if !sample.clockRunning then none
    else match backwardsGateSource.get trio with
    | some (tick, routed) =>
      if routed.arms voice then some (halfCellGate config.time (widths.get trio) tick) else none
    | none =>
      if forward && forwardArms.get voice && (crossings.get trio).isSome then
        (crossings.get trio).map fun edge =>
          halfCellGate config.time (widths.get trio) edge.tick.val
      else if sample.started then none else state.preGateBounds voice
  let held := Vector.ofFn fun voice => (updates.get voice).getD (state.heldNote voice)
  set { state with heldNote := held.get, gateBounds := bounds.get, preGateBounds := preBounds.get }
  let events := fun trio =>
    let trigger := fun lane => forward && (updates.get (voiceInTrio trio lane)).isSome
    { trigger
      release := fun _ => false
      holdFactor := if (List.finRange 3).any trigger then
        phaseAtTick change.time (widths.get trio).toInt else 1
      voiceCellCrossed := (crossings.get trio).isSome
      subsampleTrigger := ((crossings.get trio).map fun edge =>
        sample.modulatedPhase - phaseAtTick change.time edge.tick.val).getD 0 }
  return ⟨{
    noteStarted := fun voice => (updates.get voice).isSome
    crossings := fun trio => (crossings.get trio).map fun edge =>
      ⟨phaseAtTick change.time edge.tick.val, edge.direction⟩
    started := sample.started }, events⟩

/-- Attach phase deltas and update gates and envelope releases from the current phase.
An absent event packet produces no trigger or crossing pulse. -/
def processSample {R : Type} [OfNat R 0] [OfNat R 1] [LE R] [LT R] [DecidableLE R] [DecidableLT R]
    (bounds preBounds : GateBounds R) (sample : SampleTime R) (muted : Voice → Bool)
    (events : Option (Trio → Events R 3)) : SampleControls R :=
  let gates := Vector.ofFn fun voice =>
    sample.clockRunning && (bounds voice).any (·.contains sample.modulatedPhase)
  { gate := fun voice => gates.get voice
    preGate := fun voice =>
      sample.clockRunning && (preBounds voice).any (·.contains sample.modulatedPhase)
    phase := sample.modulatedPhase
    transportRunning := sample.transportRunning
    ahd := fun trio =>
      let release := fun lane =>
        let voice := voiceInTrio trio lane
        !sample.clockRunning || (!gates.get voice && (!sample.transportRunning || muted voice))
      let trioEvents := (events.map (· trio)).getD ⟨fun _ => false, fun _ => false, 1, false, 0⟩
      ({ trioEvents with release := fun lane => trioEvents.release lane || release lane } : Events R 3)
        |>.withDeltas sample.deltas (sample.turnaround.bind (·.forTrio trio)) }

theorem processSample_turnaround {R : Type} [OfNat R 0] [OfNat R 1] [LE R] [LT R]
    [DecidableLE R] [DecidableLT R] (bounds preBounds : GateBounds R)
    (sample : SampleTime R) (muted : Voice → Bool) (events : Option (Trio → Events R 3)) (trio : Trio) :
    ((processSample bounds preBounds sample muted events).ahd trio).turnaroundPhase =
      sample.turnaround.bind (·.forTrio trio) := rfl

/-- Run the change path when Theory of Time signals a change, then produce
controls from the resulting state on every sample. -/
def process {R S : Type} [SelectorMath S] [IntervalLog S]
    [IntCast R] [NatCast R] [Add R] [Sub R] [Div R] [OfNat R 0] [OfNat R 1] [OfNat R 2]
    [LE R] [LT R] [DecidableLE R] [DecidableLT R]
    (settings : NonagonSettings S) (anyChange : Bool) (timeChange : TimeChange) (sample : SampleTime R) :
    StateM (NonagonState R S) (ProcessOutput R) := do
  let change ← if anyChange then some <$> processChange settings timeChange sample else pure none
  let state ← get
  let controls := processSample state.gateBounds state.preGateBounds sample
    settings.routing.muted (change.map Prod.snd)
  return ⟨change.map Prod.fst, controls⟩

/-- Recover the original voice from its trio and local lane. -/
theorem voiceInTrio_lane (voice : Voice) :
    voiceInTrio (trioOf voice) ⟨voice.val % 3, Nat.mod_lt _ (by decide)⟩ = voice := by
  apply Fin.ext
  change 3 * (voice.val / 3) + voice.val % 3 = voice.val
  omega

/-- The active change path emits the accepted crossing and routes its forward
trigger with the accepted config. -/
theorem process_crossing_routing {R : Type} [SelectorMath R] [IntervalLog R]
    [OfNat R 0] [OfNat R 1] [OfNat R 2]
    (settings : NonagonSettings R) (change : TimeChange) (sample : SampleTime R)
    (state : NonagonState R R) (travel : TickSpan change.time.history)
    (travelAt : change.travel = some travel)
    (running : sample.transportRunning = true) (clock : sample.clockRunning = true)
    (room : travel.current.val / change.time.globalCellWidth.toInt -
      travel.previous.val / change.time.globalCellWidth.toInt ≤ 1)
    (voice : Voice) (edge : VoiceCellCrossing change.time.history) :
    let result := (process settings true change sample).run state
    let config := result.2.evaluationConfig settings change.time
    let trio := trioOf voice
    let lane : Fin 3 := ⟨voice.val % 3, Nat.mod_lt _ (by decide)⟩
    let width := voiceCellWidth config trio
    voiceCellCrossing width travel = some edge →
    let tick := edge.tick.weaken (reserve := arpHistory + 1)
      (Nat.add_le_add_right (Nat.le_add_left ..) 1)
    let fires := (forwardTriggersAt config settings.routing tick.predecessor
      (tick.weaken (Nat.le_succ _))).fires voice
    result.1.change.bind (fun packet => packet.crossings trio) =
      some ⟨phaseAtTick change.time edge.tick.val, edge.direction⟩ ∧
    result.1.change.any (fun packet => packet.noteStarted voice) = fires ∧
    (result.1.controls.ahd trio).events.trigger lane = ((edge.direction == .forward) && fires) ∧
    (fires = true → edge.direction = .forward →
      (result.1.controls.ahd trio).events.holdFactor = phaseAtTick change.time width.toInt) ∧
    (result.1.controls.ahd trio).events.subsampleTrigger =
      sample.modulatedPhase - phaseAtTick change.time edge.tick.val := by
  let accepted := { state with logic :=
    ((updateConfig settings.matrix sample.transportRunning change.ticked).run state.logic).2 }
  let config := accepted.evaluationConfig settings change.time
  let trio := trioOf voice
  let lane : Fin 3 := ⟨voice.val % 3, Nat.mod_lt _ (by decide)⟩
  let widths := Vector.ofFn (voiceCellWidth config)
  let width := voiceCellWidth config trio
  let crossings := Vector.ofFn fun trio =>
    if sample.clockRunning then change.travel.bind (voiceCellCrossing (widths.get trio)) else none
  let covered : ∀ trio, (widths.get trio).val ≤ (config.time.period globalLoop).val := fun trio => by
    rw [show widths.get trio = voiceCellWidth config trio from Vector.getElem_ofFn trio.isLt]
    exact config.time.cellWidth_le_globalPeriod _
  let tick := edge.tick.weaken (reserve := arpHistory + 1)
    (Nat.add_le_add_right (Nat.le_add_left ..) 1)
  let routed (tick : ClockTick (arpHistory + 1)) :=
    forwardTriggersAt config settings.routing tick.predecessor (tick.weaken (Nat.le_succ _))
  let moving := decide (travel.previous.val < travel.current.val)
  let noForward := Vector.ofFn (n := 9) fun _ => false
  let noBackward := Vector.ofFn (n := 3) fun _ => (none : Option (GlobalTick × TriggerOutput))
  let updates := if moving then
      let result := forwardNotes config settings change travel crossings.get
      (result.1, result.2, noBackward)
    else
      let result := backwardChange config settings widths covered crossings
      (result.1, noForward, result.2)
  have widthsAt : widths.get trio = width := Vector.getElem_ofFn trio.isLt
  have laneAt : voiceInTrio trio lane = voice := voiceInTrio_lane voice
  dsimp only
  intro crossed
  change voiceCellCrossing width travel = some edge at crossed
  have crosses : crossings.get trio = some edge := by
    rw [show crossings.get trio =
      (if sample.clockRunning then change.travel.bind (voiceCellCrossing (widths.get trio)) else none)
      from Vector.getElem_ofFn trio.isLt]
    simp only [clock, ↓reduceIte, travelAt, Option.bind_some, widthsAt, crossed]
  have movingAt : change.travel.any (fun travel => travel.previous.val < travel.current.val) = moving := by
    rw [travelAt]; rfl
  have direction := voiceCellCrossing_direction width travel edge crossed
  have fired : (updates.1.get voice).isSome = (routed tick).fires voice := by
    cases move : moving
    · have back : edge.direction = .backward := by
        cases dir : edge.direction
        · have h := direction.mp dir
          simp [moving, h] at move
        · rfl
      simp only [updates, move, Bool.false_eq_true, ↓reduceIte]
      exact (backwardChange_spec config settings widths covered crossings voice edge crosses back).1
    · have forw : edge.direction = .forward := direction.mpr (of_decide_eq_true move)
      have route := forwardBoundary_routing config settings.routing change rfl travel travelAt room
        trio edge crossed forw
      simp only [updates, move, ↓reduceIte]
      have evaluate :
          (forwardNotes config settings change travel crossings.get).1.get voice = (if
            (processTriggers settings.routing (triggerInputAtTicks config true change.ticked
              (travel.previous.weaken (Nat.le_add_left ..))
              (travel.current.weaken (Nat.le_add_left ..)))).fires voice && (crossings.get trio).isSome
            then
              let result := processTriggers settings.routing
                (triggerInputAtTicks config true change.ticked (travel.previous.weaken (Nat.le_add_left ..))
                  (travel.current.weaken (Nat.le_add_left ..)))
              let source := result.sourceVoice voice
              some (noteAt settings voice
                ((voicePointsAt config (travel.current.weaken (Nat.le_add_left ..))).get source))
            else none) := Vector.getElem_ofFn voice.isLt
      rw [evaluate]
      rw [route, crosses]
      cases (routed tick).fires voice <;> rfl
  have moveDir : moving = (edge.direction == .forward) := by
    cases dir : edge.direction
    · exact decide_eq_true (direction.mp dir)
    · exact decide_eq_false (fun h => by have := direction.mpr h; rw [dir] at this; cases this)
  let computed := (processChange settings change sample).run state
  let choices : Vector (Option (VoiceNote R)) 9 × Vector Bool 9 ×
      Vector (Option (GlobalTick × TriggerOutput)) 3 :=
    if sample.transportRunning && sample.clockRunning then
      match change.travel with
      | none => (Vector.ofFn fun _ => none, noForward, noBackward)
      | some span =>
        if change.travel.any (fun travel => travel.previous.val < travel.current.val) then
          let result := forwardNotes config settings change span crossings.get
          (result.1, result.2, noBackward)
        else
          let result := backwardChange config settings widths covered crossings
          (result.1, noForward, result.2)
    else (Vector.ofFn fun _ => none, noForward, noBackward)
  have choicesAt : choices = updates := by
    simp only [choices, updates, running, clock, Bool.and_self, ↓reduceIte, travelAt, Option.any_some, moving]
  have edgeAt : computed.1.1.crossings trio =
      some ⟨phaseAtTick change.time edge.tick.val, edge.direction⟩ := by
    change (crossings.get trio).map _ = _
    rw [crosses]; rfl
  have noteAt : computed.1.1.noteStarted voice = (routed tick).fires voice := by
    change (choices.1.get voice).isSome = _
    rw [choicesAt, fired]
  let events := computed.1.2 trio
  let control := (processSample computed.2.gateBounds computed.2.preGateBounds sample settings.routing.muted
    (some computed.1.2)).ahd trio
  have triggered : control.events.trigger lane = ((edge.direction == .forward) && (routed tick).fires voice) := by
    change (change.travel.any (fun travel => travel.previous.val < travel.current.val) &&
      (choices.1.get (voiceInTrio trio lane)).isSome) = _
    rw [movingAt, choicesAt, laneAt, fired, moveDir]
  have factor : (routed tick).fires voice = true → edge.direction = .forward →
      control.events.holdFactor = phaseAtTick change.time width.toInt := by
    intro fire dir
    have yes : (List.finRange 3).any events.trigger = true := List.any_eq_true.mpr
      ⟨lane, List.mem_finRange lane, by
        change control.events.trigger lane = true
        rw [triggered, fire, dir]
        rfl⟩
    change (if (List.finRange 3).any events.trigger then phaseAtTick change.time
      ((widths.get trio).val : Int) else 1) = _
    rw [yes, if_pos rfl, widthsAt]
    rfl
  have subsample : control.events.subsampleTrigger =
      sample.modulatedPhase - phaseAtTick change.time edge.tick.val := by
    change ((crossings.get trio).map fun edge =>
      sample.modulatedPhase - phaseAtTick change.time edge.tick.val).getD 0 = _
    rw [crosses]
    rfl
  exact ⟨edgeAt, noteAt, triggered, factor, subsample⟩

theorem process_active_release {R : Type} [SelectorMath R] [IntervalLog R]
    [OfNat R 0] [OfNat R 1] [OfNat R 2]
    (settings : NonagonSettings R) (change : TimeChange) (sample : SampleTime R)
    (state : NonagonState R R) (voice : Voice)
    (running : sample.transportRunning = true) (clock : sample.clockRunning = true)
    (unmuted : settings.routing.muted voice = false) :
    (((process settings true change sample).run state).1.controls.ahd (trioOf voice)).events.release
      ⟨voice.val % 3, Nat.mod_lt _ (by decide)⟩ = false := by
  let res := (processChange settings change sample).run state
  change ((processSample res.2.gateBounds res.2.preGateBounds sample settings.routing.muted (some res.1.2)).ahd
    (trioOf voice)).events.release ⟨voice.val % 3, Nat.mod_lt _ (by decide)⟩ = false
  have noRelease : (res.1.2 (trioOf voice)).release
      ⟨voice.val % 3, Nat.mod_lt _ (by decide)⟩ = false := rfl
  simp only [processSample, Events.withDeltas, Option.map_some, Option.getD_some, voiceInTrio_lane, noRelease,
    running, clock, unmuted, Bool.not_true, Bool.or_false, Bool.and_false, Bool.false_or]

/-- A stopped clock exposes closed gates and discards the intervals before the next start. -/
theorem clockStopped_spec {R S : Type} [Field R] [LinearOrder R]
    [SelectorMath S] [IntervalLog S]
    (settings : NonagonSettings S) (change : TimeChange) (sample : SampleTime R)
    (state : NonagonState R S)
    (h : sample.clockRunning = false) (voice : Voice) :
    let result := (process settings true change sample).run state
    result.1.controls.gate voice = false ∧ result.2.gateBounds voice = none := by
  let result := (processChange settings change sample).run state
  change (processSample result.2.gateBounds result.2.preGateBounds sample settings.routing.muted
    (some result.1.2)).gate voice = false ∧ result.2.gateBounds voice = none
  constructor
  · let gate := fun v : Voice =>
      sample.clockRunning && (result.2.gateBounds v).any (·.contains sample.modulatedPhase)
    change (Vector.ofFn gate).get voice = false
    rw [show (Vector.ofFn gate).get voice = gate voice from Vector.getElem_ofFn voice.isLt]
    simp only [gate, h, Bool.false_and]
  · change (Vector.ofFn fun v : Voice =>
      if !sample.clockRunning then (none : Option (HalfCellGate R)) else _).get voice = none
    have closed : (Vector.ofFn fun _ : Voice => (none : Option (HalfCellGate R))).get voice = none :=
      Vector.getElem_ofFn voice.isLt
    simpa only [h, Bool.not_false, if_true] using closed

/-- The sequencer retains the same sheaf that fresh evaluation of its accepted
matrix would produce. -/
def NonagonState.harmonicCacheCorrect {R S : Type} [SelectorMath S] [IntervalLog S]
    (state : NonagonState R S) : Prop :=
  state.logic.2 = evaluateSheaf state.logic.1

theorem init_harmonicCacheCorrect {R S : Type} [SelectorMath S] [IntervalLog S]
    (matrix : LogicMatrixConfig) : (init (R := R) (S := S) matrix).harmonicCacheCorrect := rfl

/-- The audio percentile selector always finds its clamped rank in the
coherent cache owned by the sequencer. -/
theorem NonagonState.percentile_hasRank {R S : Type} [SelectorMath S] [IntervalLog S]
    (state : NonagonState R S) (correct : state.harmonicCacheCorrect) (lens : Lens)
    (slice : TimeSlice) (rank : Nat → Nat) :
    let sheaf := state.logic.2
    let matching := ((List.finRange 64).map sheaf.pitchOrder.get).filter
      (fun i => canonicalize lens ⟨i⟩ == canonicalize lens slice)
    ∃ valid : min (rank (classSize lens)) (classSize lens - 1) < matching.length,
      rankedSection sheaf lens slice rank =
        sheaf.entries.get (matching[min (rank (classSize lens)) (classSize lens - 1)]'valid) := by
  apply rankedSection_hasRank
  change state.logic.2 = evaluateSheaf state.logic.1 at correct
  rw [correct]
  exact (pitchOrder_correct _).1

private theorem process_logic {R S : Type} [SelectorMath S] [IntervalLog S]
    [IntCast R] [NatCast R] [Add R] [Sub R] [Div R] [OfNat R 0] [OfNat R 1] [OfNat R 2]
    [LE R] [LT R] [DecidableLE R] [DecidableLT R]
    (settings : NonagonSettings S) (anyChange : Bool) (change : TimeChange)
    (sample : SampleTime R) (state : NonagonState R S) :
    ((process settings anyChange change sample).run state).2.logic =
      if anyChange then ((updateConfig settings.matrix sample.transportRunning change.ticked).run state.logic).2
      else state.logic := by
  cases anyChange <;> rfl

theorem process_harmonicCacheCorrect {R S : Type} [SelectorMath S] [IntervalLog S]
    [IntCast R] [NatCast R] [Add R] [Sub R] [Div R] [OfNat R 0] [OfNat R 1] [OfNat R 2]
    [LE R] [LT R] [DecidableLE R] [DecidableLT R]
    (settings : NonagonSettings S) (anyChange : Bool) (change : TimeChange)
    (sample : SampleTime R) (state : NonagonState R S) (correct : state.harmonicCacheCorrect) :
    ((process settings anyChange change sample).run state).2.harmonicCacheCorrect := by
  unfold NonagonState.harmonicCacheCorrect at correct ⊢
  rw [process_logic]
  cases anyChange with
  | false => exact correct
  | true =>
    have update := updateConfig_matches_evaluate settings.matrix sample.transportRunning
      change.ticked state.logic.1 state.logic.2 correct
    change (((updateConfig settings.matrix sample.transportRunning change.ticked).run state.logic).2).2 =
      evaluateSheaf (((updateConfig settings.matrix sample.transportRunning change.ticked).run state.logic).2).1
    rw [← Prod.eta state.logic, update]

theorem NonagonState.harmonicCache_logCorrect {R : Type} (state : NonagonState R ℝ)
    (correct : state.harmonicCacheCorrect) (i : Fin 64) :
    (state.logic.2.entries.get i).value.logCorrect := by
  change state.logic.2 = evaluateSheaf state.logic.1 at correct
  rw [correct]
  exact evaluateSheaf_logCorrect state.logic.1 i

theorem init_heldNote_logCorrect {R : Type} (matrix : LogicMatrixConfig) (voice : Voice) :
    ((init (R := R) (S := ℝ) matrix).heldNote voice).logCorrect := Pitch.unison_logCorrect

theorem process_heldNote_logCorrect {R : Type}
    [IntCast R] [NatCast R] [Add R] [Sub R] [Div R] [OfNat R 0] [OfNat R 1] [OfNat R 2]
    [LE R] [LT R] [DecidableLE R] [DecidableLT R]
    (settings : NonagonSettings ℝ) (anyChange : Bool) (change : TimeChange)
    (sample : SampleTime R) (state : NonagonState R ℝ) (cache : state.harmonicCacheCorrect)
    (voice : Voice) (held : (state.heldNote voice).logCorrect) :
    (((process settings anyChange change sample).run state).2.heldNote voice).logCorrect := by
  cases anyChange with
  | false => exact held
  | true =>
    let accepted := { state with logic :=
      ((updateConfig settings.matrix sample.transportRunning change.ticked).run state.logic).2 }
    have acceptedCache : accepted.harmonicCacheCorrect :=
      process_harmonicCacheCorrect settings true change sample state cache
    let config := accepted.evaluationConfig settings change.time
    let widths := Vector.ofFn (voiceCellWidth config)
    let crossings := Vector.ofFn fun trio =>
      if sample.clockRunning then change.travel.bind (voiceCellCrossing (widths.get trio)) else none
    have covered (trio : Trio) : (widths.get trio).val ≤ (config.time.period globalLoop).val := by
      rw [show widths.get trio = voiceCellWidth config trio from Vector.getElem_ofFn trio.isLt]
      exact config.time.cellWidth_le_globalPeriod _
    have correct (i : Fin 64) : (config.harmonic.entries.get i).value.logCorrect :=
      accepted.harmonicCache_logCorrect acceptedCache i
    let forward := change.travel.any fun travel => travel.previous.val < travel.current.val
    let noNotes := Vector.ofFn fun _ : Voice => (none : Option (VoiceNote ℝ))
    let noForward := Vector.ofFn fun _ : Voice => false
    let noBackward := Vector.ofFn fun _ : Trio => (none : Option (GlobalTick × TriggerOutput))
    let updates := if sample.transportRunning && sample.clockRunning then
      match change.travel with
      | none => noNotes
      | some travel => if forward then (forwardNotes config settings change travel crossings.get).1
          else (backwardChange config settings widths covered crossings).1
      else noNotes
    have heldAt : (((process settings true change sample).run state).2.heldNote voice) =
        (updates.get voice).getD (state.heldNote voice) := by
      change (Vector.ofFn fun voice => ((if sample.transportRunning && sample.clockRunning then
        match change.travel with
        | none => (noNotes, noForward, noBackward)
        | some travel => if forward then
            let result := forwardNotes config settings change travel crossings.get
            (result.1, result.2, noBackward)
          else
            let result := backwardChange config settings widths covered crossings
            (result.1, noForward, result.2)
        else (noNotes, noForward, noBackward)).1.get
          voice).getD (state.heldNote voice)).get voice = _
      rw [show ∀ (f : Voice → VoiceNote ℝ), (Vector.ofFn f).get voice = f voice from
        fun _ => Vector.getElem_ofFn voice.isLt]
      unfold updates
      split
      · split
        · rfl
        · split <;> rfl
      · rfl
    rw [heldAt]
    cases pitch : updates.get voice with
    | none => exact held
    | some note =>
      change note.logCorrect
      have empty : noNotes.get voice = none := Vector.getElem_ofFn voice.isLt
      unfold updates at pitch
      split at pitch
      · split at pitch
        · rw [empty] at pitch
          contradiction
        · split at pitch
          · exact forwardNotes_logCorrect config settings change _ _ correct voice note pitch
          · exact backwardChange_logCorrect config settings widths covered crossings correct voice note pitch
      · rw [empty] at pitch
        contradiction

end Nonagon
