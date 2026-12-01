import Init.Data.Fin.Basic
import DSP.Widening

namespace DSP

/-- Take lane `i` from the packed sample selected by the Lean expression
`read i`. The read may index and project through any supported storage. -/
class Gather (lanes : Nat) (R : Type) where
  gather : (Fin lanes → R) → R

instance {lanes : Nat} {R : Type} : Gather lanes (Fin lanes → R) :=
  ⟨fun read i => read i i⟩

/-- Share an address decision between reads while gathering each result. -/
instance {lanes : Nat} {R S : Type} [Gather lanes R] [Gather lanes S] : Gather lanes (R × S) :=
  ⟨fun read => (Gather.gather fun i => (read i).1, Gather.gather fun i => (read i).2)⟩

/-- One bounded unsigned index per lane. The bound is erased in native storage. -/
structure PackedIndex (lanes bound : Nat) where
  lane : Fin lanes → Fin bound

/-- Assemble packed values from lane-local scalar observations. Product
instances let one lane read share addresses and guards between several taps. -/
class GatherScalars (lanes : Nat) (R : Type) (S : outParam Type) where
  gather : (Fin lanes → S) → R

instance {lanes : Nat} {R : Type} : GatherScalars lanes (Fin lanes → R) R := ⟨id⟩

instance {lanes bound : Nat} : GatherScalars lanes (PackedIndex lanes bound) (Fin bound) :=
  ⟨PackedIndex.mk⟩

instance {lanes : Nat} {R S A B : Type} [GatherScalars lanes R A] [GatherScalars lanes S B] :
    GatherScalars lanes (R × S) (A × B) :=
  ⟨fun read => (GatherScalars.gather fun i => (read i).1, GatherScalars.gather fun i => (read i).2)⟩

/-- Read one lane directly from a packed sample, including a sample in a table. -/
class ReadLane (lanes : Nat) (R : Type) [LaneOps R] where
  read : R → Fin lanes → ScalarType R

instance {lanes : Nat} : ReadLane lanes (Fin lanes → Float32) := ⟨fun x i => x i⟩
instance {lanes : Nat} : ReadLane lanes (Fin lanes → Float) := ⟨fun x i => x i⟩

/-- Convert packed unsigned indices to floating point for interpolation. -/
class IndexValues (lanes : Nat) (R : Type) where
  values {bound : Nat} : PackedIndex lanes bound → R

instance {lanes : Nat} : IndexValues lanes (Fin lanes → Float32) :=
  ⟨fun x i => Float32.ofNat (x.lane i).val⟩
instance {lanes : Nat} : IndexValues lanes (Fin lanes → Float) :=
  ⟨fun x i => Float.ofNat (x.lane i).val⟩

/-- Select a lane and replicate its value across the packed sample. -/
class BroadcastLane (lanes : Nat) (R : Type) where
  lane : R → Fin lanes → R

instance {lanes : Nat} {R : Type} : BroadcastLane lanes (Fin lanes → R) :=
  ⟨fun values i _ => values i⟩

@[simp] theorem gather_apply {lanes : Nat} {R : Type} (read : Fin lanes → Fin lanes → R)
    (i : Fin lanes) : Gather.gather read i = read i i := rfl

end DSP
