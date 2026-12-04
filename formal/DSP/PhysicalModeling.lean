import DSP.Filters.StateResponse
import DSP.Filters.TunedDecayComb.Runtime
import DSP.SampleRateReducer
import DSP.WhiteNoise

namespace DSP.PhysicalModeling

structure ExciterState (R Word : Type) where
  noise : WhiteNoise.State Word
  svf : MorphingTPTSVF.Runtime.State R
  resonance : R
  q : R
  reducer : SampleRateReducer.State R

structure Input (R : Type) where
  cutoff : R
  resonance : R
  morph : R
  envelope : R
  rate : R

structure Output (R : Type) where
  sample : R
  noiseModulation : R
  envelopeModulation : R

variable {R : Type} {lanes : Nat} [Word32Lanes R] [LaneOps R]
  [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfNat R 3] [OfNat R 9]
  [OfNat R 65536] [OfNat R 131070] [OfScientific R]
  [Add R] [Sub R] [Neg R] [Mul R] [Div R] [FMA R] [IfLess R] [Trig R] [DelayMath R]

private def clampCutoff (cutoff : R) : R := IfLess.ifLess cutoff 0.499 cutoff 0.499

private def installSVF (controls : MorphingTPTSVF.LogicalSpec R)
    (s : ExciterState R (PackedWord32 R)) : ExciterState R (PackedWord32 R) :=
  {s with svf := MorphingTPTSVF.Runtime.tune controls s.svf}

private def initExciter (seed : Nat) : StateM (ExciterState R (PackedWord32 R)) PUnit := do
  focus ExciterState.noise (fun s noise => {s with noise}) (WhiteNoise.reseed seed)
  modify fun s =>
    let tuned := installSVF (R := R) ⟨⟨0.1, 0.5⟩, 0.5⟩ s
    { tuned with resonance := 0, q := 0.5, reducer := { tuned.reducer with freq := 0 } }

def exciterSpec (input : Input R) (state : ExciterState R (PackedWord32 R)) : MorphingTPTSVF.LogicalSpec R :=
  let cutoff := clampCutoff input.cutoff
  let morph := IfLess.ifLess input.morph 0 0 input.morph
  let morph := IfLess.ifLess morph 1 morph 1
  let q := if LaneOps.anyDifferent input.resonance state.resonance then
    DelayMath.exp2 (input.resonance * 3.4594316186372973) * 0.5 else state.q
  ⟨⟨cutoff, q⟩, morph⟩

/-- The envelope is the published amplitude-scaled AHD sample supplied by the
caller. Noise modulation observes the filter before envelope gain. -/
private def excite (input : Input R) (spec : CertifiedSpec (MorphingTPTSVF.LogicalSpec R)
    MorphingTPTSVF.Runtime.validSpec) (rateValid : SampleRateReducer.Rate.Valid ⟨input.rate⟩) :
    StateM (ExciterState R (PackedWord32 R)) (Output R) := do
  let noise : R ← focus ExciterState.noise (fun s noise => {s with noise}) (StatefulProcessor.process PUnit.unit)
  let filtered : Sample R ← focus ExciterState.svf (fun s svf => {s with svf})
    (Processor.tuned spec (Sample.mk noise))
  modify fun s => {s with resonance := input.resonance, q := spec.val.svf.q}
  let gain := (DelayMath.exp2 (input.envelope * 3.32192809488736234787) - 1) / 9
  let sample ← focus ExciterState.reducer (fun s reducer => {s with reducer})
    (SampleRateReducer.process ⟨input.rate, filtered.x * gain⟩ rateValid)
  pure ⟨sample, filtered.x * 0.5 + 0.5, input.envelope⟩

structure InitInput (R : Type) where
  seed : Nat
  lowPassCutoff : R
  gain : R

structure OutputFilter (R : Type) where
  core : TPTSVF.Runtime.State R
  gain : R

structure State (R W S Word : Type) (lanes : Nat) where
  exciter : ExciterState R Word
  outputFilter : OutputFilter R
  comb : TunedDecayComb.Runtime.State R W S lanes

structure Snapshot (R W : Type) where
  exciter : MorphingTPTSVF.Runtime.Snapshot R
  outputFilter : TPTSVF.Runtime.Snapshot R
  comb : DelayKernels.Snapshot W
  reducer : SampleRateReducer.Snapshot R
  excitationGain : R

def readSnapshot {W Word : Type} [LaneOps W] [OfNat R 0] [OfNat R 1] [OfNat R 2]
    [Div R] [IfLess R] : StateM (State R W (ScalarType W) Word lanes) (Snapshot R W) := do
  let (exciter, reducer) ← focus State.exciter (fun s exciter => {s with exciter}) do
    let s ← get
    pure (HasSnapshot.snapshot s.svf, HasSnapshot.snapshot s.reducer)
  let (output, gain) ← focus State.outputFilter (fun s outputFilter => {s with outputFilter}) do
    let s ← get
    pure (HasSnapshot.snapshot s.core, s.gain)
  let comb ← focus State.comb (fun s comb => {s with comb}) TunedDecayComb.Runtime.readSnapshot
  pure ⟨exciter, output, comb, reducer, gain⟩

instance {W Word : Type} [LaneOps W] [OfNat R 0] [OfNat R 1] [OfNat R 2] [Div R] [IfLess R] :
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

/-- The native controls certify the selected cutoff, blend, and Q, including
the cached Q on an unchanged input, and a positive sample-rate reducer rate. -/
def process (input : Input R) (state : SourceState)
    (valid : MorphingTPTSVF.Runtime.validSpec (exciterSpec input state.exciter))
    (rateValid : SampleRateReducer.Rate.Valid ⟨input.rate⟩) : Output R × SourceState :=
  let (driven, next) := focusWith State.exciter (fun s exciter => {s with exciter})
    (fun exciter proof =>
      let spec := exciterSpec input exciter
      (excite input ⟨spec, proof⟩ rateValid).run exciter) state valid
  (render driven).run next

end DSP.PhysicalModeling
