import Nonagon.LogicMatrix
import Nonagon.MelodyView
import Nonagon.Trigger
import Nonagon.AHDController
import Nonagon.Processor
import Mathlib.Data.Rat.Floor
import Mathlib.Algebra.Order.Archimedean.Real.Basic

namespace Nonagon

private def testTime : TimeConfig where
  period := fun loop => if loop == globalLoop then ⟨6, by decide⟩ else ⟨1, by decide⟩
  rhythm := fun loop =>
    ⟨⟨2, by decide, by decide, (· == 0)⟩, if loop == 0 then some globalLoop else none⟩

private def testArp : ArpConfig Rat where
  settings := fun _ =>
    { offset := 1 / 4, interval := 1 / 8, pageInterval := 0, min := 0, max := 4
      invert := false, retro := false, cycle := false
      rhythm := ⟨4, by decide, by decide, fun slot => slot == 2 || slot == 7⟩ }
  clock := fun _ => some 0
  reset := fun _ => some globalLoop

private def testHarmonic : HarmonicSheaf Rat where
  sections := fun i =>
    ⟨fun axis => if axis == 0 then UInt8.ofNat (i.val % 2 + 1) else 0, fun _ => UInt8.ofNat i.val⟩
  coefficients := fun _ => 1
  chooser := fun _ => ⟨62, .lowest, .closest⟩

private def testConfig : NonagonConfig Rat := ⟨testTime, testArp, testHarmonic⟩

-- At the leading rest, the preceding enabled slot belongs to the previous reset.
#guard (forwardCoordinates (testArp.settings 0) 0 6).rhythmSlot == 2
#guard motiveAt testConfig 0 (melodies testConfig 0 (-6)).time == (-2, 0)

-- The base selection shifts the target before the main chooser runs.
#guard (melodies testConfig 0 0).choice == 1
#guard (melodies testConfig 0 0).pitch.value == 2

-- Midpoints use the higher actual pitch, including after circular octave placement.
#guard let low : SectionWithValue Rat := ⟨.empty, 0⟩
  let high : SectionWithValue Rat := ⟨.empty, 1⟩
  (closestSection (1 / 2) false low [high]).value == 1 &&
    (closestSection (1 / 2) true low []).value == 1 &&
    (closestSection (0 : Rat) true ⟨.empty, 3 / 4⟩ [⟨.empty, 1 / 4⟩]).value == 1 / 4

private def disabledClock : NonagonConfig Rat :=
  { testConfig with arp := { testArp with clock := fun _ => none } }

#guard (melodies disabledClock 0 (-1)).time.clockPosition == 0
#guard !(melodies disabledClock 0 (-1)).time.timeSlice.getLsb 0
#guard (melodies disabledClock 0 (-1)).choice == 1

-- Retro uses the enabled slots in storage even when the active length is shorter.
#guard choiceValue { testArp.settings 0 with retro := true } 0 0 == 2

-- Equal pitches retain both ranks and their sections across an octave boundary.
private def tiedPercentile : SectionWithValue Rat :=
  chooseStrategy { testHarmonic with coefficients := fun _ => 0 } 62 0 .percentile (-1 / 2)

#guard tiedPercentile.selectedSection.total 0 == 1 && tiedPercentile.value == -1

-- The reset truncates the arp rhythm, so the aligned view uses the reset period.
#guard (viewPeriod testConfig 1 #[0]).map Subtype.val == some 6
#guard windowAt (-1) (viewPeriod testConfig 1 #[0]) == ⟨-6, 6⟩
#guard (sampleWindow (melodies testConfig 0) ⟨-2, 3⟩).map (·.time.tick) == #[-2, -1, 0]
#guard windowAt (-1) none == ⟨-129, 256⟩

private def pagedArp : ArpConfig Rat :=
  { testArp with
    reset := fun _ => none
    settings := fun voice => { testArp.settings voice with pageInterval := 1 } }

-- A page interval without a reset drops the arp contribution to the view period.
#guard (arpPeriod testTime pagedArp #[0]).isNone
#guard (viewPeriod { testConfig with arp := pagedArp } 1 #[0]).map Subtype.val == some 2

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

private def matrixTuning : AccumulatorInterval → Rat
  | .octave => 1
  | .perfectFifth => 3 / 5
  | _ => 0

private def matrixSheaf : HarmonicSheaf Rat := evaluateSheafWith matrixTuning testMatrix

