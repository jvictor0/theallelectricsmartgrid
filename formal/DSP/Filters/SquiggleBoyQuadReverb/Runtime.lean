import DSP.Filters.SchroederAllPass.Storage
import DSP.Filters.StateResponse

namespace DSP.SquiggleBoyQuadReverb.Runtime

open WanderingSchroederAllPass WanderingRandomLFO

abbrev Diffusion (R Clock : Type) (order : List (Fin 8)) :=
  SizedFields (fun capacity => Storage capacity R Clock) (order.map squiggleBoyReverbIntroAPFCapacity)

structure Settings (R : Type) where
  delaySamples : R
  feedback : R
  saturatorGain : R

structure Spec (R : Type) where
  delaySamples : R
  feedback : R
  dampingBase : R
  dampingWidth : R
  saturatorGain : R

structure Initial (R : Type) where
  spec : Spec R
  seedBase : UInt64

structure State (R Clock : Type) where
  diffusion : Diffusion R Clock squiggleBoyReverbIntroOrder
  delay : DelayBuffer squiggleBoyReverbDelayCapacity R
  settings : Settings R
  first : Storage squiggleBoyReverbFirstCapacity R Clock
  damping : TPTBaseWidth.Runtime.State R
  second : Storage squiggleBoyReverbSecondCapacity R Clock
  wet : R

instance {R Clock : Type} : HasSnapshot (State R Clock) (TPTBaseWidth.Runtime.Snapshot R) :=
  ⟨fun s => HasSnapshot.snapshot s.damping⟩

def snapshotFramed {R : Type} (_ : PUnit.{1}) :
    StateM (State R (QuadClock (FramedStream R))) (TPTBaseWidth.Runtime.Snapshot R) :=
  focus State.damping (fun s damping => {s with damping}) do
    let damping ← get
    pure (HasSnapshot.snapshot damping)

def introTap (stage : Fin 8) : TapSpec :=
  let tap := UInt64.ofNat (squiggleBoyReverbIntroAPFsDelayTime stage)
  ⟨UInt64.ofNat squiggleBoyReverbWanderSpec.depth, tap, tap, tap, tap⟩

def feedbackTap (stage : Fin 2) : TapSpec :=
  let tap := fun ch => UInt64.ofNat (squiggleBoyReverbLoopAPFsDelayTime stage ch)
  ⟨UInt64.ofNat squiggleBoyReverbWanderSpec.depth, tap 0, tap 1, tap 2, tap 3⟩

private def diffusionInit {R Clock : Type} [OfNat R 0]
    (start : Float → UInt64 → StateM Clock PUnit) :
    (order : List (Fin 8)) → StateM (Diffusion R Clock order) PUnit
  | [] => pure ⟨⟩
  | stage :: rest => do
    focus Prod.fst (fun s child => (child, s.2))
      (initializeStage (start squiggleBoyReverbWanderSpec.lambdaSamples (squiggleBoyReverbIntroSeed stage)))
    focus Prod.snd (fun s child => (s.1, child)) (diffusionInit start rest)

private def dampingSpec {R : Type} [OfScientific R] [Mul R] [IfLess R] (spec : Spec R) :
    TPTBaseWidth.LogicalSpec R :=
  let (high, low) := dampingCutoffs spec.dampingBase spec.dampingWidth
  ⟨⟨high⟩, ⟨low⟩⟩

private def installSettings {R Clock : Type} (settings : Settings R)
    (damping : StateM (TPTBaseWidth.Runtime.State R) PUnit) : StateM (State R Clock) PUnit := do
  focus State.settings (fun s settings => { s with settings }) (set settings)
  focus State.damping (fun s state => { s with damping := state }) damping

def tune {R Clock : Type} [OfNat R 0] [OfNat R 1] [OfScientific R] [Add R] [Mul R]
    [Div R] [Trig R] [IfLess R] (spec : Spec R) : StateM (State R Clock) PUnit :=
  installSettings ⟨spec.delaySamples, spec.feedback, spec.saturatorGain⟩
    (modify (TPTBaseWidth.Runtime.tune (dampingSpec spec)))

section Coefficients
variable {R Clock : Type} [OfNat R 0] [OfNat R 1] [OfScientific R] [Add R] [Mul R]
  [Div R] [Trig R] [IfLess R] [LaneOps R]

