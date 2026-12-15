import DSP.SmartGridOne.TuningArithmetic
import DSP.SubOscillator

namespace SmartGridOne.Sub

open DSP ParameterCurve

def DriveRange {R : Type} [OfNat R 0] [OfNat R 1] [OfNat R 8] [OfScientific R] [IfLess R] [LaneOps R]
    (drive : R) : Prop :=
  TuningRange.allLE 0.125 drive ∧ TuningRange.allLE drive 8

structure State (R : Type) [UnitPhaseBounds R] [ParameterOrder R] [OfNat R 0] [OfNat R 1]
    [OfNat R 6] [OfScientific R] [IfLess R] [DelayMath R] [Mul R] where
  volume : ExpParam.Fixed R 0 1
  drive : ExpCache (0.125 : R) 6
  rise : ExpCache (0.001 : R) 9.965784284662087
  fall : ExpCache (0.001 : R) 12.287712379549449

structure Targets (R : Type) where
  volume : R
  drive : R
  driveKnob : R
  shape : R
  riseSeconds : R
  fallSeconds : R


inductive SourceMachine where
  | dualVCO | thru | physicalModeling | sample
  deriving DecidableEq

structure AmpInput (R : Type) [PackedLayout R] [LaneOps R] [Widening (ScalarType R)] where
  triggered : BitVec 8
  subTrigger : BorrowedInput (Fin (laneCount R) → Bool)
  targetFrequency : BorrowedInput (Packed (laneCount R) (ScalarType R))
  source : SourceMachine
  engineRate : WideType (ScalarType R)
  filtered : BorrowedInput R

structure Signal (R : Type) [PackedLayout R] [LaneOps R] [Widening (ScalarType R)] where
  baseFreq : R
  ampEnvelope : R
  samplePeriod : R
  voiceGain : R
  amp : AmpInput R

structure Live (R : Type) [PackedLayout R] [LaneOps R] [Widening (ScalarType R)] where
  trio : Trio
  signal : Signal R
  table : BorrowedInput (Wavefolder.FundamentalTable (ScalarType R))

structure ProcessorInput (R : Type) [PackedLayout R] [LaneOps R] [Widening (ScalarType R)] where
  signal : Signal R
  table : BorrowedInput (Wavefolder.FundamentalTable (ScalarType R))

structure Frame (R : Type) [PackedLayout R] [LaneOps R] [Widening (ScalarType R)] [UnitPhaseBounds R] where
  encoders : Encoders R
  live : Live R

variable {R : Type} [PackedLayout R] [UnitPhaseBounds R] [ParameterOrder R] [Widening R] [LaneOps R]
  [Trig R] [Tanh R] [IfLess R] [DelayBuffer.SampleAges (laneCount R) R] [GatherScalars (laneCount R) R (ScalarType R)]
  [Widening (ScalarType R)] [Mul (WideType (ScalarType R))] [SquareRoot (ScalarType R)]
  [LT (ScalarType R)] [DecidableLT (ScalarType R)] [Div (ScalarType R)]
  [OfNat (ScalarType R) 0] [OfNat (ScalarType R) 1] [OfNat (ScalarType R) 100]
  [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfNat R 3] [OfNat R 4] [OfNat R 5] [OfNat R 6] [OfNat R 8] [OfNat R 19]
  [OfNat R 255] [OfNat R 256] [OfScientific R] [Mul R] [Add R] [Sub R] [Div R] [Neg R] [FMA R]
  [DelayMath R] [IfLess (WideType R)] [Add (WideType R)] [Sub (WideType R)] [Mul (WideType R)]
  [IntervalLaws R] [BinaryLog R] [TuningArithmetic R]
  [OfNat (WideType R) 0] [OfNat (WideType R) 1] [Neg (WideType R)] [Div (WideType R)]

structure AmpState (R : Type) [PackedLayout R] [LaneOps R] where
  target : Packed (laneCount R) (ScalarType R)
  running : Packed (laneCount R) (ScalarType R)
  gain : R
  alpha : R

structure CoreState (R : Type) [PackedLayout R] [LaneOps R] [Widening R] where
  oscillator : VectorPhaseShaper.Clock R
  voice : SubOscillator.State R
  amp : AmpState R