-- Check all slices for inverted inputs, shared targets, empty rows, and both RHS endpoints.
#guard (List.finRange 64).all fun i =>
  let slice : TimeSlice := ⟨i⟩
  let entry := matrixSheaf.sections i
  let high₀ : UInt8 := (if slice.getLsb 0 != slice.getLsb 1 then 1 else 0) + (if slice.getLsb 5 then 1 else 0)
  entry.total 0 == 2 && entry.total 1 == 1 && entry.total 2 == 1 &&
    entry.high 0 == high₀ && entry.high 1 == (if slice == 63 then 1 else 0) &&
    entry.high 2 == (if slice.getLsb 3 then 1 else 0)

#guard matrixSheaf.coefficients 0 == 1 && matrixSheaf.coefficients 1 == 0 &&
  matrixSheaf.coefficients 2 == 3 / 5
#guard (matrixSheaf.chooser 0).lens == 63 && (matrixSheaf.chooser 7).lens == 42
#guard (melodies { testConfig with harmonic := matrixSheaf } 0 0).pitch.value == 8 / 5

example : AccumulatorInterval.off.volts = 0 := by
  simp [AccumulatorInterval.volts, AccumulatorInterval.ratio]

example : AccumulatorInterval.octave.volts = 1 := by
  simp [AccumulatorInterval.volts, AccumulatorInterval.ratio,
    ne_of_gt (Real.log_pos (one_lt_two : (1 : ℝ) < 2))]

private def requestedMatrix : LogicMatrixConfig where
  operations := fun row =>
    if row == 0 then ⟨fun _ => .muted, fun _ => true, 1⟩
    else if row == 2 then ⟨fun _ => .muted, (· == 6), 2⟩
    else testMatrix.operations row
  intervals := fun axis => if axis == 1 then .octave else testMatrix.intervals axis
  laneChooser := fun lane => { testMatrix.laneChooser lane with lens := 0, strategy := .percentile }

-- Intervals and strategies apply immediately, while operation edits and lens bits wait for ticks.
#guard let (next, sheaf) := ((updateConfigWith matrixTuning requestedMatrix true (fun _ => false)).run
    (testMatrix, matrixSheaf)).2
  (next.operations 0).inputs 0 == .normal && (next.operations 0).target == 0 &&
    sheaf.coefficients 1 == 1 && (sheaf.chooser 0).strategy == .percentile && (sheaf.chooser 0).lens == 63

-- A tick accepts its own input and the row's RHS and target. A later tick can finish muting the row.
#guard let (next, sheaf) := ((updateConfigWith matrixTuning requestedMatrix true (· == 0)).run
    (testMatrix, matrixSheaf)).2
  let (_, laterSheaf) := ((updateConfigWith matrixTuning requestedMatrix true (· == 1)).run (next, sheaf)).2
  let row := next.operations 0
  row.inputs 0 == .muted && row.inputs 1 == .inverted && row.rhs 1 && row.target == 1 &&
    (sheaf.chooser 0).lens == 62 && (sheaf.sections 0).total 1 == 2 && (laterSheaf.sections 0).total 1 == 1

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
  let (_, sheaf) := ((updateConfigWith matrixTuning request true (fun _ => false)).run
    (testMatrix, matrixSheaf)).2
  (sheaf.chooser 0).strategy == .percentile && (sheaf.sections 63).total 0 == 2

-- A voice with neither a clock nor read bits stays quiet even if its supplied notes differ.
#guard let silent := { disabledClock with harmonic :=
    { testHarmonic with chooser := fun voice => { testHarmonic.chooser voice with lens := 0 } } }
  let current := voicePoint silent 0 0
  let previous := { current with pitch := { current.pitch with value := current.pitch.value + 1 } }
  voiceTriggerInput silent 0 (fun _ => true) previous current == ⟨false, false⟩

-- A denominator-only change keeps the pitch trigger quiet on a read tick.
#guard let point := voicePoint disabledClock 0 0
  let previous := { point with pitch := ⟨⟨fun _ => 0, fun _ => 4⟩, 0⟩ }
  let current := { point with pitch := ⟨⟨fun _ => 0, fun _ => 3⟩, 0⟩ }
  voiceTriggerInput disabledClock 0 (· == 1) previous current == ⟨false, false⟩ &&
    voiceTriggerInput disabledClock 0 (· == 0) previous current == ⟨false, false⟩

-- A clock tick can repeat a note, but a held note in a destination rest emits no sub-trigger.
#guard let clockOnly := { testConfig with harmonic :=
    { testHarmonic with chooser := fun voice => { testHarmonic.chooser voice with lens := 0 } } }
  let enabled := voicePoint clockOnly 0 2
  let rest := voicePoint clockOnly 0 3
  voiceTriggerInput clockOnly 0 (· == 0) enabled enabled == ⟨false, true⟩ &&
    voiceTriggerInput clockOnly 0 (· == 0) enabled rest == ⟨false, false⟩

