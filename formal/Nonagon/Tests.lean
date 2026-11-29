import Nonagon.LogicMatrix
import Nonagon.MelodyView
import Nonagon.Trigger
import Nonagon.Runtime
import Mathlib.Data.Rat.Floor
import Mathlib.Algebra.Order.Archimedean.Real.Basic

namespace Nonagon

private def clockTick {history : Nat} (value : Int)
    (fits : -(2 ^ 63 : Int) + (history : Int) ≤ value ∧ value < 2 ^ 63 := by decide +kernel) :
    ClockTick history :=
  ⟨value, fits⟩

private def testTime : TimeConfig where
  period := fun loop => if loop == globalLoop then ⟨6, by decide⟩ else ⟨1, by decide⟩
  rhythm := fun loop =>
    ⟨⟨⟨2, by decide⟩, (· == 0)⟩, if loop == 0 then some globalLoop else none⟩

private def testArp : ArpConfig Float where
  settings := fun _ =>
    { offset := 1 / 4, interval := 1 / 8, pageInterval := 0, min := 0, max := 4
      invert := false, retro := false, cycle := false
      rhythm := ⟨⟨4, by decide⟩, fun slot => slot == 2 || slot == 7⟩ }
  clock := fun _ => some 0
  reset := fun _ => some globalLoop

private def atOctave (octave : Fin 12) : PitchProduct Float 6 :=
  ⟨(Pitch.unison (R := Float)).fraction, octave, 0⟩

private def testHarmonic : HarmonicSheaf (PitchProduct Float 6) :=
  let entries := Vector.ofFn fun i =>
    let octave : Fin 12 := ⟨i.val % 2 + 1, by omega⟩
    ⟨⟨fun axis => if axis == 0 then UInt8.ofNat octave.val else 0, fun _ => UInt8.ofNat i.val⟩,
      atOctave octave⟩
  ⟨entries, (fun _ => ⟨62, .lowest, .closest⟩), pitchOrder entries⟩

private def testConfig : NonagonConfig Float := ⟨testTime, testArp, testHarmonic⟩

-- At the leading rest, the preceding enabled slot belongs to the previous reset.
#guard (forwardCoordinates (testArp.settings 0) (clockPoint ⟨1, by decide⟩ (some ⟨6, by decide⟩) (clockTick 0))).rhythmSlot == 2
#guard motiveAt testConfig 0 (ClockTick.forQuery (-6)) (melodies testConfig 0 (-6)).time.clock == (-2, 0)

-- The base selection shifts the target before the main chooser runs.
#guard (melodies testConfig 0 0).choice == 1
#guard (melodies testConfig 0 0).pitch.value.octave == 2

-- Midpoints use the higher actual pitch, including after circular octave placement.
#guard let low : SectionWithValue (Pitch Float) := ⟨.empty, .unison⟩
  let high : SectionWithValue (Pitch Float) := ⟨.empty, { Pitch.unison with octave := 1 }⟩
  (nearerSection (1 / 2 : Float) low high).value.octave == 1 &&
    (liftClosest (1 / 2 : Float) low).value.octave == 1

-- Different interval paths compare equal when their exact frequency ratios agree.
#guard let fifth := AccumulatorInterval.perfectFifth.pitch (R := Float)
  let fourth := AccumulatorInterval.perfectFourth.pitch (R := Float)
  let unison := AccumulatorInterval.off.pitch (R := Float)
  let pair := fifth.mul fourth (by decide)
  let fillers := unison.mul unison (by decide)
  let pitch := ((pair.mul fillers (by decide)).mul fillers (by decide)).toPitch
  pitch.same { Pitch.unison with octave := 1 } && pitch.fractionOctaves == 0

-- Rounding in the stored coordinate cannot move an equal-ratio candidate ahead.
#guard
  let best : SectionWithValue (Pitch Float) := ⟨.empty, .unison⟩
  let next := { best with
    selectedSection := { best.selectedSection with high := fun _ => 1 }
    value := { best.value with fractionOctaves := 0.000000000000001 } }
  (nearerSection (0.01 : Float) best next).selectedSection.high 0 == 0

