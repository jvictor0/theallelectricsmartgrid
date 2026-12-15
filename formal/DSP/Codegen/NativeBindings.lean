import Lean
import DSP.AdaptiveWaveTable
import DSP.Atomic
import DSP.ChannelMean
import DSP.DelayBuffer.Quad
import DSP.DelayMath
import DSP.FourierStorage
import DSP.Nonlinear
import DSP.PriorityQueueStorage
import DSP.UnitPhase
import DSP.Widening
import DSP.Word32Lanes
import DSP.Codegen.Index
import DSP.Codegen.Rational

namespace DSP.Codegen

open Lean

inductive FourierStep where
  | previous
  | current
  | forward
  | inverse

inductive FourierRow where
  | sample
  | real
  | imag

def FourierRow.place (field : FourierRow) (receiver index : String) : String :=
  match field with
  | .sample => s!"{receiver}.m_table[{index}]"
  | .real => s!"{receiver}.m_components[{index}].m_real"
  | .imag => s!"{receiver}.m_components[{index}].m_imag"

inductive FourierField where
  | sample
  | sampleRow
  | packedRow
  | real
  | imag
  | clearBin
  | putRow (field : FourierRow)

inductive StateInterpretation where
  | fourier
  | ownedFourier (step : FourierStep)
  | fourierField (field : FourierField)
  | priority

/-- A native implementation of a `StateM` storage or numeric primitive.
The method acts on the single borrowed state and returns its observation. -/
structure StateBinding where
  source : Name
  method : String
  arguments : Nat
  generated : Array Name := #[]
  interpretation : Option StateInterpretation := none
  indexed : Bool := false

/-- Template parameters for a registered native state member. -/
inductive StorageParameter where
  | number (argument : Nat)
  | scalar (argument : Nat)
  | packed (argument : Nat)
  | channels
  | natural (argument : Nat)

structure StorageBinding where
  source : Name
  cppName : String
  header : String
  parameters : Array StorageParameter

structure RecordExport where
  cppName : String
  header : String

inductive BitVecLowering where
  | fromNat
  | laneIndices
  | bitwise (operator : String)
  | wrapping (operator : String)
  | complement
  | shift (right : Bool)
  | testBit (bounded : Bool)

inductive NumericLowering where
  | typeField
  | trig (method : String)
  | expDecay
  | exp2
  | log2
  | floor
  | phaseTurns (wideDivision : Bool)
  | decay
  | tanh
  | sqrt
  | channelMean
  | ifLess
  | fma
  | splat
  | splatNat
  | convert
  | anyDifferent
  | abs
  | word32 (operation : BitVecLowering)
  | libm (method result : String)

inductive PackedStorageLowering where
  | sampleWord (fromWord : Bool)
  | sampleAges
  | broadcastLane
  | gather
  | gatherScalars
  | readLane
  | indexValues

inductive ValueLowering where
  | constantLog2
  | numeric (operation : NumericLowering)
  | integer (method type : String) (operands : Nat)
  | integerCast (source target : String)
  | wordCall (method result : String) (operands : Array String)
  | bitVec (operation : BitVecLowering)
  | packedStorage (operation : PackedStorageLowering)
  | fourierRead (row : FourierRow)
  | waveTableBank

inductive NativeBinding where
  | action (binding : StateBinding)
  | storage (binding : StorageBinding)
  | record (source : Name) (target : RecordExport)
  | value (source : Name) (lowering : ValueLowering)
  /-- Correspond to the fields of an arithmetic class in declaration order. -/
  | arithmetic (source : Name) (fields : Array NumericLowering)

private def native (source : Name) (method : String) (arguments : Nat) : NativeBinding :=
  .action { source, method, arguments }

private def fourierField (source : Name) (field : FourierField) (arguments : Nat) : NativeBinding :=
  .action {source, method := "", arguments, interpretation := some (.fourierField field)}

private def numeric (source : Name) (operation : NumericLowering) : NativeBinding :=
  .value source (.numeric operation)

private def integer (source : Name) (method type : String) (operands : Nat) : NativeBinding :=
  .value source (.integer method type operands)

def rationalWord := "CodegenRational::Value"

