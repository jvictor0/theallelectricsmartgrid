import Init

namespace DSP

/-- Unsigned 32-bit words with operations interpreted independently in each
sample lane. Arithmetic on words is modulo `2^32`. -/
class Word32Lanes (R : Type) where
  Word : Type
  broadcast : Nat → Word
  indices : Word
  add : Word → Word → Word
  mul : Word → Word → Word
  and : Word → Word → Word
  xor : Word → Word → Word
  shiftLeft : Word → Nat → Word
  shiftRight : Word → Nat → Word
  ifLess : Word → Word → Word → Word → Word
  toSample : Word → R

abbrev PackedWord32 (R : Type) [Word32Lanes R] : Type := Word32Lanes.Word (R := R)

@[reducible] def Word32Lanes.scalar {R : Type} (ofNat : Nat → R) : Word32Lanes R where
  Word := BitVec 32
  broadcast := BitVec.ofNat 32
  indices := 0
  add := (· + ·)
  mul := (· * ·)
  and := (· &&& ·)
  xor := (· ^^^ ·)
  shiftLeft := (· <<< ·)
  shiftRight := (· >>> ·)
  ifLess a b yes no := if a < b then yes else no
  toSample x := ofNat x.toNat

@[reducible] instance : Word32Lanes Float32 := Word32Lanes.scalar Float32.ofNat

@[reducible] instance {n : Nat} {R : Type} [Word32Lanes R] : Word32Lanes (Fin n → R) where
  Word := Fin n → PackedWord32 R
  broadcast value _ := Word32Lanes.broadcast (R := R) value
  indices lane := Word32Lanes.broadcast (R := R) lane.val
  add a b lane := Word32Lanes.add (R := R) (a lane) (b lane)
  mul a b lane := Word32Lanes.mul (R := R) (a lane) (b lane)
  and a b lane := Word32Lanes.and (R := R) (a lane) (b lane)
  xor a b lane := Word32Lanes.xor (R := R) (a lane) (b lane)
  shiftLeft a count lane := Word32Lanes.shiftLeft (R := R) (a lane) count
  shiftRight a count lane := Word32Lanes.shiftRight (R := R) (a lane) count
  ifLess a b yes no lane := Word32Lanes.ifLess (R := R) (a lane) (b lane) (yes lane) (no lane)
  toSample a lane := Word32Lanes.toSample (a lane)

end DSP
