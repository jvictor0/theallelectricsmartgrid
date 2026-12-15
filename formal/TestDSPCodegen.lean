import DSP.Filters.StateResponse
import DSP.Filters.Runtime
import DSP.Codegen.Cpp
import DSP.Tests.CodegenFixtures
import DSP.Tests.DelayKernels
import DSP.Tests.PackedStorage
import DSP.Filters.Responses
import DSP.Filters.LinkwitzRileySplitter
import DSP.Filters.Capture
import DSP.Filters.MultibandSaturator.Exports
import DSP.DelayBuffer.Quad
import DSP.PolyXFader
import DSP.SmartGridOne.Envelope
import Nonagon.Runtime

#generate_cpp DSP.Tests.swapProcessor as SwapProcessor to "build/lean/codegen-test/fixtures/SwapProcessor.hpp"
#generate_cpp DSP.Tests.gainProcessor as GainProcessor to "build/lean/codegen-test/fixtures/GainProcessor.hpp"
#generate_cpp DSP.Tests.indexedStateFold as IndexedStateFold to "build/lean/codegen-test/fixtures/IndexedStateFold.hpp"
#generate_cpp_bounded DSP.Tests.largeTableRead as LargeTableRead to "build/lean/codegen-test/fixtures/LargeTableRead.hpp"
#generate_cpp_view SmartGridOne.Envelope.playbackInput module_entry as AHDPlaybackInput
  to "build/lean/codegen-test/fixtures/AHDPlaybackInput.hpp"

open Lean Elab Command in
run_cmd liftTermElabM do
  let fill ← DSP.Codegen.generate ``DSP.Tests.largeTableFill "LargeTableFill"
  unless fill.contains "std::array<double, 537>" && fill.contains "< 537;" do
    throwError "large finite tables must allocate indexed storage and initialize it in a loop"
  let read ← IO.FS.readFile "build/lean/codegen-test/fixtures/LargeTableRead.hpp"
  unless read.contains "input.m_table.m_values[input.m_index]" do
    throwError "large finite table reads must index the input directly"
#generate_cpp DSP.Tests.boundedEdit as BoundedEdit to "build/lean/codegen-test/fixtures/BoundedEdit.hpp"
#generate_cpp DSP.Tests.boundedExit as BoundedExit to "build/lean/codegen-test/fixtures/BoundedExit.hpp"
#generate_cpp_bounded DSP.Tests.finiteTableStep as FiniteTableStep to "build/lean/codegen-test/fixtures/FiniteTableStep.hpp"
#generate_cpp_bounded DSP.Tests.optionalStep as OptionalStep to "build/lean/codegen-test/fixtures/OptionalStep.hpp"
#generate_cpp_view DSP.Tests.clockArithmetic as ClockArithmetic to "build/lean/codegen-test/fixtures/ClockArithmetic.hpp"
#generate_cpp_view DSP.Tests.bitArithmetic as BitArithmetic to "build/lean/codegen-test/fixtures/BitArithmetic.hpp"

namespace DSP.Tests

