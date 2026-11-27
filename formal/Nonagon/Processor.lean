import DSP.StateFocus
import Nonagon.AHDController
import Nonagon.LogicMatrix
import Mathlib.Data.Rat.Floor
import Mathlib.Tactic.Linarith

namespace Nonagon

structure NonagonSettings where
  matrix : LogicMatrixConfig
  arp : ArpConfig Rat
  routing : TriggerConfig
  octaveOffset : Voice → Int

structure TickSpan where
  previous : GlobalTick
  current : GlobalTick

structure TimeChange where
  time : TimeConfig
  currentTick : GlobalTick
  /-- The earlier position in the same accepted grid. A refresh or stop can omit it. -/
  previousTick : Option GlobalTick
  rebased : Bool

def TimeChange.travel (change : TimeChange) : Option TickSpan :=
  change.previousTick.map fun previous => ⟨previous, change.currentTick⟩

def TimeChange.ticked (change : TimeChange) (loop : Loop) : Bool :=
  let period : Int := (change.time.period loop).val
  change.previousTick.any fun previous => previous / period != change.currentTick / period

/-- Startup enters tick zero. The sample's phase delta is supplied separately. -/
def TimeChange.startup (time : TimeConfig) : TimeChange := ⟨time, 0, some (-1), false⟩

/-- Startup presents the same tick-zero boundary to every loop on the accepted grid. -/
theorem TimeChange.startup_spec (time : TimeConfig) :
    (startup time).travel = some ⟨-1, 0⟩ ∧ ∀ loop, (startup time).ticked loop = true := by
  refine ⟨rfl, ?_⟩
  intro loop
  have positive : (0 : Int) < (time.period loop).val := by
    exact_mod_cast (time.period loop).property
  have beforeZero := (Int.ediv_lt_iff_lt_mul positive).mpr (by simp : (-1 : Int) < 0 * _)
  simp [startup, ticked, ne_of_lt beforeZero]

structure SampleTime (R : Type) where
  modulatedPhase : R
  deltas : PhaseDeltas R
  transportRunning : Bool
  /-- The clock may still run while an open gate keeps it alive after transport stops. -/
  clockRunning : Bool

structure VoiceNote where
  pitch : SectionWithValue Rat
  octave : Int
  sourceVoice : Voice

def VoiceNote.voltsPerOctave (note : VoiceNote) : Rat := note.pitch.value + (note.octave : Rat)

def VoiceNote.timbre (note : VoiceNote) (axis : Fin 3) : Rat :=
  let entry := note.pitch.selectedSection
  ((entry.high axis).toNat : Rat) / ((entry.total axis).toNat : Rat)

structure NonagonState (R : Type) where
  tuning : AccumulatorInterval → Rat
  logic : LogicMatrixConfig × HarmonicSheaf Rat
  heldNote : Voice → VoiceNote
  gateBounds : GateBounds R

inductive CellDirection where
  | forward | backward
  deriving DecidableEq

/-- The crossed boundary in the accepted grid. Kept on the Nonagon side of the AHD query. -/
structure VoiceCellCrossing where
  tick : GlobalTick
  direction : CellDirection

structure NonagonChange (R : Type) where
  events : Trio → AHDEvents R 3
  noteStarted : Voice → Bool
  crossings : Trio → Option VoiceCellCrossing
  rowGates : Fin 6 → Bool
  rebased : Bool

structure NonagonOutput (R : Type) where
  heldNote : Voice → VoiceNote
  noteStarted : Voice → Bool
  gate : Voice → Bool
  ahd : Trio → AHDControl R 3

def NonagonOutput.anyGate {R : Type} (output : NonagonOutput R) : Bool :=
  (List.finRange 9).any output.gate

def init {R : Type} (tuning : AccumulatorInterval → Rat) (matrix : LogicMatrixConfig) :
    NonagonState R :=
  { tuning
    logic := (matrix, evaluateSheafWith tuning matrix)
    heldNote := fun voice => ⟨⟨.empty, 0⟩, 0, voice⟩
    gateBounds := fun _ => none }

