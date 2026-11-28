import Mathlib.Algebra.Order.Floor.Ring
import Mathlib.Data.Rat.Floor
import Mathlib.Analysis.SpecialFunctions.Log.Basic
import DSP.Codegen.Rational

namespace Nonagon

/-- The arithmetic used by the arp and harmonic selector. The pitches themselves
remain rational. -/
class SelectorMath (R : Type) extends Add R, Sub R, Mul R, Div R, Neg R,
    LT R, LE R, NatCast R, IntCast R where
  decLt : DecidableLT R
  decLe : DecidableLE R
  floor : R → R
  floorInt : R → Int
  ofRat : Rat → R

attribute [implicit_reducible] SelectorMath.decLt SelectorMath.decLe
attribute [instance] SelectorMath.decLt SelectorMath.decLe

instance {R : Type} [Field R] [LinearOrder R] [FloorRing R] : SelectorMath R where
  decLt := inferInstance
  decLe := inferInstance
  floor value := (Int.floor value : R)
  floorInt := Int.floor
  ofRat value := (value : R)

instance : SelectorMath Float where
  natCast := Float.ofNat
  intCast value := (Int64.ofInt value).toFloat
  decLt := inferInstance
  decLe := inferInstance
  floor := Float.floor
  floorInt value := value.floor.toInt64.toInt
  ofRat := DSP.Codegen.Rational.toFloat

def SelectorMath.fract {R : Type} [SelectorMath R] (value : R) : R :=
  value - floor value

def SelectorMath.abs {R : Type} [SelectorMath R] (value : R) : R :=
  if value < ((0 : Nat) : R) then -value else value

end Nonagon