/-- The native storage and numeric allowlist. Generated adapters require their
underlying Lean procedures to have been exported. -/
def nativeBindings : Array NativeBinding := #[
  .arithmetic ``Trig #[.trig "Sin2pi", .trig "Cos2pi", .trig "TanPi"],
  .arithmetic ``SatSin #[.trig "SatSin2pi"],
  .arithmetic ``UnitTrig #[.trig "Sin2piUnit", .trig "Cos2piUnit", .trig "CosPiUnit", .trig "SatNegCosPiUnit"],
  .arithmetic ``Widening #[.typeField, .convert, .convert],
  .arithmetic ``LaneOps #[.typeField, .splat, .splatNat, .anyDifferent, .abs, .floor],
  .arithmetic ``Word32Lanes #[.typeField, .word32 .fromNat, .word32 .laneIndices,
    .word32 (.wrapping "+"), .word32 (.wrapping "*"), .word32 (.bitwise "&"),
    .word32 (.bitwise "^"), .word32 (.shift false), .word32 (.shift true), .ifLess, .convert],
  .arithmetic ``ExpDecay #[.expDecay],
  .arithmetic ``BinaryLog #[.log2],
  .value ``BinaryLog.constant .constantLog2,
  .arithmetic ``DelayMath #[.exp2, .floor, .phaseTurns false, .decay],
  .arithmetic ``Tanh #[.tanh],
  .arithmetic ``SquareRoot #[.sqrt],
  .arithmetic ``ChannelMean #[.channelMean],
  .arithmetic ``IfLess #[.ifLess],
  .arithmetic ``FMA #[.fma],
  numeric ``Trig.sinFloat (.trig "Sin2pi"),
  numeric ``Trig.sinFloat32 (.trig "Sin2pi"),
  numeric ``Trig.cosFloat (.trig "Cos2pi"),
  numeric ``Trig.cosFloat32 (.trig "Cos2pi"),
  numeric ``Trig.tanFloat (.trig "TanPi"),
  numeric ``Trig.tanFloat32 (.trig "TanPi"),
  numeric ``SatSin.float (.trig "SatSin2pi"),
  numeric ``SatSin.float32 (.trig "SatSin2pi"),
  numeric ``UnitTrig.sineFloat (.trig "Sin2piUnit"),
  numeric ``UnitTrig.sineFloat32 (.trig "Sin2piUnit"),
  numeric ``UnitTrig.cosineFloat (.trig "Cos2piUnit"),
  numeric ``UnitTrig.cosineFloat32 (.trig "Cos2piUnit"),
  numeric ``UnitTrig.halfCosineFloat (.trig "CosPiUnit"),
  numeric ``UnitTrig.halfCosineFloat32 (.trig "CosPiUnit"),
  numeric ``UnitTrig.saturatedFloat (.trig "SatNegCosPiUnit"),
  numeric ``UnitTrig.saturatedFloat32 (.trig "SatNegCosPiUnit"),
  numeric ``ExpDecay.float .expDecay,
  numeric ``ExpDecay.float32 .expDecay,
  numeric ``DelayMath.exp2Float .exp2,
  numeric ``DelayMath.exp2Float32 .exp2,
  numeric ``DelayMath.floorFloat .floor,
  numeric ``DelayMath.floorFloat32 .floor,
  numeric ``DelayMath.phaseFloat (.phaseTurns false),
  numeric ``DelayMath.phaseFloat32 (.phaseTurns false),
  numeric ``DelayMath.phaseFloat32Wide (.phaseTurns true),
  numeric ``DelayMath.decayFloat .decay,
  numeric ``DelayMath.decayFloat32 .decay,
  numeric ``FMA.float .fma,
  numeric ``FMA.float32 .fma,
  numeric ``Float.sqrt .sqrt,
  numeric ``Float32.sqrt .sqrt,
  numeric ``Float.floor (.libm "floor" "double"),
  numeric ``Float32.floor (.libm "floor" "float"),
  numeric ``Float.ceil (.libm "ceil" "double"),
  numeric ``Float.round (.libm "round" "double"),
  numeric ``Float.isFinite (.libm "isfinite" "bool"),
  numeric ``Float.exp (.libm "exp" "double"),
  numeric ``Float.log (.libm "log" "double"),
  numeric ``Float.log2 (.libm "log2" "double"),
  numeric ``Float.cos (.libm "cos" "double"),
  numeric ``Float.tan (.libm "tan" "double"),
  integer ``Index.floorDiv "CodegenInteger::FloorDiv" "std::int64_t" 2,
  integer ``Index.floorMod "CodegenInteger::FloorMod" "std::int64_t" 2,
  integer ``Index.gcdNat "std::gcd<size_t, size_t>" "size_t" 2,
  .value ``Rat.ofInt (.wordCall "CodegenRational::FromInt" rationalWord #["std::int64_t"]),
  .value ``Rat.blt (.wordCall "CodegenRational::Less" "bool" #[rationalWord, rationalWord]),
  .value ``Rat.floor (.wordCall "CodegenRational::Floor" "std::int64_t" #[rationalWord]),
  .value ``Rational.toFloat (.wordCall "CodegenRational::ToFloat" "double" #[rationalWord]),
  .value ``Rational.add (.wordCall "CodegenRational::Add" rationalWord #[rationalWord, rationalWord]),
  .value ``Rational.sub (.wordCall "CodegenRational::Subtract" rationalWord #[rationalWord, rationalWord]),
  .value ``Rational.mul (.wordCall "CodegenRational::Multiply" rationalWord #[rationalWord, rationalWord]),
  .value ``UInt8.ofNat (.integerCast "size_t" "std::uint8_t"),
  .value ``UInt8.toNat (.integerCast "std::uint8_t" "size_t"),
  .value ``BitVec.ofNat (.bitVec .fromNat),
  .value ``BitVec.and (.bitVec (.bitwise "&")),
  .value ``BitVec.or (.bitVec (.bitwise "|")),
  .value ``BitVec.xor (.bitVec (.bitwise "^")),
  .value ``BitVec.not (.bitVec .complement),
  .value ``BitVec.shiftLeft (.bitVec (.shift false)),
  .value ``BitVec.ushiftRight (.bitVec (.shift true)),
  .value ``BitVec.add (.bitVec (.wrapping "+")),
  .value ``BitVec.mul (.bitVec (.wrapping "*")),
  .value ``BitVec.getLsb (.bitVec (.testBit true)),
  .value ``BitVec.getLsbD (.bitVec (.testBit false)),
  .value ``DelayBuffer.SampleIndex.ofWord (.packedStorage (.sampleWord true)),
  .value ``DelayBuffer.SampleIndex.toWord (.packedStorage (.sampleWord false)),
  .value ``DelayBuffer.SampleAges.toAges (.packedStorage .sampleAges),
  .value ``BroadcastLane.lane (.packedStorage .broadcastLane),
  .value ``Gather.gather (.packedStorage .gather),
  .value ``GatherScalars.gather (.packedStorage .gatherScalars),
  .value ``ReadLane.read (.packedStorage .readLane),
  .value ``IndexValues.values (.packedStorage .indexValues),
  .record `DSP.ResponseFrequency ⟨"ResponseFrequencyGeneric", "ResponseFrequency.hpp"⟩,
  .storage ⟨`DSP.DelayBuffer, "CircularBufferGeneric", "CircularBuffer.hpp",
    #[.number 1, .channels, .natural 0]⟩,
  .storage ⟨`PhaseTime.InverseRuntime.OwnedInverter, "TimeWarpInverter", "TimeWarpInverter.hpp",
    #[.natural 0, .natural 1]⟩,
  .storage ⟨``Atomic.Cell, "AtomicCell", "AtomicStorage.hpp", #[.scalar 0]⟩,
  .storage ⟨``Atomic.Buffer, "AtomicBuffer", "AtomicStorage.hpp", #[.scalar 0, .natural 1]⟩,
  .storage ⟨``FourierStorage.OwnedSamples, "FourierOwnedSamples", "FourierStorage.hpp", #[.packed 0, .natural 1]⟩,
  .storage ⟨``FourierStorage.OwnedSpectrum, "FourierOwnedSpectrum", "FourierStorage.hpp", #[.packed 0, .natural 1]⟩,
  .storage ⟨``FourierStorage.OwnedWorkspace, "FourierOwnedWorkspace", "FourierStorage.hpp", #[.packed 0, .natural 1]⟩,
  .storage ⟨``FourierStorage.InverseWorkspace, "FourierInverseWorkspace", "FourierStorage.hpp", #[.packed 0, .natural 1]⟩,
  .storage ⟨``AdaptiveWaveTable.BankSlot, "AdaptiveWaveTableSlot", "AdaptiveWaveTableBank.hpp", #[.number 0, .channels]⟩,
  .value ``AdaptiveWaveTable.BankSlot.selected .waveTableBank,
  native ``Atomic.load "load" 0,
  native ``Atomic.store "store" 1,
  .action { source := ``Atomic.loadAt, method := "load", arguments := 1, indexed := true },
  .action { source := ``Atomic.storeAt, method := "store", arguments := 2, indexed := true },
  native `DSP.DelayBuffer.readWrappedAge "ReadWrappedAge" 1,
  native `DSP.DelayBuffer.readAgeOffsets "ReadAgeOffsets" 2,
  native `DSP.DelayBuffer.pushFrame "Push" 1,
  native `DSP.DelayBuffer.clear "Clear" 0,
  .action { source := ``FourierStorage.fft, method := "FFT", arguments := 0, interpretation := some .fourier },
  .action { source := ``FourierStorage.ifft, method := "IFFT", arguments := 0, interpretation := some .fourier },
  .action {
    source := ``FourierStorage.forwardPrevious
    method := "Transform"
    arguments := 0
    interpretation := some (.ownedFourier .previous) },
  .action {
    source := ``FourierStorage.forwardCurrent
    method := "Transform"
    arguments := 0
    interpretation := some (.ownedFourier .current) },
  .action {
    source := ``FourierStorage.forward
    method := "Transform"
    arguments := 0
    interpretation := some (.ownedFourier .forward) },
  .action {
    source := ``FourierStorage.inverseShared
    method := "InverseTransform"
    arguments := 0
    interpretation := some (.ownedFourier .inverse) },
  .action {
    source := ``FourierStorage.inverse
    method := "InverseTransform"
    arguments := 0
    interpretation := some (.ownedFourier .inverse) },
  .value ``FourierStorage.OwnedSamples.at (.fourierRead .sample),
  .value ``FourierStorage.OwnedSpectrum.realAt (.fourierRead .real),
  .value ``FourierStorage.OwnedSpectrum.imagAt (.fourierRead .imag),
  fourierField ``FourierStorage.OwnedSamples.put (.putRow .sample) 2,
  fourierField ``FourierStorage.OwnedSpectrum.putReal (.putRow .real) 2,
  fourierField ``FourierStorage.OwnedSpectrum.putImag (.putRow .imag) 2,
  fourierField ``FourierStorage.OwnedSamples.readLane .sample 2,
  fourierField ``FourierStorage.OwnedSamples.readPackedRow .packedRow 1,
  fourierField ``FourierStorage.OwnedSamples.writeLane .sample 3,
  fourierField ``FourierStorage.OwnedSamples.writeRow .sampleRow 2,
  fourierField ``FourierStorage.OwnedSpectrum.readReal .real 2,
  fourierField ``FourierStorage.OwnedSpectrum.readImag .imag 2,
  fourierField ``FourierStorage.OwnedSpectrum.writeReal .real 3,
  fourierField ``FourierStorage.OwnedSpectrum.writeImag .imag 3,
  fourierField ``FourierStorage.OwnedSpectrum.clearBin .clearBin 1,
  .action ⟨`PhaseTime.InverseRuntime.OwnedInverter.write, "Write", 2,
    #[`PhaseTime.InverseRuntime.writeFloat], none, false⟩,
  .action { source := ``PriorityQueueStorage.push, method := "Push", arguments := 2, interpretation := some .priority },
  .action { source := ``PriorityQueueStorage.pop, method := "TryPop", arguments := 0, interpretation := some .priority }]

def stateBindings : Array StateBinding := nativeBindings.filterMap fun
  | .action binding => some binding
  | _ => none

def storageBindings : Array StorageBinding := nativeBindings.filterMap fun
  | .storage binding => some binding
  | _ => none

def nativeRecords : NameMap RecordExport := nativeBindings.foldl (init := ∅) fun records entry =>
  match entry with
  | .record source record => records.insert source record
  | _ => records

def valueLowerings : NameMap ValueLowering := nativeBindings.foldl (init := ∅) fun bindings entry =>
  match entry with
  | .value source lowering => bindings.insert source lowering
  | _ => bindings

def arithmeticLowerings : NameMap (Array NumericLowering) := nativeBindings.foldl (init := ∅) fun bindings entry =>
  match entry with
  | .arithmetic source fields => bindings.insert source fields
  | _ => bindings

end DSP.Codegen
