import DSP.SmartGridOne.FixedCurve
import DSP.Filters.OnePoleZOHLowPass
import DSP.TuningSpec

namespace SmartGridOne.TrackPitch

open DSP

abbrev CutoffRange {R : Type} [ParameterOrder R] [OfNat R 0] [OfScientific R] (cutoff : R) :=
  InBounds cutoff 0 0.5

structure ProcessorState (R : Type) [Widening R] [UnitPhaseBounds R] [ParameterOrder R]
    [OfNat R 0] [OfScientific R] where
  cutoff : ExpParam.Fixed R 0 0.5
  pitch : WideType R
  alpha : WideType R

structure State (R : Type) [Widening R] [UnitPhaseBounds R] [ParameterOrder R] [OfNat R 0] [OfScientific R] where
  processor : ProcessorState R

structure Live (R : Type) where
  trio : Trio
  target : R
  minCutoff : R

structure Input (R : Type) [UnitPhaseBounds R] where
  encoders : Encoders R
  live : Live R

variable {R : Type} [UnitPhaseBounds R] [Widening R] [LaneOps R]
  [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfScientific R] [Add R] [Sub R] [Neg R] [Mul R] [IfLess R] [DelayMath R] [Div R] [ParameterOrder R] [ParameterCurve.IntervalLaws R]
  [OfNat (WideType R) 0] [OfNat (WideType R) 1] [Sub (WideType R)] [Mul (WideType R)] [FMA (WideType R)]

def cutoffLogRatio (R : Type) [OfScientific R] : R := 11.965784284662087

abbrev Spec (R : Type) [ParameterOrder R] [OfNat R 0] [OfScientific R] := InRange (0 : R) 0.5

/-- The engine-rate minimum leaves the entire portamento sweep below Nyquist. -/
def ValidMinimum (minimum : R) : Prop :=
  InBounds minimum 0 (0.5 / ParameterCurve.upper 1 (DelayMath.exp2 (cutoffLogRatio R)))

structure Startup (R : Type) where
  minimum : R

def init (input : Startup R) (valid : ValidMinimum input.minimum) : StateM (State R) PUnit :=
  focus State.processor (fun s processor => {s with processor}) <|
    set (⟨⟨⟨0, ParameterCurve.IntervalLaws.zero⟩, input.minimum,
      (ParameterCurve.IntervalLaws.cappedExp valid).1⟩, 0, 0⟩ : ProcessorState R)

instance : SetsCoefficients (ProcessorState R) (Spec R) where
  setCoefficients cutoff :=
    modify fun state => {state with alpha := Widening.widen (ParameterCurve.poleAlpha cutoff.val)}

instance : StatefulProcessor (ProcessorState R) R R where
  process target := do
    let state ← get
    let pitch := OnePoleZOHLowPass.onePoleStep state.alpha (Widening.widen target) state.pitch
    modify fun state => {state with pitch}
    return Widening.narrow pitch

instance : Module (Encoders R) (State R) (Live R) (ProcessorState R) (Spec R) R R where
  Valid _ input := ValidMinimum input.minCutoff
  getProc := State.processor
  putProc s processor := {s with processor}
  procInput := Live.target
  makeSpec encoders input valid := do
    let knob := ParameterCurve.reverse (encoders.getIndexed .portamento input.trio)
    letI : ExpParam.Profile R 0 0.5 :=
      ⟨input.minCutoff, cutoffLogRatio R, (ParameterCurve.IntervalLaws.cappedExp valid).2⟩
    focus State.processor (fun s processor => {s with processor}) <|
      focus ProcessorState.cutoff (fun s cutoff => {s with cutoff}) (ExpParam.Fixed.update knob)

def process (input : Input R) (valid : ValidMinimum input.live.minCutoff) : StateM (State R) R :=
  fun state => runModule input.encoders input.live valid state

end SmartGridOne.TrackPitch
