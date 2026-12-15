import DSP.SmartGridOne.ParameterCurve

namespace SmartGridOne

open DSP

def InBounds {R : Type} [ParameterOrder R] (value lo hi : R) : Prop :=
  ParameterOrder.allLE lo value ∧ ParameterOrder.allLE value hi

/-- Only the previous key and the mapped number occupy native storage. -/
abbrev ExpParam.Fixed (R : Type) [UnitPhaseBounds R] [ParameterOrder R] (lo hi : R) :=
  ParameterCurve.Cache (KnobValue R) {x : R // InBounds x lo hi}

/-- Profile data is a static argument for fixed curves. -/
class ExpParam.Profile (R : Type) [UnitPhaseBounds R] [ParameterOrder R] [DelayMath R] [Mul R] (lo hi : R) where
  start : R
  logRatio : R
  bounds : ∀ k : KnobValue R, InBounds (ParameterCurve.exponential start logRatio k.val) lo hi

def ExpParam.Fixed.updateWith {R : Type} [ParameterOrder R] [LaneOps R] [UnitPhaseBounds R]
    {lo hi : R} (curve : KnobValue R → InRange lo hi) (knob : KnobValue R) :
    StateM (ExpParam.Fixed R lo hi) (InRange lo hi) :=
  ParameterCurve.Cache.update (fun a b => LaneOps.anyDifferent a.val b.val) curve knob

def ExpParam.Fixed.update {R : Type} [ParameterOrder R] [LaneOps R] [UnitPhaseBounds R]
    [DelayMath R] [Mul R] {lo hi : R} [profile : ExpParam.Profile R lo hi] (knob : KnobValue R) :
    StateM (ExpParam.Fixed R lo hi) (InRange lo hi) :=
  updateWith (fun k => ⟨ParameterCurve.exponential profile.start profile.logRatio k.val, profile.bounds k⟩) knob

abbrev ZeroedExpParam.Fixed (R : Type) [UnitPhaseBounds R] [ParameterOrder R] [OfNat R 0] (hi : R) :=
  ExpParam.Fixed R 0 hi

/-- Some profiles use the unit curve directly. Scaled profiles apply the
existing multiplication after dividing by the prepared denominator. -/
def ZeroedExpParam.evaluate {R : Type} [DelayMath R] [OfNat R 1] [Mul R] [Sub R] [Div R]
    (rate denominator : R) (scale : Option R) (key : R) : R :=
  let mapped := ParameterCurve.zeroedPrepared rate denominator key
  match scale with
  | none => mapped
  | some factor => mapped * factor

class ZeroedExpParam.Profile (R : Type) [UnitPhaseBounds R] [ParameterOrder R] [DelayMath R]
    [OfNat R 0] [OfNat R 1] [Mul R] [Sub R] [Div R] (hi : R) where
  logBase : R
  denominator : R
  scale : Option R
  bounds : ∀ k : KnobValue R, InBounds (ZeroedExpParam.evaluate logBase denominator scale k.val) 0 hi

def ZeroedExpParam.Fixed.update {R : Type} [UnitPhaseBounds R] [ParameterOrder R] [LaneOps R] [DelayMath R]
    [OfNat R 0] [OfNat R 1] [Mul R] [Sub R] [Div R] {hi : R} [profile : ZeroedExpParam.Profile R hi]
    (knob : KnobValue R) : StateM (ZeroedExpParam.Fixed R hi) (InRange (0 : R) hi) :=
  ExpParam.Fixed.updateWith (fun k =>
    ⟨ZeroedExpParam.evaluate profile.logBase profile.denominator profile.scale k.val, profile.bounds k⟩) knob

namespace ParameterCurve

/-- Interpret both endpoint expressions using the same carrier and evaluation order
as the mapped value. These bounds are erased from the native cache. -/
def lower {R : Type} [IfLess R] (a b : R) := minValue a b
def upper {R : Type} [IfLess R] (a b : R) := maxValue a b

/-- Arithmetic laws of an interpretation. These are independent of any module,
encoder, or curve configuration. -/
class IntervalLaws (R : Type) [UnitPhaseBounds R] [ParameterOrder R] [IfLess R]
    [OfNat R 0] [OfNat R 1] [DelayMath R] [Mul R] [Sub R] [Div R] : Prop where
  zero : UnitPhaseBounds.contains (0 : R)
  one : UnitPhaseBounds.contains (1 : R)
  reverse : ∀ x : KnobValue R, UnitPhaseBounds.contains (1 - x.val)
  start : ∀ a b : R, InBounds a (lower a b) (upper a b)
  includePoint : ∀ seed lo hi : R, InBounds seed (lower lo seed) (upper hi seed)
  includeRange : ∀ {x lo hi : R} (seed : R), InBounds x lo hi → InBounds x (lower lo seed) (upper hi seed)
  exponential : ∀ a r (x : KnobValue R),
    InBounds (ParameterCurve.exponential a r x.val)
      (lower a (ParameterCurve.exponential a r 1)) (upper a (ParameterCurve.exponential a r 1))
  cappedExp : ∀ {a r cap : R},
    InBounds a 0 (cap / upper 1 (DelayMath.exp2 r)) →
    InBounds a 0 cap ∧ ∀ k : KnobValue R, InBounds (ParameterCurve.exponential a r k.val) 0 cap
  zeroed : ∀ r d s (x : KnobValue R),
    InBounds (zeroedPrepared r d x.val * s)
      (lower 0 (zeroedPrepared r d 1 * s)) (upper 0 (zeroedPrepared r d 1 * s))

/-- Bounds for stateless controls, including lane-wise choices of two bounded targets. -/
class MappingLaws (R : Type) [LaneOps R] [UnitPhaseBounds R] [ParameterOrder R] [IfLess R]
    [OfNat R 0] [OfNat R 1] [DelayMath R] [Neg R] [Mul R] [Sub R] [Div R] : Prop where
  pow : ∀ r (k : KnobValue R), InBounds (DelayMath.exp2 (k.val * r)) (lower 1 (DelayMath.exp2 r)) (upper 1 (DelayMath.exp2 r))
  powLeft : ∀ r (k : KnobValue R), InBounds (DelayMath.exp2 (r * k.val)) (lower 1 (DelayMath.exp2 r)) (upper 1 (DelayMath.exp2 r))
  capped : ∀ (n : Nat) (k : KnobValue R), UnitPhaseBounds.contains (minValue 1 (k.val * LaneOps.splatNat n))
  zeroedRaw : ∀ r d (k : KnobValue R), InBounds (zeroedPrepared r d k.val)
    (lower 0 (zeroedPrepared r d 1)) (upper 0 (zeroedPrepared r d 1))
  select : ∀ x y a b lo hi : R, InBounds a lo hi → InBounds b lo hi → InBounds (IfLess.ifLess x y a b) lo hi
  signedScale : ∀ s (k : {x : R // UnitPhaseBounds.containsSigned x}),
    InBounds (k.val * s) (lower (-s) s) (upper (-s) s)

/-- The endpoints of an affine map of a normalized knob, in either orientation. -/
class AffineLaws (R : Type) [UnitPhaseBounds R] [ParameterOrder R] [IfLess R]
    [OfNat R 0] [OfNat R 1] [OfScientific R] [Add R] [Mul R] [Sub R] : Prop where
  half : UnitPhaseBounds.contains (0.5 : R)
  add : ∀ a b (k : KnobValue R), InBounds (k.val * a + b) (lower b (a + b)) (upper b (a + b))
  sub : ∀ a b (k : KnobValue R), InBounds (k.val * a - b) (lower (0 - b) (a - b)) (upper (0 - b) (a - b))
  shift : ∀ b (k : KnobValue R), InBounds (b + k.val) b (b + 1)

section
variable {R : Type} [UnitPhaseBounds R] [ParameterOrder R] [IfLess R] [OfNat R 0] [OfNat R 1]
  [DelayMath R] [Mul R] [Sub R] [Div R] [IntervalLaws R]

def reverse (knob : KnobValue R) : KnobValue R := ⟨1 - knob.val, IntervalLaws.reverse knob⟩

abbrev ExpRange (start rate : R) :=
  InRange (lower start (exponential start rate 1)) (upper start (exponential start rate 1))

abbrev ExpCache (start rate : R) :=
  ExpParam.Fixed R (lower start (exponential start rate 1)) (upper start (exponential start rate 1))

def initialExp (start rate : R) : ExpCache start rate :=
  ⟨⟨0, IntervalLaws.zero⟩, start, IntervalLaws.start _ _⟩

def ExpBounds (start rate : R) : Prop :=
  ∀ k : KnobValue R, InBounds (exponential start rate k.val)
    (lower start (exponential start rate 1)) (upper start (exponential start rate 1))

def updateExpWith [LaneOps R] (start rate : R) (bounds : ExpBounds start rate) (knob : KnobValue R) :
    StateM (ExpCache start rate) (ExpRange start rate) :=
  letI : ExpParam.Profile R _ _ := ⟨start, rate, bounds⟩
  ExpParam.Fixed.update knob

def updateExp [LaneOps R] (start rate : R) (knob : KnobValue R) :
    StateM (ExpCache start rate) (ExpRange start rate) :=
  updateExpWith start rate (IntervalLaws.exponential start rate) knob

/-- Some legacy gain controls start at unity with their comparison key already at
zero. The cache admits precisely the range spanned by the seed and the curve. -/
abbrev SeededExpCache (start rate seed : R) :=
  ExpParam.Fixed R (lower (lower start (exponential start rate 1)) seed)
    (upper (upper start (exponential start rate 1)) seed)

abbrev SeededExpRange (start rate seed : R) :=
  InRange (lower (lower start (exponential start rate 1)) seed)
    (upper (upper start (exponential start rate 1)) seed)

def initialSeeded (start rate seed : R) : SeededExpCache start rate seed :=
  ⟨⟨0, IntervalLaws.zero⟩, seed, IntervalLaws.includePoint seed _ _⟩

def updateSeeded [LaneOps R] (start rate seed : R) (knob : KnobValue R) :
    StateM (SeededExpCache start rate seed) (SeededExpRange start rate seed) :=
  letI : ExpParam.Profile R _ _ :=
    ⟨start, rate, fun k => IntervalLaws.includeRange seed (IntervalLaws.exponential start rate k)⟩
  ExpParam.Fixed.update knob

abbrev ZeroedRange (rate denom scale : R) :=
  InRange (lower 0 (zeroedPrepared rate denom 1 * scale)) (upper 0 (zeroedPrepared rate denom 1 * scale))

abbrev ZeroedCache (rate denom scale : R) :=
  ExpParam.Fixed R (lower 0 (zeroedPrepared rate denom 1 * scale)) (upper 0 (zeroedPrepared rate denom 1 * scale))

def updateZeroed [LaneOps R] (rate denom scale : R) (knob : KnobValue R) :
    StateM (ZeroedCache rate denom scale) (ZeroedRange rate denom scale) :=
  ExpParam.Fixed.updateWith (fun k => ⟨zeroedPrepared rate denom k.val * scale, IntervalLaws.zeroed rate denom scale k⟩) knob

end
end ParameterCurve
end SmartGridOne