structure CoefficientSpec (R : Type) [OfNat R 0] [OfNat R 1] [OfScientific R] [IfLess R] [LaneOps R] where
  delay : CertifiedSpec (TuningQuantity .samples R) (fun delay => TuningRange.allLT 0 delay.value)
  feedback : R
  saturatorGain : R
  damping : TPTBaseWidth.Runtime.CoefficientSpec R

def validSpec (spec : Spec R) : Prop :=
  TuningRange.allLT 0 spec.delaySamples ∧ TPTBaseWidth.Runtime.validSpec (dampingSpec spec)

instance : SetsCoefficients (State R Clock) (CoefficientSpec R) :=
  ⟨fun spec => installSettings ⟨spec.delay.val.value, spec.feedback, spec.saturatorGain⟩
    (SetsCoefficients.setCoefficients spec.damping)⟩

def tuneCertified (spec : Spec R) (valid : validSpec spec) : StateM (State R Clock) PUnit :=
  SetsCoefficients.setCoefficients ({
    delay := ⟨⟨spec.delaySamples⟩, valid.1⟩
    feedback := spec.feedback
    saturatorGain := spec.saturatorGain
    damping := TPTBaseWidth.Runtime.CoefficientSpec.ofLogical (dampingSpec spec) valid.2
  } : CoefficientSpec R)
def tuneFramedCertified (spec : Spec R) (valid : validSpec spec) :
    StateM (State R (QuadClock (FramedStream R))) PUnit := tuneCertified spec valid
end Coefficients

private def init {R Clock : Type} [OfNat R 0] [OfNat R 1] [OfScientific R] [Add R] [Mul R]
    [Div R] [Trig R] [IfLess R] (start : Float → UInt64 → StateM Clock PUnit) (spec : Spec R) :
    StateM (State R Clock) PUnit := do
  let startFeedback := fun i => start squiggleBoyReverbWanderSpec.lambdaSamples (squiggleBoyReverbLoopSeed i)
  focus State.diffusion (fun s diffusion => { s with diffusion }) (diffusionInit start squiggleBoyReverbIntroOrder)
  focus State.delay (fun s delay => { s with delay }) DelayBuffer.clear
  focus State.first (fun s first => { s with first }) (initializeStage (startFeedback 0))
  focus State.second (fun s second => { s with second }) (initializeStage (startFeedback 1))
  focus State.wet (fun s wet => { s with wet }) (set (0 : R))
  focus State.damping (fun s damping => { s with damping })
    (set (⟨⟨⟨0, 0⟩⟩, ⟨0, 0⟩⟩ : TPTBaseWidth.Runtime.State R))
  tune spec

section Initialization
variable {R : Type} [OfNat R 0] [OfNat R 1] [OfScientific R] [Add R] [Mul R]
  [Div R] [Trig R] [IfLess R]

private def initializeClocks {Clock : Type}
    (start : WanderingRandomLFO.Initial → StateM Clock PUnit) (input : Initial R) :
    StateM (State R (QuadClock Clock)) PUnit :=
  init (fun lambda seed => QuadClock.initializeLanes fun lane =>
    start ⟨lambda, input.seedBase + squiggleBoyReverbLaneSeed seed lane⟩) input.spec

def initializeFramed [Sub R] [FMA R] [WanderingRandomLFO.SampleValue R] (input : Initial R) :
    StateM (State R (QuadClock (FramedStream R))) PUnit :=
  initializeClocks (fun start => FramedStream.initialize start.lambdaSamples start.seed) input

def initializeSample [FMA R] [WanderingRandomLFO.SampleValue R] (input : Initial R) :
    StateM (State R (QuadClock (Stream R))) PUnit :=
  initializeClocks (fun start => Stream.initialize start.lambdaSamples start.seed) input

def initializeFramed32 := initializeClocks (R := R) WanderingRandomLFO.initializeFramed32
def initializeFramed64 := initializeClocks (R := R) WanderingRandomLFO.initializeFramed64
def initializeSample32 := initializeClocks (R := R) WanderingRandomLFO.initialize32
def initializeSample64 := initializeClocks (R := R) WanderingRandomLFO.initialize64

def tuneFramed (spec : Spec R) :
    StateM (State R (QuadClock (FramedStream R))) PUnit :=
  tune spec

