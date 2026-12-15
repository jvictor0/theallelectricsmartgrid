import DSP.SmartGridOne.ParameterCurve
import DSP.PhysicalModeling
import DSP.SmartGridOne.Envelope

namespace SmartGridOne.PhysicalModeling

open DSP ParameterCurve

structure TuningInputs (R : Type) [UnitPhaseBounds R] where
  cutoff : KnobValue R
  resonance : KnobValue R
  rate : KnobValue R
  oversample : R

structure Live (R Signal : Type) [Widening R] [LaneOps (WideType R)] where
  trio : Trio
  oversample : R
  baseFreq : R
  sampleRate : ScalarType (WideType R)
  signal : Signal

structure Frame (R Signal : Type) [Widening R] [LaneOps (WideType R)] [UnitPhaseBounds R] where
  encoders : Encoders R
  live : Live R Signal

variable {Signal Voices R : Type} [PackedLayout R] [UnitPhaseBounds R] [Word32Lanes R] [LaneOps R]
  [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfNat R 3] [OfNat R 9] [OfNat R 48]
  [OfNat R 16] [OfNat R 65536] [OfNat R 131070] [OfScientific R]
  [Add R] [Sub R] [Neg R] [Mul R] [Div R] [FMA R] [IfLess R] [Trig R] [DelayMath R]
  [Widening R]
  [OfNat (WideType R) 0] [OfNat (WideType R) 1] [OfNat (WideType R) 2]
  [OfScientific (WideType R)] [Neg (WideType R)] [Add (WideType R)]
  [Sub (WideType R)] [Mul (WideType R)] [Div (WideType R)] [IfLess (WideType R)]
  [LaneOps (WideType R)] [Trig (WideType R)] [SquareRoot (WideType R)] [DelayMath (WideType R)]
  [DelayBuffer.SampleAges (laneCount R) R] [Gather (laneCount R) R]
  [OfNat (ScalarType (WideType R)) 0] [OfNat (ScalarType (WideType R)) 1]
  [OfScientific (ScalarType (WideType R))] [Neg (ScalarType (WideType R))]
  [Add (ScalarType (WideType R))] [Mul (ScalarType (WideType R))] [Div (ScalarType (WideType R))]

variable [ParameterOrder R] [BinaryLog R] [IntervalLaws R] [TuningArithmetic R]

variable (R) in
structure Tuning where
  cutoff : CutoffSpec R
  q : ExpRange (0.5 : R) 3.4594316186372973
  rate : SampleRateReducer.RateSpec R

private def tuningInputs (encoders : Encoders R) (input : Live R Signal) : TuningInputs R :=
  ⟨encoders.getIndexed .pmMainSVFCutoff input.trio, encoders.getIndexed .pmMainSVFResonance input.trio,
    encoders.getIndexed .pmSampleRateReduction input.trio, input.oversample⟩

private def cutoffAt (cutoff oversample : R) : R :=
  let frequency := cutoff / oversample
  IfLess.ifLess frequency 0.499 frequency 0.499

