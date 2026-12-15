import DSP.SmartGridOne.TuningArithmetic
import DSP.SmartGridOne.RandomLFO
import DSP.DualWaveShapingVCO

namespace SmartGridOne.DualVCO

open DSP

open ParameterCurve

section Curves
variable {R : Type} [UnitPhaseBounds R] [ParameterOrder R] [LaneOps R] [IfLess R]
  [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfScientific R] [DelayMath R] [BinaryLog R]
  [Mul R] [Div R] [Sub R] [IntervalLaws R] [TuningArithmetic R]

variable (R) in
structure Mapping where
  offset : ExpCache (1 : R) 2
  detune : ExpCache (1 : R) 0.042644297334865744
  crossModFirst : ExpParam.Fixed R 0 1
  crossModSecond : ExpParam.Fixed R 0 1

variable (R) in
structure Targets where
  vFirst : KnobValue R
  vSecond : KnobValue R
  dFirst : KnobValue R
  dSecond : KnobValue R
  harmonicsFirst : KnobValue R
  harmonicsSecond : KnobValue R
  crossModFirst : InRange (0 : R) 1
  crossModSecond : InRange (0 : R) 1
  fade : KnobValue R
  bitCrushAmount : {value : R // TuningRange.unitInterval value}
  offsetFreqFactor : ExpRange (1 : R) 2
  detune : ExpRange (1 : R) 0.042644297334865744

def prepare (encoders : Encoders R) (trio : Trio) : StateM (Mapping R) (Targets R) := do
  let base : R := OfScientific.ofScientific 20 false 0
  have above : TuningRange.allLT 1 base := TuningArithmetic.aboveOne 20 (by decide)
  let crossModFirst ← focus Mapping.crossModFirst (fun s crossModFirst => {s with crossModFirst})
    (updateZeroedUnit base above (encoders.getIndexed .phaseMod1 trio))
  let crossModSecond ← focus Mapping.crossModSecond (fun s crossModSecond => {s with crossModSecond})
    (updateZeroedUnit base above (encoders.getIndexed .phaseMod2 trio))
  let offset ← focus Mapping.offset (fun s offset => {s with offset})
    (updateExp 1 2 (encoders.getIndexed .pitchOffset trio))
  let detune ← focus Mapping.detune (fun s detune => {s with detune})
    (updateExp 1 0.042644297334865744 (encoders.getIndexed .oscillatorDetune trio))
  let crush := encoders.getIndexed .bitReduction trio
  pure ⟨encoders.getIndexed .vpsv1 trio, encoders.getIndexed .vpsv2 trio,
    encoders.getIndexed .vpsd1 trio, encoders.getIndexed .vpsd2 trio,
    encoders.getIndexed .harmonics1 trio, encoders.getIndexed .harmonics2 trio, crossModFirst, crossModSecond,
    encoders.getIndexed .oscillatorMix trio, ⟨crush.val, TuningArithmetic.unit crush⟩, offset, detune⟩

end Curves

structure Signal (R : Type) where
  baseFreq : BorrowedInput R
  maxFreq : R
  scalePerFrequency : R
  bands : BorrowedInput AdaptiveWaveTable.Bands
  period : Float
  count : Fin 5

structure Input (R : Type) where
  trio : Trio
  signal : Signal R

structure Frame (R : Type) [UnitPhaseBounds R] where
  encoders : Encoders R
  live : Input R

variable {R : Type} [PackedLayout R] [UnitPhaseBounds R] [LaneOps R] [Widening R] [ReadLane (laneCount R) R (ScalarType R)]
  [DelayBuffer.SampleAges (laneCount R) R] [IndexValues (laneCount R) R]
  [gatherSample : GatherScalars (laneCount R) R (ScalarType R)] [OfNat (ScalarType R) 0]
  [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfNat R 4] [OfNat R 17] [OfNat R 19]
  [OfNat R 512] [OfNat R 513] [OfNat R 1024]
  [OfScientific R] [Add R] [Sub R] [Mul R] [Div R] [Neg R] [IfLess R] [FMA R] [Trig R]
  [BinaryLog R] [DelayMath R] [SquareRoot R]
  [OfNat (WideType R) 0] [OfNat (WideType R) 1] [Neg (WideType R)] [Div (WideType R)]
  [IfLess (WideType R)] [LaneOps (WideType R)] [Sub (WideType R)] [Mul (WideType R)]
  [GatherScalars (laneCount R) R Float32] [GatherScalars (laneCount R) (WideType R) Float]

variable [ParameterOrder R] [IntervalLaws R] [TuningArithmetic R]

variable (R) in
abbrev ProcessorState :=
  Configured (DSP.DualWaveShapingVCO.ProcessorState R (laneCount R) (AdaptiveWaveTable.OwnedBanks R)) (Targets R)

variable (R) in
structure State where
  processor : ProcessorState R
  mapping : Mapping R

def render (input : Signal R) : StateM (ProcessorState R) (DSP.DualWaveShapingVCO.Output R) := do
  let morph ← focus Configured.core (fun s core => {s with core})
    (DSP.DualWaveShapingVCO.advanceMorph input.period input.count)
  let t ← focus Configured.spec (fun s spec => {s with spec}) get
  focus Configured.core (fun s core => {s with core})
    (DSP.DualWaveShapingVCO.renderOwned (gatherSample := gatherSample)
      ⟨⟨⟨t.dFirst.val, t.vFirst.val⟩, t.harmonicsFirst.val, t.crossModFirst.val⟩,
        ⟨⟨t.dSecond.val, t.vSecond.val⟩, t.harmonicsSecond.val, t.crossModSecond.val⟩,
        input.baseFreq.value, t.offsetFreqFactor.val, t.detune.val, t.fade.val, t.bitCrushAmount.val,
        input.maxFreq, input.scalePerFrequency, input.bands.value, input.period, input.count⟩ t.bitCrushAmount.property morph)

instance : StatefulProcessor (ProcessorState R) (Signal R) (DSP.DualWaveShapingVCO.Output R) :=
  ⟨render⟩

instance : Module (Encoders R) (State R) (Input R) (ProcessorState R)
    (Targets R) (Signal R) (DSP.DualWaveShapingVCO.Output R) where
  Valid _ _ := True
  getProc := State.processor
  putProc s processor := {s with processor}
  procInput := Input.signal
  makeSpec encoders input _ :=
    focus State.mapping (fun s mapping => {s with mapping}) (prepare encoders input.trio)

def process (input : Frame R) : StateM (State R) (DSP.DualWaveShapingVCO.Output R) :=
  fun state => runModule input.encoders input.live trivial state

variable (R) in
structure PreparedFrame where
  signal : Signal R
  targets : Targets R

instance : Module PUnit (State R) (PreparedFrame R) (ProcessorState R)
    (Targets R) (Signal R) (DSP.DualWaveShapingVCO.Output R) where
  Valid _ _ := True
  getProc := State.processor
  putProc s processor := {s with processor}
  procInput := PreparedFrame.signal
  makeSpec _ input _ := pure input.targets

def prepared (input : PreparedFrame R) :
    StateM (State R) (DSP.DualWaveShapingVCO.Output R) :=
  fun state => runModule PUnit.unit input trivial state

structure Startup where
  firstSeed : UInt64
  secondSeed : UInt64

private def initOscillator : StateM (DSP.DualWaveShapingVCO.Oscillator R (laneCount R) (AdaptiveWaveTable.OwnedBanks R)) PUnit := do
  modify fun s => {s with sample := 0, frequency := 0, phaseMod := 0}
  focus DSP.DualWaveShapingVCO.Oscillator.core (fun s core => {s with core}) do
    modify fun s => {s with clock := ⟨0⟩, top := ⟨0, 0⟩, dutyScale := 1}
    focus VectorPhaseShaper.State.controls (fun s controls => {s with controls}) do
      set (⟨0, 0, 0, 0⟩ : VectorPhaseShaper.Controls R)
      VectorPhaseShaper.setControls ⟨0.5, 0.5⟩

def init (input : Startup) : StateM (State R) PUnit := do
  focus State.mapping (fun s mapping => {s with mapping}) (set (⟨initialExp 1 2, initialExp 1 0.042644297334865744, initialUnit, initialUnit⟩ : Mapping R))
  focus State.processor (fun s processor => {s with processor}) <|
    focus Configured.core (fun s core => {s with core}) do
      focus DSP.DualWaveShapingVCO.ProcessorState.core (fun s core => {s with core}) do
        focus DSP.DualWaveShapingVCO.State.first (fun s first => {s with first}) initOscillator
        focus DSP.DualWaveShapingVCO.State.second (fun s second => {s with second}) initOscillator
        focus DSP.DualWaveShapingVCO.State.reducer (fun s reducer => {s with reducer})
          (set (⟨0, 0⟩ : BitRateReducer.State R))
      focus DSP.DualWaveShapingVCO.ProcessorState.firstMorph (fun s firstMorph => {s with firstMorph})
        (RandomLFO.initProcessor input.firstSeed)
      focus DSP.DualWaveShapingVCO.ProcessorState.secondMorph (fun s secondMorph => {s with secondMorph})
        (RandomLFO.initProcessor input.secondSeed)

end SmartGridOne.DualVCO