-- An edit that changes the selection at both endpoints creates no across-tick pitch change.
#guard let changed := { disabledClock with harmonic := { testHarmonic with coefficients := fun _ => 0 } }
  (voicePoint disabledClock 0 0).pitch.value != (voicePoint changed 0 0).pitch.value &&
    !((triggerInputAtTicks changed true (· != globalLoop) 0 2).voice 0).pitchChanged

private def testTriggerConfig : TriggerConfig where
  onPitchChange := fun _ => true
  onSubTrigger := fun _ => true
  muted := fun _ => false
  unisonMaster := fun _ => none
  interrupts := fun target source => (target == 1 && source == 0) || (target == 2 && source == 1)

private def testTriggerInput : TriggerInput :=
  ⟨true, fun voice => ⟨voice == 0 || voice == 6, voice == 3⟩⟩

-- An interrupted voice cannot interrupt a later voice, and a muted voice cannot interrupt.
#guard let ordinary := processTriggers testTriggerConfig testTriggerInput
  let muted := processTriggers { testTriggerConfig with muted := (· == 0) } testTriggerInput
  ordinary.requested 0 && !ordinary.requested 3 && ordinary.requested 6 &&
    muted.muted 0 && muted.requested 3 && !muted.requested 6

-- In unison, the master supplies the trigger source even with an intra-trio interrupt set.
#guard let config := { testTriggerConfig with
    unisonMaster := fun trio => if trio == 0 then some 2 else none
    interrupts := fun target source => target == source }
  let output := processTriggers config ⟨false, fun voice => ⟨voice == 2, false⟩⟩
  output.requested 0 && output.requested 1 && output.requested 2 &&
    output.sourceVoice 0 == 2 && !output.canStart