structure RationalOperands where
  left : {value : Rat // Codegen.Rational.Fits value}
  right : {value : Rat // Codegen.Rational.Fits value}

structure RationalArithmeticInput where
  operands : {values : RationalOperands //
    Codegen.Rational.Fits (values.left.val + values.right.val) ∧
    Codegen.Rational.Fits (values.left.val - values.right.val) ∧
    Codegen.Rational.Fits (values.left.val * values.right.val)}

structure RationalArithmeticOutput where
  sum : Rat
  difference : Rat
  product : Rat
  floor : Int
  less : Bool
  lessEqual : Bool
  equal : Bool
  approximate : Float

def rationalArithmetic (input : RationalArithmeticInput) : RationalArithmeticOutput :=
  let left := input.operands.val.left.val
  let right := input.operands.val.right.val
  let fits := input.operands.property
  ⟨Codegen.Rational.add left right fits.1,
    Codegen.Rational.sub left right fits.2.1,
    Codegen.Rational.mul left right fits.2.2,
    left.floor, decide (left < right), decide (left ≤ right), decide (left = right),
    Codegen.Rational.toFloat left⟩

section

local instance : LT Rat := ⟨fun a b => b.blt a = true⟩
local instance : LE Rat := ⟨fun a b => a.blt b = false⟩
local instance (a b : Rat) : Decidable (a < b) :=
  inferInstanceAs (Decidable (b.blt a = true))
local instance (a b : Rat) : Decidable (a ≤ b) :=
  inferInstanceAs (Decidable (a.blt b = false))

def reverseRationalOrder (input : RationalOperands) : Bool × Bool :=
  (decide (input.left.val < input.right.val), decide (input.left.val ≤ input.right.val))

end

def unprovedRationalAddition (input : RationalOperands) : Rat := input.left.val + input.right.val

structure SelectorInput where
  settings : Nonagon.ArpSettings Float
  phase : Float

def selector (input : SelectorInput) : Float :=
  Nonagon.choiceFromPhase input.settings input.phase

structure CellCrossingInput where
  width : Nonagon.PeriodTicks
  travel : Nonagon.TickSpan

def cellCrossing (input : CellCrossingInput) : Option Nonagon.VoiceCellCrossing :=
  Nonagon.voiceCellCrossing input.width input.travel

structure PreviousCellInput where
  width : Nonagon.PeriodTicks
  crossing : Nonagon.VoiceCellCrossing width.val

structure PreviousCellOutput where
  boundary : Int
  previous : Int

def previousCell (input : PreviousCellInput) : PreviousCellOutput :=
  let tick := input.crossing.previousCellTick (reserve := 0) input.width (Nat.le_refl _)
  ⟨tick.val, tick.predecessor.val⟩

structure NoteVoltageInput where
  note : Nonagon.VoiceNote Float

def noteVoltage (input : NoteVoltageInput) : Float :=
  input.note.voltsPerOctave

structure VoiceIndexInput where
  trio : Nonagon.Trio
  channel : Fin 3

def voiceIndex (input : VoiceIndexInput) : Nonagon.Voice :=
  Nonagon.voiceInTrio input.trio input.channel

structure SampleControlsState where
  bounds : Nonagon.GateBounds Float

structure SampleControlsInput where
  sample : Nonagon.SampleTime Float
  muted : Nonagon.Voice → Bool
  events : Option (Nonagon.Trio → DSP.AHD.Events Float 3)

def nonagonSampleControls (state : SampleControlsState) (input : SampleControlsInput) :
    SampleControlsState × Nonagon.SampleControls Float :=
  (state, Nonagon.processSample state.bounds state.bounds input.sample input.muted input.events)

structure EnumTableInput where
  key : Nonagon.AccumulatorInterval
  enabled : Nonagon.AccumulatorInterval → Bool
  counts : Nonagon.AccumulatorInterval → UInt8
  replacement : Nat

structure EnumTableOutput where
  enabled : Nonagon.AccumulatorInterval → Bool
  count : Nat
  replacement : UInt8

def enumTable (input : EnumTableInput) : EnumTableOutput :=
  ⟨fun key => if key = input.key then !input.enabled key else input.enabled key,
    (input.counts input.key).toNat, UInt8.ofNat input.replacement⟩

structure HarmonicRankInput where
  sheaf : Nonagon.HarmonicSheaf Nat
  lens : Nonagon.Lens
  slice : Nonagon.TimeSlice
  rank : Nat

def harmonicRank (input : HarmonicRankInput) : Nonagon.SectionWithValue Nat :=
  let order := Nonagon.pitchOrderWith input.sheaf.entries (fun l r => decide (l < r))
    (by simp)
  Nonagon.rankedSection { input.sheaf with pitchOrder := order } input.lens input.slice fun _ => input.rank

structure MatrixSectionInput where
  config : Nonagon.LogicMatrixConfig
  slice : Nonagon.TimeSlice

def matrixSection (input : MatrixSectionInput) : Nonagon.Section :=
  Nonagon.evaluate input.config input.slice


structure ArpLookbackInput where
  clock : Nonagon.ClockPoint
  distance : Fin (Nonagon.arpHistory + 1)

def arpLookback (input : ArpLookbackInput) : Int :=
  Nonagon.heldPosition input.clock input.distance

end DSP.Tests

#generate_cpp_view DSP.Tests.rationalArithmetic as RationalArithmetic to "build/lean/codegen-test/fixtures/RationalArithmetic.hpp"
#generate_cpp_view DSP.Tests.reverseRationalOrder as ReverseRationalOrder to "build/lean/codegen-test/fixtures/ReverseRationalOrder.hpp"
#generate_cpp_view DSP.Tests.selector as Selector to "build/lean/codegen-test/fixtures/Selector.hpp"

#generate_cpp_view DSP.Tests.cellCrossing as CellCrossing to "build/lean/codegen-test/fixtures/CellCrossing.hpp"
#generate_cpp_view DSP.Tests.previousCell as PreviousCell to "build/lean/codegen-test/fixtures/PreviousCell.hpp"
#generate_cpp_view DSP.Tests.noteVoltage as NoteVoltage to "build/lean/codegen-test/fixtures/NoteVoltage.hpp"
#generate_cpp_view DSP.Tests.voiceIndex as VoiceIndex to "build/lean/codegen-test/fixtures/VoiceIndex.hpp"
#generate_cpp_bounded DSP.Tests.nonagonSampleControls as NonagonSampleControls to "build/lean/codegen-test/fixtures/NonagonSampleControls.hpp"
#generate_cpp_view DSP.Tests.enumTable as EnumTable to "build/lean/codegen-test/fixtures/EnumTable.hpp"
#generate_cpp_view DSP.Tests.harmonicRank as HarmonicRank to "build/lean/codegen-test/fixtures/HarmonicRank.hpp"
#generate_cpp_view DSP.Tests.matrixSection as MatrixSection to "build/lean/codegen-test/fixtures/MatrixSection.hpp"

#generate_cpp_view DSP.Tests.arpLookback as ArpLookback to "build/lean/codegen-test/fixtures/ArpLookback.hpp"
open Lean Elab Command in
run_cmd liftTermElabM do
  for name in #["NonagonInit", "NonagonProcess", "SelectNonagonPitch", "NonagonNote", "NonagonVoicePoint", "NonagonRankedPitches"] do
    let code ← IO.FS.readFile s!"build/lean/generated/{name}.hpp"
    if code.contains "std::log" then
      throwError "cached pitch coordinates must eliminate runtime logarithms in {name}"
  let nonagon ← IO.FS.readFile "build/lean/generated/NonagonProcess.hpp"
  let selectorCalls := (nonagon.splitOn "\n").filter (·.contains "SelectNonagonPitch::Evaluate")
  unless selectorCalls.length == 3 &&
      selectorCalls.all (·.contains "SelectNonagonPitch::EvaluateFields(state.m_logic.m_snd,") do
    throwError "each Nonagon selector site must borrow the cached sheaf"
  unless nonagon.contains "state.m_logic.m_snd.m_entries[" &&
      !nonagon.contains "state.m_logic.m_snd.m_entries = " &&
      !nonagon.contains " = state.m_logic.m_snd.m_entries;" do
    throwError "Nonagon must rebuild the sheaf directly and keep unchanged entries in place"
  let playback ← IO.FS.readFile "build/lean/generated/AHDHistoryPlayback.hpp"
  let events ← IO.FS.readFile "build/lean/generated/AHDHistoryEvents.hpp"
  unless events.contains "state.m_history.m_data[" &&
      !events.contains ".m_data = " && !events.contains "Nonagon" && !playback.contains "Nonagon" do
    throwError "AHD history must update slots directly and use only its local inputs"
  unless playback.contains "AHDHistoryEvents::Process" &&
      !playback.contains "state.m_history" && !playback.contains "AHDHistoryTravel::Process" &&
      !playback.contains "m_lowestPhase" do
    throwError "Ordinary AHD samples must integrate directly and leave the ring alone"
  let code ← DSP.Codegen.generateView ``DSP.Tests.cellCrossing "ProvedCrossing"
  unless code.contains " * " && !code.contains "CodegenInteger::Add" &&
      !code.contains "CodegenInteger::FromIndex" && !code.contains "CodegenInteger::EuclideanDiv" do
    throwError "the proved crossing must emit the native arithmetic"
  let code ← DSP.Codegen.generateView ``DSP.Tests.previousCell "PreviousCell"
  unless code.contains " - " && !code.contains "CodegenInteger::Subtract" do
    throwError "the previous cell and its predecessor must emit direct subtractions"
  let code ← DSP.Codegen.generateView ``DSP.Tests.arpLookback "ArpLookback"
  unless code.contains " - " && !code.contains "CodegenInteger::Subtract" &&
      !code.contains "CodegenInteger::Add" do
    throwError "arp lookback must emit direct arithmetic"
  for source in #[``DSP.Tests.rawSignedSum, ``DSP.Tests.rawSignedDifference, ``DSP.Tests.rawSignedProduct,
      ``DSP.Tests.rawSignedQuotient, ``DSP.Tests.rawSignedRemainder, ``DSP.Tests.rawSignedNegation,
      ``DSP.Tests.rawSignedCast, ``DSP.Tests.rawNaturalSum, ``DSP.Tests.rawNaturalDifference,
      ``DSP.Tests.rawNaturalProduct, ``DSP.Tests.rawNaturalQuotient, ``DSP.Tests.rawNaturalRemainder,
      ``DSP.Tests.rawNaturalSuccessor, ``DSP.Tests.rawNaturalGcd, ``DSP.Tests.rawNaturalCast] do
    let mut rejected := false
    try
      let _ ← DSP.Codegen.generateView source "UnprovedIntegerArithmetic"
    catch error =>
      unless (← error.toMessageData.toString).contains "requires a range proof via Codegen.Index" do
        throw error
      rejected := true
    unless rejected do throwError "codegen accepted unproved runtime integer arithmetic in {source}"
  let mut rejected := false
  try
    let _ ← DSP.Codegen.generateView ``DSP.Tests.unprovedRationalAddition "UnprovedRationalAddition"
  catch error =>
    unless (← error.toMessageData.toString).contains "rational arithmetic requires a range proof" do
      throw error
    rejected := true
  unless rejected do throwError "codegen accepted unproved rational addition"
#generate_cpp DSP.Tests.fmaProcessorFloat as FMAProcessor to "build/lean/codegen-test/fixtures/FMAProcessor.hpp"
#generate_cpp DSP.Tests.fmaProcessorFloat32 as FMAProcessor32 to "build/lean/codegen-test/fixtures/FMAProcessor32.hpp"
#generate_cpp_generic DSP.Tests.fmaProcessor as FMAProcessorGeneric to "build/lean/codegen-test/fixtures/FMAProcessorGeneric.hpp"

#generate_cpp_generic DSP.Tests.arithmeticProcessor as ArithmeticProcessorGeneric to "build/lean/codegen-test/fixtures/ArithmeticProcessorGeneric.hpp"

#generate_cpp_state_generic DSP.Tests.PackedStorage.gatherObjects owning
  as ObjectGather to "build/lean/codegen-test/fixtures/ObjectGather.hpp"
#generate_cpp_state_generic DSP.Tests.PackedStorage.gatherWavetable
  as PackedWavetableGather to "build/lean/codegen-test/fixtures/PackedWavetableGather.hpp"
#generate_cpp_state_generic DSP.Tests.PackedStorage.gatherRetainingSource owning
  as GatherRetainingSource to "build/lean/codegen-test/fixtures/GatherRetainingSource.hpp"
#generate_cpp_state DSP.Tests.PackedStorage.replaceAfterRead owning
  as ReplaceAfterFiniteRead to "build/lean/codegen-test/fixtures/ReplaceAfterFiniteRead.hpp"
#generate_cpp_state_generic DSP.Tests.PackedStorage.sameGrid
  as FourierSameGrid to "build/lean/codegen-test/fixtures/FourierSameGrid.hpp"
#generate_cpp_state_generic DSP.Tests.PackedStorage.expandedGrid
  as FourierExpandedGrid to "build/lean/codegen-test/fixtures/FourierExpandedGrid.hpp"

namespace DSP.Tests

structure SharedFourierInput where
  previous : Bool
  inverse : Bool

private def sharedFourier {size : Nat} [FourierStorage.Transform (Vector Float32 4) 1024 size]
    (input : SharedFourierInput) : StateM (FourierStorage.Shared (Vector Float32 4) 1024 size) Float32 := do
  if input.inverse then
    FourierStorage.inverseShared
  else if input.previous then
    FourierStorage.forwardPrevious
  else
    FourierStorage.forwardCurrent
  focus FourierStorage.Shared.analysis (fun s analysis => {s with analysis})
    (FourierStorage.OwnedSpectrum.readReal 1 2)

def sharedFourierHost [FourierStorage.Transform (Vector Float32 4) 1024 1024] (input : SharedFourierInput) :=
  sharedFourier (size := 1024) input

def sharedFourierEngine [FourierStorage.Transform (Vector Float32 4) 1024 4096] (input : SharedFourierInput) :=
  sharedFourier (size := 4096) input

structure TransformContractState where
  ports : FourierStorage.View Float 4 4

def transformContract [FourierStorage.Transform Float 4 4] (_ : PUnit.{1}) :
    StateM TransformContractState PUnit.{1} :=
  focus TransformContractState.ports (fun state ports => { state with ports }) FourierStorage.fft

@[implicit_reducible] def transformOverride : FourierStorage.Transform Float 4 4 where
  forward _ := ⟨Vector.replicate 2 0, Vector.replicate 2 0⟩
  inverse _ := ⟨Vector.replicate 4 0⟩

def callTransformOverride (input : PUnit.{1}) : StateM TransformContractState PUnit.{1} :=
  @transformContract transformOverride input

@[implicit_reducible] def reversedPriority : LT Float := ⟨fun left right => right < left⟩

@[implicit_reducible] def decideReversedPriority : @DecidableLT Float reversedPriority :=
  fun left right => Float.decLt right left

structure PriorityContractState where
  heap : PriorityQueueStorage.View Float (Fin 4) 4

def popReversedPriority (_ : PUnit.{1}) :
    StateM PriorityContractState (Option (PriorityQueueStorage.Item Float (Fin 4))) :=
  focus PriorityContractState.heap (fun state heap => { state with heap })
    (@PriorityQueueStorage.pop Float (Fin 4) 4 reversedPriority decideReversedPriority)

end DSP.Tests

#generate_cpp_state DSP.Tests.sharedFourierHost owning as SharedFourierHost
  to "build/lean/codegen-test/fixtures/SharedFourierHost.hpp"
#generate_cpp_state DSP.Tests.sharedFourierEngine owning as SharedFourierEngine
  to "build/lean/codegen-test/fixtures/SharedFourierEngine.hpp"

open Lean Elab Command in
run_cmd liftTermElabM do
  for rate in ["1", "4"] do
    let delay ← IO.FS.readFile s!"build/lean/generated/QuadDelayModule{rate}.hpp"
    let frame ← IO.FS.readFile s!"build/lean/generated/QuadDelayFrame{rate}.hpp"
    unless !delay.contains "m_queue" && !delay.contains "PriorityQueueStorage<" &&
        delay.contains s!"QuadDelayFrame{rate}::Process" && frame.contains "PriorityQueueStorage<" do
      throwError "Quad Delay traversal scratch must belong to the outlined grain call"

#generate_cpp_state DSP.Tests.transformContract outlined
  as TransformContract to "build/lean/codegen-test/fixtures/TransformContract.hpp"

open Lean Elab Command in
run_cmd liftTermElabM do
  for (source, expected) in #[
      (``DSP.Tests.callTransformOverride, "must forward a Fourier interpretation"),
      (``DSP.Tests.popReversedPriority, "requires the built-in scalar ordering")] do
    let mut rejected := false
    try
      let _ ← DSP.Codegen.generateEffect source "InvalidStorageInterpretation" (ownRecord := true)
    catch error =>
      unless (← error.toMessageData.toString).contains expected do throw error
      rejected := true
    unless rejected do throwError "C++ codegen accepted a different storage interpretation in {source}"

