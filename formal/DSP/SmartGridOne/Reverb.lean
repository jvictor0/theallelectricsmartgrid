import DSP.SmartGridOne.TuningArithmetic
import DSP.FMA
import DSP.Filters.SquiggleBoyQuadReverb.Runtime

namespace SmartGridOne.Reverb

open DSP ParameterCurve

structure Knobs (R : Type) [UnitPhaseBounds R] where
  time : KnobValue R
  offset : KnobValue R
  feedback : KnobValue R
  dampingBase : KnobValue R
  dampingWidth : KnobValue R
  saturation : KnobValue R

structure WidenerRanges (S : Type) where
  first : S
  second : S
  third : S
  fourth : S

structure Parameters (R : Type) [Widening R] [LaneOps R] [UnitPhaseBounds (WideType R)] where
  minimumDelay : R
  minimumDamping : R
  modulationSamples : R
  widenerLogRatios : WidenerRanges (ScalarType R)
  timeAlpha : KnobValue (WideType R)

structure Targets (R : Type) where
  delaySamples : R
  feedback : R
  dampingBase : R
  dampingWidth : R
  saturatorGain : R

variable {R : Type} [Widening R] [LaneOps R] [UnitPhaseBounds R] [ParameterOrder R] [IfLess R]
  [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfNat R 3] [OfNat R 10] [OfNat R 11]
  [OfScientific R] [DelayMath R] [Mul R] [Div R] [Add R] [Sub R] [BinaryLog R]
  [UnitPhaseBounds (WideType R)] [OfNat (WideType R) 0] [OfNat (WideType R) 1] [Sub (WideType R)] [Mul (WideType R)] [FMA (WideType R)]
  [GatherScalars 4 R (ScalarType R)] [LaneOps (ScalarType R)] [UnitPhaseBounds (ScalarType R)]
  [ParameterOrder (ScalarType R)] [IfLess (ScalarType R)] [DelayMath (ScalarType R)]
  [OfNat (ScalarType R) 0] [OfNat (ScalarType R) 1] [Mul (ScalarType R)] [Sub (ScalarType R)] [Div (ScalarType R)]
  [IntervalLaws R] [IntervalLaws (ScalarType R)] [TuningArithmetic R]

variable (R) in
class Smoothing : Prop where
  zero : UnitPhaseBounds.contains (0 : WideType R)
  blend : ∀ (alpha : KnobValue (WideType R)) (target : KnobValue R) (previous : KnobValue (WideType R)),
    UnitPhaseBounds.contains (FMA.fma alpha.val (Widening.widen target.val) ((1 - alpha.val) * previous.val))
  narrow : ∀ x : KnobValue (WideType R), UnitPhaseBounds.contains (Widening.narrow (R := R) x.val)

variable {S : Type} [OfNat S 1] [IfLess S] [Mul S] [DelayMath S] [ParameterOrder S] [UnitPhaseBounds S]

structure WidenerCache (r : WidenerRanges S) where
  first : ExpCache (1 : S) r.first
  second : ExpCache (1 : S) r.second
  third : ExpCache (1 : S) r.third
  fourth : ExpCache (1 : S) r.fourth

structure WidenerValues (r : WidenerRanges S) where
  first : ExpRange (1 : S) r.first
  second : ExpRange (1 : S) r.second
  third : ExpRange (1 : S) r.third
  fourth : ExpRange (1 : S) r.fourth

def adjustedDelay (c : Parameters R) (delay : R) (offset : KnobValue R)
    (v : WidenerValues c.widenerLogRatios) : R :=
  let widen := GatherScalars.gather (lanes := 4) (R := R) fun i =>
    if i.val == 0 then v.first.val else if i.val == 1 then v.second.val else if i.val == 2 then v.third.val else v.fourth.val
  delay * widen + (offset.val * 2 - 1) * c.modulationSamples

structure Safe (c : Parameters R) : Prop where
  damping : Positive c.minimumDamping
  delay : ∀ (d : ExpRange c.minimumDelay 10) (offset : KnobValue R) (w : WidenerValues c.widenerLogRatios),
    Positive (adjustedDelay c d.val offset w)

