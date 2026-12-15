import DSP.Filters.StateResponse
import DSP.Filters.TunedDecayComb.Runtime
import DSP.SampleRateReducer
import DSP.WhiteNoise
import DSP.SmartGridOne.TuningArithmetic

namespace DSP.PhysicalModeling

open SmartGridOne SmartGridOne.ParameterCurve

variable {R : Type} {lanes : Nat} [UnitPhaseBounds R] [ParameterOrder R] [OfNat R 0] [OfNat R 1]
  [IfLess R] [LaneOps R] [OfScientific R] [DelayMath R] [Mul R] [Div R] [Sub R] [BinaryLog R]
  [IntervalLaws R] [TuningArithmetic R]

variable (R) in
abbrev ExciterQ := ExpCache (0.5 : R) 3.4594316186372973

variable (R) in
structure ExciterState (Word : Type) where
  noise : WhiteNoise.State Word
  svf : MorphingTPTSVF.Runtime.State R
  q : ExciterQ R
  reducer : SampleRateReducer.State R

structure PreparedControls (R : Type) [UnitPhaseBounds R] where
  cutoff : R
  resonance : KnobValue R
  morph : KnobValue R
  rate : R

structure Input (R : Type) [UnitPhaseBounds R] where
  controls : PreparedControls R
  envelope : R

structure Output (R : Type) where
  sample : R
  noiseModulation : R
  envelopeModulation : R

variable [Word32Lanes R]
  [OfNat R 2] [OfNat R 3] [OfNat R 9]
  [OfNat R 65536] [OfNat R 131070]
  [Add R] [Neg R] [FMA R] [Trig R]

private def clampCutoff (cutoff : R) : R := IfLess.ifLess cutoff 0.499 cutoff 0.499

private def installSVF (controls : MorphingTPTSVF.LogicalSpec R)
    (s : ExciterState R (PackedWord32 R)) : ExciterState R (PackedWord32 R) :=
  {s with svf := MorphingTPTSVF.Runtime.tune controls s.svf}

private def initExciter (seed : Nat) :
    StateM (ExciterState R (PackedWord32 R)) PUnit := do
  focus ExciterState.noise (fun s noise => {s with noise}) (WhiteNoise.reseed seed)
  modify fun s =>
    let tuned := installSVF (R := R) ⟨⟨0.1, 0.5⟩, 0.5⟩ s
    { tuned with q := initialExp 0.5 3.4594316186372973, reducer := { tuned.reducer with freq := 0 } }

def updateQ (resonance : KnobValue R) :
    StateM (ExciterState R (PackedWord32 R)) (ExpRange (0.5 : R) 3.4594316186372973) :=
  focus ExciterState.q (fun s q => {s with q}) (updateExp 0.5 3.4594316186372973 resonance)

def setExciterCoefficients (q : ExpRange (0.5 : R) 3.4594316186372973)
    (cutoff : CutoffSpec R) (morph : CertifiedSpec R TuningRange.unitInterval) (rate : SampleRateReducer.RateSpec R) :
    StateM (ExciterState R (PackedWord32 R)) PUnit := do
  let svf : CertifiedSpec (MorphingTPTSVF.LogicalSpec R) MorphingTPTSVF.Runtime.validSpec :=
    ⟨⟨⟨cutoff.val.value, q.val⟩, morph.val⟩, ⟨cutoff.property,
      expRange_positive (TuningArithmetic.decimalPos _ _ _ (by decide)) q⟩, morph.property⟩
  focus ExciterState.svf (fun s svf => {s with svf}) (SetsCoefficients.setCoefficients svf)
  focus ExciterState.reducer (fun s reducer => {s with reducer}) (SetsCoefficients.setCoefficients rate)

private def nextNoise : StateM (ExciterState R (PackedWord32 R)) R :=
  focus ExciterState.noise (fun s noise => {s with noise}) (StatefulProcessor.process PUnit.unit)

/-- Noise modulation observes the filter before envelope gain. -/
private def driveExciter (noise envelope : R) : StateM (ExciterState R (PackedWord32 R)) (Output R) := do
  let filtered : Sample R ← focus ExciterState.svf (fun s svf => {s with svf})
    (StatefulProcessor.process (Sample.mk noise))
  let gain := SmartGridOne.ParameterCurve.zeroedPrepared 3.32192809488736234787 9 envelope
  let sample ← focus ExciterState.reducer (fun s reducer => {s with reducer})
    (StatefulProcessor.process (filtered.x * gain))
  pure ⟨sample, filtered.x * 0.5 + 0.5, envelope⟩

structure InitInput (R : Type) where
  seed : Nat
  lowPassCutoff : R
  gain : R

structure OutputFilter (R : Type) where
  core : TPTSVF.Runtime.State R
  gain : R

variable (R) in
structure State (W S Word : Type) (lanes : Nat) where
  exciter : ExciterState R Word
  outputFilter : OutputFilter R
  comb : TunedDecayComb.Runtime.State R W S lanes