private def disabledClock : NonagonConfig Float :=
  { testConfig with arp := { testArp with clock := fun _ => none } }

#guard (melodies disabledClock 0 (-1)).time.clockPosition == 0
#guard !(melodies disabledClock 0 (-1)).time.timeSlice.getLsb 0
#guard (melodies disabledClock 0 (-1)).choice == 1

-- Retro uses the enabled slots in storage even when the active length is shorter.
#guard choiceValue { testArp.settings 0 with retro := true } ⟨0, by decide⟩ 0 == 2

-- Equal pitches retain both ranks and their sections across an octave boundary.
private def tiedPercentile : SectionWithValue (Pitch Float) :=
  let entries := Vector.ofFn fun i => { testHarmonic.entries.get i with value := atOctave 0 }
  chooseStrategy { testHarmonic with entries, pitchOrder := pitchOrder entries }
    62 0 .percentile (-1 / 2 : Float)

#guard tiedPercentile.selectedSection.total 0 == 1 && tiedPercentile.value.octave == -1

-- A cached global order restricts to the stable order of each lens class.
#guard let entries : Vector (SectionWithValue Nat) 64 :=
    Vector.ofFn (fun i => ⟨⟨fun _ => 0, fun _ => UInt8.ofNat i.val⟩, (63 - i.val) % 5⟩)
  let order := pitchOrderWith entries (fun a b => decide (a < b)) (by simp)
  let sheaf : HarmonicSheaf Nat := ⟨entries, testHarmonic.chooser, order⟩
  let slice : TimeSlice := 42
  let lens : Lens := 32
  let candidates := (List.finRange 64).filter fun i => canonicalize lens ⟨i⟩ == canonicalize lens slice
  let reference := (candidates.map sheaf.entries.get).mergeSort (fun a b => a.value ≤ b.value)
  [0, 7, 15, 23, 31].all fun index =>
    let actual := rankedSection sheaf lens slice (fun _ => index)
    (reference[index]?.map (·.selectedSection.total 0)) == some (actual.selectedSection.total 0)

-- Sharing preserves individual voice points even when only two trios share a reset.
#guard
  let arp := { testArp with reset := fun trio => if trio == 2 then none else some globalLoop }
  let config := { testConfig with arp }
  ([-7, -1, 0, 3, 8, 17] : List Int).all fun value =>
    let tick := ClockTick.forQuery value
    let points := voicePointsAt config tick
    (List.finRange 9).all fun voice =>
      let shared := points.get voice
      let single := voicePoint config voice tick
      shared.time.timeSlice == single.time.timeSlice &&
        shared.time.clockPosition == single.time.clockPosition &&
        shared.time.resetCycleCount == single.time.resetCycleCount &&
        shared.choice == single.choice && shared.pitch.value.same single.pitch.value &&
        (List.finRange 3).all (fun axis => shared.pitch.selectedSection.total axis ==
          single.pitch.selectedSection.total axis)

-- The reset truncates the arp rhythm, so the aligned view uses the reset period.
#guard (viewPeriod testTime testArp 1 (· == 0)).map Subtype.val == some 6
#guard let period := viewPeriod testTime testArp 1 (· == 0)
  windowAt ⟨-1, by decide⟩ period == ⟨-6, 0, period⟩
#guard (sampleWindow (melodies testConfig 0) ⟨-2, 3⟩).map (·.time.tick) == #[-2, -1, 0]
#guard windowAt ⟨-1, by decide⟩ none == ⟨-129, 127, none⟩

private def pagedArp : ArpConfig Float :=
  { testArp with
    reset := fun _ => none
    settings := fun voice => { testArp.settings voice with pageInterval := 1 } }

-- A page interval without a reset drops the arp contribution to the view period.
#guard (arpPeriod testTime pagedArp (· == 0)).isNone
#guard (viewPeriod testTime pagedArp 1 (· == 0)).map Subtype.val == some 2