namespace DSP.Tests

structure RecordState where
  left : Float
  right : Float
  values : Vector Float 2

structure RecordInput where
  swap : Bool
  reset : Bool
  index : Fin 2

def recordPairUpdate (swap : Bool) : StateM RecordState Float :=
  modifyGet fun s => (s.left, if swap then { s with left := s.right, right := s.left }
    else { s with right := s.right + 1 })

def recordUpdate (input : RecordInput) : StateM RecordState Float := do
  let before ← get
  let left ← recordPairUpdate input.swap
  modify fun state => { state with values := state.values.set input.index state.left }
  if input.reset then set before
  return left + (← get : RecordState).right

structure FocusState where
  first : RecordState
  second : RecordState

def nestedUpdate (swap : Bool) : StateM FocusState Float :=
  focus FocusState.first (fun parent first => { parent with first }) (recordPairUpdate swap)

def invalidFocus (swap : Bool) : StateM FocusState Float :=
  focus FocusState.first (fun parent first => { parent with first, second := first })
    (recordPairUpdate swap)

def readFocusParent (_ : PUnit.{1}) : StateM FocusState Float :=
  modifyGet fun parent => (parent.second.left, parent)

def focusCapturesParent (_ : PUnit.{1}) : StateM FocusState Float := fun parent =>
  (focus FocusState.first (fun s first => { s with first }) (fun child =>
    let saved := (readFocusParent ⟨⟩).run parent
    (saved.1, child))).run parent

