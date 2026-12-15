import DSP.Filters.NaiveReuppingLadder.Runtime
import DSP.Filters.StateResponse
import DSP.SampleRateReducer
import DSP.StateFocus
import DSP.Widening

namespace DSP.VoiceShape

variable {R : Type}

structure LadderState (R : Type) where
  lowPass : NaiveReuppingLadder.Runtime.State R
  highPass : TPTSVF4Pole.Runtime.State R
  reducer : SampleRateReducer.State R

structure SVFState (R : Type) where
  lowPass : TPTSVF.Runtime.State R
  highPass : TPTSVF.Runtime.State R
  reducer : SampleRateReducer.State R
  saturation : NormalizedTanh.Coefficients R

structure LadderControls (R : Type) where
  lowPass : NaiveReuppingLadder.LogicalSpec R
  highPass : TPTSVF.LogicalSpec R
  rate : R

structure SVFControls (R : Type) where
  lowPass : TPTSVF.LogicalSpec R
  highPass : TPTSVF.LogicalSpec R
  rate : R
  gain : R

structure Input (Controls R : Type) where
  controls : Controls
  sample : R

structure Snapshot (Low High R : Type) where
  lowPass : Low
  highPass : High
  reducer : SampleRateReducer.Snapshot R

abbrev LadderSnapshot (R : Type) :=
  Snapshot (NaiveReuppingLadder.LogicalSpec R) (TPTSVF4Pole.Runtime.Snapshot R) R

abbrev SVFSnapshot (R : Type) :=
  Snapshot (TPTSVF.Runtime.Snapshot R) (TPTSVF.Runtime.Snapshot R) R

instance : HasSnapshot (LadderState R) (LadderSnapshot R) :=
  ⟨fun s => ⟨HasSnapshot.snapshot s.lowPass, HasSnapshot.snapshot s.highPass,
    HasSnapshot.snapshot s.reducer⟩⟩

instance : HasSnapshot (SVFState R) (SVFSnapshot R) :=
  ⟨fun s => ⟨HasSnapshot.snapshot s.lowPass, HasSnapshot.snapshot s.highPass,
    HasSnapshot.snapshot s.reducer⟩⟩

def ladderSnapshot (_ : PUnit.{1}) : StateM (LadderState R) (LadderSnapshot R) := do
  let state ← get
  pure (HasSnapshot.snapshot state)

def svfSnapshot (_ : PUnit.{1}) : StateM (SVFState R) (SVFSnapshot R) := do
  let state ← get
  pure (HasSnapshot.snapshot state)

section Processing

variable [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfScientific R]
  [Add R] [Sub R] [Neg R] [Mul R] [Div R] [FMA R] [IfLess R] [Tanh R]
  [LaneOps R] [Trig R] [DelayMath R]

private def ladderLowPass {R : Type} [OfScientific R] [IfLess R] (controls : LadderControls R) :
    NaiveReuppingLadder.LogicalSpec R :=
  let cutoff := controls.lowPass.cutoff
  { controls.lowPass with cutoff := minValue 0.5 cutoff }

def LadderControls.Valid (controls : LadderControls R) : Prop :=
  NaiveReuppingLadder.Runtime.validSpec (ladderLowPass controls) ∧
    TPTSVF.Runtime.validSpec controls.highPass ∧ SampleRateReducer.Rate.Valid ⟨controls.rate⟩

def tuneLadder [SquareRoot R] (controls : LadderControls R) (valid : controls.Valid) : StateM (LadderState R) PUnit := do
  let spec := ladderLowPass controls
  let highPass := controls.highPass
  focus LadderState.lowPass (fun s lowPass => { s with lowPass }) do
    let current ← get
    if LaneOps.anyDifferent spec.cutoff current.cutoff ||
        LaneOps.anyDifferent spec.resonance current.requestedResonance ||
        LaneOps.anyDifferent spec.gain current.saturation.gain then
      SetsCoefficients.setCoefficients (NaiveReuppingLadder.Runtime.CoefficientSpec.ofLogical spec valid.1)
  focus LadderState.highPass (fun s highPass => { s with highPass })
    (SetsCoefficients.setCoefficients
      (⟨⟨highPass, highPass⟩, ⟨valid.2.1, valid.2.1⟩⟩ :
        CertifiedSpec (TPTSVF4Pole.LogicalSpec R) TPTSVF4Pole.Runtime.validSpec))
  focus LadderState.reducer (fun s reducer => { s with reducer })
    (SetsCoefficients.setCoefficients (⟨⟨controls.rate⟩, valid.2.2⟩ : SampleRateReducer.RateSpec R))