private def cellTest : NonagonConfig Rat :=
  { testConfig with
    arp := { testArp with settings := fun voice =>
      { testArp.settings voice with rhythm := ⟨1, by decide, by decide, fun _ => true⟩ } }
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
  let travel := TickSpan.betweenPhases time (1 - 1 / 384 : Rat) (1 + 1 / 384)
  let first := voiceCellWidth config 0
  let second := voiceCellWidth config 1
  letI : Decidable (smallPhaseStep time (1 / 192 : Rat)) := by
    unfold smallPhaseStep
    infer_instance
  time.globalCellWidth.val == 1 && first.val == 4 && second.val == 6 &&
    decide (smallPhaseStep time (1 / 192 : Rat)) &&
    (voiceCellCrossing first travel).map (·.tick) == some 12 &&
    (voiceCellCrossing second travel).map (·.tick) == some 12

-- Forward triggers update their gate; release and cell crossings travel independently.
#guard let change :=
    TriggerChange.forward 2 (forwardTriggersAt cellTest cellRouting 2) (· == 1) (· == 0)
  let previous : GateBounds Rat := fun _ => some ⟨0, 1 / 2⟩
  let ((events, bounds), _) := (onAnyChange cellTest change).run previous
  (events 0).trigger 0 && !(events 0).trigger 1 && (events 0).release 1 &&
    (events 0).voiceCellCrossed && (events 0).holdFactor == 1 / 6 &&
    bounds 0 == some ⟨1 / 3, 5 / 12⟩ && bounds 1 == previous 1

private def processorMatrix : LogicMatrixConfig where
  operations := fun row =>
    ⟨fun loop => if row == 0 && loop == 0 then .normal else .muted, (· == 1), 0⟩
  intervals := fun _ => .octave
  laneChooser := fun _ => ⟨1, .none, .lowest⟩

private def processorSettings : NonagonSettings :=
  ⟨processorMatrix, cellTest.arp, cellRouting, fun _ => 0⟩

private def processorStart : NonagonState Rat := init matrixTuning processorMatrix

private def processorChange (previous current : GlobalTick) : TimeChange :=
  ⟨testTime, current, some previous, false⟩

private def afterForward : SampleTime Rat := ⟨65 / 192, ⟨1 / 96, 1 / 192⟩, true, true⟩
private def afterBackward : SampleTime Rat := ⟨63 / 192, ⟨-1 / 96, 1 / 192⟩, true, true⟩

-- Startup fires tick zero independently of the sample's phase delta.
#guard
  let start := TimeChange.startup testTime
  let sample : SampleTime Rat := ⟨0, ⟨0, 0⟩, true, true⟩
  let (change, state) := (process processorSettings start sample).run processorStart
  let output := processSample state sample cellRouting.muted (some change)
  (List.finRange 6).all start.ticked && output.noteStarted 0 &&
    (output.ahd 0).trigger 0 && (output.ahd 0).deltas.deltaPhase == 0 && output.gate 0

-- An expired gate is low while its interval is retained. A full stop clears the interval.
#guard
  let sample : SampleTime Rat := ⟨0, ⟨0, 0⟩, true, true⟩
  let (_, state) := (process processorSettings (TimeChange.startup testTime) sample).run processorStart
  let afterGate := { sample with modulatedPhase := 1 / 12, transportRunning := false }
  let tail := processSample state afterGate cellRouting.muted none
  let stopped := { sample with transportRunning := false, clockRunning := false }
  let (_, cleared) := (process processorSettings ⟨testTime, 0, none, false⟩ stopped).run state
  !tail.gate 0 && (state.gateBounds 0).isSome && (cleared.gateBounds 0).isNone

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
  let rebased := TimeChange.betweenPhases { testTime with period := newPeriods } before after true
  old.ticked 0 && !old.ticked 1 && rebased.previousTick == some 1 &&
    rebased.currentTick == 2 && !rebased.ticked 0 && rebased.ticked 1

-- The processor latches notes in both directions. Only a forward note starts a forward AHD.
#guard let (forward, state) :=
    (process processorSettings (processorChange 1 2) afterForward).run processorStart
  let first := processSample state afterForward cellRouting.muted (some forward)
  let steady := processSample state afterForward cellRouting.muted none
  let (backward, state) := (process processorSettings (processorChange 2 1) afterBackward).run state
  let second := processSample state afterBackward cellRouting.muted (some backward)
  (processorStart.heldNote 0).voltsPerOctave == 0 && (processorStart.heldNote 0).timbre 0 == 0 &&
    (processorStart.gateBounds 0).isNone &&
    first.noteStarted 0 && (first.heldNote 0).voltsPerOctave == 1 && first.gate 0 &&
    (first.heldNote 0).timbre 0 == 1 && (second.heldNote 0).timbre 0 == 0 &&
    (first.ahd 0).trigger 0 && (first.ahd 0).holdFactor == 1 / 6 &&
    !steady.noteStarted 0 && !(steady.ahd 0).trigger 0 && !(steady.ahd 0).voiceCellCrossed &&
    second.noteStarted 0 && (second.heldNote 0).voltsPerOctave == 0 &&
    !(second.ahd 0).trigger 0 && (second.ahd 0).voiceCellCrossed &&
    (second.ahd 0).deltas.deltaPhase == -1 / 96 && state.gateBounds 0 == some ⟨1 / 6, 1 / 4⟩

-- Accepting a fully muted lens and disabling the arp clock leaves the sounding note latched.
#guard let (_, state) := (process processorSettings (processorChange 1 2) afterForward).run processorStart
  let settings := { processorSettings with
    matrix := { processorMatrix with laneChooser := fun _ => ⟨0, .none, .lowest⟩ }
    arp := { processorSettings.arp with clock := fun _ => none } }
  let (change, state) := (process settings (processorChange 2 3) afterForward).run state
  !(change.noteStarted 0) && (state.heldNote 0).voltsPerOctave == 1

-- Directional endpoint ownership uses the entered cell, including at exact endpoints.
#guard let boundary : VoiceCellCrossing := ⟨0, .backward⟩
  recoveryEndpoint cellTest cellRouting boundary 0 .backward (1 / 6 : Rat) == some 0 &&
    recoveryEndpoint cellTest cellRouting boundary 0 .forward (1 / 6 : Rat) == some (-1 / 6) &&
    (recoveryEndpoint cellTest cellRouting boundary 1 .backward (1 / 6 : Rat)).isNone

-- The phase adapter snaps to the nearest boundary even to the left of the origin.
#guard let config := { cellTest with arp := testArp }
  let boundary : VoiceCellCrossing := ⟨0, .backward⟩
  hasForwardTrigger config cellRouting boundary 0 (-4 / 6 + 1 / 192 : Rat) &&
    !hasForwardTrigger config cellRouting boundary 0 (-5 / 6 + 1 / 192 : Rat)

noncomputable example (settings : NonagonSettings) (change : TimeChange) (sample : SampleTime ℝ) :
    StateM (NonagonState ℝ) (NonagonChange ℝ) := process settings change sample

end Nonagon
