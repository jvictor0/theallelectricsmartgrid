import DSP.SmartGridOne.FixedCurve

namespace SmartGridOne.TheoryOfTime

open DSP ParameterCurve

variable {R : Type} [UnitPhaseBounds R] [ParameterOrder R] [IfLess R] [OfNat R 0] [OfNat R 1]
  [OfNat R 8] [OfScientific R] [DelayMath R] [Div R] [Mul R]

/-- The engine's minimum tempo leaves room for the full eight-octave sweep. -/
abbrev Minimum (R : Type) [ParameterOrder R] [IfLess R] [OfNat R 0] [OfNat R 1]
    [OfNat R 8] [OfScientific R] [DelayMath R] [Div R] :=
  InRange (0 : R) (0.5 / upper 1 (DelayMath.exp2 (8 : R)))

variable (R) in
structure Input where
  encoders : Encoders R
  minFrequency : Minimum R

structure Modulation (R : Type) [UnitPhaseBounds R] where
  skew : KnobValue R
  mult : KnobValue R
  shape : KnobValue R
  center : KnobValue R
  slope : KnobValue R
  depth : KnobValue R

variable (R) in
structure Controls where
  frequency : InRange (0 : R) 0.5
  lfo : Modulation R

variable (R) in
abbrev TempoParam :=
  {_curve : ExpParam.Fixed R 0 0.5 // ∀ (minimum : Minimum R) (knob : KnobValue R),
    InBounds (exponential minimum.val 8 knob.val) 0 0.5}

def initial [Sub R] [IntervalLaws R] (minimum : Minimum R) : TempoParam R :=
  ⟨⟨⟨0, IntervalLaws.zero⟩, minimum.val, (IntervalLaws.cappedExp minimum.property).1⟩,
    fun m => (IntervalLaws.cappedExp m.property).2⟩

def prepare [LaneOps R] (input : Input R) : StateM (TempoParam R) (Controls R) := fun state =>
  letI : ExpParam.Profile R 0 0.5 := ⟨input.minFrequency.val, 8, state.property input.minFrequency⟩
  let (frequency, curve) := (ExpParam.Fixed.update (input.encoders.getNormalized .tempo)).run state.val
  (⟨frequency, input.encoders.getNormalized .tempoLFOSkew, input.encoders.getNormalized .tempoLFOMult,
    input.encoders.getNormalized .tempoLFOShape, input.encoders.getNormalized .tempoLFOCenter,
    input.encoders.getNormalized .tempoLFOSlope, input.encoders.getNormalized .tempoLFOIndex⟩,
   ⟨curve, state.property⟩)

end SmartGridOne.TheoryOfTime