variable (R) in
abbrev Configuration := {c : Parameters R // Safe c}

structure Curves (c : Configuration R) where
  smoothTime : KnobValue (WideType R)
  delay : ExpCache c.val.minimumDelay 10
  dampingBase : ExpCache c.val.minimumDamping 10
  dampingWidth : ExpCache (1 : R) 11
  saturation : ExpCache (0.5 : R) 3
  feedback : ExpParam.Fixed R 0 1
  wideners : WidenerCache c.val.widenerLogRatios

variable (R) in
structure State where
  config : Configuration R
  curves : Curves config

variable (R) in
structure Spec where
  config : Configuration R
  delay : ExpRange config.val.minimumDelay 10
  dampingBase : ExpRange config.val.minimumDamping 10
  dampingWidth : ExpRange (1 : R) 11
  saturation : ExpRange (0.5 : R) 3
  feedback : KnobValue R
  offset : KnobValue R
  wideners : WidenerValues config.val.widenerLogRatios

private def wideners (r : WidenerRanges (ScalarType R)) : StateM (WidenerCache r) (WidenerValues r) := do
  let key : KnobValue (ScalarType R) := ⟨1, IntervalLaws.one⟩
  let update := fun rate => updateExp (1 : ScalarType R) rate key
  let first ← focus WidenerCache.first (fun s first => {s with first}) (update r.first)
  let second ← focus WidenerCache.second (fun s second => {s with second}) (update r.second)
  let third ← focus WidenerCache.third (fun s third => {s with third}) (update r.third)
  let fourth ← focus WidenerCache.fourth (fun s fourth => {s with fourth}) (update r.fourth)
  pure ⟨first, second, third, fourth⟩

private def mapKnobs [Smoothing R] (c : Configuration R) (knobs : Knobs R) : StateM (Curves c) (Spec R) := do
  let previous ← readState Curves.smoothTime
  let time : KnobValue (WideType R) := ⟨FMA.fma c.val.timeAlpha.val (Widening.widen knobs.time.val)
    ((1 - c.val.timeAlpha.val) * previous.val), Smoothing.blend c.val.timeAlpha knobs.time previous⟩
  modify fun s => {s with smoothTime := time}
  let delay ← focus Curves.delay (fun s delay => {s with delay})
    (updateExp c.val.minimumDelay 10 ⟨Widening.narrow time.val, Smoothing.narrow time⟩)
  let base ← focus Curves.dampingBase (fun s dampingBase => {s with dampingBase}) (updateExp c.val.minimumDamping 10 knobs.dampingBase)
  let width ← focus Curves.dampingWidth (fun s dampingWidth => {s with dampingWidth}) (updateExp 1 11 knobs.dampingWidth)
  let sat ← focus Curves.saturation (fun s saturation => {s with saturation}) (updateExp 0.5 3 knobs.saturation)
  let base9 : R := OfScientific.ofScientific 9 false 0
  let feedback ← focus Curves.feedback (fun s feedback => {s with feedback})
    (updateZeroedUnit base9 (TuningArithmetic.aboveOne 9 (by decide)) knobs.feedback)
  let widen ← focus Curves.wideners (fun s wideners => {s with wideners}) (wideners (R := R) c.val.widenerLogRatios)
  pure ⟨c, delay, base, width, sat, asKnob feedback, knobs.offset, widen⟩

private def mapping [Smoothing R] (knobs : Knobs R) : StateM (State R) (Spec R) :=
  focusIndexed State.config State.curves (fun s curves => {s with curves}) (fun c => mapKnobs c knobs)

private def targets (spec : Spec R) : Targets R :=
  ⟨adjustedDelay spec.config.val spec.delay.val spec.offset spec.wideners, spec.feedback.val * 1.25 / spec.saturation.val, spec.dampingBase.val,
   spec.dampingWidth.val, spec.saturation.val⟩

def prepare [Smoothing R] (knobs : Knobs R) : StateM (State R) (Targets R) := do
  pure (targets (← mapping knobs))

def readKnobs (encoders : Encoders R) : Knobs R :=
  ⟨encoders.getNormalized .reverbTime, encoders.getNormalized .reverbModDepth, encoders.getNormalized .reverbFeedback,
   encoders.getNormalized .reverbDampBase, encoders.getNormalized .reverbDampWidth, encoders.getNormalized .reverbSaturation⟩

open DSP.SquiggleBoyQuadReverb
open DSP.WanderingRandomLFO

structure ProcessorState (R : Type) [Widening R] where
  core : Runtime.State R (QuadClock (FramedStream Float32))

variable (R) in
structure ModuleState where
  processor : ProcessorState R
  mapping : State R

structure Frame (R : Type) [Widening R] [UnitPhaseBounds R] where
  encoders : Encoders R
  live : Sample R

structure Init where
  hostRate : Bool
  seed : UInt64

def timeAlpha {W : Type} [OfNat W 1] [OfScientific W] [Mul W] [Div W] [Neg W] [Sub W]
    [DelayMath W] (hostRate : Bool) : W :=
  let rate : W := if hostRate then 48000.0 else 192000.0
  1 - DelayMath.exp2 ((-((1 / rate) * 6.283185307179586)) * 1.4426950408889634)

def parameters [OfScientific (ScalarType R)] [BinaryLog (ScalarType R)]
    (hostRate : Bool) (alpha : KnobValue (WideType R)) : Parameters R :=
  ⟨if hostRate then 60.0 else 240.0, if hostRate then 0.00048828125 else 0.0001220703125,
   if hostRate then 50.0 else 200.0,
   ⟨BinaryLog.constant 0.978615137775, BinaryLog.constant 1.0, BinaryLog.constant 0.986803398875,
     BinaryLog.constant 0.989701964951⟩, alpha⟩

variable [OfScientific (ScalarType R)] [BinaryLog (ScalarType R)]
  [OfScientific (WideType R)] [Div (WideType R)] [Neg (WideType R)] [DelayMath (WideType R)]

variable (R) in
class StartupLaws : Prop where
  alpha : ∀ host, UnitPhaseBounds.contains (timeAlpha (W := WideType R) host)
  safe : ∀ host (alpha : KnobValue (WideType R)), Safe (parameters (R := R) host alpha)

private def configuration [StartupLaws R] (host : Bool) : Configuration R :=
  let alpha : KnobValue (WideType R) := ⟨timeAlpha host, StartupLaws.alpha (R := R) host⟩
  ⟨parameters host alpha, StartupLaws.safe host alpha⟩

private def toSpec (targets : Targets R) : Runtime.Spec R :=
  ⟨targets.delaySamples, targets.feedback, targets.dampingBase, targets.dampingWidth, targets.saturatorGain⟩

variable [Trig R] [Smoothing R]

def init [StartupLaws R] (input : Init) : StateM (ModuleState R) PUnit := do
  let c := configuration (R := R) input.hostRate
  let curves : Curves c := ⟨⟨0, Smoothing.zero (R := R)⟩, initialExp _ _, initialExp _ _,
    initialExp _ _, initialExp _ _, initialUnit, initialExp _ _, initialExp _ _, initialExp _ _, initialExp _ _⟩
  focus ModuleState.mapping (fun s mapping => {s with mapping}) (set (⟨c, curves⟩ : State R))
  focus ModuleState.processor (fun s processor => {s with processor}) <|
    focus ProcessorState.core (fun s core => {s with core})
      (Runtime.initializeFramed32 ⟨⟨(if input.hostRate then 64.0 else 256.0), 0.5, c.val.minimumDamping, 1, 0.5⟩, input.seed⟩)

instance : SetsCoefficients (ProcessorState R) (Spec R) where
  setCoefficients spec :=
    let safe := spec.config.property
    let base := expRange_positive safe.damping spec.dampingBase
    let width := expRange_positive TuningArithmetic.onePos spec.dampingWidth
    let valid : Runtime.validSpec (toSpec (targets spec)) :=
      ⟨safe.delay spec.delay spec.offset spec.wideners, TuningArithmetic.minCutoff base,
        TuningArithmetic.minCutoff (TuningArithmetic.mulPos base width)⟩
    focus ProcessorState.core (fun s core => {s with core})
      (Runtime.tuneCertified (toSpec (targets spec)) valid)

instance [GatherScalars 4 R Float32] [OfNat R 4] [OfNat R 5] [Neg R] [FMA R] [DelayBuffer.SampleIndex R]
    [DelayBuffer.SampleAges 4 R] [Gather 4 R] [Tanh R] [BroadcastLane 4 R] :
    StatefulProcessor (ProcessorState R) (Sample R) R :=
  ⟨fun sample => focus ProcessorState.core (fun s core => {s with core}) (Runtime.processFramed32 sample)⟩

instance : Module (Encoders R) (ModuleState R) (Sample R)
    (ProcessorState R) (Spec R) (Sample R) R where
  Valid _ _ := True
  getProc := ModuleState.processor
  putProc s processor := {s with processor}
  procInput := id
  makeSpec encoders _ _ :=
    focus ModuleState.mapping (fun s mapping => {s with mapping}) (mapping (readKnobs encoders))

def process [GatherScalars 4 R Float32] [OfNat R 4] [OfNat R 5] [Neg R] [FMA R] [DelayBuffer.SampleIndex R]
    [DelayBuffer.SampleAges 4 R] [Gather 4 R] [Tanh R] [BroadcastLane 4 R]
    (input : Frame R) : StateM (ModuleState R) R :=
  fun state => runModule input.encoders input.live trivial state

instance : SetsCoefficients (ProcessorState R) PUnit := ⟨fun _ => pure ⟨⟩⟩

instance : Module PUnit (ModuleState R) (Sample R) (ProcessorState R) PUnit (Sample R) R where
  Valid _ _ := True
  getProc := ModuleState.processor
  putProc s processor := {s with processor}
  procInput := id
  makeSpec _ _ _ := pure ⟨⟩

def processInstalled [GatherScalars 4 R Float32] [OfNat R 4] [OfNat R 5] [Neg R] [FMA R] [DelayBuffer.SampleIndex R]
    [DelayBuffer.SampleAges 4 R] [Gather 4 R] [Tanh R] [BroadcastLane 4 R]
    (sample : Sample R) : StateM (ModuleState R) R :=
  fun state => runModule PUnit.unit sample trivial state

end SmartGridOne.Reverb