structure SampleTable where
  rows : Vector Float 4
  offset : Float

structure ReadSampleInput where
  table : SampleTable
  slot : Fin 4
  shift : Float

def readSample (input : ReadSampleInput) : Float :=
  input.table.rows.get input.slot + input.table.offset + input.shift

def readSampleView := readSample

structure TableState where
  table : SampleTable
  previousFirst : Float

structure TableInput where
  update : Bool
  rebuild : Bool
  rotate : Bool
  base : Float
  slot : Fin 4

structure TableReadings where
  beforeWrite : Float
  saved : Float
  current : Float

def tableUpdate (input : TableInput) : StateM TableState TableReadings := do
  let saved ← get
  let read := fun table => readSample ⟨table, input.slot, 0.5⟩
  let beforeWrite := read saved.table
  if input.update then
    modify fun state =>
      let table := if input.rebuild then
        let rows := Vector.ofFn fun (slot : Fin 4) =>
          if input.rotate then
            let next := DSP.Codegen.Index.addNat slot.val 1 (by have := slot.isLt; omega)
            let wrapped := DSP.Codegen.Index.modNat next 4 (by decide)
            state.table.rows.get ⟨wrapped, Nat.mod_lt _ (by decide)⟩ + input.base
          else input.base + Float.ofNat slot.val
        ⟨rows, state.table.offset + 1⟩
      else { state.table with offset := state.table.offset + 1 }
      ⟨table, state.table.rows.get 0⟩
  let current ← get
  return ⟨beforeWrite, read saved.table, read current.table⟩

structure RotationInput where
  useView : Bool

def rotateSavedTable (input : RotationInput) : StateM SampleTable Unit := do
  let old ← get
  set { old with rows := Vector.ofFn fun (slot : Fin 4) =>
    let next := Codegen.Index.addNat slot.val 1 (by have := slot.isLt; omega)
    let wrapped := Codegen.Index.modNat next 4 (by decide)
    let source : Fin 4 := ⟨wrapped, Nat.mod_lt _ (by decide)⟩
    if input.useView then readSample ⟨old, source, 0⟩
    else old.rows.get source }

structure PackedCopyInput (R : Type) where
  samples : Vector R 2

structure PackedCopyState (R : Type) where
  samples : Vector R 2

def copyPacked {R : Type} (input : PackedCopyInput R) : StateM (PackedCopyState R) PUnit :=
  modify fun _ => ⟨input.samples⟩

structure ScalarViewInput where
  value : Float32

def curveBodyView (input : ScalarViewInput) : Float32 :=
  (PolyXFader.curves input.value).1

end DSP.Tests

#generate_cpp_state_generic DSP.Tests.copyPacked owning as PackedCopy to "build/lean/codegen-test/fixtures/PackedCopy.hpp"
#generate_cpp_view DSP.Tests.curveBodyView as CurveBodyView to "build/lean/codegen-test/fixtures/CurveBodyView.hpp"
#generate_cpp_view_callable DSP.Tests.readSampleView as ReadSample to "build/lean/codegen-test/fixtures/ReadSample.hpp"
#generate_cpp_state DSP.Tests.tableUpdate as TableUpdate to "build/lean/codegen-test/fixtures/TableUpdate.hpp"
set_option dsp.codegen.requireDirectTabulation true in
#generate_cpp_state DSP.Tests.rotateSavedTable as RotateSavedTable to "build/lean/codegen-test/fixtures/RotateSavedTable.hpp"
#generate_cpp_state DSP.Tests.recordPairUpdate outlined as RecordPairUpdate to "build/lean/codegen-test/fixtures/RecordPairUpdate.hpp"
#generate_cpp_state DSP.Tests.recordUpdate as RecordUpdate to "build/lean/codegen-test/fixtures/RecordUpdate.hpp"
#generate_cpp_state DSP.Tests.readFocusParent outlined as ReadFocusParent to "build/lean/codegen-test/fixtures/ReadFocusParent.hpp"

open Lean Elab Command in
run_cmd liftTermElabM do
  let table ← IO.FS.readFile "build/lean/codegen-test/fixtures/TableUpdate.hpp"
  let liveCalls := (table.splitOn "\n").filter (·.contains "ReadSample::EvaluateFields(state.m_table,")
  unless liveCalls.length == 4 && table.contains "decltype(ReadSample::Input::m_table)" do
    throwError "generated view must borrow the current table and use a saved value across a possible write"
  unless table.contains "state.m_table.m_rows[" && !table.contains "state.m_table.m_rows = " do
    throwError "tabulation must write the replacement slots directly without copying the table back"
  let (code, _) ← DSP.Codegen.generateEffect ``DSP.Tests.recordPairUpdate "StateUpdate" (ownRecord := true)
  let [swap, increment] := code.splitOn "else\n" | throwError "expected one state update branch"
  if code.contains "state.m_values" || increment.contains "state.m_left = " then
    throwError "unmodified fields should not be written by an in-place branch"
  unless swap.contains "state.m_left = " && increment.contains "state.m_right = " do
    throwError "stores should remain in their own update branch"
  let (focused, _) ← DSP.Codegen.generateEffect ``DSP.Tests.nestedUpdate "FocusedUpdate" (ownRecord := true)
  unless focused.contains "RecordPairUpdate::Process(state.m_first," &&
      !focused.contains "state.m_second" do
    throwError "focus must pass the current child field without accessing its sibling"
  for (source, expected) in #[
      (``DSP.Tests.invalidFocus, "focus setter must replace only the selected field"),
      (``DSP.Tests.focusCapturesParent, "a focused action may only use its current child storage")] do
    let mut rejected := false
    try
      let _ ← DSP.Codegen.generateEffect source "InvalidFocus" (ownRecord := true)
    catch error =>
      unless (← error.toMessageData.toString).contains expected do throw error
      rejected := true
    unless rejected do throwError "C++ codegen accepted an invalid focus in {source}"

namespace DSP.Tests

abbrev BorrowedSamples := DelayBuffer 2 Float

structure BorrowedSampleInput where
  second : Bool
  replacement : Float

structure BorrowedSampleOutput where
  previous : Float
  current : Float

def staleBorrowedBranch (input : BorrowedSampleInput) (state : BorrowedSamples) : PUnit × BorrowedSamples :=
  if input.second then
    let next := (DelayBuffer.pushFrame input.replacement).run state
    (next.1, state)
  else (⟨⟩, state)

