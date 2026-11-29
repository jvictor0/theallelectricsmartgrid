import Nonagon.SelectorMath
import DSP.Codegen.Index
import Lean.Elab.Tactic.Omega
import Mathlib.Tactic.Ring
import Mathlib.Tactic.Linarith

namespace Nonagon

open DSP.Codegen

structure RatioWords where
  numerator : Nat
  denominator : Nat

/-- A frequency ratio in [1, 2). The numerator budget grows by five bits
for each interval that contributed to it. -/
abbrev PitchFraction (factors : Nat) :=
  {ratio : RatioWords // 0 < ratio.denominator ∧ ratio.denominator ≤ ratio.numerator ∧
    ratio.numerator < 2 * ratio.denominator ∧ ratio.numerator < 2 ^ (5 * factors)}

def PitchFraction.mk {factors : Nat} (numerator denominator : Nat)
    (positive : 0 < denominator) (oneLe : denominator ≤ numerator)
    (belowTwo : numerator < 2 * denominator) (fits : numerator < 2 ^ (5 * factors)) :
    PitchFraction factors :=
  ⟨⟨numerator, denominator⟩, ⟨positive, oneLe, belowTwo, fits⟩⟩

def PitchFraction.numerator {factors : Nat} (fraction : PitchFraction factors) : Nat :=
  fraction.val.numerator

def PitchFraction.denominator {factors : Nat} (fraction : PitchFraction factors) : Nat :=
  fraction.val.denominator

theorem PitchFraction.positive {factors : Nat} (fraction : PitchFraction factors) :
    0 < fraction.denominator := fraction.property.1

theorem PitchFraction.oneLe {factors : Nat} (fraction : PitchFraction factors) :
    fraction.denominator ≤ fraction.numerator := fraction.property.2.1

theorem PitchFraction.belowTwo {factors : Nat} (fraction : PitchFraction factors) :
    fraction.numerator < 2 * fraction.denominator := fraction.property.2.2.1

theorem PitchFraction.numeratorFits {factors : Nat} (fraction : PitchFraction factors) :
    fraction.numerator < 2 ^ (5 * factors) := fraction.property.2.2.2

structure PitchProduct (R : Type) (factors : Nat) where
  fraction : PitchFraction factors
  octave : Fin (2 * factors)
  fractionOctaves : R

/-- An exact pitch with octave displacement kept separate from the ratio. -/
structure Pitch (R : Type) where
  fraction : PitchFraction 6
  octave : Int
  fractionOctaves : R

noncomputable def PitchFraction.log2 {factors : Nat} (fraction : PitchFraction factors) : ℝ :=
  Real.log ((fraction.numerator : ℝ) / (fraction.denominator : ℝ)) / Real.log 2

/-- Interpret a fixed interval coordinate. The executable uses the stored constant. -/
class IntervalLog (R : Type) where
  ofConstant : PitchFraction 1 → Float → R

noncomputable instance : IntervalLog ℝ := ⟨fun fraction _ => fraction.log2⟩

instance : IntervalLog Float := ⟨fun _ octaves => octaves⟩

private theorem productLt {a b m n : Nat} (ha : a < m) (hb : b < n)
    (positive : 0 < b) : a * b < m * n :=
  (Nat.mul_lt_mul_of_pos_right ha positive).trans_le (Nat.mul_le_mul_left _ hb.le)

def PitchProduct.mul {R : Type} [Add R] [Sub R] [NatCast R] {a b : Nat}
    (left : PitchProduct R a) (right : PitchProduct R b)
    (countFits : a + b ≤ 6) : PitchProduct R (a + b) :=
  let l := left.fraction
  let r := right.fraction
  have rightPositive : 0 < r.numerator := r.positive.trans_le r.oneLe
  have nFits : l.numerator * r.numerator < 2 ^ (5 * (a + b)) := by
    rw [Nat.mul_add, Nat.pow_add]
    exact productLt l.numeratorFits r.numeratorFits rightPositive
  have nWord : l.numerator * r.numerator < 2 ^ 64 :=
    nFits.trans_le (Nat.pow_le_pow_right (by decide) (by omega))
  have dLe : l.denominator * r.denominator ≤ l.numerator * r.numerator :=
    Nat.mul_le_mul l.oneLe r.oneLe
  let n := Index.mulNat l.numerator r.numerator nWord
  let d := Index.mulNat l.denominator r.denominator (dLe.trans_lt nWord)
  have dSmall : d < 2 ^ 30 :=
    dLe.trans_lt (nFits.trans_le
      (Nat.pow_le_pow_right (by decide) (show 5 * (a + b) ≤ 30 by omega)))
  have dPositive : 0 < d := Nat.mul_pos l.positive r.positive
  let doubled := Index.addNat d d (by omega)
  have nSmall : n < 2 * doubled := by
    have h := productLt l.belowTwo r.belowTwo rightPositive
    change l.numerator * r.numerator < 2 * (l.denominator * r.denominator + l.denominator * r.denominator)
    rw [Nat.mul_mul_mul_comm] at h
    rw [← Nat.two_mul (l.denominator * r.denominator), ← Nat.mul_assoc]
    exact h
  have lOctave := left.octave.isLt
  have rOctave := right.octave.isLt
  let octave := Index.addNat left.octave.val right.octave.val (by omega)
  let octaves := left.fractionOctaves + right.fractionOctaves
  if shift : doubled ≤ n then
    ⟨PitchFraction.mk n doubled (by change 0 < d + d; omega) shift nSmall nFits,
      ⟨Index.addNat octave 1 (by unfold octave Index.addNat; omega),
        by unfold octave Index.addNat; omega⟩,
      if n == doubled then ((0 : Nat) : R) else octaves - ((1 : Nat) : R)⟩
  else
    ⟨PitchFraction.mk n d dPositive dLe (by
        have below := Nat.lt_of_not_ge shift
        change n < d + d at below
        simpa only [Nat.two_mul] using below) nFits,
      ⟨octave, by unfold octave Index.addNat; omega⟩, octaves⟩