#guard let playhead := playheadAt testTime (-1 / 4 : Rat)
  playhead.tick == -2 && playhead.fraction == 1 / 2

noncomputable example (config : NonagonConfig ℝ) : Voice → GlobalTick → VoicePoint ℝ :=
  melodies config

private def testMatrix : LogicMatrixConfig where
  operations := fun row =>
    match row.val with
    | 0 => ⟨fun bit => if bit == 0 then .normal else if bit == 1 then .inverted else .muted,
        fun count => count == 0 || count == 2, 0⟩
    | 1 => ⟨fun bit => if bit == 5 then .normal else .muted, (· == 1), 0⟩
    | 3 => ⟨fun _ => .normal, (· == 6), 1⟩
    | 4 => ⟨fun bit => if bit == 3 then .inverted else .muted, (· == 0), 2⟩
    | _ => ⟨fun _ => .muted, (· == 0), 0⟩
  intervals := fun axis => if axis == 0 then .octave else if axis == 1 then .off else .perfectFifth
  laneChooser := fun lane => ⟨if lane == 0 then 63 else 42, .none, .lowest⟩

private def matrixSheaf := evaluateSheaf (R := Float) testMatrix

-- The grid follows the clock through rests and resets, including when the arp choice holds.
#guard let state : NonagonState Float Float := init testMatrix
  let slot := fun tick => (Runtime.indicators ⟨testTime, testArp, state, tick⟩).arpSlots 0
  slot (clockTick 2) == some 2 && slot (clockTick 3) == some 3 && slot (clockTick 6) == some 0

-- Check all slices for inverted inputs, shared targets, empty rows, and both RHS endpoints.
#guard (List.finRange 64).all fun i =>
  let slice : TimeSlice := ⟨i⟩
  let entry := (matrixSheaf.entries.get i).selectedSection
  let high₀ : UInt8 := (if slice.getLsb 0 != slice.getLsb 1 then 1 else 0) + (if slice.getLsb 5 then 1 else 0)
  entry.total 0 == 2 && entry.total 1 == 1 && entry.total 2 == 1 &&
    entry.high 0 == high₀ && entry.high 1 == (if slice == 63 then 1 else 0) &&
    entry.high 2 == (if slice.getLsb 3 then 1 else 0)

#guard (matrixSheaf.chooser 0).lens == 63 && (matrixSheaf.chooser 7).lens == 42
#guard let pitch := (melodies { testConfig with harmonic := matrixSheaf } 0 0).pitch.value
  pitch.octave == 1 && pitch.fraction.numerator * 2 == pitch.fraction.denominator * 3

example : AccumulatorInterval.off.volts = 0 := by
  have ratio : AccumulatorInterval.off.ratio = 1 := by decide +kernel
  simp [AccumulatorInterval.volts, ratio]

example : AccumulatorInterval.octave.volts = 1 := by
  have ratio : AccumulatorInterval.octave.ratio = 2 := by decide +kernel
  simp [AccumulatorInterval.volts, ratio, ne_of_gt (Real.log_pos (one_lt_two : (1 : ℝ) < 2))]

private def requestedMatrix : LogicMatrixConfig where
  operations := fun row =>
    if row == 0 then ⟨fun _ => .muted, fun _ => true, 1⟩
    else if row == 2 then ⟨fun _ => .muted, (· == 6), 2⟩
    else testMatrix.operations row
  intervals := fun axis => if axis == 1 then .octave else testMatrix.intervals axis
  laneChooser := fun lane => { testMatrix.laneChooser lane with lens := 0, strategy := .percentile }

-- Intervals and strategies apply immediately, while operation edits and lens bits wait for ticks.
#guard let (next, sheaf) := ((updateConfig requestedMatrix true (fun _ => false)).run
    (testMatrix, matrixSheaf)).2
  (next.operations 0).inputs 0 == .normal && (next.operations 0).target == 0 &&
    next.intervals 1 == .octave && (sheaf.chooser 0).strategy == .percentile && (sheaf.chooser 0).lens == 63