structure AmpOutput (R : Type) where
  sub : SubOscillator.Output R
  voiceTap : R
  audio : R

structure Output (R : Type) [Widening R] where
  amp : AmpOutput R
  oscillator : SubOscillator.OscillatorOutput R

abbrev Spec (R : Type) [PackedLayout R] [LaneOps R] [IfLess R] [DelayBuffer.SampleAges (laneCount R) R]
    [OfNat R 5] [OfNat R 6] [OfNat R 255] [OfNat R 256] [Mul R] [Sub R] :=
  CertifiedSpec (Targets R) (fun t => Wavefolder.LookupBounds (lanes := laneCount R) t.driveKnob t.shape ∧ laneCount R ≤ 8)

def shapeValid (shape : R) : Prop :=
  (∀ drive : KnobValue R, Wavefolder.LookupBounds (lanes := laneCount R) drive.val shape) ∧ laneCount R ≤ 8

variable (R) in
class TableArithmetic : Prop where
  lookup : ∀ drive shape : KnobValue R, Wavefolder.LookupBounds (lanes := laneCount R) drive.val shape.val

abbrev ShapeSpec (R : Type) [PackedLayout R] [UnitPhaseBounds R] [LaneOps R] [IfLess R]
    [DelayBuffer.SampleAges (laneCount R) R] [OfNat R 5] [OfNat R 6] [OfNat R 255] [OfNat R 256] [Mul R] [Sub R] :=
  CertifiedSpec R (shapeValid (R := R))

variable (R) in
structure Tuning where
  volume : InRange (0 : R) 1
  drive : ExpRange (0.125 : R) 6
  driveKnob : KnobValue R
  shape : ShapeSpec R
  rise : ExpRange (0.001 : R) 9.965784284662087
  fall : ExpRange (0.001 : R) 12.287712379549449

structure ProcessorState (R : Type) [PackedLayout R] [Widening R] [UnitPhaseBounds R] [ParameterOrder R] [DelayMath R] [OfNat R 0] [OfNat R 1]
    [OfNat R 5] [OfNat R 6] [OfNat R 8] [OfNat R 255] [OfNat R 256] [OfScientific R] [LaneOps R] [IfLess R]
    [DelayBuffer.SampleAges (laneCount R) R] [Mul R] [Sub R] where
  core : CoreState R
  mapping : State R
  shape : ShapeSpec R

structure ModuleState (R : Type) [PackedLayout R] [Widening R] [UnitPhaseBounds R] [ParameterOrder R] [DelayMath R] [OfNat R 0] [OfNat R 1]
    [OfNat R 5] [OfNat R 6] [OfNat R 8] [OfNat R 255] [OfNat R 256] [OfScientific R] [LaneOps R] [IfLess R]
    [DelayBuffer.SampleAges (laneCount R) R] [Mul R] [Sub R] where
  processor : ProcessorState R

structure Startup (R : Type) where
  samplePeriod : R
  gainAlpha : R

variable [TableArithmetic R]

def init [ExpDecay R] (input : Startup R) (fits : laneCount R ≤ 8) : StateM (ModuleState R) PUnit := do
  focus ModuleState.processor (fun s processor => {s with processor}) do
    modify fun s => {s with shape := ⟨0, fun drive => TableArithmetic.lookup drive ⟨0, IntervalLaws.zero⟩, fits⟩}
    focus ProcessorState.mapping (fun s mapping => {s with mapping}) <|
      set (⟨initialUnit, initialExp _ _, initialExp _ _, initialExp _ _⟩ : State R)
    focus ProcessorState.core (fun s core => {s with core}) do
      focus CoreState.amp (fun s amp => {s with amp}) do
        modify fun amp => {amp with gain := 0, alpha := input.gainAlpha}
        Fin.foldlM (laneCount R) (fun (_ : PUnit) lane => do
          focus AmpState.target (fun s target => {s with target})
            (focusFunctionElement lane (set (1 : ScalarType R)))
          focus AmpState.running (fun s running => {s with running})
            (focusFunctionElement lane (set (0 : ScalarType R)))) PUnit.unit
      focus CoreState.voice (fun s voice => {s with voice}) <|
        focus SubOscillator.State.wavefolder (fun s wavefolder => {s with wavefolder})
          (Wavefolder.setDCAlpha ⟨input.samplePeriod⟩)

