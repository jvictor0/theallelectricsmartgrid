import DSP.Word32Lanes
import DSP.Processor

namespace DSP.WhiteNoise

open Word32Lanes

structure State (W : Type) where
  bits : W

variable {R : Type} [Word32Lanes R]

def seedWords (seed : Nat) : PackedWord32 R :=
  let one := broadcast (R := R) 1
  let channelSeed := mul (R := R) (add (R := R) (add (R := R) (broadcast (R := R) seed)
    (indices (R := R))) one) (broadcast (R := R) 2654435761)
  ifLess (R := R) channelSeed one one channelSeed

def reseed (seed : Nat) : StateM (State (PackedWord32 R)) PUnit :=
  set (State.mk (seedWords (R := R) seed))

def advance (bits : PackedWord32 R) : PackedWord32 R :=
  let bits := xor (R := R) bits (shiftLeft (R := R) bits 13)
  let bits := xor (R := R) bits (shiftRight (R := R) bits 17)
  xor (R := R) bits (shiftLeft (R := R) bits 5)

def next (_ : PUnit.{1}) : StateM (State (PackedWord32 R)) (PackedWord32 R) :=
  modifyGet fun state =>
    let bits := advance (R := R) state.bits
    (bits, ⟨bits⟩)

def uniformValue [OfNat R 1] [OfNat R 16777216] [Div R] [Mul R] (bits : PackedWord32 R) : R :=
  toSample (shiftRight (R := R) bits 8) * (1 / 16777216)

def uniform [OfNat R 1] [OfNat R 16777216] [Div R] [Mul R] (_ : PUnit.{1}) :
    StateM (State (PackedWord32 R)) R :=
  modifyGet fun state =>
    let bits := advance (R := R) state.bits
    (uniformValue bits, ⟨bits⟩)

section White

variable [OfNat R 1] [OfNat R 3] [OfNat R 65536] [OfNat R 131070]
  [OfScientific R] [Add R] [Sub R] [Mul R] [Div R]

def whiteValue (first second : PackedWord32 R) : R :=
  let low := fun bits => toSample (R := R) (and (R := R) bits (broadcast (R := R) 65535))
  let high := fun bits => toSample (R := R) (shiftRight (R := R) bits 16)
  let sum := low first + high first + low second + high second
  let scale := (1 / 65536 / 3) * (1.7320508075688772 : R)
  (sum - 131070) * scale

def generate (_ : PUnit.{1}) : StateM (State (PackedWord32 R)) R :=
  modifyGet fun state =>
    let first := advance (R := R) state.bits
    let second := advance (R := R) first
    (whiteValue first second, ⟨second⟩)

instance : StatefulProcessor (State (PackedWord32 R)) PUnit R := ⟨generate⟩

end White
end DSP.WhiteNoise