def PitchProduct.ratio {R : Type} {count : Nat} (pitch : PitchProduct R count) : Rat :=
  mkRat (Int.ofNat (pitch.fraction.numerator * 2 ^ pitch.octave.val)) pitch.fraction.denominator

theorem PitchProduct.ratio_mul {R : Type} [Add R] [Sub R] [NatCast R] {a b : Nat}
    (left : PitchProduct R a) (right : PitchProduct R b)
    (countFits : a + b ≤ 6) :
    (left.mul right countFits).ratio = left.ratio * right.ratio := by
  unfold PitchProduct.ratio
  rw [Rat.mkRat_mul_mkRat]
  dsimp only [PitchProduct.mul, Index.addNat, Index.mulNat]
  split <;> rename_i shift
  · have positive := Nat.mul_pos left.fraction.positive right.fraction.positive
    apply (Rat.mkRat_eq_iff (Nat.ne_of_gt (Nat.add_pos_left positive _))
      (Nat.ne_of_gt positive)).mpr
    push_cast
    simp only [Int.ofNat_eq_natCast, Int.natCast_mul, Int.natCast_pow, PitchFraction.numerator, PitchFraction.mk, pow_add, pow_one]
    ring
  · have positive := Nat.ne_of_gt (Nat.mul_pos left.fraction.positive right.fraction.positive)
    apply (Rat.mkRat_eq_iff positive positive).mpr
    push_cast
    simp only [Int.ofNat_eq_natCast, Int.natCast_mul, Int.natCast_pow, PitchFraction.numerator, PitchFraction.mk, pow_add]
    ring

def PitchProduct.logCorrect {factors : Nat} (pitch : PitchProduct ℝ factors) : Prop :=
  pitch.fractionOctaves = pitch.fraction.log2

