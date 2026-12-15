import DSP.DelayMath
import DSP.SmartGridOne.Module
import DSP.Widening

namespace SmartGridOne

class ParameterOrder (R : Type) where
  allLE : R → R → Prop

instance : ParameterOrder Float := ⟨(· ≤ ·)⟩
instance : ParameterOrder Float32 := ⟨(· ≤ ·)⟩
instance {n : Nat} {R : Type} [ParameterOrder R] : ParameterOrder (Fin n → R) :=
  ⟨fun lo hi => ∀ lane, ParameterOrder.allLE (lo lane) (hi lane)⟩

abbrev InRange {R : Type} [ParameterOrder R] (lo hi : R) :=
  { value : R // ParameterOrder.allLE lo value ∧ ParameterOrder.allLE value hi }

namespace ParameterCurve

variable {R : Type} [DSP.DelayMath R] [Mul R]

/-- Evaluation order matches ExpParamGeneric::Evaluate. -/
def exponential (start logRatio knob : R) : R :=
  DSP.DelayMath.exp2 (knob * logRatio) * start

/-- A prepared zeroed curve with its denominator supplied at construction. -/
def zeroedPrepared [OfNat R 1] [Sub R] [Div R] (logBase denominator knob : R) : R :=
  (DSP.DelayMath.exp2 (knob * logBase) - 1) / denominator

def zeroed [OfNat R 1] [Sub R] [Div R] (base logBase knob : R) : R :=
  zeroedPrepared logBase (base - 1) knob

structure Cache (K : Type) (V : Type := K) where
  previous : K
  mapped : V

/-- Compare the original knob key, evaluating the mapping only on a miss. Both
key and value may carry proofs, which are erased from their native storage. -/
def Cache.mapKey {K V A : Type} (cache : Cache K V) (different : K → K → Bool)
    (curve : K → V) (key : K) (miss hit : Cache K V → A) : A :=
  if different cache.previous key then miss ⟨key, curve key⟩ else hit cache

def Cache.update {K V : Type} (different : K → K → Bool) (curve : K → V) (key : K) :
    StateM (Cache K V) V :=
  modifyGet fun cache =>
    if different cache.previous key then
      let mapped := curve key
      (mapped, ⟨key, mapped⟩)
    else
      (cache.mapped, cache)

/-- The app's one-pole alpha polynomial, evaluated in the original order. -/
def poleAlpha {R : Type} [OfNat R 1] [OfNat R 2] [OfScientific R] [DSP.IfLess R] [DSP.LaneOps R]
    [Add R] [Sub R] [Neg R] [Mul R] (frequency : R) : R :=
  let omega := DSP.minValue 0.499 frequency * 6.283185307179586
  if DSP.LaneOps.anyDifferent omega (DSP.minValue 0.05 omega) then
    let x := omega * 0.125
    let alpha := x * (((((-0.001388888888888889 * x + 0.008333333333333333) * x
      - 0.041666666666666667) * x + 0.166666666666666667) * x - 0.5) * x + 1)
    let double := fun y : R => y * (2 - y)
    double (double (double alpha))
  else omega * (((-0.041666666666666667 * omega + 0.166666666666666667) * omega - 0.5) * omega + 1)

end ParameterCurve

def svfQCurve {R : Type} [DSP.DelayMath R] [Mul R] [OfScientific R] (resonance : R) : R :=
  ParameterCurve.exponential 0.5 3.4594316186372973 resonance

/-- Endpoints index the certificate. The runtime record holds only curve data. -/
structure ExpParam {R : Type} (_lo _hi : R) where
  start : R
  logRatio : R
  cache : ParameterCurve.Cache R

structure ZeroedExpParam {R : Type} (_max : R) where
  base : R
  logBase : R
  scale : R
  cache : ParameterCurve.Cache R

variable {R : Type} [DSP.UnitPhaseBounds R] [ParameterOrder R]
  [DSP.DelayMath R] [DSP.LaneOps R] [Mul R]

def ExpParam.Valid {lo hi : R} (p : ExpParam lo hi) : Prop :=
  (∀ knob : KnobValue R, let value := ParameterCurve.exponential p.start p.logRatio knob.val
    ParameterOrder.allLE lo value ∧ ParameterOrder.allLE value hi) ∧
  ParameterOrder.allLE lo p.cache.mapped ∧ ParameterOrder.allLE p.cache.mapped hi

def ExpParam.update {lo hi : R} (knob : KnobValue R) :
    StateM {p : ExpParam lo hi // p.Valid} (InRange lo hi) := do
  let state ← get
  let p := state.val
  if DSP.LaneOps.anyDifferent p.cache.previous knob.val then
    let value := ParameterCurve.exponential p.start p.logRatio knob.val
    have valid := state.property.1 knob
    set (⟨{p with cache := ⟨knob.val, value⟩}, state.property.1, valid⟩ :
      {p : ExpParam lo hi // p.Valid})
    return ⟨value, valid⟩
  else
    return ⟨p.cache.mapped, state.property.2⟩

def ZeroedExpParam.Valid [OfNat R 0] [OfNat R 1] [Sub R] [Div R] {max : R}
    (p : ZeroedExpParam max) : Prop :=
  (∀ knob : KnobValue R, let value := ParameterCurve.zeroed p.base p.logBase knob.val * p.scale
    ParameterOrder.allLE 0 value ∧ ParameterOrder.allLE value max) ∧
  ParameterOrder.allLE 0 p.cache.mapped ∧ ParameterOrder.allLE p.cache.mapped max

def ZeroedExpParam.update [OfNat R 0] [OfNat R 1] [Sub R] [Div R] {max : R}
    (knob : KnobValue R) : StateM {p : ZeroedExpParam max // p.Valid} (InRange 0 max) := do
  let state ← get
  let p := state.val
  if DSP.LaneOps.anyDifferent p.cache.previous knob.val then
    let value := ParameterCurve.zeroed p.base p.logBase knob.val * p.scale
    have valid := state.property.1 knob
    set (⟨{p with cache := ⟨knob.val, value⟩}, state.property.1, valid⟩ :
      {p : ZeroedExpParam max // p.Valid})
    return ⟨value, valid⟩
  else
    return ⟨p.cache.mapped, state.property.2⟩

end SmartGridOne
