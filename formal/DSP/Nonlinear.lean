import DSP.FMA
import DSP.IfLess
import DSP.Transcendental

namespace DSP

/-- Numeric interpretation of tanh. Reals use the transcendental; executable
instances use the app's clamped cubic rational approximation. These are not
asserted to be equal. -/
class Tanh (R : Type) where
  tanh : R → R

class SquareRoot (R : Type) where
  sqrt : R → R

/-- A bipolar periodic sine shaped by the gain-eight clamped rational
saturator. The native implementation interpolates a 4096-entry table. -/
class SatSin (R : Type) where
  sin2pi : R → R

/-- Match `MultiChannelNumber::Min/Max`, including their operand ordering. -/
def minValue {R : Type} [IfLess R] (a b : R) : R := IfLess.ifLess b a b a
def maxValue {R : Type} [IfLess R] (a b : R) : R := IfLess.ifLess a b b a

def SatSin.curve {R : Type} [Trig R] [OfNat R 1] [OfNat R 8] [OfNat R 9] [OfNat R 27]
    [Neg R] [Add R] [Mul R] [Div R] [IfLess R] (phase : R) : R :=
  let t := 8 * Trig.sin2pi phase
  let t2 := t * t
  minValue 1 (maxValue (-1) (t * (27 + t2) / (27 + 9 * t2)))

def SatSin.float (phase : Float) : Float := SatSin.curve phase
def SatSin.float32 (phase : Float32) : Float32 := (SatSin.float phase.toFloat).toFloat32

instance : SatSin Float := ⟨SatSin.float⟩
instance : SatSin Float32 := ⟨SatSin.float32⟩
instance {ι R : Type} [SatSin R] : SatSin (ι → R) := ⟨fun x i => SatSin.sin2pi (x i)⟩

/-- The executable approximation, also available over real arithmetic for
future approximation-specific analysis. Preserve the app's explicit FMA. -/
def Tanh.rational {R : Type} [OfNat R 1] [OfNat R 9] [OfNat R 27]
    [Neg R] [Add R] [Mul R] [Div R] [FMA R] [IfLess R] (x : R) : R :=
  let x2 := x * x
  let y := x * (x2 + 27) / FMA.fma (x * 9) x 27
  minValue 1 (maxValue (-1) y)

instance : Tanh Float := ⟨Tanh.rational⟩
instance : Tanh Float32 := ⟨Tanh.rational⟩
instance : SquareRoot Float := ⟨Float.sqrt⟩
instance : SquareRoot Float32 := ⟨Float32.sqrt⟩
instance {ι R : Type} [Tanh R] : Tanh (ι → R) := ⟨fun x i => Tanh.tanh (x i)⟩
instance {ι R : Type} [SquareRoot R] : SquareRoot (ι → R) :=
  ⟨fun x i => SquareRoot.sqrt (x i)⟩

end DSP