/-- Multiplication adds the logarithms. Octave normalization divides the
fraction by two, so it subtracts one from the fractional coordinate. -/
theorem PitchProduct.mul_logCorrect {a b : Nat} (left : PitchProduct ℝ a) (right : PitchProduct ℝ b)
    (countFits : a + b ≤ 6) (leftCorrect : left.logCorrect) (rightCorrect : right.logCorrect) :
    (left.mul right countFits).logCorrect := by
  have fractionPositive {n : Nat} (f : PitchFraction n) :
      0 < (f.numerator : ℝ) / (f.denominator : ℝ) := by
    apply div_pos
    · exact_mod_cast f.positive.trans_le f.oneLe
    · exact_mod_cast f.positive
  let x := (left.fraction.numerator : ℝ) / (left.fraction.denominator : ℝ)
  let y := (right.fraction.numerator : ℝ) / (right.fraction.denominator : ℝ)
  have xPos : 0 < x := fractionPositive left.fraction
  have yPos : 0 < y := fractionPositive right.fraction
  have logTwo : Real.log 2 ≠ 0 := (Real.log_pos one_lt_two).ne'
  have productRatio :
      ((left.fraction.numerator * right.fraction.numerator : Nat) : ℝ) /
        ((left.fraction.denominator * right.fraction.denominator : Nat) : ℝ) = x * y := by
    push_cast
    exact (div_mul_div_comm ..).symm
  have shiftedRatio :
      ((left.fraction.numerator * right.fraction.numerator : Nat) : ℝ) /
        (((left.fraction.denominator * right.fraction.denominator) +
          (left.fraction.denominator * right.fraction.denominator) : Nat) : ℝ) = (x * y) / 2 := by
    have twice (d : Nat) : ((d + d : Nat) : ℝ) = (d : ℝ) * 2 := by
      push_cast
      ring
    rw [twice, ← div_div, productRatio]
  change left.fractionOctaves = Real.log x / Real.log 2 at leftCorrect
  change right.fractionOctaves = Real.log y / Real.log 2 at rightCorrect
  dsimp only [PitchProduct.logCorrect, PitchProduct.mul, Index.addNat, Index.mulNat]
  split
  · change (if left.fraction.numerator * right.fraction.numerator ==
        left.fraction.denominator * right.fraction.denominator +
          left.fraction.denominator * right.fraction.denominator then ((0 : Nat) : ℝ)
      else left.fractionOctaves + right.fractionOctaves - ((1 : Nat) : ℝ)) =
      Real.log (((left.fraction.numerator * right.fraction.numerator : Nat) : ℝ) /
        (((left.fraction.denominator * right.fraction.denominator) +
          (left.fraction.denominator * right.fraction.denominator) : Nat) : ℝ)) / Real.log 2
    split
    · rename_i exactOctave
      have equal := beq_iff_eq.mp exactOctave
      have positive := Nat.mul_pos left.fraction.positive right.fraction.positive
      have nonzero : (((left.fraction.denominator * right.fraction.denominator) +
          (left.fraction.denominator * right.fraction.denominator) : Nat) : ℝ) ≠ 0 := by
        exact_mod_cast (Nat.add_pos_left positive _).ne'
      rw [equal, div_self nonzero, Real.log_one, zero_div, Nat.cast_zero]
    · rw [shiftedRatio, leftCorrect, rightCorrect, Real.log_div (mul_pos xPos yPos).ne' two_ne_zero,
        Real.log_mul xPos.ne' yPos.ne', sub_div, add_div, div_self logTwo, Nat.cast_one]
  · change left.fractionOctaves + right.fractionOctaves =
      Real.log (((left.fraction.numerator * right.fraction.numerator : Nat) : ℝ) /
        ((left.fraction.denominator * right.fraction.denominator : Nat) : ℝ)) / Real.log 2
    rw [productRatio, leftCorrect, rightCorrect, Real.log_mul xPos.ne' yPos.ne', add_div]

def PitchProduct.toPitch {R : Type} (product : PitchProduct R 6) : Pitch R :=
  ⟨product.fraction, Index.ofNat product.octave.val (by
    have := product.octave.isLt
    change -(2 ^ 63 : Int) ≤ (product.octave.val : Int) ∧ (product.octave.val : Int) < 2 ^ 63
    omega), product.fractionOctaves⟩

def Pitch.unison {R : Type} [NatCast R] : Pitch R :=
  ⟨PitchFraction.mk 1 1 (by decide) (by decide) (by decide) (by decide), 0, ((0 : Nat) : R)⟩

private def PitchFraction.cross (left right : PitchFraction 6) : Nat :=
  Index.mulNat left.numerator right.denominator (by
    have h := productLt left.numeratorFits (right.oneLe.trans_lt right.numeratorFits) right.positive
    exact h.trans_le (by decide))

def Pitch.less {R : Type} (left right : Pitch R) : Bool :=
  bif left.octave == right.octave then decide (left.fraction.cross right.fraction < right.fraction.cross left.fraction)
  else decide (left.octave < right.octave)

def Pitch.same {R : Type} (left right : Pitch R) : Bool :=
  left.octave == right.octave && left.fraction.cross right.fraction == right.fraction.cross left.fraction

/-- A rational key whose disjoint octave intervals preserve exact pitch order. -/
def Pitch.orderKey {R : Type} (pitch : Pitch R) : Rat :=
  (pitch.octave : Rat) + (pitch.fraction.numerator : Rat) / (pitch.fraction.denominator : Rat)

private theorem PitchFraction.ratio_bounds {n : Nat} (f : PitchFraction n) :
    (1 : Rat) ≤ (f.numerator : Rat) / (f.denominator : Rat) ∧
      (f.numerator : Rat) / (f.denominator : Rat) < 2 := by
  have positive : (0 : Rat) < (f.denominator : Rat) := by exact_mod_cast f.positive
  constructor
  · apply (le_div_iff₀ positive).mpr
    simpa using (show (f.denominator : Rat) ≤ (f.numerator : Rat) by exact_mod_cast f.oneLe)
  · apply (div_lt_iff₀ positive).mpr
    exact_mod_cast f.belowTwo