def NonagonState.evaluationConfig {R : Type} (state : NonagonState R)
    (settings : NonagonSettings) (time : TimeConfig) : NonagonConfig Rat :=
  ⟨time, settings.arp, state.logic.2⟩

/-- Returns the boundary entering the destination cell. Under the small phase-step
contract it is the only crossed boundary of this voice grid. -/
def voiceCellCrossing (width : PeriodTicks) (travel : TickSpan) : Option VoiceCellCrossing :=
  let ticks : Int := width.val
  let previous := travel.previous / ticks
  let current := travel.current / ticks
  if previous < current then some ⟨current * ticks, .forward⟩
  else if current < previous then some ⟨(current + 1) * ticks, .backward⟩
  else none

variable {R : Type} [Field R] [LinearOrder R] [FloorRing R]

/-- Tick coordinates for actual travel in one accepted grid. -/
def TickSpan.betweenPhases (time : TimeConfig) (previous current : R) : TickSpan :=
  let period : R := (time.period globalLoop).val
  ⟨Int.floor (previous * period), Int.floor (current * period)⟩

/-- Convert both phase endpoints with the accepted grid, including on a rebase. -/
def TimeChange.betweenPhases (time : TimeConfig) (previous current : R) (rebased : Bool) :
    TimeChange :=
  let travel := TickSpan.betweenPhases time previous current
  ⟨time, travel.current, some travel.previous, rebased⟩

/-- Clock contract for ordinary travel and topology changes. The accepted grid
determines both endpoints and each loop's phase-based crossing decision. -/
def TimeChange.MatchesAcceptedGrid (change : TimeChange) (accepted : TimeConfig)
    (previous current : R) : Prop :=
  let ticks : R := (accepted.period globalLoop).val
  change.time = accepted ∧
    change.previousTick = some (Int.floor (previous * ticks)) ∧
    change.currentTick = Int.floor (current * ticks) ∧
    ∀ loop,
      let width := phaseAtTick accepted ((accepted.period loop).val : Int)
      change.ticked loop = true ↔ Int.floor (previous / width) ≠ Int.floor (current / width)

theorem TimeChange.betweenPhases_spec [IsStrictOrderedRing R] (accepted : TimeConfig)
    (previous current : R) (rebased : Bool) :
    (betweenPhases accepted previous current rebased).MatchesAcceptedGrid accepted previous current := by
  refine ⟨rfl, rfl, rfl, ?_⟩
  intro loop
  simp [betweenPhases, TickSpan.betweenPhases, ticked, phaseAtTick, div_div_eq_mul_div,
    Int.floor_div_natCast]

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
    let travel := TickSpan.betweenPhases time previous current
    let width : Int := time.globalCellWidth.val
    |travel.current / width - travel.previous / width| ≤ 1 := by
  let width : R := phaseAtTick time (time.globalCellWidth.val : Int)
  have width_pos : 0 < width := by
    exact div_pos (by exact_mod_cast time.globalCellWidth.property)
      (by exact_mod_cast (time.period globalLoop).property)
  have distance := phaseStep_cell_distance width previous current width_pos step
  simpa only [TickSpan.betweenPhases, width, phaseAtTick, Int.cast_natCast,
    div_div_eq_mul_div, Int.floor_div_natCast] using distance

