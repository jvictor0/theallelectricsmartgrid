import DSP.SmartGridOne.FixedCurve
import DSP.TuningSpec

namespace SmartGridOne.ParameterCurve
open DSP

abbrev Positive {R : Type} [OfNat R 0] [OfNat R 1] [IfLess R] [LaneOps R] (v : R) :=
  TuningRange.allLT 0 v

/-- The ordered arithmetic used to compose filter targets. There are no
encoder IDs or processor specifications in these interpretation laws. -/
class TuningArithmetic (R : Type) [UnitPhaseBounds R] [ParameterOrder R] [LaneOps R] [IfLess R]
    [OfNat R 0] [OfNat R 1] [OfScientific R] [Mul R] [Div R] [Sub R]
    [DelayMath R] [BinaryLog R] : Prop where
  onePos : Positive (1 : R)
  decimalPos : ∀ m sign e, 0 < m → Positive (OfScientific.ofScientific m sign e : R)
  expPos : ∀ x : R, Positive (DelayMath.exp2 x)
  mulPos : ∀ {a b : R}, Positive a → Positive b → Positive (a * b)
  divPos : ∀ {a b : R}, Positive a → Positive b → Positive (a / b)
  minPos : ∀ {a b : R}, Positive a → Positive b → Positive (minValue a b)
  posBetween : ∀ {x a b : R}, Positive a → Positive b → InBounds x (lower a b) (upper a b) → Positive x
  normalized : ∀ x : R, UnitPhaseBounds.contains x ↔ InBounds x 0 1
  unit : ∀ x : KnobValue R, TuningRange.unitInterval x.val
  minCutoff : ∀ {x : R}, Positive x → TuningRange.cutoff ⟨minValue 0.499 x⟩
  zeroedUnit : ∀ {base : R}, TuningRange.allLT 1 base → ∀ x : KnobValue R,
    UnitPhaseBounds.contains (zeroedPrepared (BinaryLog.log2 base) (base - 1) x.val)
  aboveOne : ∀ m : Nat, 1 < m → TuningRange.allLT (1 : R) (OfScientific.ofScientific m false 0 : R)

theorem expRange_positive {R : Type} [UnitPhaseBounds R] [ParameterOrder R] [LaneOps R] [IfLess R]
    [OfNat R 0] [OfNat R 1] [OfScientific R] [Mul R] [Div R] [Sub R] [DelayMath R] [BinaryLog R]
    [TuningArithmetic R] {start rate : R} (h : Positive start) (v : ExpRange start rate) :
    Positive v.val :=
  TuningArithmetic.posBetween h (TuningArithmetic.mulPos (TuningArithmetic.expPos _) h) v.property

section
variable {R : Type} [UnitPhaseBounds R] [ParameterOrder R] [LaneOps R] [IfLess R]
    [OfNat R 0] [OfNat R 1] [OfScientific R] [Mul R] [Div R] [Sub R] [DelayMath R] [BinaryLog R]
    [TuningArithmetic R]

def asKnob (x : InRange (0 : R) 1) : KnobValue R :=
  ⟨x.val, (TuningArithmetic.normalized x.val).2 x.property⟩

def updateZeroedUnit (base : R) (positive : TuningRange.allLT 1 base) (knob : KnobValue R) :
    StateM (ExpParam.Fixed R 0 1) (InRange (0 : R) 1) :=
  letI : ZeroedExpParam.Profile R 1 :=
    ⟨BinaryLog.constant base, base - 1, none,
      fun k => (TuningArithmetic.normalized _).1 (TuningArithmetic.zeroedUnit positive k)⟩
  ZeroedExpParam.Fixed.update knob

def initialUnit [IntervalLaws R] : ExpParam.Fixed R 0 1 :=
  ⟨⟨0, IntervalLaws.zero⟩, 0, (TuningArithmetic.normalized _).1 IntervalLaws.zero⟩

end
end SmartGridOne.ParameterCurve