instance [SquareRoot R] : SetsCoefficients (LadderState R) (CertifiedSpec (LadderControls R) LadderControls.Valid) :=
  ⟨fun spec => tuneLadder spec.val spec.property⟩

def processLadder (sample : R) : StateM (LadderState R) R := do
  let low ← focus LadderState.lowPass (fun s lowPass => { s with lowPass }) do
    let output : Sample R ← StatefulProcessor.process (Sample.mk sample)
    pure output.x
  let reduced : R ← focus LadderState.reducer (fun s reducer => { s with reducer })
    (StatefulProcessor.process low)
  focus LadderState.highPass (fun s highPass => { s with highPass }) do
    let output : TPTSVF4Pole.Runtime.HighPassOutput R ← StatefulProcessor.process (Sample.mk reduced)
    pure output.highPass

instance : StatefulProcessor (LadderState R) R R := ⟨processLadder⟩

def ladder [SquareRoot R] (input : Input (LadderControls R) R) (valid : input.controls.Valid) :
    StateM (LadderState R) R :=
  Processor.tuned (⟨input.controls, valid⟩ : CertifiedSpec (LadderControls R) LadderControls.Valid) input.sample

def SVFControls.Valid (controls : SVFControls R) : Prop :=
  TPTSVF.Runtime.validSpec controls.lowPass ∧ TPTSVF.Runtime.validSpec controls.highPass ∧
    SampleRateReducer.Rate.Valid ⟨controls.rate⟩

def tuneSVF (controls : SVFControls R) (valid : controls.Valid) : StateM (SVFState R) PUnit := do
  focus SVFState.lowPass (fun s lowPass => { s with lowPass })
    (SetsCoefficients.setCoefficients (TPTSVF.Runtime.CoefficientSpec.ofLogical controls.lowPass valid.1))
  focus SVFState.highPass (fun s highPass => { s with highPass })
    (SetsCoefficients.setCoefficients (TPTSVF.Runtime.CoefficientSpec.ofLogical controls.highPass valid.2.1))
  focus SVFState.saturation (fun s saturation => { s with saturation }) do
    let current ← get
    if LaneOps.anyDifferent controls.gain current.gain then
      set (NormalizedTanh.prepare ⟨controls.gain⟩)
  focus SVFState.reducer (fun s reducer => { s with reducer })
    (SetsCoefficients.setCoefficients (⟨⟨controls.rate⟩, valid.2.2⟩ : SampleRateReducer.RateSpec R))

instance : SetsCoefficients (SVFState R) (CertifiedSpec (SVFControls R) SVFControls.Valid) :=
  ⟨fun spec => tuneSVF spec.val spec.property⟩

def processSVF (sample : R) : StateM (SVFState R) R := do
  let saturation ← focus SVFState.saturation (fun s saturation => { s with saturation }) get
  let driven := NormalizedTanh.apply saturation sample
  let low ← focus SVFState.lowPass (fun s lowPass => { s with lowPass }) do
    let output : TPTSVF.Runtime.LowPassOutput R ← StatefulProcessor.process (Sample.mk driven)
    pure output.lowPass
  let reduced : R ← focus SVFState.reducer (fun s reducer => { s with reducer })
    (StatefulProcessor.process (NormalizedTanh.apply saturation low))
  let high ← focus SVFState.highPass (fun s highPass => { s with highPass }) do
    let output : TPTSVF.Runtime.HighPassOutput R ← StatefulProcessor.process (Sample.mk reduced)
    pure output.highPass
  pure (NormalizedTanh.apply saturation high)

instance : StatefulProcessor (SVFState R) R R := ⟨processSVF⟩

def svf (input : Input (SVFControls R) R) (valid : input.controls.Valid) : StateM (SVFState R) R :=
  Processor.tuned (⟨input.controls, valid⟩ : CertifiedSpec (SVFControls R) SVFControls.Valid) input.sample

end Processing

end DSP.VoiceShape