private theorem voiceCellCrossing_spec (width : PeriodTicks) (travel : TickSpan)
    (edge : VoiceCellCrossing) (crossed : voiceCellCrossing width travel = some edge) :
    min travel.previous travel.current < edge.tick ∧ edge.tick ≤ max travel.previous travel.current ∧
      (width.val : Int) ∣ edge.tick := by
  let w : Int := width.val
  have wpos : 0 < w := by
    change 0 < (width.val : Int)
    exact_mod_cast width.property
  change (if travel.previous / w < travel.current / w then
      some ⟨travel.current / w * w, CellDirection.forward⟩
    else if travel.current / w < travel.previous / w then
      some ⟨(travel.current / w + 1) * w, CellDirection.backward⟩
    else none) = some edge at crossed
  split at crossed
  · rename_i forward
    obtain rfl := (Option.some.inj crossed).symm
    have low : travel.previous < (travel.previous / w + 1) * w :=
      (Int.ediv_lt_iff_lt_mul wpos).mp (by omega)
    have ordered := Int.mul_le_mul_of_nonneg_right (Int.add_one_le_iff.mpr forward) wpos.le
    have lower := low.trans_le ordered
    have high := Int.ediv_mul_le travel.current wpos.ne'
    have order := lower.le.trans high
    rw [min_eq_left order, max_eq_right order]
    exact ⟨lower, high, dvd_mul_left _ _⟩
  · split at crossed
    · rename_i backward
      obtain rfl := (Option.some.inj crossed).symm
      have low : travel.current < (travel.current / w + 1) * w :=
        (Int.ediv_lt_iff_lt_mul wpos).mp (by omega)
      have ordered := Int.mul_le_mul_of_nonneg_right (Int.add_one_le_iff.mpr backward) wpos.le
      have high := Int.ediv_mul_le travel.previous wpos.ne'
      have upper := ordered.trans high
      have order := low.le.trans upper
      rw [min_eq_right order, max_eq_left order]
      exact ⟨low, upper, dvd_mul_left _ _⟩
    · contradiction

/-- Under the common phase bound, any trio crossings belong to one musical tick. -/
theorem smallPhaseStep_crossings_agree [IsStrictOrderedRing R] {P : Type}
    (config : NonagonConfig P) (previous current : R)
    (step : smallPhaseStep config.time (current - previous)) (first second : Trio)
    (firstEdge secondEdge : VoiceCellCrossing)
    (firstCrossed : voiceCellCrossing (voiceCellWidth config first)
      (TickSpan.betweenPhases config.time previous current) = some firstEdge)
    (secondCrossed : voiceCellCrossing (voiceCellWidth config second)
      (TickSpan.betweenPhases config.time previous current) = some secondEdge) :
    firstEdge.tick = secondEdge.tick := by
  let travel := TickSpan.betweenPhases config.time previous current
  let w : Int := config.time.globalCellWidth.val
  have wpos : 0 < w := by
    change 0 < (config.time.globalCellWidth.val : Int)
    exact_mod_cast config.time.globalCellWidth.property
  have distance : |travel.current / w - travel.previous / w| ≤ 1 :=
    smallPhaseStep_cell_distance config.time previous current step
  have locate (trio : Trio) (edge : VoiceCellCrossing)
      (crossed : voiceCellCrossing (voiceCellWidth config trio) travel = some edge) :
      min travel.previous travel.current / w < edge.tick / w ∧
        edge.tick / w ≤ max travel.previous travel.current / w ∧ w ∣ edge.tick := by
    obtain ⟨low, high, aligned⟩ := voiceCellCrossing_spec _ _ _ crossed
    have common : w ∣ edge.tick := (Int.ofNat_dvd.mpr
      (globalCellWidth_dvd_voiceCellWidth config trio)).trans aligned
    refine ⟨?_, Int.ediv_le_ediv wpos high, common⟩
    apply (Int.ediv_lt_iff_lt_mul wpos).mpr
    simpa only [Int.ediv_mul_cancel common] using low
  obtain ⟨firstLo, firstHi, firstAligned⟩ := locate first firstEdge firstCrossed
  obtain ⟨secondLo, secondHi, secondAligned⟩ := locate second secondEdge secondCrossed
  have unique (lo hi a b : Int) (span : hi ≤ lo + 1) (aLo : lo < a) (aHi : a ≤ hi)
      (bLo : lo < b) (bHi : b ≤ hi) : a = b := by omega
  have equal : firstEdge.tick / w = secondEdge.tick / w := by
    rcases le_total travel.previous travel.current with forward | backward
    · simp only [min_eq_left forward, max_eq_right forward] at firstLo firstHi secondLo secondHi
      have span := sub_le_iff_le_add.mp (abs_le.mp distance).2
      rw [add_comm] at span
      exact unique _ _ _ _ span firstLo firstHi secondLo secondHi
    · simp only [min_eq_right backward, max_eq_left backward] at firstLo firstHi secondLo secondHi
      rw [abs_sub_comm] at distance
      have span := sub_le_iff_le_add.mp (abs_le.mp distance).2
      rw [add_comm] at span
      exact unique _ _ _ _ span firstLo firstHi secondLo secondHi
  calc
    firstEdge.tick = (firstEdge.tick / w) * w := (Int.ediv_mul_cancel firstAligned).symm
    _ = (secondEdge.tick / w) * w := by rw [equal]
    _ = secondEdge.tick := Int.ediv_mul_cancel secondAligned

