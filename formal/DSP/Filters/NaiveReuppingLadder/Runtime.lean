import DSP.Filters.NaiveReuppingLadder
import DSP.Filters.TPTSVF.Runtime
import DSP.HasSnapshot

namespace DSP.NaiveReuppingLadder.Runtime

variable {R : Type}

structure DetectorState (R : Type) where
  stage1 : TPTSVF.Runtime.State R
  stage2 : TPTSVF.Runtime.State R
  power : R
  powerAlpha : R

def DetectorState.save (s : BandPassedEnvelopeFollower R) : DetectorState R :=
  ⟨TPTSVF.Runtime.save s.stage1, TPTSVF.Runtime.save s.stage2, s.power, s.powerAlpha⟩

def DetectorState.restore [OfNat R 0] (s : DetectorState R) : BandPassedEnvelopeFollower R :=
  ⟨TPTSVF.Runtime.restore s.stage1, TPTSVF.Runtime.restore s.stage2, s.power, s.powerAlpha⟩

structure State (R : Type) where
  alpha : R
  saturation : NormalizedTanh.Coefficients R
  stage1 : R
  stage2 : R
  stage3 : R
  stage4 : R
  inputEnvelope : DetectorState R
  feedbackEnvelope : DetectorState R
  baseFeedback : R
  referencePowerGain : R
  dampingScale : R
  cutoff : R
  requestedResonance : R

def save (s : NaiveReuppingLadder R) : State R :=
  ⟨s.alpha, s.saturation, s.stage1, s.stage2, s.stage3, s.stage4,
    DetectorState.save s.inputEnvelope, DetectorState.save s.feedbackEnvelope,
    s.baseFeedback, s.referencePowerGain, s.dampingScale, s.cutoff, s.requestedResonance⟩

def restore [OfNat R 0] (s : State R) : NaiveReuppingLadder R :=
  ⟨s.alpha, s.saturation, s.cutoff, 0, s.stage1, s.stage2, s.stage3, s.stage4, 0, 0, 0,
    s.inputEnvelope.restore, s.feedbackEnvelope.restore, 0, 0,
    s.baseFeedback, s.referencePowerGain, s.dampingScale, s.requestedResonance⟩

/-- The finite-noise table indexes the applied controls. Feedback in the
recurrence can be capped, so keep the requested resonance in state. -/
instance : HasSnapshot (State R) (LogicalSpec R) :=
  ⟨fun s => ⟨s.cutoff, s.requestedResonance, s.saturation.gain⟩⟩

def snapshot (s : State R) : LogicalSpec R := HasSnapshot.snapshot s

section Processing
variable [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfScientific R]
  [Add R] [Sub R] [Neg R] [Mul R] [Div R] [FMA R] [IfLess R] [Tanh R]

def model : Processor (NaiveReuppingLadder R) (Sample R) (Sample R) :=
  fun s x => let next := s.step x; (next, ⟨next.output⟩)

def process : Processor (State R) (Sample R) (Sample R) :=
  Processor.compact model save restore

instance : StatefulProcessor (State R) (Sample R) (Sample R) := ⟨Processor.action process⟩

theorem simulation : Processor.Simulation (model (R := R)) process (fun s m => m = save s) := by
  intro s m hm x
  subst m
  exact ⟨rfl, rfl⟩

def tune [Trig R] [SquareRoot R] (spec : LogicalSpec R) (s : State R) : State R :=
  save (NaiveReuppingLadder.computeCoefficients spec (restore s))

omit [Neg R] in
theorem tune_save [Trig R] [SquareRoot R] (spec : LogicalSpec R) (s : NaiveReuppingLadder R) :
    tune spec (save s) = save (NaiveReuppingLadder.computeCoefficients spec s) := rfl

omit [Neg R] in
theorem snapshot_tune [Trig R] [SquareRoot R] (spec : LogicalSpec R) (s : State R) :
    snapshot (tune spec s) = {spec with cutoff := minValue 0.5 spec.cutoff} := rfl
end Processing

section Coefficients
variable [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfScientific R]
  [Add R] [Sub R] [Mul R] [Div R] [FMA R] [IfLess R] [Tanh R] [LaneOps R] [Trig R] [SquareRoot R]

def validSpec (spec : LogicalSpec R) : Prop :=
  TuningRange.allLT 0 spec.cutoff ∧ TuningRange.unitInterval spec.resonance ∧ TuningRange.allLT 0 spec.gain

structure CoefficientSpec (R : Type) [OfNat R 0] [OfNat R 1] [IfLess R] [LaneOps R] where
  cutoff : TuningQuantity .cyclesPerSample R
  resonance : R
  gain : R
  valid : TuningRange.allLT 0 cutoff.value ∧ TuningRange.unitInterval resonance ∧ TuningRange.allLT 0 gain

def CoefficientSpec.ofLogical (spec : LogicalSpec R) (valid : validSpec spec) : CoefficientSpec R :=
  ⟨⟨spec.cutoff⟩, spec.resonance, spec.gain, valid⟩

instance : SetsCoefficients (State R) (CoefficientSpec R) :=
  ⟨fun spec => modify (tune ⟨spec.cutoff.value, spec.resonance, spec.gain⟩)⟩

def tuneCertified (spec : CertifiedSpec (LogicalSpec R) validSpec) (state : State R) : State R :=
  Processor.install (CoefficientSpec.ofLogical spec.val spec.property) state
end Coefficients

def reset [OfNat R 0] (s : State R) : State R × Sample R :=
  let next := NaiveReuppingLadder.reset (restore s)
  (save next, ⟨next.output⟩)

theorem reset_save [OfNat R 0] (s : NaiveReuppingLadder R) :
    reset (save s) = (save (NaiveReuppingLadder.reset s), ⟨0⟩) := rfl

end DSP.NaiveReuppingLadder.Runtime