def staleEmptyFold (input : BorrowedSampleInput) (state : BorrowedSamples) : PUnit × BorrowedSamples :=
  let next := (DelayBuffer.pushFrame input.replacement).run state
  let loop : StateM BorrowedSamples PUnit := Fin.foldlM 0 (fun _ _ => pure ⟨⟩) ⟨⟩
  let old := loop.run state
  (next.1, old.2)

def staleLoopCapture (input : BorrowedSampleInput) (state : BorrowedSamples) : PUnit × BorrowedSamples :=
  let step (_ : PUnit) (_ : Fin 2) : StateM BorrowedSamples PUnit :=
    fun _ => (DelayBuffer.pushFrame input.replacement).run state
  (Fin.foldlM 2 step ⟨⟩).run state

def staleStorageArgument (input : BorrowedSampleInput) (state : BorrowedSamples) : PUnit × BorrowedSamples :=
  (DelayBuffer.pushFrame (((do
    DelayBuffer.pushFrame input.replacement
    DelayBuffer.readWrappedAge 1 : StateM BorrowedSamples Float).run state).1)).run state

def staleValueReturn (input : BorrowedSampleInput) (state : BorrowedSamples) : Float × BorrowedSamples :=
  let next := ((do
    DelayBuffer.pushFrame input.replacement
    DelayBuffer.readWrappedAge 0 : StateM BorrowedSamples Float).run state)
  (next.1, state)

def readBorrowedSample (input : BorrowedSampleInput) : StateM BorrowedSamples Float :=
  if input.second then DelayBuffer.readWrappedAge 1 else DelayBuffer.readWrappedAge 0

def readBorrowedFirstSample (input : BorrowedSampleInput) (_first : input.second = false) :
    StateM BorrowedSamples Float :=
  readBorrowedSample input

def replaceBorrowedSample (input : BorrowedSampleInput) : StateM BorrowedSamples BorrowedSampleOutput := do
  let previous ← readBorrowedSample { input with second := false }
  DelayBuffer.pushFrame input.replacement
  let current ← readBorrowedFirstSample { input with second := false } rfl
  return ⟨previous, current⟩

def escapingScratch (input : BorrowedSampleInput) :
    StateM BorrowedSamples (Codegen.Scratch Float 4 (fun i => i < 2)) :=
  pure (Codegen.Scratch.ofFn 4 2 (by decide) fun _ => input.replacement)

end DSP.Tests

#generate_cpp_effect DSP.Tests.readBorrowedSample callable
  as ReadBorrowedSample to "build/lean/codegen-test/fixtures/ReadBorrowedSample.hpp"
#generate_cpp_effect DSP.Tests.readBorrowedFirstSample callable with_contract scalar_inputs
  as ReadBorrowedFirstSample to "build/lean/codegen-test/fixtures/ReadBorrowedFirstSample.hpp"
#generate_cpp_effect DSP.Tests.replaceBorrowedSample
  as ReplaceBorrowedSample to "build/lean/codegen-test/fixtures/ReplaceBorrowedSample.hpp"

open Lean Elab Command in
run_cmd liftTermElabM do
  for (source, expected) in #[
      (``DSP.Tests.staleBorrowedBranch, "branch returned an old storage snapshot"),
      (``DSP.Tests.staleEmptyFold, "old storage snapshot"),
      (``DSP.Tests.staleLoopCapture, "effect used an old state snapshot"),
      (``DSP.Tests.staleStorageArgument, "a storage argument invalidated the current state"),
      (``DSP.Tests.staleValueReturn, "action returned an old state snapshot"),
      (``DSP.Tests.escapingScratch, "scratch storage must stay local")] do
    let mut rejected := false
    try
      let _ ← DSP.Codegen.generateEffect source "StaleBorrowedStorage"
    catch error =>
      let message ← error.toMessageData.toString
      unless (message.splitOn expected).length > 1 do
        throwError "unexpected borrowed storage rejection for {source}: {message}"
      rejected := true
    unless rejected do throwError "C++ codegen accepted an invalid storage operation in {source}"
  logInfo "Borrowed storage and local scratch rejection checks passed."

#generate_cpp_filter DSP.Tests.zohStepFloat32 response DSP.Tests.zohMagnitudeSquaredFloat32
  as OnePoleZOHLowPass32 to "build/lean/codegen-test/fixtures/OnePoleZOHLowPass32.hpp"
#generate_cpp_function_generic DSP.Tests.frequencyProbe
  as FrequencyProbeGeneric method Evaluate to "build/lean/codegen-test/fixtures/FrequencyProbeGeneric.hpp"
#generate_cpp_function DSP.Tests.frequencyProbeFloat
  as FrequencyProbe method Evaluate to "build/lean/codegen-test/fixtures/FrequencyProbe.hpp"
#generate_cpp_function DSP.Tests.frequencyProbeFloat32
  as FrequencyProbe32 method Evaluate to "build/lean/codegen-test/fixtures/FrequencyProbe32.hpp"
#generate_cpp_function_generic DSP.Tests.constantFunction
  as ConstantFunctionGeneric method Evaluate to "build/lean/codegen-test/fixtures/ConstantFunctionGeneric.hpp"
#generate_cpp_function_generic DSP.Tests.snapshotFunction
  as SnapshotFunctionGeneric method Evaluate to "build/lean/codegen-test/fixtures/SnapshotFunctionGeneric.hpp"

-- Exact table constants must not become a native transcendental evaluation.
-- The C++ tuning oracle checks both precisions against Math4096 bit for bit.
open Lean Elab Command in
run_cmd liftTermElabM do
  let (_, lines) ← DSP.Codegen.generateParts ``DSP.LinkwitzRileySplitter.prepareSection
    "ConstantPreparation" true none "Input" (preparation := true)
  let code := String.intercalate "\n" lines.toList
  unless (code.splitOn "Math4096::CosEighth(1)").length == 2 do
    throwError "constant LR damping must use the constexpr Math4096 table entry"
  unless (code.splitOn "Math4096::TanPi(input)").length == 2 do
    throwError "runtime cutoff must retain Math4096 tangent"
  if (code.splitOn "Math4096::Cos2pi(").length > 1 then
    throwError "constant cosine still performs runtime table interpolation"
  for (value, expected) in [(0.125, some 1), (-0.125, some 7), (2.125, some 1),
      (0.0625, none), (0.1, none)] do
    unless DSP.Codegen.eighthCycle value == expected do
      throwError "incorrect constant cosine phase recognition"
  logInfo "Constant Math4096 preparation regression checks passed."