-- A tick accepts its own input and the row's RHS and target. A later tick can finish muting the row.
#guard let (next, sheaf) := ((updateConfig requestedMatrix true (· == 0)).run
    (testMatrix, matrixSheaf)).2
  let (_, laterSheaf) := ((updateConfig requestedMatrix true (· == 1)).run (next, sheaf)).2
  let row := next.operations 0
  row.inputs 0 == .muted && row.inputs 1 == .inverted && row.rhs 1 && row.target == 1 &&
    (sheaf.chooser 0).lens == 62 && (sheaf.entries.get 0).selectedSection.total 1 == 2 && (laterSheaf.entries.get 0).selectedSection.total 1 == 1

-- All loops ticking while running still leaves a fully muted row's metadata pending.
#guard let running := acceptConfig testMatrix requestedMatrix true (fun _ => true)
  let stopped := acceptConfig testMatrix requestedMatrix false (fun _ => false)
  (running.operations 2).target == 0 && (running.operations 2).rhs 0 &&
    (stopped.operations 2).target == 2 && (stopped.operations 2).rhs 6

-- A newly requested non-muted input makes an otherwise empty row eligible.
#guard let unmuted : LogicOperation := ⟨fun bit => if bit == 5 then .normal else .muted, (· == 6), 2⟩
  let operations := fun row => if row == 2 then unmuted else requestedMatrix.operations row
  let request := { requestedMatrix with operations }
  let next := acceptConfig testMatrix request true (· == 5)
  (next.operations 2).inputs 5 == .normal && (next.operations 2).target == 2 && (next.operations 2).rhs 6

-- Refresh choosers even when no operation or interval changes.
#guard let request := { requestedMatrix with intervals := testMatrix.intervals }
  let (_, sheaf) := ((updateConfig request true (fun _ => false)).run
    (testMatrix, matrixSheaf)).2
  (sheaf.chooser 0).strategy == .percentile && (sheaf.entries.get 63).selectedSection.total 0 == 2

-- A voice with neither a clock nor read bits stays quiet even if its supplied notes differ.
#guard let silent := { disabledClock with harmonic :=
    { testHarmonic with chooser := fun voice => { testHarmonic.chooser voice with lens := 0 } } }
  let current := voicePoint silent 0 (clockTick 0)
  let previous := { current with pitch := { current.pitch with value := { current.pitch.value with octave := current.pitch.value.octave + 1 } } }
  voiceTriggerInput silent 0 (fun _ => true) previous current == ⟨false, false⟩

-- A denominator-only change keeps the pitch trigger quiet on a read tick.
#guard let point := voicePoint disabledClock 0 (clockTick 0)
  let previous := { point with pitch := ⟨⟨fun _ => 0, fun _ => 4⟩, .unison⟩ }
  let current := { point with pitch := ⟨⟨fun _ => 0, fun _ => 3⟩, .unison⟩ }
  voiceTriggerInput disabledClock 0 (· == 1) previous current == ⟨false, false⟩ &&
    voiceTriggerInput disabledClock 0 (· == 0) previous current == ⟨false, false⟩

-- A clock tick can repeat a note, but a held note in a destination rest emits no sub-trigger.
#guard let clockOnly := { testConfig with harmonic :=
    { testHarmonic with chooser := fun voice => { testHarmonic.chooser voice with lens := 0 } } }
  let enabled := voicePoint clockOnly 0 (clockTick 2)
  let rest := voicePoint clockOnly 0 (clockTick 3)
  voiceTriggerInput clockOnly 0 (· == 0) enabled enabled == ⟨false, true⟩ &&
    voiceTriggerInput clockOnly 0 (· == 0) enabled rest == ⟨false, false⟩

-- An edit that changes the selection at both endpoints creates no across-tick pitch change.
#guard let changed := { disabledClock with harmonic := { testHarmonic with entries := Vector.ofFn fun i => { testHarmonic.entries.get i with value := atOctave 0 } } }
  !((voicePoint disabledClock 0 (clockTick 0)).pitch.value.same (voicePoint changed 0 (clockTick 0)).pitch.value) &&
    !((triggerInputAtTicks changed true (· != globalLoop) (clockTick 0) (clockTick 2)).voice 0).pitchChanged