private def driveKnob (encoders : Encoders R) (trio : Trio) : KnobValue R :=
  encoders.getNormalized (EncoderId.subTanhGain trio) (by
    have bound := trio.isLt
    simp [EncoderId.isBipolar, EncoderId.subTanhGain, Codegen.Index.addNat] <;> omega)

def driveCurve (knob : R) : R := ParameterCurve.exponential 0.125 6 knob

private def prepareAmp (input : AmpInput R) (maskFits : laneCount R ≤ 8) : StateM (AmpState R) (R × R) := do
  Fin.foldlM (laneCount R) (fun (_ : PUnit) lane => do
    if input.triggered.getLsb (lane.castLE maskFits) then
      let frequency := Widening.widen (input.targetFrequency.value lane)
      let hz := Widening.narrow (R := ScalarType R) (frequency * input.engineRate)
      let target : ScalarType R :=
        if hz < 100 ∨ (input.source != .dualVCO && input.source != .physicalModeling) = true then 1
        else 1 / SquareRoot.sqrt (hz / 100)
      focus AmpState.target (fun s target => {s with target})
        (focusFunctionElement lane (set target))
      let running : ScalarType R := if input.subTrigger.value lane then 1 else 0
      focus AmpState.running (fun s running => {s with running}) <|
        focusFunctionElement lane (set running)) PUnit.unit
  let state ← get
  let target : R := GatherScalars.gather state.target
  let running : R := GatherScalars.gather state.running
  let gain := FMA.fma state.alpha target ((1 - state.alpha) * state.gain)
  modify fun s => {s with gain}
  pure (gain, running)

private def processAmp (waveform envelope period volume : R) (input : AmpInput R)
    (table : Wavefolder.FundamentalTable (ScalarType R)) (spec : Spec R) : StateM (CoreState R) (AmpOutput R) := do
  let (frequencyGain, running) ← focus CoreState.amp (fun s amp => {s with amp}) (prepareAmp input spec.property.2)
  let t := spec.val
  let sub ← focus CoreState.voice (fun s voice => {s with voice})
    (SubOscillator.processFromTable table
      ⟨waveform, t.drive, t.driveKnob, t.shape, running, envelope, period,
        t.riseSeconds, t.fallSeconds, frequencyGain, t.volume, volume⟩ spec.property.1)
  let tap := frequencyGain * envelope * input.filtered.value
  pure ⟨sub, tap, tap * volume⟩

private def installed (state : ProcessorState R) : Spec R :=
  let c := state.mapping
  ⟨⟨c.volume.mapped.val, c.drive.mapped.val, c.drive.previous.val, state.shape.val, c.rise.mapped.val, c.fall.mapped.val⟩,
    state.shape.property.1 c.drive.previous, state.shape.property.2⟩

instance : SetsCoefficients (ProcessorState R) (Tuning R) where
  setCoefficients spec := do
    modify fun state => {state with shape := spec.shape}
    focus ProcessorState.mapping (fun s mapping => {s with mapping}) do
      focus State.volume (fun s volume => {s with volume}) (modify fun c => {c with mapped := spec.volume})
      focus State.drive (fun s drive => {s with drive}) (set (⟨spec.driveKnob, spec.drive⟩ : ExpCache (0.125 : R) 6))
      focus State.rise (fun s rise => {s with rise}) (modify fun c => {c with mapped := spec.rise})
      focus State.fall (fun s fall => {s with fall}) (modify fun c => {c with mapped := spec.fall})