theorem Pitch.less_iff_orderKey {R : Type} (left right : Pitch R) :
    left.less right = true ↔ left.orderKey < right.orderKey := by
  by_cases equal : left.octave = right.octave
  · have ld : (0 : Rat) < left.fraction.denominator := by exact_mod_cast left.fraction.positive
    have rd : (0 : Rat) < right.fraction.denominator := by exact_mod_cast right.fraction.positive
    simp only [Pitch.less, equal, beq_self_eq_true, cond_true, decide_eq_true_eq,
      Pitch.orderKey, add_lt_add_iff_left, div_lt_div_iff₀ ld rd, PitchFraction.cross, Index.mulNat]
    norm_cast
  · have different : (left.octave == right.octave) = false := by
      exact Bool.eq_false_iff.mpr (fun h => equal (beq_iff_eq.mp h))
    simp only [Pitch.less, different, cond_false, decide_eq_true_eq]
    have higher (low high : Pitch R) (h : low.octave < high.octave) :
        low.orderKey < high.orderKey := by
      have gap : (low.octave : Rat) + 1 ≤ (high.octave : Rat) := by
        exact_mod_cast (Int.add_one_le_iff.mpr h)
      have lo := low.fraction.ratio_bounds
      have hi := high.fraction.ratio_bounds
      unfold Pitch.orderKey
      linarith
    exact ⟨higher left right, fun ordered =>
      (lt_or_gt_of_ne equal).resolve_right (fun h => (not_lt_of_gt (higher right left h)) ordered)⟩

theorem Pitch.same_iff_orderKey {R : Type} (left right : Pitch R) :
    left.same right = true ↔ left.orderKey = right.orderKey := by
  by_cases equal : left.octave = right.octave
  · have ld : (0 : Rat) < left.fraction.denominator := by exact_mod_cast left.fraction.positive
    have rd : (0 : Rat) < right.fraction.denominator := by exact_mod_cast right.fraction.positive
    simp only [Pitch.same, equal, beq_self_eq_true, Bool.true_and, beq_iff_eq,
      Pitch.orderKey, add_left_cancel_iff, div_eq_div_iff ld.ne' rd.ne', PitchFraction.cross, Index.mulNat]
    norm_cast
  · have different : (left.octave == right.octave) = false := beq_eq_false_iff_ne.mpr equal
    have distinct : left.orderKey ≠ right.orderKey := by
      rcases lt_or_gt_of_ne equal with lt | gt
      · exact ne_of_lt ((Pitch.less_iff_orderKey _ _).mp (by simp [Pitch.less, different, lt]))
      · have reversed : (right.octave == left.octave) = false := beq_eq_false_iff_ne.mpr (Ne.symm equal)
        exact ne_of_gt ((Pitch.less_iff_orderKey _ _).mp (by simp [Pitch.less, reversed, gt]))
    simp [Pitch.same, different, distinct]

def Pitch.volts {R : Type} [IntCast R] [Add R] (pitch : Pitch R) : R :=
  (pitch.octave : R) + pitch.fractionOctaves

theorem Pitch.volts_eq_log2 (pitch : Pitch ℝ) (correct : pitch.fractionOctaves = pitch.fraction.log2) :
    pitch.volts = Real.log ((2 : ℝ) ^ pitch.octave *
      ((pitch.fraction.numerator : ℝ) / (pitch.fraction.denominator : ℝ))) / Real.log 2 := by
  have fractionPos : 0 < (pitch.fraction.numerator : ℝ) / (pitch.fraction.denominator : ℝ) := by
    apply div_pos
    · exact_mod_cast pitch.fraction.positive.trans_le pitch.fraction.oneLe
    · exact_mod_cast pitch.fraction.positive
  have twoPos : (0 : ℝ) < 2 := by norm_num
  rw [Pitch.volts, correct, PitchFraction.log2,
    Real.log_mul (zpow_pos twoPos _).ne' fractionPos.ne', Real.log_zpow, add_div,
    mul_div_cancel_right₀ _ (Real.log_pos one_lt_two).ne']

/-- The UI selector works in a small range of octaves. Reserve a signed
32-bit range for the floor before adding a cell's octave adjustment. -/
abbrev SelectorOctave := {value : Int // -(2 ^ 31 : Int) ≤ value ∧ value < 2 ^ 31}

def SelectorMath.octave {R : Type} [SelectorMath R] (target : R) : SelectorOctave :=
  let value := max (-2147483648 : Int) (min 2147483647 (SelectorMath.floorInt target))
  ⟨value, by
    have lower : -(2 ^ 31 : Int) ≤ value := le_max_left ..
    have upper : value ≤ 2 ^ 31 - 1 := max_le (by decide) (min_le_left ..)
    omega⟩

def Pitch.place {R : Type} (pitch : Pitch R) (octave : SelectorOctave)
    (offset : {value : Int // -1 ≤ value ∧ value ≤ 11}) : Pitch R :=
  { pitch with octave := Index.add octave.val offset.val (by
      have ⟨lo, hi⟩ := octave.property
      have ⟨lo', hi'⟩ := offset.property
      unfold Index.Fits
      omega) }

end Nonagon