open Lean Elab Command in
run_cmd liftTermElabM do
  for (function, cppName, expected) in #[
      (``DSP.Tests.scalarPreparationResult, "ScalarPreparation", "preparation must return a record"),
      (``DSP.Tests.arrayPreparation, "ArrayPreparation", "preparation input must be numeric or a record"),
      (``DSP.LinkwitzRileySplitter.prepareSection, "Prepared", "preparation name conflicts"),
      (``DSP.LinkwitzRileySplitter.prepareSection, "Prepare", "preparation name conflicts")] do
    let mut rejected := false
    try
      let _ ← DSP.Codegen.generatePreparation function cppName true
    catch error =>
      let message ← error.toMessageData.toString
      unless (message.splitOn expected).length > 1 do
        throwError "unexpected preparation rejection for {function}: {message}"
      rejected := true
    unless rejected do throwError "C++ codegen incorrectly accepted preparation {function}"
  logInfo "Standalone preparation rejection checks passed."

-- The coupled processor needs its old q values for the output. Store q0 only
-- after that read, but do not retain it across the independent output tail.
-- The native differential suite checks swaps and conditional execution too.
open Lean Elab Command in
run_cmd liftTermElabM do
  let code ← DSP.Codegen.generateGeneric ``DSP.Coupled.processor "ScheduledProcessor"
  let [beforeStore, afterStore] := code.splitOn "m_state.m_q[0] = "
    | throwError "coupled processor should store q0 once"
  unless (beforeStore.splitOn "m_state.m_model.m_C[0] * m_state.m_q[0]").length == 2 do
    throwError "coupled processor overwrites q0 before its old-state output read"
  unless (afterStore.splitOn "m_state.m_model.m_D").length == 2 do
    throwError "coupled processor delays state stores until after independent output work"
  if (code.splitOn "m_state.m_model.m_A[0][0] = ").length > 1 then
    throwError "processing should not rewrite unchanged coefficients"
  logInfo "Processor store scheduling regression checks passed."

open Lean Elab Command in
run_cmd liftTermElabM do
  for (name, expected) in #[
      (``DSP.Tests.unsupportedField, "unsupported field type"),
      (``DSP.Tests.unsupportedExtern, "unsupported external implementation"),
      (``DSP.Tests.unsupportedLiteral, "unsupported external implementation"),
      (``DSP.Tests.unsupportedDecision, "unsupported external implementation"),
      (``DSP.Tests.unsupportedStaticCount, "unsupported external implementation"),
      (``DSP.Tests.unsupportedUnsafe, "unsafe/partial definition"),
      (``DSP.Tests.wrongState, "returned state type differs"),
      (``DSP.Tests.wrongStateOnly, "returned state type differs")] do
    let mut rejected := false
    try
      let _ ← DSP.Codegen.generate name "TestProcessor"
    catch error =>
      let message ← error.toMessageData.toString
      unless (message.splitOn expected).length > 1 do
        throwError "unexpected rejection for {name}: {message}"
      rejected := true
    unless rejected do throwError "C++ codegen incorrectly accepted {name}"
  logInfo "C++ codegen rejection checks passed."

open Lean Elab Command in
run_cmd liftTermElabM do
  for (name, cppName, expected) in #[
      (``DSP.Tests.swapProcessor, "TestProcessor", "expects one arithmetic type parameter"),
      (``DSP.Tests.unsupportedGenericOrder, "TestProcessor", "unsupported generic parameter"),
      (``DSP.Tests.unsupportedGenericLiteral, "TestProcessor", "unsupported external implementation"),
      (``DSP.Tests.wrongGenericState, "TestProcessor", "returned state type differs"),
      (``DSP.Tests.arithmeticProcessor, "Vector", "processor name conflicts")] do
    let mut rejected := false
    try
      let _ ← DSP.Codegen.generateGeneric name cppName
    catch error =>
      let message ← error.toMessageData.toString
      unless (message.splitOn expected).length > 1 do
        throwError "unexpected generic rejection for {name}: {message}"
      rejected := true
    unless rejected do throwError "C++ codegen incorrectly accepted generic {name}"
  logInfo "Generic C++ codegen rejection checks passed."

open Lean Elab Command in
run_cmd liftTermElabM do
  for (name, cppName, methodName, generic, expected) in #[
      (``DSP.Tests.functionWithoutSnapshot, "Response", "Evaluate", false, "expects a Snapshot record"),
      (``DSP.Tests.functionRecordInput, "Response", "Evaluate", false, "numeric or an exported record"),
      (``DSP.Tests.functionRecordResult, "Response", "Evaluate", false, "input's numeric type"),
      (``DSP.Tests.functionExtern, "Response", "Evaluate", false, "unsupported external implementation"),
      (``DSP.Tests.functionWrongArity, "Response", "Evaluate", false, "two runtime arguments"),
      (``DSP.Tests.functionNoArguments, "Response", "Evaluate", true, "expects one arithmetic type parameter"),
      (``DSP.Tests.functionMixedNumbers, "Response", "Evaluate", false, "input's numeric type"),
      (``DSP.Tests.wrongGenericState, "Response", "Evaluate", true, "numeric or an exported record"),
      (``DSP.Tests.constantFunction, "Snapshot", "Evaluate", true, "function name conflicts"),
      (``DSP.Tests.constantFunction, "Response", "Response", true, "function name conflicts"),
      (``DSP.Tests.constantFunction, "Response", "Vector", true, "function name conflicts"),
      (``DSP.Tests.constantFunction, "Response", "Snapshot", true, "function name conflicts"),
      (``DSP.Tests.constantFunction, "Response", "Input", true, "function name conflicts"),
      (``DSP.Tests.constantFunction, "ResponseFrequencyGeneric", "Evaluate", true, "exported record"),
      (``DSP.Tests.constantFunction, "Response", "evaluate", true, "method name must be")] do
    let mut rejected := false
    try
      let _ ← DSP.Codegen.generateFunction name cppName methodName generic
    catch error =>
      let message ← error.toMessageData.toString
      unless (message.splitOn expected).length > 1 do
        throwError "unexpected function rejection for {name}: {message}"
      rejected := true
    unless rejected do throwError "C++ codegen incorrectly accepted function {name}"
  logInfo "Pure-function C++ codegen rejection checks passed."

open Lean Elab Command in
run_cmd liftTermElabM do
  for (name, cppName, expected) in #[
      (``DSP.Tests.GainState, "TestRecord", "one number type parameter"),
      (``DSP.Tests.functionWithoutSnapshot, "TestRecord", "expects a structure"),
      (``DSP.Tests.UnsupportedRecord, "TestRecord", "unsupported field type"),
      (``DSP.ResponseFrequency, "Number", "record name must be")] do
    let mut rejected := false
    try
      let _ ← DSP.Codegen.generateRecord name cppName
    catch error =>
      let message ← error.toMessageData.toString
      unless (message.splitOn expected).length > 1 do
        throwError "unexpected record rejection for {name}: {message}"
      rejected := true
    unless rejected do throwError "C++ codegen incorrectly accepted record {name}"
  logInfo "Shared-record C++ codegen rejection checks passed."

