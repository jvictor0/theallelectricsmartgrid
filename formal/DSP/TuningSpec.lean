import DSP.IfLess
import DSP.Widening

namespace DSP

inductive TuningUnit where
  | cyclesPerSample
  | samples
  | seconds
  | samplesPerSecond
  | turns

/-- A quantity in the units used by the algorithm. The arithmetic kernel
consumes `value` after choosing the appropriate units at its interface. -/
structure TuningQuantity (_unit : TuningUnit) (R : Type) where
  value : R

/-- Native entry points carry the payload. Lean callers supply the proof. -/
abbrev CertifiedSpec (Spec : Type) (valid : Spec → Prop) := {spec : Spec // valid spec}

namespace TuningRange

variable {R : Type} [OfNat R 0] [OfNat R 1] [IfLess R] [LaneOps R]

/-- Strict comparison in every lane, including the single-lane case. -/
def allLT (left right : R) : Prop :=
  LaneOps.anyDifferent (IfLess.ifLess left right 1 0) 1 = false

def allLE (left right : R) : Prop :=
  LaneOps.anyDifferent left left = false ∧ LaneOps.anyDifferent right right = false ∧
    LaneOps.anyDifferent (IfLess.ifLess right left 1 0) 0 = false

def unitInterval (value : R) : Prop := allLE 0 value ∧ allLE value 1

def cutoff [OfScientific R] (frequency : TuningQuantity .cyclesPerSample R) : Prop :=
  allLT 0 frequency.value ∧ allLT frequency.value 0.5

end TuningRange

/-- TPT section cutoff in the open digital tuning interval. -/
abbrev CutoffSpec (R : Type) [OfNat R 0] [OfNat R 1] [OfScientific R] [IfLess R] [LaneOps R] :=
  CertifiedSpec (TuningQuantity .cyclesPerSample R) TuningRange.cutoff

end DSP
