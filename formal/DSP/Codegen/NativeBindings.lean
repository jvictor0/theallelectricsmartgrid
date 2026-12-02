import Lean
import DSP.ChannelMean
import DSP.DelayBuffer.Quad
import DSP.DelayMath
import DSP.FourierStorage
import DSP.Nonlinear
import DSP.UnitPhase
import DSP.Widening
import DSP.Word32Lanes
import DSP.Codegen.Index
import DSP.Codegen.Rational

namespace DSP.Codegen

open Lean

/-- A native implementation of a `StateM` storage or numeric primitive.
The method acts on the single borrowed state and returns its observation. -/
structure StateBinding where
  source : Name
  method : String
  arguments : Nat
  generated : Array Name := #[]

/-- Template parameters for a registered native state member. -/
inductive StorageParameter where
  | number (argument : Nat)
  | channels
  | natural (argument : Nat)
  | boolean (value : Bool)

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
  | phaseTurns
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
  | numeric (operation : NumericLowering)
  | integer (method type : String) (operands : Nat)
  | integerCast (source target : String)
  | wordCall (method result : String) (operands : Array String)
  | bitVec (operation : BitVecLowering)
  | packedStorage (operation : PackedStorageLowering)

inductive NativeBinding where
  | action (binding : StateBinding)
  | storage (binding : StorageBinding)
  | record (source : Name) (target : RecordExport)
  | value (source : Name) (lowering : ValueLowering)
  /-- Correspond to the fields of an arithmetic class in declaration order. -/
  | arithmetic (source : Name) (fields : Array NumericLowering)