private def testTriggerConfig : TriggerConfig where
  onPitchChange := fun _ => true
  onSubTrigger := fun _ => true
  muted := fun _ => false
  unisonMaster := fun _ => none
  interrupts := fun target source => (target == 1 && source == 0) || (target == 2 && source == 1)

private def testTriggerInput : TriggerInput :=
  ⟨true, Vector.ofFn fun voice => ⟨voice == 0 || voice == 6, voice == 3⟩⟩

-- An interrupted voice cannot interrupt a later voice, and a muted voice cannot interrupt.
#guard let ordinary := processTriggers testTriggerConfig testTriggerInput
  let muted := processTriggers { testTriggerConfig with muted := (· == 0) } testTriggerInput
  ordinary.requested 0 && !ordinary.requested 3 && ordinary.requested 6 &&
    muted.muted 0 && muted.requested 3 && !muted.requested 6

-- In unison, the master supplies the trigger source even with an intra-trio interrupt set.
#guard let config := { testTriggerConfig with
    unisonMaster := fun trio => if trio == 0 then some 2 else none
    interrupts := fun target source => target == source }
  let output := processTriggers config ⟨false, Vector.ofFn fun voice => ⟨voice == 2, false⟩⟩
  output.requested 0 && output.requested 1 && output.requested 2 &&
    output.sourceVoice 0 == 2 && !output.canStart

private def cellTest : NonagonConfig Float :=
  { testConfig with
    arp := { testArp with settings := fun voice =>
      { testArp.settings voice with rhythm := ⟨⟨1, by decide⟩, fun _ => true⟩ } }
    harmonic := { testHarmonic with chooser := fun _ => ⟨0, .none, .none⟩ } }

private def cellRouting : TriggerConfig :=
  { testTriggerConfig with onPitchChange := fun _ => false, muted := (· != 0) }

-- The shared grid can be finer than both trio grids, including loops neither trio reads.
#guard
  let periods : Loop → PeriodTicks := fun loop => match loop.val with
    | 0 => ⟨4, by decide⟩
    | 1 => ⟨6, by decide⟩
    | 2 => ⟨3, by decide⟩
    | _ => ⟨12, by decide⟩
  let clocks : Trio → Option Loop := fun trio => match trio.val with
    | 0 => some 0
    | 1 => some 1
    | _ => none
  let time := { testTime with period := periods }
  let config := { cellTest with time, arp := { cellTest.arp with clock := clocks } }
  let change := TimeChange.betweenPhases time (1 - 1 / 384 : Rat) (1 + 1 / 384) false
    (by decide +kernel)
    (by decide +kernel)
  let first := voiceCellWidth config 0
  let second := voiceCellWidth config 1
  letI : Decidable (smallPhaseStep time (1 / 192 : Rat)) := by
    unfold smallPhaseStep
    infer_instance
  time.globalCellWidth.val == 1 && first.val == 4 && second.val == 6 &&
    decide (smallPhaseStep time (1 / 192 : Rat)) &&
    (change.travel.bind (voiceCellCrossing first)).map (·.tick.val) == some 12 &&
    (change.travel.bind (voiceCellCrossing second)).map (·.tick.val) == some 12

private def processorMatrix : LogicMatrixConfig where
  operations := fun row =>
    ⟨fun loop => if row == 0 && loop == 0 then .normal else .muted, (· == 1), 0⟩
  intervals := fun _ => .octave
  laneChooser := fun _ => ⟨1, .none, .lowest⟩

private def processorSettings : NonagonSettings Float :=
  ⟨processorMatrix, cellTest.arp, cellRouting, fun _ => 0⟩

private def processorStart : NonagonState Rat Float := init processorMatrix

private def processorChange (previous current : ClockTick testTime.history) : TimeChange :=
  ⟨testTime, current, some previous, false⟩