structure Snapshot (R W : Type) where
  exciter : MorphingTPTSVF.Runtime.Snapshot R
  outputFilter : TPTSVF.Runtime.Snapshot R
  comb : DelayKernels.Snapshot W
  reducer : SampleRateReducer.Snapshot R
  excitationGain : R

def readSnapshot {W Word : Type} [LaneOps W] [OfNat R 2] : StateM (State R W (ScalarType W) Word lanes) (Snapshot R W) := do
  let (exciter, reducer) ← focus State.exciter (fun s exciter => {s with exciter}) do
    let s ← get
    pure (HasSnapshot.snapshot s.svf, HasSnapshot.snapshot s.reducer)
  let (output, gain) ← focus State.outputFilter (fun s outputFilter => {s with outputFilter}) do
    let s ← get
    pure (HasSnapshot.snapshot s.core, s.gain)
  let comb ← focus State.comb (fun s comb => {s with comb}) TunedDecayComb.Runtime.readSnapshot
  pure ⟨exciter, output, comb, reducer, gain⟩

instance {W Word : Type} [LaneOps W] [OfNat R 2] :
    HasSnapshot (State R W (ScalarType W) Word lanes) (Snapshot R W) :=
  ⟨fun s => (readSnapshot.run s).1⟩

variable [Widening R]
  [OfNat (WideType R) 0] [OfNat (WideType R) 1] [OfNat (WideType R) 2]
  [OfScientific (WideType R)] [Neg (WideType R)] [Add (WideType R)]
  [Sub (WideType R)] [Mul (WideType R)] [Div (WideType R)] [IfLess (WideType R)]
  [LaneOps (WideType R)] [Trig (WideType R)] [SquareRoot (WideType R)] [DelayMath (WideType R)]
  [DelayBuffer.SampleAges lanes R] [Gather lanes R]
  [OfNat (ScalarType (WideType R)) 0] [OfNat (ScalarType (WideType R)) 1]
  [OfScientific (ScalarType (WideType R))] [Neg (ScalarType (WideType R))]
  [Add (ScalarType (WideType R))] [Mul (ScalarType (WideType R))] [Div (ScalarType (WideType R))]

local notation "SourceState" => State R (WideType R) (ScalarType (WideType R)) (PackedWord32 R) lanes

def snapshot (_ : PUnit.{1}) : StateM SourceState (Snapshot R (WideType R)) :=
  readSnapshot

def init (input : InitInput R) : StateM SourceState PUnit := do
  focus State.exciter (fun s exciter => {s with exciter}) (initExciter input.seed)
  focus State.outputFilter (fun s outputFilter => {s with outputFilter}) (modify fun s =>
    let controls : TPTSVF.LogicalSpec R := ⟨clampCutoff input.lowPassCutoff, 0.7071067811865475⟩
    ⟨TPTSVF.Runtime.tune controls s.core, input.gain⟩)
  focus State.comb (fun s comb => {s with comb}) (TunedDecayComb.Runtime.init ⟨⟩)

private def render (driven : Output R) : StateM SourceState (Output R) := do
  let excitation ← focus State.outputFilter (fun s outputFilter => {s with outputFilter}) (modifyGet fun s =>
    let (core, result) := TPTSVF.Runtime.processLowPass s.core ⟨driven.sample⟩
    (result.lowPass * s.gain, {s with core}))
  let sample ← focus State.comb (fun s comb => {s with comb}) (StatefulProcessor.process excitation)
  pure {driven with sample}

/-- The live envelope is independent of the installed filter and rate. -/
def processInstalled (envelope : R) : StateM SourceState (Output R) := do
  let driven ← focus State.exciter (fun s exciter => {s with exciter}) do
    let noise ← nextNoise
    driveExciter noise envelope
  render driven

variable (R) in
structure ExciterSpec where
  q : ExpRange (0.5 : R) 3.4594316186372973
  cutoff : CutoffSpec R
  morph : CertifiedSpec R TuningRange.unitInterval
  rate : SampleRateReducer.RateSpec R

def PreparedControls.Valid (c : PreparedControls R) : Prop := Positive c.cutoff ∧ Positive c.rate

def prepare (controls : PreparedControls R) (h : controls.Valid) :
    StateM (ExciterState R (PackedWord32 R)) (ExciterSpec R) := do
  let q ← updateQ controls.resonance
  pure ⟨q, ⟨⟨clampCutoff controls.cutoff⟩, TuningArithmetic.minCutoff h.1⟩,
    ⟨controls.morph.val, TuningArithmetic.unit controls.morph⟩, ⟨⟨controls.rate⟩, h.2⟩⟩

instance : SetsCoefficients (ExciterState R (PackedWord32 R)) (ExciterSpec R) :=
  ⟨fun spec => setExciterCoefficients spec.q spec.cutoff spec.morph spec.rate⟩

end DSP.PhysicalModeling