/-- Evaluate the routed forward trigger nearest a phase offset from the crossed boundary. -/
def hasForwardTrigger (config : NonagonConfig Rat) (routing : TriggerConfig)
    (crossing : VoiceCellCrossing) (voice : Voice) (phaseOffset : R) : Bool :=
  let ticks := (voiceCellWidth config (trioOf voice)).val
  let width : R := phaseAtTick config.time (ticks : Int)
  let cell := Int.floor (phaseOffset / width + 1 / 2)
  forwardFiresAt config routing voice (crossing.tick + cell * (ticks : Int))

/-- AHD supplies the nominal duration from the hypothesized trigger to the stage
endpoint. Nonagon queries the single candidate in the entered cell and returns
the endpoint as signed phase relative to the crossed boundary. -/
def recoveryEndpoint (config : NonagonConfig Rat) (routing : TriggerConfig)
    (crossing : VoiceCellCrossing) (voice : Voice) (direction : CellDirection)
    (duration : R) : Option R :=
  let ticks := (voiceCellWidth config (trioOf voice)).val
  let width : R := phaseAtTick config.time (ticks : Int)
  let lower : R := if crossing.direction = .forward then 0 else -1
  let cell := match direction with
    | .forward => Int.ceil (lower - duration / width)
    | .backward => Int.floor (lower + 1 - duration / width)
  let tick := crossing.tick + cell * (ticks : Int)
  if forwardFiresAt config routing voice tick then some ((cell : R) * width + duration)
  else none

private def noteAt (settings : NonagonSettings) (voice source : Voice) (point : VoicePoint Rat) :
    VoiceNote :=
  ⟨point.pitch, settings.octaveOffset voice, source⟩

private def forwardNotes (config : NonagonConfig Rat) (settings : NonagonSettings)
    (change : TimeChange) (travel : TickSpan) (crossings : Trio → Option VoiceCellCrossing) :
    Voice → Option VoiceNote :=
  let previous := Vector.ofFn fun voice => voicePoint config voice travel.previous
  let current := Vector.ofFn fun voice => voicePoint config voice travel.current
  let input := triggerInputFromVoicePoints config true change.ticked previous.get current.get
  let routed := processTriggers settings.routing input
  fun voice =>
    if routed.fires voice && (crossings (trioOf voice)).isSome then
      let source := routed.sourceVoice voice
      some (noteAt settings voice source (current.get source))
    else none

private def backwardNotes (config : NonagonConfig Rat) (settings : NonagonSettings)
    (crossings : Trio → Option VoiceCellCrossing) : Voice → Option VoiceNote :=
  let routed := Vector.ofFn fun trio => (crossings trio).map fun crossing =>
    (crossing.tick, forwardTriggersAt config settings.routing crossing.tick)
  fun voice => do
    let (boundary, output) ← routed.get (trioOf voice)
    if output.fires voice then
      let source := output.sourceVoice voice
      some (noteAt settings voice source (voicePoint config source (boundary - 1)))
    else none

private def halfCellGate (time : TimeConfig) (width : PeriodTicks) (tick : GlobalTick) :
    HalfCellGate R :=
  let start := phaseAtTick time tick
  ⟨start, start + phaseAtTick time (width.val : Int) / 2⟩