variable (R) in
structure Comb where
  frequency : R
  feedback : KnobValue R
  damping : KnobValue R
  sampleRate : {rate : ScalarType (WideType R) // TuningRange.allLT 0 (LaneOps.splat rate : WideType R)}

private def Comb.controls (s : Comb R) : TunedDecayComb.Runtime.Controls (WideType R) (ScalarType (WideType R)) :=
  ⟨Widening.widen s.frequency, Widening.widen s.feedback.val, Widening.widen s.damping.val, s.sampleRate.val⟩

def valid (input : Live R Signal) : Prop :=
  Positive input.oversample ∧ TuningRange.allLT 0 (LaneOps.splat input.sampleRate : WideType R)

variable (R) in
structure Spec where
  exciter : DSP.PhysicalModeling.ExciterSpec R
  comb : Comb R

structure ResonanceState (W : Type) where
  phase : W

variable (R) in
structure ProcessorState where
  core : DSP.PhysicalModeling.State R (WideType R) (ScalarType (WideType R)) (PackedWord32 R) (laneCount R)
  resonance : ResonanceState (WideType R)

variable (R) in
structure Mapping where
  cutoff : ExpCache (0.001 : R) 8.962895786777194
  resonance : ExpParam.Fixed R 0 1
  rate : ExpCache (0.001 : R) 11.965820351587078

variable (R) in
structure SourceProcessor (Voices : Type) where
  model : ProcessorState R
  excitation : Envelope.ProcessorState R Voices

variable (R) in
structure ModuleState (Voices : Type) where
  processor : SourceProcessor R Voices
  mapping : Mapping R

private def updateTuning (input : TuningInputs R) (oversample : Positive input.oversample) :
    StateM (ModuleState R Voices) (Tuning R) := do
  let (cutoff, resonance, rate) ← focus ModuleState.mapping (fun s mapping => {s with mapping}) do
    let cutoff ← focus Mapping.cutoff (fun s cutoff => {s with cutoff})
      (updateExp 0.001 8.962895786777194 input.cutoff)
    let base : R := OfScientific.ofScientific 49 false 0
    let res ← focus Mapping.resonance (fun s resonance => {s with resonance})
      (updateZeroedUnit base (TuningArithmetic.aboveOne 49 (by decide)) input.resonance)
    let rate ← focus Mapping.rate (fun s rate => {s with rate})
      (updateExp 0.001 11.965820351587078 input.rate)
    pure (cutoff, asKnob res, rate)
  let q ← focus ModuleState.processor (fun s processor => {s with processor}) <|
    focus SourceProcessor.model (fun s model => {s with model}) <|
     focus ProcessorState.core (fun s core => {s with core}) <|
      focus DSP.PhysicalModeling.State.exciter (fun s exciter => {s with exciter})
        (DSP.PhysicalModeling.updateQ resonance)
  have start : Positive (0.001 : R) := TuningArithmetic.decimalPos _ _ _ (by decide)
  pure ⟨⟨⟨cutoffAt cutoff.val input.oversample⟩,
      TuningArithmetic.minCutoff (TuningArithmetic.divPos (expRange_positive start cutoff) oversample)⟩,
    q,
    ⟨⟨rate.val / input.oversample⟩, TuningArithmetic.divPos (expRange_positive start rate) oversample⟩⟩

instance : SetsCoefficients (ProcessorState R) (Spec R) :=
  ⟨fun spec => focus ProcessorState.core (fun s core => {s with core}) do
      focus DSP.PhysicalModeling.State.comb (fun s comb => {s with comb})
        (TunedDecayComb.Runtime.setParamsCertified spec.comb.controls spec.comb.sampleRate.property)
      focus DSP.PhysicalModeling.State.exciter (fun s exciter => {s with exciter})
        (SetsCoefficients.setCoefficients spec.exciter)⟩

instance : StatefulProcessor (ProcessorState R) R (DSP.PhysicalModeling.Output R) :=
  ⟨fun envelope => focus ProcessorState.core (fun s core => {s with core})
    (DSP.PhysicalModeling.processInstalled envelope)⟩

structure TopInput (W : Type) where
  frequency : W

structure Top (W : Type) where
  crossed : W
  offset : W

private def advanceResonance {W : Type} [OfNat W 0] [OfNat W 1] [Add W] [Sub W] [Neg W]
    [Div W] [IfLess W] [LaneOps W] (input : TopInput W) : StateM (ResonanceState W) (Top W) := do
  let phase ← readState ResonanceState.phase
  let next := phase + input.frequency
  let wrapped := next - LaneOps.floor next
  let crossed := IfLess.ifLess next 1 0 1
  set (⟨IfLess.ifLess next 1 next wrapped⟩ : ResonanceState W)
  if LaneOps.anyDifferent crossed 0 then
    let numerator := IfLess.ifLess 0 crossed (-wrapped) 0
    let denominator := IfLess.ifLess 0 crossed input.frequency 1
    pure ⟨crossed, numerator / denominator⟩
  else
    pure ⟨crossed, 0⟩

instance {W : Type} [OfNat W 0] [OfNat W 1] [Add W] [Sub W] [Neg W]
    [Div W] [IfLess W] [LaneOps W] : StatefulProcessor (ResonanceState W) (TopInput W) (Top W) :=
  ⟨advanceResonance⟩

private def advanceTop : StateM (ProcessorState R) (Top (WideType R)) := do
  let frequency ← focus ProcessorState.core (fun s core => {s with core}) <|
    focus DSP.PhysicalModeling.State.comb (fun s comb => {s with comb})
      (TunedDecayComb.Runtime.resonance ⟨⟩)
  focus ProcessorState.resonance (fun s resonance => {s with resonance})
    (StatefulProcessor.process (TopInput.mk frequency))

structure SourceOutput (R W : Type) where
  audio : DSP.PhysicalModeling.Output R
  top : Top W

variable (R) in
structure SourceSpec where
  model : Spec R
  excitation : Envelope.Spec R

instance : SetsCoefficients (SourceProcessor R Voices) (SourceSpec R) where
  setCoefficients spec := do
    focus SourceProcessor.excitation (fun s excitation => {s with excitation})
      (SetsCoefficients.setCoefficients spec.excitation)
    focus SourceProcessor.model (fun s model => {s with model})
      (SetsCoefficients.setCoefficients spec.model)

instance : Module (Encoders R) (ModuleState R Voices) (Live R Signal) (SourceProcessor R Voices)
    (SourceSpec R) Signal (SourceOutput R (WideType R)) where
  Valid _ := valid
  getProc := ModuleState.processor
  putProc s processor := {s with processor}
  procInput := Live.signal
  makeSpec encoders input h := do
    let excitation ← focus ModuleState.processor (fun s processor => {s with processor}) <|
      focus SourceProcessor.excitation (fun s excitation => {s with excitation}) <|
        focus Envelope.ProcessorState.mapping (fun s mapping => {s with mapping})
          (Envelope.tune (Envelope.readKnobs encoders input.trio .excitation))
    let tuning ← updateTuning (tuningInputs encoders input) h.1
    let morph := encoders.getIndexed .pmMainSVFMorph input.trio
    let comb : Comb R := ⟨input.baseFreq, encoders.getIndexed .pmCombFeedback input.trio,
      encoders.getIndexed .pmCombDampenCutoff input.trio, input.sampleRate, h.2⟩
    let exciter : DSP.PhysicalModeling.ExciterSpec R :=
      ⟨tuning.q, tuning.cutoff, ⟨morph.val, TuningArithmetic.unit morph⟩, tuning.rate⟩
    pure ⟨⟨exciter, comb⟩, excitation⟩

private def renderSource
    (excite : StateM (Envelope.ProcessorState R Voices) R) :
    StateM (SourceProcessor R Voices) (SourceOutput R (WideType R)) := do
  let envelope ← focus SourceProcessor.excitation (fun s excitation => {s with excitation}) excite
  focus SourceProcessor.model (fun s model => {s with model}) do
    let audio ← StatefulProcessor.process envelope
    let top ← advanceTop
    pure ⟨audio, top⟩

instance [ReadLane 3 R Float32] [GatherScalars 3 R Float32] :
    StatefulProcessor (SourceProcessor R Envelope.TrioVoices) Envelope.TrioSignal (SourceOutput R (WideType R)) where
  process signal := renderSource do
    let output : Envelope.TrioOutput R ← StatefulProcessor.process {signal with useVoiceGain := false}
    pure output.voiceGain

instance [reader : ReadLane 1 R Float32] [GatherScalars 1 R Float32] :
    StatefulProcessor (SourceProcessor R Envelope.Core) Envelope.Signal (SourceOutput R (WideType R)) where
  process signal := renderSource do
    let output ← Envelope.monoSample (fun x => @ReadLane.read 1 R Float32 reader x 0) {signal with lane.muting := ⟨false, false, 0⟩}
    pure (GatherScalars.gather (lanes := 1) (fun _ => output.voice.sample))

def source [ReadLane 3 R Float32] [GatherScalars 3 R Float32]
    (frame : Frame R Envelope.TrioSignal) (h : valid frame.live) :
    StateM (ModuleState R Envelope.TrioVoices) (SourceOutput R (WideType R)) :=
  fun state => runModule frame.encoders frame.live h state

def sourceMono [ReadLane 1 R Float32] [GatherScalars 1 R Float32]
    (frame : Frame R Envelope.Signal) (h : valid frame.live) :
    StateM (ModuleState R Envelope.Core) (SourceOutput R (WideType R)) :=
  fun state => runModule frame.encoders frame.live h state

structure Prepared (R Signal : Type) [UnitPhaseBounds R] where
  controls : DSP.PhysicalModeling.PreparedControls R
  signal : Signal

private def prepareExciter (controls : DSP.PhysicalModeling.PreparedControls R) (h : controls.Valid) :
    StateM (ProcessorState R) (DSP.PhysicalModeling.ExciterSpec R) :=
  focus ProcessorState.core (fun s core => {s with core}) <|
    focus DSP.PhysicalModeling.State.exciter (fun s exciter => {s with exciter})
      (DSP.PhysicalModeling.prepare controls h)

instance : SetsCoefficients (ProcessorState R) (DSP.PhysicalModeling.ExciterSpec R) where
  setCoefficients spec := focus ProcessorState.core (fun s core => {s with core}) <|
    focus DSP.PhysicalModeling.State.exciter (fun s exciter => {s with exciter})
      (SetsCoefficients.setCoefficients spec)

variable (R) in
private abbrev ModelCore :=
  DSP.PhysicalModeling.State R (WideType R) (ScalarType (WideType R)) (PackedWord32 R) (laneCount R)

instance : SetsCoefficients (ModelCore R) (DSP.PhysicalModeling.ExciterSpec R) where
  setCoefficients spec := focus DSP.PhysicalModeling.State.exciter (fun s exciter => {s with exciter})
    (SetsCoefficients.setCoefficients spec)

instance : StatefulProcessor (ModelCore R) R (DSP.PhysicalModeling.Output R) :=
  ⟨DSP.PhysicalModeling.processInstalled⟩

instance : Module PUnit (ProcessorState R) (DSP.PhysicalModeling.Input R) (ModelCore R)
    (DSP.PhysicalModeling.ExciterSpec R) R (DSP.PhysicalModeling.Output R) where
  Valid _ input := input.controls.Valid
  getProc := ProcessorState.core
  putProc s core := {s with core}
  procInput := DSP.PhysicalModeling.Input.envelope
  makeSpec _ input := prepareExciter input.controls

def prepared (input : DSP.PhysicalModeling.Input R) (h : input.controls.Valid) :
    StateM (ProcessorState R) (DSP.PhysicalModeling.Output R) :=
  fun state => runModule PUnit.unit input h state

instance : SetsCoefficients (SourceProcessor R Voices) (DSP.PhysicalModeling.ExciterSpec R) where
  setCoefficients spec := focus SourceProcessor.model (fun s model => {s with model})
    (SetsCoefficients.setCoefficients spec)

instance : Module PUnit (ModuleState R Voices) (Prepared R Signal) (SourceProcessor R Voices)
    (DSP.PhysicalModeling.ExciterSpec R) Signal (SourceOutput R (WideType R)) where
  Valid _ input := input.controls.Valid
  getProc := ModuleState.processor
  putProc s processor := {s with processor}
  procInput := Prepared.signal
  makeSpec _ input h := focus ModuleState.processor (fun s processor => {s with processor}) <|
    focus SourceProcessor.model (fun s model => {s with model}) (prepareExciter input.controls h)

instance [ReadLane 3 R Float32] [GatherScalars 3 R Float32] :
    StatefulProcessor (SourceProcessor R Envelope.TrioVoices) Envelope.PreparedTrio (SourceOutput R (WideType R)) where
  process signal := renderSource do
    let output : Envelope.TrioOutput R ← StatefulProcessor.process {signal with useVoiceGain := false}
    pure output.voiceGain

instance [GatherScalars 1 R Float32] :
    StatefulProcessor (SourceProcessor R Envelope.Core) Envelope.PreparedSignal (SourceOutput R (WideType R)) where
  process signal := renderSource do
    let output ← focus Envelope.ProcessorState.core (fun s core => {s with core}) (Envelope.preparedVoice signal)
    pure (GatherScalars.gather (lanes := 1) (fun _ => output.sample))

def preparedSource [ReadLane 3 R Float32] [GatherScalars 3 R Float32]
    (input : Prepared R Envelope.PreparedTrio) (h : input.controls.Valid) :
    StateM (ModuleState R Envelope.TrioVoices) (SourceOutput R (WideType R)) :=
  fun state => runModule PUnit.unit input h state

def preparedSourceMono [GatherScalars 1 R Float32]
    (input : Prepared R Envelope.PreparedSignal) (h : input.controls.Valid) :
    StateM (ModuleState R Envelope.Core) (SourceOutput R (WideType R)) :=
  fun state => runModule PUnit.unit input h state

private def initSource (input : DSP.PhysicalModeling.InitInput R)
    (excitation : StateM (Envelope.ProcessorState R Voices) PUnit) : StateM (ModuleState R Voices) PUnit := do
  focus ModuleState.mapping (fun s mapping => {s with mapping})
    (set (⟨initialExp 0.001 8.962895786777194, initialUnit, initialExp 0.001 11.965820351587078⟩ : Mapping R))
  focus ModuleState.processor (fun s processor => {s with processor}) do
    focus SourceProcessor.excitation (fun s excitation => {s with excitation}) excitation
    focus SourceProcessor.model (fun s model => {s with model}) do
      modify fun s => {s with resonance := ⟨0⟩}
      focus ProcessorState.core (fun s core => {s with core}) (DSP.PhysicalModeling.init input)

def init [Envelope.FixedProfiles R] (input : DSP.PhysicalModeling.InitInput R) :
    StateM (ModuleState R Envelope.TrioVoices) PUnit :=
  initSource input (Envelope.initTrioProcessor ⟨true⟩)

def initMono [Envelope.FixedProfiles R] (input : DSP.PhysicalModeling.InitInput R) :
    StateM (ModuleState R Envelope.Core) PUnit :=
  initSource input (Envelope.initMonoProcessor ⟨true⟩)

end SmartGridOne.PhysicalModeling
