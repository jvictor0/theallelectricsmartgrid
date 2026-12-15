import Init.Data.Int.DivMod.Lemmas
import Init.Data.SInt.Float
import Lean.Elab.Tactic.Omega

namespace DSP.Codegen.Index

/-- The range of a native signed index. The surrounding arithmetic stays in Int. -/
def Fits (value : Int) : Prop := -(2 ^ 63) ≤ value ∧ value < 2 ^ 63

def add (left right : Int) (_ : Fits (left + right)) : Int := left + right

def sub (left right : Int) (_ : Fits (left - right)) : Int := left - right

def mul (left right : Int) (_ : Fits (left * right)) : Int := left * right

def neg (value : Int) (_ : Fits (-value)) : Int := -value

def floorDiv (value divisor : Int) (_ : 0 < divisor) : Int := value / divisor

def floorMod (value divisor : Int) (_ : 0 < divisor) : Int := value % divisor

private theorem needsFloorAdjustment {value divisor : Int} (positive : 0 < divisor) :
    value.tmod divisor < 0 ↔ ¬ (0 ≤ value ∨ divisor ∣ value) := by
  rw [Int.tmod_eq_emod]
  have lower := Int.emod_nonneg value (Int.ne_of_gt positive)
  have upper := Int.emod_lt_of_pos value positive
  by_cases h : 0 ≤ value ∨ divisor ∣ value
  · simp [h, Int.not_lt.mpr lower]
  · have adjustment : value % divisor - (divisor.natAbs : Int) < 0 := by
      rw [Int.natAbs_of_nonneg (Int.le_of_lt positive)]
      omega
    simpa [h] using adjustment

/-- The correction of the native truncating quotient implements mathematical floor. -/
theorem floorDiv_eq_native (value divisor : Int) (positive : 0 < divisor) :
    floorDiv value divisor positive =
      value.tdiv divisor - (if value.tmod divisor < 0 then 1 else 0) := by
  rw [floorDiv, Int.ediv_eq_tdiv, Int.sign_eq_one_of_pos positive]
  by_cases h : 0 ≤ value ∨ divisor ∣ value <;> simp [h, needsFloorAdjustment positive]

/-- The correction of the native truncating remainder implements Euclidean modulo. -/
theorem floorMod_eq_native (value divisor : Int) (positive : 0 < divisor) :
    floorMod value divisor positive =
      if value.tmod divisor < 0 then value.tmod divisor + divisor else value.tmod divisor := by
  rw [floorMod, Int.emod_eq_tmod]
  by_cases h : 0 ≤ value ∨ divisor ∣ value <;>
    simp [h, needsFloorAdjustment positive, Int.natAbs_of_nonneg (Int.le_of_lt positive)]

theorem floorDiv_fits (value divisor : Int) (positive : 0 < divisor) (fits : Fits value) :
    Fits (floorDiv value divisor positive) := by
  have oneLe : 1 ≤ divisor := by omega
  have lower : -(2 ^ 63 : Int) * divisor ≤ -(2 ^ 63 : Int) := by
    simpa using Int.mul_le_mul_of_nonpos_left (by decide : -(2 ^ 63 : Int) ≤ 0) oneLe
  have upper : (2 ^ 63 : Int) ≤ (2 ^ 63 : Int) * divisor := by
    simpa using Int.mul_le_mul_of_nonneg_left oneLe (by decide : (0 : Int) ≤ 2 ^ 63)
  exact ⟨(Int.le_ediv_iff_mul_le positive).mpr (Int.le_trans lower fits.1),
    (Int.ediv_lt_iff_lt_mul positive).mpr (Int.lt_of_lt_of_le fits.2 upper)⟩

theorem floorMod_fits (value divisor : Int) (positive : 0 < divisor) (fits : Fits divisor) :
    Fits (floorMod value divisor positive) :=
  ⟨Int.le_trans (by decide) (Int.emod_nonneg value (Int.ne_of_gt positive)),
    Int.lt_trans (Int.emod_lt_of_pos value positive) fits.2⟩

def ofNat (value : Nat) (_ : Fits (Int.ofNat value)) : Int := Int.ofNat value

/-- Size indices use a native size_t with at least 64 bits. -/
def toNat (value : Int) (_ : 0 ≤ value) : Nat := value.toNat

def addNat (left right : Nat) (_ : left + right < 2 ^ 64) : Nat := left + right

/-- The emitter checks that the concrete result bound fits its native index word. -/
def addFin (left right bound : Nat) (fits : left + right < bound) : Fin bound :=
  ⟨left + right, fits⟩

@[simp] theorem addFin_val (left right bound : Nat) (fits : left + right < bound) :
    (addFin left right bound fits).val = left + right := rfl

def subNat (left right : Nat) (_ : right ≤ left) : Nat := left - right

def mulNat (left right : Nat) (_ : left * right < 2 ^ 64) : Nat := left * right

def divNat (value divisor : Nat) (_ : 0 < divisor) : Nat := value / divisor

def modNat (value divisor : Nat) (_ : 0 < divisor) : Nat := value % divisor

def gcdNat (left right : Nat) (_ : Nat.gcd left right < 2 ^ 64) : Nat := Nat.gcd left right

/-- A deliberate clamp at zero, for conversions that retain Lean's saturation semantics. -/
def saturatingToNat (value : Int) : Nat :=
  if nonnegative : 0 ≤ value then toNat value nonnegative else 0

theorem saturatingToNat_eq (value : Int) : saturatingToNat value = value.toNat := by
  unfold saturatingToNat
  split
  · rfl
  · exact (Int.toNat_of_nonpos (by omega)).symm

/-- Finite inputs whose truncation is strictly inside the saturation endpoints.
    On this domain Lean's saturating conversion agrees with a native cast. -/
def FloatFits (value : Float) : Prop :=
  value.isFinite = true ∧ -(2 ^ 63) < value.toInt64.toInt ∧ value.toInt64.toInt < 2 ^ 63 - 1

def fromFloat (value : Float) (_ : FloatFits value) : Int := value.toInt64.toInt

/-- Import an ordinal from a host enum whose declaration order matches the model. -/
def hostOrdinal {A : Type} (value : A) : A := value

/-- A shift whose count is inside the word. The native operation needs no count check. -/
def shiftLeftBounded {width : Nat} (value : BitVec width) (index : Fin width) : BitVec width :=
  value.shiftLeft index.val

/-- Keep finite-index semantics while giving persistent storage its native width. -/
structure StoredFin (bound : Nat) (signed : Bool) where
  index : Fin bound
  fits : bound ≤ if signed then 32768 else 65536

/-- The backend admits only closed enums with at most 256 constructors. -/
structure StoredTag (Tag : Type) where
  tag : Tag

end DSP.Codegen.Index