private def native (source : Name) (method : String) (arguments : Nat) : NativeBinding :=
  .action ⟨source, method, arguments, #[]⟩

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
  .arithmetic ``DelayMath #[.exp2, .floor, .phaseTurns, .decay],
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
  numeric ``DelayMath.phaseFloat .phaseTurns,
  numeric ``DelayMath.phaseFloat32 .phaseTurns,
  numeric ``DelayMath.decayFloat .decay,
  numeric ``DelayMath.decayFloat32 .decay,
  numeric ``FMA.float .fma,
  numeric ``FMA.float32 .fma,
  numeric ``Float.sqrt .sqrt,
  numeric ``Float32.sqrt .sqrt,
  numeric ``Float.floor (.libm "floor" "double"),
  numeric ``Float32.floor (.libm "floor" "float"),
  numeric ``Float.ceil (.libm "ceil" "double"),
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
  .storage ⟨`DSP.WanderingRandomLFO.Stream, "PackedWanderingRandomLFO", "WanderingRandomLFO.hpp",
    #[.number 0, .channels, .boolean false]⟩,
  .storage ⟨`DSP.WanderingRandomLFO.FramedStream, "PackedWanderingRandomLFO", "WanderingRandomLFO.hpp",
    #[.number 0, .channels, .boolean true]⟩,
  .storage ⟨`PhaseTime.InverseRuntime.OwnedInverter, "TimeWarpInverter", "TimeWarpInverter.hpp",
    #[.natural 0, .natural 1]⟩,
  native `DSP.DelayBuffer.readWrappedAge "ReadWrappedAge" 1,
  native `DSP.DelayBuffer.readAgeOffsets "ReadAgeOffsets" 2,
  native `DSP.DelayBuffer.pushFrame "Push" 1,
  native `DSP.DelayBuffer.clear "Clear" 0,
  native ``FourierStorage.fft "FFT" 0,
  native ``FourierStorage.ifft "IFFT" 0,
  .action ⟨`DSP.WanderingRandomLFO.FramedStream.initialize, "Initialize", 2,
    #[`DSP.WanderingRandomLFO.initializeFramed32, `DSP.WanderingRandomLFO.initializeFramed64]⟩,
  .action ⟨`DSP.WanderingRandomLFO.Stream.initialize, "Initialize", 2,
    #[`DSP.WanderingRandomLFO.initialize32, `DSP.WanderingRandomLFO.initialize64]⟩,
  .action ⟨`DSP.WanderingRandomLFO.FramedStream.nextValue, "NextSpline", 0,
    #[`DSP.WanderingRandomLFO.processFramed32, `DSP.WanderingRandomLFO.processFramed64]⟩,
  .action ⟨`DSP.WanderingRandomLFO.Stream.nextValue, "NextSpline", 0,
    #[`DSP.WanderingRandomLFO.process32, `DSP.WanderingRandomLFO.process64]⟩,
  .action ⟨`PhaseTime.InverseRuntime.OwnedInverter.write, "Write", 2,
    #[`PhaseTime.InverseRuntime.writeFloat]⟩,
  native `DSP.Resynthesis.PVDR.Storage.magnitude "Magnitude" 2,
  native `DSP.Resynthesis.PVDR.Storage.previousMagnitude "PreviousMagnitude" 2,
  native `DSP.Resynthesis.PVDR.Storage.phase "AnalysisPhase" 2,
  native `DSP.Resynthesis.PVDR.Storage.omega "Omega" 2,
  native `DSP.Resynthesis.PVDR.Storage.gate "Gate" 2,
  native `DSP.Resynthesis.PVDR.Storage.setGate "SetGate" 3,
  native `DSP.Resynthesis.PVDR.Storage.computed "Computed" 2,
  native `DSP.Resynthesis.PVDR.Storage.link "Link" 2,
  native `DSP.Resynthesis.PVDR.Storage.put "Put" 3,
  native `DSP.Resynthesis.PVDR.Storage.push "Push" 1,
  native `DSP.Resynthesis.PVDR.Storage.pop "Pop" 0,
  .action ⟨`DSP.Resynthesis.PVDR.Storage.nextPhase, "NextPhase", 1, #[`DSP.Random.phaseIncrement]⟩,
  native `DSP.Resynthesis.SpectrumStorage.controls "Controls" 1,
  native `DSP.Resynthesis.SpectrumStorage.graphSize "GraphSize" 1,
  native `DSP.Resynthesis.SpectrumStorage.visitAt "VisitAt" 2,
  native `DSP.Resynthesis.SpectrumStorage.gate "Gate" 2,
  native `DSP.Resynthesis.SpectrumStorage.analysisPhase "AnalysisPhase" 2,
  native `DSP.Resynthesis.SpectrumStorage.omega "Omega" 2,
  native `DSP.Resynthesis.SpectrumStorage.setOmega "SetOmega" 3,
  native `DSP.Resynthesis.SpectrumStorage.synthesisMagnitude "SynthesisMagnitude" 2,
  native `DSP.Resynthesis.SpectrumStorage.phase "Phase" 3,
  native `DSP.Resynthesis.SpectrumStorage.setPhase "SetPhase" 4,
  native `DSP.Resynthesis.SpectrumStorage.clearOutput "ClearOutput" 0,
  native `DSP.Resynthesis.SpectrumStorage.coefficient "Coefficient" 2,
  native `DSP.Resynthesis.SpectrumStorage.setCoefficient "SetCoefficient" 3,
  native `DSP.Resynthesis.SpectrumStorage.polar "Polar" 2,
  native `DSP.Resynthesis.SpectrumStorage.round "Round" 1,
  native `DSP.Resynthesis.SpectrumStorage.ratio "Ratio" 1,
  native `DSP.Resynthesis.SpectrumStorage.drive "Drive" 1,
  native `DSP.Resynthesis.FrameStorage.fft "FFT" 1,
  native `DSP.Resynthesis.FrameStorage.ifft "IFFT" 0,
  native `DSP.Resynthesis.FrameStorage.measurement "Measurement" 2,
  native `DSP.Resynthesis.FrameStorage.previousPhase "PreviousPhase" 2,
  native `DSP.Resynthesis.FrameStorage.current "Current" 2,
  native `DSP.Resynthesis.FrameStorage.setPrevious "SetPrevious" 3,
  native `DSP.Resynthesis.FrameStorage.setCurrent "SetCurrent" 4,
  native `DSP.Resynthesis.FrameStorage.magnitude "SynthesisMagnitude" 2,
  native `DSP.Resynthesis.FrameStorage.setMagnitude "SetMagnitude" 3,
  native `DSP.Resynthesis.FrameStorage.slewCutoff "SlewCutoff" 1,
  native `DSP.Resynthesis.FrameStorage.slewCoefficient "SlewCoefficient" 1,
  native `DSP.Resynthesis.FrameStorage.getSample "GetSample" 2,
  native `DSP.Resynthesis.FrameStorage.putSample "PutSample" 3,
  native `DSP.Resynthesis.FrameStorage.window "Window" 1,
  native `DSP.Resynthesis.FrameStorage.clearAnalysisMagnitude "ClearAnalysisMagnitude" 1,
  native `DSP.Resynthesis.FrameStorage.clearPreviousMagnitude "ClearPreviousMagnitude" 1,
  native `DSP.Resynthesis.FrameStorage.clearAnalysisPhase "ClearAnalysisPhase" 1,
  native `DSP.Resynthesis.FrameStorage.clearPreviousPhase "ClearPreviousPhase" 1,
  native `DSP.Resynthesis.FrameStorage.clearOmega "ClearOmega" 1,
  native `DSP.Resynthesis.FrameStorage.clearOscillatorPhase "ClearOscillatorPhase" 2,
  native `DSP.Resynthesis.FrameStorage.clearGates "ClearGates" 1,
  native `DSP.Resynthesis.FrameStorage.clearOrder "ClearOrder" 1,
  native `DSP.Resynthesis.FrameStorage.clearMagnitude "ClearMagnitude" 1,
  native `DSP.Resynthesis.FrameStorage.setSlewCutoff "SetSlewCutoff" 2,
  native `PhaseTime.InverseRuntime.Storage.beginRevision "BeginWrite" 0,
  native `PhaseTime.InverseRuntime.Storage.endRevision "EndWrite" 0,
  native `PhaseTime.InverseRuntime.Storage.capacityMinusOne "CapacityMinusOne" 0,
  native `PhaseTime.InverseRuntime.Storage.gridResolution "GridResolution" 0,
  native `PhaseTime.InverseRuntime.Storage.base "LoadBase" 1,
  native `PhaseTime.InverseRuntime.Storage.fallback "LoadFallback" 1,
  native `PhaseTime.InverseRuntime.Storage.cut "LoadCut" 1,
  native `PhaseTime.InverseRuntime.Storage.startDelta "LoadStartDelta" 1,
  native `PhaseTime.InverseRuntime.Storage.endDelta "LoadEndDelta" 1,
  native `PhaseTime.InverseRuntime.Storage.seed "LoadSeed" 0,
  native `PhaseTime.InverseRuntime.Storage.frontier "LoadFrontier" 0,
  native `PhaseTime.InverseRuntime.Storage.previous "LoadPrevious" 0,
  native `PhaseTime.InverseRuntime.Storage.highest "LoadHighest" 0,
  native `PhaseTime.InverseRuntime.Storage.hasForward "HasForward" 0,
  native `PhaseTime.InverseRuntime.Storage.descending "IsDescending" 0,
  native `PhaseTime.InverseRuntime.Storage.sameSlot "SameSlot" 2,
  native `PhaseTime.InverseRuntime.Storage.clearSeed "ClearSeed" 0,
  native `PhaseTime.InverseRuntime.Storage.storeSeed "StoreSeed" 2,
  native `PhaseTime.InverseRuntime.Storage.storeFrontier "StoreFrontier" 2,
  native `PhaseTime.InverseRuntime.Storage.storePrevious "StoreObservation" 2,
  native `PhaseTime.InverseRuntime.Storage.storeViewPrevious "StorePreviousObservation" 2,
  native `PhaseTime.InverseRuntime.Storage.storeHighest "StoreHighest" 1,
  native `PhaseTime.InverseRuntime.Storage.storeOldest "StoreOldest" 1,
  native `PhaseTime.InverseRuntime.Storage.storeDirection "StoreDirection" 2,
  native `PhaseTime.InverseRuntime.Storage.markDescending "MarkDescending" 0,
  native `PhaseTime.InverseRuntime.Storage.incrementIslands "IncrementIslands" 0,
  native `PhaseTime.InverseRuntime.Storage.clearCell "ClearIndex" 1,
  native `PhaseTime.InverseRuntime.Storage.putCell "PutCell" 4,
  native `PhaseTime.InverseRuntime.Storage.putFallback "PutFallback" 2,
  native `PhaseTime.InverseRuntime.Storage.putReplacement "PutReplacement" 3,
  native `PhaseTime.InverseRuntime.Storage.putEndDelta "PutEndDelta" 3]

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
