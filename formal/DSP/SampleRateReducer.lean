import DSP.DelayMath
import DSP.IfLess
import DSP.HasSnapshot

namespace DSP.SampleRateReducer

structure State (R : Type) where
  phase : R
  output : R
  freq : R

structure Snapshot (R : Type) where
  rate : R

instance {R : Type} : HasSnapshot (State R) (Snapshot R) :=
  ⟨fun s => ⟨s.freq⟩⟩

structure Input (R : Type) where
  freq : R
  sample : R

/-- Advance using the installed rate and capture on wrap. An in-range phase
and its held sample stay frozen at full-rate bypass. -/
def processConfigured {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Sub R] [DelayMath R] [IfLess R]
    (sample : R) : StateM (State R) R :=
  modifyGet fun state =>
    let phase := state.phase + IfLess.ifLess state.freq 1 state.freq 0
    let output := IfLess.ifLess phase 1 state.output sample
    let nextPhase := IfLess.ifLess phase 1 phase (phase - DelayMath.floor phase)
    (IfLess.ifLess state.freq 1 output sample, { state with phase := nextPhase, output })

def process {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Sub R] [DelayMath R] [IfLess R]
    (input : Input R) : StateM (State R) R := do
  modify fun s => { s with freq := input.freq }
  processConfigured input.sample

end DSP.SampleRateReducer