end Initialization

section Processing
variable {R Clock : Type} [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfNat R 3]
  [OfNat R 4] [OfNat R 5] [OfScientific R] [Add R] [Sub R] [Neg R] [Mul R]
  [FMA R] [IfLess R] [DelayMath R] [DelayBuffer.SampleIndex R] [DelayBuffer.SampleAges 4 R]
  [Gather 4 R]

def diffuse (tick : StateM Clock R) :
    (order : List (Fin 8)) → R → StateM (Diffusion R Clock order) R
  | [], input => pure input
  | stage :: rest, input => do
    let sample ← focus Prod.fst (fun s child => (child, s.2))
      (WanderingSchroederAllPass.step (introTap stage) tick input)
    focus Prod.snd (fun s child => (s.1, child)) (diffuse tick rest sample)

def dampingStep (input : R) : StateM (TPTBaseWidth.Runtime.State R) R := do
  let output : Sample R ← StatefulProcessor.process (Sample.mk input)
  pure output.x

variable [Div R] [Tanh R] [BroadcastLane 4 R]

def process (tick : StateM Clock R) (input : Sample R) : StateM (State R Clock) R := do
  let diffused ← focus State.diffusion (fun s diffusion => { s with diffusion })
    (diffuse tick squiggleBoyReverbIntroOrder input.x)
  let previous ← focus State.wet (fun s wet => { s with wet }) get
  let feedback ← focus State.settings (fun s settings => { s with settings })
    (focus Settings.feedback (fun s feedback => { s with feedback }) get)
  focus State.delay (fun s delay => { s with delay })
    (DelayBuffer.pushFrame (sumFeedback diffused previous feedback))
  let samples ← focus State.settings (fun s settings => { s with settings })
    (focus Settings.delaySamples (fun s delaySamples => { s with delaySamples }) get)
  let delayed ← focus State.delay (fun s delay => { s with delay }) (readMainDelay ⟨samples⟩)
  let mixed := Gather.gather (lanes := 4) (squiggleBoyReverbMix (BroadcastLane.lane (lanes := 4) delayed))
  let first ← focus State.first (fun s first => { s with first })
    (WanderingSchroederAllPass.step (feedbackTap 0) tick mixed)
  let gain ← focus State.settings (fun s settings => { s with settings })
    (focus Settings.saturatorGain (fun s saturatorGain => { s with saturatorGain }) get)
  let damped ← focus State.damping (fun s damping => { s with damping })
    (dampingStep (saturate gain first))
  let wet ← focus State.second (fun s second => { s with second })
    (WanderingSchroederAllPass.step (feedbackTap 1) tick damped)
  focus State.wet (fun s wet => { s with wet }) (set wet)
  pure wet

def processFramed [WanderingRandomLFO.SampleValue R] (input : Sample R) :
    StateM (State R (QuadClock (FramedStream R))) R :=
  process (QuadClock.nextValue (Gather.gather (lanes := 4)) FramedStream.nextValue) input

def processSample [WanderingRandomLFO.SampleValue R] (input : Sample R) :
    StateM (State R (QuadClock (Stream R))) R :=
  process (QuadClock.nextValue (Gather.gather (lanes := 4)) Stream.nextValue) input

private def processClocks {S Child : Type} [GatherScalars 4 R S] (tick : StateM Child S)
    (input : Sample R) : StateM (State R (QuadClock Child)) R :=
  process (QuadClock.nextValue (GatherScalars.gather (lanes := 4)) tick) input

def processFramed32 [GatherScalars 4 R Float32] := processClocks (R := R)
  (StatefulProcessor.process PUnit.unit : StateM (FramedStream Float32) Float32)
def processFramed64 [GatherScalars 4 R Float] := processClocks (R := R)
  (StatefulProcessor.process PUnit.unit : StateM (FramedStream Float) Float)
def processSample32 [GatherScalars 4 R Float32] := processClocks (R := R)
  (StatefulProcessor.process PUnit.unit : StateM (Stream Float32) Float32)
def processSample64 [GatherScalars 4 R Float] := processClocks (R := R)
  (StatefulProcessor.process PUnit.unit : StateM (Stream Float) Float)

end Processing
end DSP.SquiggleBoyQuadReverb.Runtime
