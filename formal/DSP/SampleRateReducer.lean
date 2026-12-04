import DSP.DelayMath
import DSP.IfLess
import DSP.HasSnapshot
import DSP.Processor
import DSP.TuningSpec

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

abbrev Rate (R : Type) := TuningQuantity .cyclesPerSample R

def Rate.Valid {R : Type} [OfNat R 0] [OfNat R 1] [IfLess R] [LaneOps R] (rate : Rate R) : Prop :=
  TuningRange.allLT 0 rate.value

abbrev RateSpec (R : Type) [OfNat R 0] [OfNat R 1] [IfLess R] [LaneOps R] :=
  CertifiedSpec (Rate R) Rate.Valid

instance {R : Type} [OfNat R 0] [OfNat R 1] [IfLess R] [LaneOps R] :
    SetsCoefficients (State R) (RateSpec R) :=
  ⟨fun rate => modify fun state => { state with freq := rate.val.value }⟩

/-- Advance using the installed rate and capture on wrap. An in-range phase
and its held sample stay frozen at full-rate bypass. -/
def processConfigured {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Sub R] [DelayMath R] [IfLess R]
    (sample : R) : StateM (State R) R :=
  modifyGet fun state =>
    let phase := state.phase + IfLess.ifLess state.freq 1 state.freq 0
    let output := IfLess.ifLess phase 1 state.output sample
    let nextPhase := IfLess.ifLess phase 1 phase (phase - DelayMath.floor phase)
    (IfLess.ifLess state.freq 1 output sample, { state with phase := nextPhase, output })

instance {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Sub R] [DelayMath R] [IfLess R] :
    StatefulProcessor (State R) R R := ⟨processConfigured⟩

def process {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Sub R] [DelayMath R] [IfLess R] [LaneOps R]
    (input : Input R) (valid : Rate.Valid ⟨input.freq⟩) : StateM (State R) R :=
  Processor.tuned (⟨⟨input.freq⟩, valid⟩ : RateSpec R) input.sample

end DSP.SampleRateReducer
