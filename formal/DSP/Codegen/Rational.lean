import DSP.Codegen.Index
import Lean.Elab.Tactic.Omega

namespace DSP.Codegen.Rational

/-- The native representation stores the reduced numerator and positive
denominator in signed words. Operations may use wider intermediates. -/
def Fits (value : Rat) : Prop :=
  Index.Fits value.num ∧ value.den < 2 ^ 63

def add (left right : Rat) (_ : Fits (left + right)) : Rat := left + right

def sub (left right : Rat) (_ : Fits (left - right)) : Rat := left - right

def mul (left right : Rat) (_ : Fits (left * right)) : Rat := left * right

/-- Convert the two native words to binary64 and divide in that precision. -/
def toFloat (value : Rat) : Float :=
  (Int64.ofInt value.num).toFloat / Float.ofNat value.den

/-- Positive signed denominators leave enough room to add or subtract two
cross products in a signed double-width word. -/
theorem crossProduct_bound (numerator denominator : Int)
    (numFits : Index.Fits numerator) (denPositive : 0 < denominator)
    (denFits : denominator < 2 ^ 63) :
    -(2 ^ 126 : Int) < numerator * denominator ∧ numerator * denominator < 2 ^ 126 := by
  have absNum : numerator.natAbs ≤ 2 ^ 63 := by unfold Index.Fits at numFits; omega
  have absDen : denominator.natAbs < 2 ^ 63 := by omega
  have product : (numerator * denominator).natAbs < 2 ^ 126 := calc
    _ = numerator.natAbs * denominator.natAbs := Int.natAbs_mul ..
    _ ≤ 2 ^ 63 * denominator.natAbs := Nat.mul_le_mul_right _ absNum
    _ < 2 ^ 63 * 2 ^ 63 := Nat.mul_lt_mul_of_pos_left absDen (by decide)
    _ = 2 ^ 126 := by decide
  omega

theorem product_bound (a b : Int) (aFits : Index.Fits a) (bFits : Index.Fits b) :
    -(2 ^ 127 : Int) < a * b ∧ a * b < 2 ^ 127 := by
  unfold Index.Fits at aFits bFits
  have absA : a.natAbs ≤ 2 ^ 63 := by omega
  have absB : b.natAbs ≤ 2 ^ 63 := by omega
  have product : (a * b).natAbs ≤ 2 ^ 126 := calc
    _ = a.natAbs * b.natAbs := Int.natAbs_mul ..
    _ ≤ 2 ^ 63 * 2 ^ 63 := Nat.mul_le_mul absA absB
    _ = 2 ^ 126 := by decide
  omega

theorem addSubNumerator_bound (a b c d : Int) (aFits : Index.Fits a) (bFits : Index.Fits b)
    (cPositive : 0 < c) (cFits : c < 2 ^ 63) (dPositive : 0 < d) (dFits : d < 2 ^ 63) :
    (-(2 ^ 127 : Int) < a * d + b * c ∧ a * d + b * c < 2 ^ 127) ∧
      (-(2 ^ 127 : Int) < a * d - b * c ∧ a * d - b * c < 2 ^ 127) := by
  obtain ⟨aLower, aUpper⟩ := crossProduct_bound a d aFits dPositive dFits
  obtain ⟨bLower, bUpper⟩ := crossProduct_bound b c bFits cPositive cFits
  omega

end DSP.Codegen.Rational