private def afterForward : SampleTime Rat := ⟨65 / 192, ⟨1 / 96, 1 / 192⟩, true, true, false⟩
private def afterBackward : SampleTime Rat := ⟨63 / 192, ⟨-1 / 96, 1 / 192⟩, true, true, false⟩

-- Startup fires tick zero independently of the sample's phase delta.
#guard
  let start := TimeChange.startup testTime
  let sample : SampleTime Rat := ⟨0, ⟨0, 0⟩, true, true, true⟩
  let (output, _) := (process processorSettings true start sample).run processorStart
  (List.finRange 6).all start.ticked && output.change.any (·.noteStarted 0) &&
    (output.controls.ahd 0).events.trigger 0 &&
    (output.controls.ahd 0).deltas.deltaPhase == 0 && output.controls.gate 0

-- An expired gate is low while its interval is retained. A full stop clears the interval.
#guard
  let sample : SampleTime Rat := ⟨0, ⟨0, 0⟩, true, true, true⟩
  let start := TimeChange.startup testTime
  let (_, state) := (process processorSettings true start sample).run processorStart
  let afterGate := { sample with modulatedPhase := 1 / 12, transportRunning := false }
  let (tail, state) := (process processorSettings false start afterGate).run state
  let stopped := { sample with transportRunning := false, clockRunning := false }
  let (stop, cleared) := (process processorSettings true ⟨testTime, clockTick 0, none, false⟩ stopped).run state
  tail.change.isNone && !tail.controls.gate 0 && (tail.controls.ahd 0).events.release 0 &&
    (state.gateBounds 0).isSome && !stop.controls.gate 0 && (cleared.gateBounds 0).isNone

-- A muted request gets an indicator interval. A restart with no request
-- drops both old intervals even if the previous clock was still running.
#guard
  let start := TimeChange.startup testTime
  let sample : SampleTime Rat := ⟨1 / 192, ⟨1 / 192, 1 / 192⟩, true, true, true⟩
  let (_, playing) := (process processorSettings true start sample).run processorStart
  let muted := { processorSettings with routing.muted := fun _ => true }
  let (flash, restarted) := (process muted true start sample).run playing
  let quiet := { muted with
    routing.onSubTrigger := fun _ => false
    routing.onPitchChange := fun _ => false }
  let (silent, cleared) := (process quiet true start sample).run restarted
  (playing.gateBounds 0).isSome && flash.controls.preGate 0 && !flash.controls.gate 0 &&
    !(flash.controls.ahd 0).events.trigger 0 && (restarted.gateBounds 0).isNone &&
    !silent.controls.preGate 0 && (cleared.preGateBounds 0).isNone

-- A rebase uses the new periods for both conversion and crossing detection.
#guard
  let oldPeriods : Loop → PeriodTicks := fun loop =>
    if loop == 0 then ⟨1, by decide⟩ else ⟨4, by decide⟩
  let newPeriods : Loop → PeriodTicks := fun loop => match loop.val with
    | 0 => ⟨4, by decide⟩
    | 1 => ⟨1, by decide⟩
    | _ => ⟨8, by decide⟩
  let before : Rat := 1 / 4 - 1 / 1024
  let after : Rat := 1 / 4 + 1 / 1024
  let old := TimeChange.betweenPhases { testTime with period := oldPeriods } before after false
    (by decide +kernel)
    (by decide +kernel)
  let rebased := TimeChange.betweenPhases { testTime with period := newPeriods } before after true
    (by decide +kernel)
    (by decide +kernel)
  old.ticked 0 && !old.ticked 1 && rebased.previousTick.map Subtype.val == some 1 &&
    rebased.currentTick.val == 2 && !rebased.ticked 0 && rebased.ticked 1

