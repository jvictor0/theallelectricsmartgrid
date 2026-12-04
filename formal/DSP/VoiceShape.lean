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

def tuneLadder [SquareRoot R] (controls : LadderControls R) : StateM (LadderState R) PUnit := do
  focus LadderState.lowPass (fun s lowPass => { s with lowPass }) do
    let current ← get
    let cutoff := minValue 0.5 controls.lowPass.cutoff
    if LaneOps.anyDifferent cutoff current.cutoff ||
        LaneOps.anyDifferent controls.lowPass.resonance current.requestedResonance ||
        LaneOps.anyDifferent controls.lowPass.gain current.saturation.gain then
      set (NaiveReuppingLadder.Runtime.tune { controls.lowPass with cutoff } current)
  focus LadderState.highPass (fun s highPass => { s with highPass })
    (modify (TPTSVF4Pole.Runtime.tune ⟨controls.highPass, controls.highPass⟩))
  focus LadderState.reducer (fun s reducer => { s with reducer })
    (modify fun s => { s with freq := controls.rate })

def ladder [SquareRoot R] (input : Input (LadderControls R) R) :
    StateM (LadderState R) R := do
  tuneLadder input.controls
  let low ← focus LadderState.lowPass (fun s lowPass => { s with lowPass }) do
    modifyGet fun s =>
      let (next, output) := NaiveReuppingLadder.Runtime.process s ⟨input.sample⟩
      (output.x, next)
  let reduced ← focus LadderState.reducer (fun s reducer => { s with reducer })
    (SampleRateReducer.processConfigured low)
  focus LadderState.highPass (fun s highPass => { s with highPass }) do
    modifyGet fun s =>
      let (next, output) := TPTSVF4Pole.Runtime.processHighPass s ⟨reduced⟩
      (output.x, next)

def tuneSVF (controls : SVFControls R) : StateM (SVFState R) PUnit := do
  focus SVFState.lowPass (fun s lowPass => { s with lowPass })
    (modify (TPTSVF.Runtime.tune controls.lowPass))
  focus SVFState.highPass (fun s highPass => { s with highPass })
    (modify (TPTSVF.Runtime.tune controls.highPass))
  focus SVFState.saturation (fun s saturation => { s with saturation }) do
    let current ← get
    if LaneOps.anyDifferent controls.gain current.gain then
      set (NormalizedTanh.prepare ⟨controls.gain⟩)
  focus SVFState.reducer (fun s reducer => { s with reducer })
    (modify fun s => { s with freq := controls.rate })

def svf (input : Input (SVFControls R) R) : StateM (SVFState R) R := do
  tuneSVF input.controls
  let saturation ← focus SVFState.saturation (fun s saturation => { s with saturation }) get
  let driven := NormalizedTanh.apply saturation input.sample
  let low ← focus SVFState.lowPass (fun s lowPass => { s with lowPass }) do
    modifyGet fun s =>
      let (next, output) := TPTSVF.Runtime.processLowPass s ⟨driven⟩
      (output.lowPass, next)
  let reduced ← focus SVFState.reducer (fun s reducer => { s with reducer })
    (SampleRateReducer.processConfigured (NormalizedTanh.apply saturation low))
  let high ← focus SVFState.highPass (fun s highPass => { s with highPass }) do
    modifyGet fun s =>
      let (next, output) := TPTSVF.Runtime.processHighPass s ⟨reduced⟩
      (output.highPass, next)
  pure (NormalizedTanh.apply saturation high)

end Processing

end DSP.VoiceShape
