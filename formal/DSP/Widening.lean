import Init

namespace DSP

/-- The wide arithmetic type and the two explicit precision boundaries. -/
class Widening (R : Type) where
  Wide : Type
  widen : R → Wide
  narrow : Wide → R

abbrev WideType (R : Type) [Widening R] : Type := Widening.Wide (R := R)

@[reducible] instance : Widening Float32 := ⟨Float, Float32.toFloat, Float.toFloat32⟩
@[reducible] instance : Widening Float := ⟨Float, id, id⟩

@[reducible] instance {n : Nat} {R : Type} [Widening R] : Widening (Fin n → R) where
  Wide := Fin n → WideType R
  widen x i := Widening.widen (x i)
  narrow x i := Widening.narrow (x i)

/-- Shared scalars and operations for the scalar or channel interpretation of
an arithmetic type. Only comparison reduces the channel dimension. -/
class LaneOps (R : Type) where
  Scalar : Type
  splat : Scalar → R
  splatNat : Nat → R
  anyDifferent : R → R → Bool
  abs : R → R
  floor : R → R

abbrev ScalarType (R : Type) [LaneOps R] : Type := LaneOps.Scalar (R := R)

@[reducible] instance : LaneOps Float32 := ⟨Float32, id, Float32.ofNat, (· != ·), Float32.abs, Float32.floor⟩
@[reducible] instance : LaneOps Float := ⟨Float, id, Float.ofNat, (· != ·), Float.abs, Float.floor⟩

@[reducible] instance {n : Nat} {R : Type} [LaneOps R] : LaneOps (Fin n → R) where
  Scalar := ScalarType R
  splat x _ := LaneOps.splat x
  splatNat x _ := LaneOps.splatNat x
  anyDifferent a b := Fin.foldl n (fun changed i => changed || LaneOps.anyDifferent (a i) (b i)) false
  abs x i := LaneOps.abs (x i)
  floor x i := LaneOps.floor (x i)

end DSP