-- The processor latches notes in both directions. Only a forward note starts a forward AHD.
#guard let (forward, forwardState) :=
    (process processorSettings true (processorChange (clockTick 1) (clockTick 2)) afterForward).run processorStart
  let noChange := { afterForward with deltas := afterBackward.deltas }
  let (steady, steadyState) :=
    (process processorSettings false (processorChange (clockTick 2) (clockTick 1)) noChange).run forwardState
  let (backward, state) :=
    (process processorSettings true (processorChange (clockTick 2) (clockTick 1)) afterBackward).run steadyState
  let first := forward.controls
  let second := backward.controls
  (processorStart.heldNote 0).voltsPerOctave == 0 && (processorStart.heldNote 0).timbre 0 == 0 &&
    (processorStart.gateBounds 0).isNone &&
    forward.change.any (·.noteStarted 0) && (forwardState.heldNote 0).voltsPerOctave == 1 && first.gate 0 &&
    (forwardState.heldNote 0).timbre 0 == 1 && (state.heldNote 0).timbre 0 == 0 &&
    (first.ahd 0).events.trigger 0 && (first.ahd 0).events.holdFactor == 1 / 6 &&
    (first.ahd 0).events.voiceCellCrossed && forwardState.gateBounds 0 == some ⟨1 / 3, 5 / 12⟩ &&
    forwardState.gateBounds 1 == processorStart.gateBounds 1 &&
    steady.change.isNone && (steadyState.heldNote 0).voltsPerOctave == 1 &&
    steadyState.gateBounds 0 == forwardState.gateBounds 0 &&
    !(steady.controls.ahd 0).events.trigger 0 && !(steady.controls.ahd 0).events.voiceCellCrossed &&
    (steady.controls.ahd 0).deltas.deltaPhase == -1 / 96 &&
    backward.change.any (·.noteStarted 0) && (state.heldNote 0).voltsPerOctave == 0 &&
    !(second.ahd 0).events.trigger 0 && (second.ahd 0).events.voiceCellCrossed &&
    (second.ahd 0).deltas.deltaPhase == -1 / 96 && state.gateBounds 0 == some ⟨1 / 6, 1 / 4⟩

-- A shared reverse crossing can enter cells with three different gate starts.
#guard
  let periods : Loop → PeriodTicks := fun loop => match loop.val with
    | 0 => ⟨1, by decide⟩
    | 1 => ⟨2, by decide⟩
    | 2 => ⟨3, by decide⟩
    | _ => ⟨6, by decide⟩
  let time := { testTime with period := periods }
  let matrix := { processorMatrix with laneChooser := fun _ => ⟨0, .none, .lowest⟩ }
  let settings := { processorSettings with
    matrix
    arp := { cellTest.arp with clock := fun trio => some ⟨trio.val, by have := trio.isLt; omega⟩ }
    routing := { cellRouting with muted := fun _ => false, interrupts := fun _ _ => false } }
  let sample : SampleTime Rat := ⟨191 / 192, ⟨-1 / 96, 0⟩, true, true, false⟩
  let change : TimeChange := ⟨time, clockTick (history := time.history) 5,
    some (clockTick (history := time.history) 6), false⟩
  let (output, state) := (process settings true change sample).run (init matrix)
  output.change.any (fun event => (List.finRange 9).all event.noteStarted) &&
    state.gateBounds 0 == some ⟨5 / 6, 11 / 12⟩ &&
    state.gateBounds 3 == some ⟨2 / 3, 5 / 6⟩ &&
    state.gateBounds 6 == some ⟨1 / 2, 3 / 4⟩

-- Accepting a fully muted lens and disabling the arp clock leaves the sounding note latched.
#guard let (_, state) := (process processorSettings true (processorChange (clockTick 1) (clockTick 2)) afterForward).run processorStart
  let settings := { processorSettings with
    matrix := { processorMatrix with laneChooser := fun _ => ⟨0, .none, .lowest⟩ }
    arp := { processorSettings.arp with clock := fun _ => none } }
  let (output, state) := (process settings true (processorChange (clockTick 2) (clockTick 3)) afterForward).run state
  output.change.isSome && !output.change.any (·.noteStarted 0) && (state.heldNote 0).voltsPerOctave == 1

noncomputable example (settings : NonagonSettings ℝ) (change : TimeChange) (sample : SampleTime ℝ) :
    StateM (NonagonState ℝ ℝ) (ProcessOutput ℝ) := process settings true change sample

end Nonagon
