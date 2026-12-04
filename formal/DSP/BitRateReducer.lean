import DSP.DelayMath
import DSP.IfLess
import DSP.Nonlinear
import DSP.Processor
import DSP.TuningSpec
import DSP.Widening

namespace DSP.BitRateReducer

structure State (R : Type) where
  amount : R
  steps : R

structure Amount (R : Type) where
  amount : R

/-- For amounts in [0, 1], the quantization step ranges from 2^-16 to 2. -/
def stepExponent {R : Type} [SquareRoot R] [OfNat R 1] [OfNat R 17]
    [Sub R] [Mul R] [Neg R] (amount : R) : R :=
  let remaining := 1 - amount
  let curve := remaining * remaining * remaining * SquareRoot.sqrt remaining
  let bits := curve * 17 - 1
  Neg.neg bits

def setAmount {R : Type} [LaneOps R] [DelayMath R] [SquareRoot R]
    [OfNat R 1] [OfNat R 17] [Sub R] [Mul R] [Neg R]
    (input : Amount R) : StateM (State R) PUnit := do
  let state : State R ← get
  if LaneOps.anyDifferent input.amount state.amount then
    set { state with amount := input.amount, steps := DelayMath.exp2 (stepExponent input.amount) }

def Amount.Valid {R : Type} [OfNat R 0] [OfNat R 1] [IfLess R] [LaneOps R] (input : Amount R) : Prop :=
  TuningRange.unitInterval input.amount

instance {R : Type} [LaneOps R] [DelayMath R] [SquareRoot R] [IfLess R]
    [OfNat R 0] [OfNat R 1] [OfNat R 17] [Sub R] [Mul R] [Neg R] :
    SetsCoefficients (State R) (CertifiedSpec (Amount R) Amount.Valid) :=
  ⟨fun spec => setAmount spec.val⟩

def setAmountCertified {R : Type} [LaneOps R] [DelayMath R] [SquareRoot R] [IfLess R]
    [OfNat R 0] [OfNat R 1] [OfNat R 17] [Sub R] [Mul R] [Neg R]
    (input : Amount R) (valid : input.Valid) : StateM (State R) PUnit :=
  SetsCoefficients.setCoefficients (⟨input, valid⟩ : CertifiedSpec (Amount R) Amount.Valid)

/-- Test the fractional part separately so the operation distinguishes a
half from the adjacent floating-point values. -/
def roundAway {R : Type} [LaneOps R] [IfLess R] [OfNat R 0] [OfNat R 1]
    [OfScientific R] [Add R] [Sub R] [Neg R] (value : R) : R :=
  let magnitude := LaneOps.abs value
  let whole := LaneOps.floor magnitude
  let rounded := IfLess.ifLess (magnitude - whole) 0.5 whole (whole + 1)
  IfLess.ifLess value 0 (-rounded) rounded

def process {R : Type} [LaneOps R] [IfLess R] [OfNat R 0] [OfNat R 1] [OfScientific R]
    [Add R] [Sub R] [Neg R] [Div R] [Mul R] (sample : R) : StateM (State R) R := do
  let state ← get
  let divisor := IfLess.ifLess 0 state.amount state.steps 1
  let crushed := roundAway ((sample + 1) / divisor) * divisor - 1
  pure (IfLess.ifLess 0 state.amount crushed sample)

instance {R : Type} [LaneOps R] [IfLess R] [OfNat R 0] [OfNat R 1] [OfScientific R]
    [Add R] [Sub R] [Neg R] [Div R] [Mul R] : StatefulProcessor (State R) R R := ⟨process⟩

end DSP.BitRateReducer