open Lean Elab Command in
run_cmd liftTermElabM do
  let low := ``DSP.OnePoleTPTLowPass.Snapshot.magnitudeSquared
  let high := ``DSP.OnePoleTPTHighPass.Snapshot.magnitudeSquared
  for (responses, expected) in #[
      (#[], "at least one response"),
      (#[(low, "MagnitudeSquared"), (low, "MagnitudeSquared")], "duplicate or reserved"),
      (#[(low, "Process")], "duplicate or reserved"),
      (#[(low, "State")], "duplicate or reserved"),
      (#[(low, "LogicalSpec")], "duplicate or reserved"),
      (#[(low, "ComputeCoefficients")], "duplicate or reserved"),
      (#[(low, "Low"), (high, "High")], "same snapshot and frequency types")] do
    let mut rejected := false
    try
      let _ ← DSP.Codegen.generateFilterResponses ``DSP.OnePoleTPTLowPass.step responses "TestFilter" true
    catch error =>
      let message ← error.toMessageData.toString
      unless (message.splitOn expected).length > 1 do
        throwError "unexpected response-list rejection: {message}"
      rejected := true
    unless rejected do throwError "C++ codegen incorrectly accepted invalid response list"
  logInfo "Multiple-response C++ codegen rejection checks passed."

namespace DSP.Tests

def coefficientWrongPrecision := OnePoleTPTLowPass.computeCoefficients (R := Float32)
def coefficientWrongReturn (spec : OnePoleTPTLowPass.LogicalSpec Float)
    (state : OnePoleTPTLowPass Float) : OnePoleTPTLowPass Float × Sample Float :=
  (OnePoleTPTLowPass.computeCoefficients spec state, ⟨0⟩)

def tptStepFloat32 := OnePoleTPTLowPass.step (R := Float32)
def tptResponseFloat32 := OnePoleTPTLowPass.Snapshot.magnitudeSquared (R := Float32)
end DSP.Tests

#generate_cpp_tuned_filter DSP.Tests.tptStepFloat32 DSP.Tests.coefficientWrongPrecision
  [DSP.Tests.tptResponseFloat32 as MagnitudeSquared]
  as OnePoleTPTLowPass32 to "build/lean/codegen-test/fixtures/OnePoleTPTLowPass32.hpp"

open Lean Elab Command in
run_cmd liftTermElabM do
  for (step, updater, responseFn, generic, expected) in #[
      (``DSP.OnePoleTPTLowPass.step, ``DSP.TPTSVF.computeCoefficients,
        ``DSP.OnePoleTPTLowPass.Snapshot.magnitudeSquared, true, "different state record"),
      (``DSP.OnePoleTPTLowPass.stepFloat, ``DSP.Tests.coefficientWrongPrecision,
        ``DSP.OnePoleTPTLowPass.Snapshot.magnitudeSquaredFloat, false, "different numeric type"),
      (``DSP.OnePoleTPTLowPass.stepFloat, ``DSP.Tests.coefficientWrongReturn,
        ``DSP.OnePoleTPTLowPass.Snapshot.magnitudeSquaredFloat, false, "must return its State")] do
    let mut rejected := false
    try
      let _ ← DSP.Codegen.generateFilterResponses step #[(responseFn,"MagnitudeSquared")]
        "TestFilter" generic (some updater)
    catch error =>
      let message ← error.toMessageData.toString
      unless (message.splitOn expected).length > 1 do
        throwError "unexpected coefficient rejection for {updater}: {message}"
      rejected := true
    unless rejected do throwError "C++ codegen incorrectly accepted coefficient updater {updater}"
  logInfo "Coefficient updater rejection checks passed."

namespace DSP.Tests

def splitterTwoBandTuning {R : Type} [OfNat R 1] [OfNat R 8] [Add R] [Mul R]
    [Div R] [FMA R] [Trig R] : LinkwitzRileySplitter.LogicalSpec 2 R →
      LinkwitzRileySplitter.State 2 R → LinkwitzRileySplitter.State 2 R :=
  LinkwitzRileySplitter.computeCoefficients
def splitterWrongCapture {R : Type} (spec : TPTSVF.LogicalSpec R) : TPTSVF.Snapshot R :=
  ⟨spec.cutoff,spec.q⟩
def splitterScalarCapture {R : Type} (spec : LinkwitzRileySplitter.LogicalSpec 4 R) : R :=
  spec.tree.value

def captureWrongPrecision (spec : OnePoleTPTLowPass.LogicalSpec Float)
    (state : OnePoleTPTLowPass Float) : OnePoleTPTLowPass Float × OnePoleTPTLowPass.Snapshot Float32 :=
  (OnePoleTPTLowPass.computeCoefficients spec state, ⟨0⟩)
end DSP.Tests

open Lean Elab Command in
run_cmd liftTermElabM do
  for (tuning, capture, expected) in #[
      (``DSP.Tests.splitterTwoBandTuning, ``DSP.LinkwitzRileySplitter.makeSnapshot4Band, "different state record"),
      (``DSP.LinkwitzRileySplitter.computeCoefficients4Band, ``DSP.Tests.splitterWrongCapture, "different logical specification"),
      (``DSP.LinkwitzRileySplitter.computeCoefficients4Band, ``DSP.Tests.splitterScalarCapture, "must return a record")] do
    let mut rejected := false
    try
      let _ ← DSP.Codegen.generateTunedSnapshot ``DSP.LinkwitzRileySplitter.step4Band tuning capture "TestSplitter"
    catch error =>
      let message ← error.toMessageData.toString
      unless (message.splitOn expected).length > 1 do
        throwError "unexpected snapshot rejection: {message}"
      rejected := true
    unless rejected do throwError "C++ codegen incorrectly accepted incompatible splitter signatures"
  logInfo "Tuned snapshot signature rejection checks passed."

namespace DSP.Tests

def nativeNatDecision (a b : Nat) : Decidable (a < b) := Nat.decLt a b
@[implemented_by nativeNatDecision] def alternateNatDecision (a b : Nat) : Decidable (a < b) :=
  Nat.decLt a b

def staticExternDecision (state : SwapState) (input : SwapInput) : SwapState :=
  @ite SwapState (3 < 4) (alternateNatDecision 3 4) state ⟨input.value,input.value⟩

@[reducible] def reverseNatOrder : LT Nat := ⟨fun a b => Nat.lt b a⟩
def staticCustomOrder (state : SwapState) (input : SwapInput) : SwapState :=
  @ite SwapState (@LT.lt Nat reverseNatOrder 3 4) (Nat.decLt 4 3) state ⟨input.value,input.value⟩

end DSP.Tests

open Lean Elab Command in
run_cmd liftTermElabM do
  for name in #[``DSP.Tests.staticExternDecision, ``DSP.Tests.staticCustomOrder] do
    let mut rejected := false
    try
      let _ ← DSP.Codegen.generate name "TestProcessor"
    catch error =>
      let message ← error.toMessageData.toString
      unless (message.splitOn "unsupported external implementation").length > 1 do
        throwError "unexpected static comparison rejection: {message}"
      rejected := true
    unless rejected do throwError "C++ codegen bypassed the static decision boundary for {name}"
  logInfo "Static topology comparison boundary checks passed."

open Lean Elab Command in
run_cmd liftTermElabM do
  for (updater, expected) in #[
      (``DSP.OnePoleTPTLowPass.computeCoefficientsFloat, "State and the response Snapshot"),
      (``DSP.Tests.coefficientWrongReturn, "State and the response Snapshot"),
      (``DSP.Tests.captureWrongPrecision, "State and the response Snapshot")] do
    let mut rejected := false
    try
      let _ ← DSP.Codegen.generateFilterResponses ``DSP.OnePoleTPTLowPass.stepFloat
        #[(``DSP.OnePoleTPTLowPass.Snapshot.magnitudeSquaredFloat,"MagnitudeSquared")]
        "TestFilter" false (some updater) true
    catch error =>
      let message ← error.toMessageData.toString
      unless (message.splitOn expected).length > 1 do
        throwError "unexpected capture rejection: {message}"
      rejected := true
    unless rejected do throwError "C++ codegen incorrectly accepted snapshot capture {updater}"
  logInfo "Snapshot capture rejection checks passed."

open Lean Elab Command in
run_cmd liftTermElabM do
  for (updater, expected) in #[
      (``DSP.TPTSVF.prepareCoefficientsFloat, "prepared updater input must be the response Snapshot"),
      (``DSP.OnePoleTPTLowPass.prepareCoefficientsFloat, "different state record"),
      (``DSP.TPTSVF.prepareFromSnapshot, "two runtime arguments")] do
    let mut rejected := false
    try
      let _ ← DSP.Codegen.generateFilterResponses ``DSP.TPTSVF.stepFloat
        #[(``DSP.TPTSVF.Snapshot.bandPassMagnitudeSquaredFloat,"BandPassMagnitudeSquared")]
        "TestFilter" false (some ``DSP.TPTSVF.prepareCoefficientsFloat) true (some updater)
    catch error =>
      let message ← error.toMessageData.toString
      unless (message.splitOn expected).length > 1 do
        throwError "unexpected prepared updater rejection: {message}"
      rejected := true
    unless rejected do throwError "C++ codegen incorrectly accepted prepared updater {updater}"
  logInfo "Prepared snapshot updater rejection checks passed."

def DSP.Tests.unrelatedReset {R : Type} (state : DSP.OnePoleZOHLowPass R) := state

def DSP.Tests.unrelatedResetFloat := DSP.Tests.unrelatedReset (R := Float)

open Lean Elab Command in
run_cmd liftTermElabM do
  for (resetName, expected) in #[
      (``DSP.Tests.unrelatedReset, "reset must take and return"),
      (``DSP.Tests.unrelatedResetFloat, "expects one arithmetic type parameter")] do
    let mut rejected := false
    try
      let _ ← DSP.Codegen.generateFilterResponses ``DSP.OnePoleTPTLowPass.step
        #[(``DSP.OnePoleTPTLowPass.Snapshot.magnitudeSquared, "MagnitudeSquared")]
        "SampledReset" true (some ``DSP.OnePoleTPTLowPass.prepareCoefficients) true
        (reset := some resetName)
    catch error =>
      let message ← error.toMessageData.toString
      unless (message.splitOn expected).length > 1 do
        throwError "unexpected sampled reset rejection: {message}"
      rejected := true
    unless rejected do throwError "C++ codegen incorrectly accepted mismatched sampled reset"
  logInfo "Sampled filter reset signature rejection checks passed."

namespace DSP.Tests

def scalarPreparation {R : Type} (input : R) := input

def invalidPreparation {R : Type} [Add R] (a b : R) : DSP.Sample R := ⟨a+b⟩

end DSP.Tests

open Lean Elab Command in
run_cmd liftTermElabM do
  for (name, expected) in #[
      (``DSP.Tests.scalarPreparation, "preparation must return a record"),
      (``DSP.Tests.invalidPreparation, "unsupported generic parameter")] do
    let mut rejected := false
    try
      let _ ← DSP.Codegen.generateParts name "TestPreparation" true none "Input" (preparation := true)
    catch error =>
      let message ← error.toMessageData.toString
      unless (message.splitOn expected).length > 1 do
        throwError "unexpected preparation rejection: {message}"
      rejected := true
    unless rejected do throwError "C++ codegen accepted invalid preparation {name}"
  logInfo "Prepared bank function boundary checks passed."

namespace DSP.Tests

def wrongCompactReset {R : Type} [OfNat R 0] (s : OnePoleTPTLowPass.Runtime.State R) :
    OnePoleTPTLowPass.Runtime.State R × TPTSVF.Runtime.Output R :=
  (s, ⟨0,0,0,0,0⟩)

def unexpectedResetOutput {R : Type} [OfNat R 0] (s : OnePoleZOHLowPass R) :
    OnePoleZOHLowPass R × Sample R := (s, ⟨0⟩)

-- The returned observation must read the old memory before Reset clears it.
def resetWithOldMemory {R : Type} [OfNat R 0] (s : OnePoleTPTLowPass.Runtime.State R) :
    OnePoleTPTLowPass.Runtime.State R × Sample R := (⟨s.G, 0⟩, ⟨s.s⟩)

def resetWithOldMemoryFloat := resetWithOldMemory (R := Float)

end DSP.Tests

#generate_cpp_sampled_filter DSP.OnePoleTPTLowPass.Runtime.processFloat DSP.OnePoleTPTLowPass.Runtime.tuneFloat
  snapshotWith DSP.OnePoleTPTLowPass.Runtime.snapshotFloat
  resetWith DSP.Tests.resetWithOldMemoryFloat
  [DSP.OnePoleTPTLowPass.Runtime.Snapshot.magnitudeSquaredFloat as MagnitudeSquared]
  as CompactResetProbe to "build/lean/codegen-test/fixtures/CompactResetProbe.hpp"

open Lean Elab Command in
run_cmd liftTermElabM do
  for (stepName, tuningName, responseName, snapshotName, resetName, expected) in #[
      (``DSP.OnePoleTPTLowPass.Runtime.process, ``DSP.OnePoleTPTLowPass.Runtime.tune,
        ``DSP.OnePoleTPTLowPass.Runtime.Snapshot.magnitudeSquared, ``DSP.OnePoleTPTLowPass.Runtime.snapshot, ``DSP.Tests.wrongCompactReset,
        "reset output differs"),
      (``DSP.OnePoleZOHLowPass.step, ``DSP.OnePoleZOHLowPass.computeCoefficients,
        ``DSP.OnePoleZOHLowPass.Snapshot.magnitudeSquared, ``DSP.OnePoleZOHLowPass.snapshot,
        ``DSP.Tests.unexpectedResetOutput,
        "reset returns Output for a state-only processor")] do
    let mut rejected := false
    try
      let _ ← DSP.Codegen.generateFilterResponses stepName #[(responseName, "MagnitudeSquared")]
        "ResetOutput" true (some tuningName) true (reset := some resetName) (stateCapture := some snapshotName)
    catch error =>
      let message ← error.toMessageData.toString
      unless (message.splitOn expected).length > 1 do
        throwError "unexpected compact reset rejection: {message}"
      rejected := true
    unless rejected do throwError "C++ codegen accepted an unrelated reset output"
  logInfo "Compact reset output identity checks passed."