instance : ModuleProcessor (ProcessorState R) (ProcessorInput R) (Output R) where
  Valid _ _ := True
  process input state _ :=
    let prepared := (readState installed).run state
    let process : StateM (ProcessorState R) (Output R) := do
      let signal := input.signal
      focus ProcessorState.core (fun s core => {s with core}) do
        let oscillator ← focus CoreState.oscillator (fun s oscillator => {s with oscillator})
          (SubOscillator.oscillate ⟨signal.baseFreq * 0.5⟩)
        let amp ← processAmp oscillator.sample signal.ampEnvelope signal.samplePeriod signal.voiceGain
          signal.amp input.table.value prepared.1
        pure (Output.mk amp oscillator)
    process.run prepared.2

private def prepareCurves (encoders : Encoders R) (trio : Trio) : StateM (State R) PUnit := do
  let base : R := OfScientific.ofScientific 20 false 0
  let _ ← focus State.volume (fun s volume => {s with volume})
    (updateZeroedUnit base (TuningArithmetic.aboveOne 20 (by decide)) (encoders.getIndexed .subOscillator trio))
  let _ ← focus State.drive (fun s drive => {s with drive}) (updateExp 0.125 6 (driveKnob encoders trio))
  let _ ← focus State.rise (fun s rise => {s with rise})
    (updateExp 0.001 9.965784284662087 (encoders.getIndexed .subSlewRise trio))
  let _ ← focus State.fall (fun s fall => {s with fall})
    (updateExp 0.001 12.287712379549449 (encoders.getIndexed .subSlewFall trio))
  pure ⟨⟩

instance : Module (Encoders R) (ModuleState R) (Live R) (ProcessorState R)
    (Tuning R) (ProcessorInput R) (Output R) where
  Valid _ _ := laneCount R ≤ 8
  getProc := ModuleState.processor
  putProc s processor := {s with processor}
  procInput input := ⟨input.signal, input.table⟩
  makeSpec encoders input fits := do
    focus ModuleState.processor (fun s processor => {s with processor}) <|
      focus ProcessorState.mapping (fun s mapping => {s with mapping}) do
        prepareCurves encoders input.trio
        let shape := encoders.getIndexed .subShape input.trio
        let bounded := (⟨shape.val, fun drive => TableArithmetic.lookup drive shape, fits⟩ : ShapeSpec R)
        readState fun c => ⟨c.volume.mapped, c.drive.mapped, c.drive.previous, bounded, c.rise.mapped, c.fall.mapped⟩

def process (input : Frame R) (fits : laneCount R ≤ 8) (state : ModuleState R) : Output R × ModuleState R :=
  runModule input.encoders input.live fits state

structure PreparedSignal (R : Type) [PackedLayout R] [LaneOps R] [Widening (ScalarType R)] where
  waveform : R
  ampEnvelope : R
  samplePeriod : R
  voiceGain : R
  amp : AmpInput R
  table : BorrowedInput (Wavefolder.FundamentalTable (ScalarType R))

structure Prepared (R : Type) [PackedLayout R] [LaneOps R] [Widening (ScalarType R)] where
  signal : PreparedSignal R
  targets : Targets R

private def preparedBounds (input : Prepared R) : Prop :=
  Wavefolder.LookupBounds (lanes := laneCount R) input.targets.driveKnob input.targets.shape ∧ laneCount R ≤ 8

instance : SetsCoefficients (ProcessorState R) PUnit := ⟨fun _ => pure ⟨⟩⟩

instance : ModuleProcessor (ProcessorState R) (Prepared R) (AmpOutput R) where
  Valid input _ := preparedBounds input
  process input state bounds :=
    let signal := input.signal
    (focus (ProcessorState.core (R := R)) (fun s core => {s with core})
      (processAmp (R := R) signal.waveform signal.ampEnvelope signal.samplePeriod signal.voiceGain
        signal.amp signal.table.value ⟨input.targets, bounds⟩)).run state

instance : Module PUnit (ModuleState R) (Prepared R) (ProcessorState R)
    PUnit (Prepared R) (AmpOutput R) where
  Valid _ := preparedBounds
  getProc := ModuleState.processor
  putProc s processor := {s with processor}
  procInput := id
  makeSpec _ _ _ := pure ⟨⟩

def prepared (input : Prepared R) (valid : preparedBounds input) :
    StateM (ModuleState R) (AmpOutput R) :=
  fun state => runModule PUnit.unit input valid state valid

end SmartGridOne.Sub