/-- Accept settings and publish the events belonging to this sample. -/
def process (settings : NonagonSettings) (change : TimeChange) (sample : SampleTime R) :
    StateM (NonagonState R) (NonagonChange R) := do
  let tuning := (← get).tuning
  DSP.focus (·.logic) (fun s logic => { s with logic })
    (updateConfigWith tuning settings.matrix sample.transportRunning change.ticked)
  let state ← get
  let config := state.evaluationConfig settings change.time
  let widths := Vector.ofFn (voiceCellWidth config)
  let crossings := Vector.ofFn fun trio =>
    if sample.clockRunning then change.travel.bind (voiceCellCrossing (widths.get trio)) else none
  let forward := change.travel.any fun travel => travel.previous < travel.current
  let noteAtChange :=
    if sample.transportRunning && sample.clockRunning then
      match change.travel with
      | none => fun _ => none
      | some travel => if forward then forwardNotes config settings change travel crossings.get
        else backwardNotes config settings crossings.get
    else fun _ => none
  let updates := Vector.ofFn noteAtChange
  let backwardsGateSource := Vector.ofFn fun trio => do
    let crossing ← crossings.get trio
    if sample.transportRunning && crossing.direction == CellDirection.backward then
      let tick := crossing.tick - ((widths.get trio).val : Int)
      some (tick, forwardTriggersAt config settings.routing tick)
    else none
  let bounds := Vector.ofFn fun (voice : Voice) =>
    let trio := trioOf voice
    if !sample.clockRunning then none
    else match backwardsGateSource.get trio with
    | some (tick, routed) =>
      if routed.fires voice then some (halfCellGate config.time (widths.get trio) tick) else none
    | none =>
      if forward && (updates.get voice).isSome then
        (crossings.get trio).map fun (edge : VoiceCellCrossing) =>
          halfCellGate config.time (widths.get trio) edge.tick
      else state.gateBounds voice
  let held := Vector.ofFn fun voice => (updates.get voice).getD (state.heldNote voice)
  set { state with heldNote := held.get, gateBounds := bounds.get }
  let slice := timeSliceAt change.time change.currentTick
  return {
    events := fun trio =>
      let trigger := fun lane => forward && (updates.get (voiceInTrio trio lane)).isSome
      { trigger
        release := fun _ => false
        holdFactor := if (List.finRange 3).any trigger then
          phaseAtTick change.time ((widths.get trio).val : Int) else 1
        voiceCellCrossed := (crossings.get trio).isSome }
    noteStarted := fun voice => (updates.get voice).isSome
    crossings := crossings.get
    rowGates := fun row => ((state.logic.1.operations row).evaluate slice).any Prod.snd
    rebased := change.rebased }

/-- Project the outputs and attach this sample's phase deltas. An absent change
packet produces no note, trigger, or crossing pulse. -/
def processSample (state : NonagonState R) (sample : SampleTime R) (muted : Voice → Bool)
    (change : Option (NonagonChange R)) : NonagonOutput R :=
  let gates := Vector.ofFn fun voice =>
    sample.clockRunning && (state.gateBounds voice).any (·.contains sample.modulatedPhase)
  { heldNote := state.heldNote
    noteStarted := fun voice => change.any (·.noteStarted voice)
    gate := gates.get
    ahd := fun trio =>
      let release := fun lane =>
        let voice := voiceInTrio trio lane
        !sample.clockRunning || (!gates.get voice && (!sample.transportRunning || muted voice))
      let events := (change.map (·.events trio)).getD ⟨fun _ => false, fun _ => false, 1, false⟩
      ({ events with release := fun lane => events.release lane || release lane } : AHDEvents R 3)
        |>.withDeltas sample.deltas }

omit [FloorRing R] in
/-- A stopped clock exposes closed gates and discards the intervals before the next start. -/
theorem clockStopped_spec (settings : NonagonSettings) (change : TimeChange) (sample : SampleTime R)
    (state : NonagonState R) (packet : Option (NonagonChange R))
    (h : sample.clockRunning = false) (voice : Voice) :
    (processSample state sample settings.routing.muted packet).gate voice = false ∧
      ((process settings change sample).run state).2.gateBounds voice = none := by
  constructor
  · simp [processSample, h, Vector.get]
  · simp [process, h, DSP.focus, StateT.run_bind]
    change (Vector.ofFn fun _ : Voice => (none : Option (HalfCellGate R))).get voice = none
    simp [Vector.get]

end Nonagon
