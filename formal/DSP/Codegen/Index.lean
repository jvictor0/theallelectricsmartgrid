import Init.Data.SInt.Float

namespace DSP.Codegen.Index

/-- The range of a native signed index. The surrounding arithmetic stays in Int. -/
def Fits (value : Int) : Prop := -(2 ^ 63) ≤ value ∧ value < 2 ^ 63

def add (left right : Int) (_ : Fits (left + right)) : Int := left + right

def sub (left right : Int) (_ : Fits (left - right)) : Int := left - right

def mul (left right : Int) (_ : Fits (left * right)) : Int := left * right

def neg (value : Int) (_ : Fits (-value)) : Int := -value

def floorDiv (value divisor : Int) (_ : 0 < divisor) : Int := value / divisor

def floorMod (value divisor : Int) (_ : 0 < divisor) : Int := value % divisor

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
def saturatingToNat (value : Int) : Nat := value.toNat

/-- Finite inputs whose truncation is strictly inside the saturation endpoints.
    On this domain Lean's saturating conversion agrees with a native cast. -/
def FloatFits (value : Float) : Prop :=
  value.isFinite = true ∧ -(2 ^ 63) < value.toInt64.toInt ∧ value.toInt64.toInt < 2 ^ 63 - 1

def fromFloat (value : Float) (_ : FloatFits value) : Int := value.toInt64.toInt

end DSP.Codegen.Index
