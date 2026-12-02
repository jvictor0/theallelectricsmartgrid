import DSP.Codegen.Cpp
import Mathlib.Data.Nat.GCD.Basic

namespace PhaseTime.TopologyRuntime

open DSP.Codegen

abbrev Loop := Fin 6
abbrev Period := { n : Nat // 0 < n ∧ n < 2 ^ 63 }

def Period.one : Period := ⟨1, by decide⟩

def Period.toInt (n : Period) : Int :=
  Index.ofNat n.val (by
    change -(2 ^ 63 : Int) ≤ (n.val : Int) ∧ (n.val : Int) < 2 ^ 63
    exact ⟨by omega, by exact_mod_cast n.property.2⟩)

theorem Period.toInt_pos (n : Period) : 0 < n.toInt := by
  change (0 : Int) < (n.val : Int)
  exact_mod_cast n.property.1

/-- Rejected products are outside the native positive signed tick range. -/
def Period.multiply (a b : Period) : Option Period :=
  if h : b.val ≤ Index.divNat 9223372036854775807 a.val a.property.1 then
    have bound := (Nat.le_div_iff_mul_le a.property.1).mp h
    have fits : a.val * b.val < 2 ^ 63 := by
      rw [Nat.mul_comm]
      omega
    some ⟨Index.mulNat a.val b.val (by omega), Nat.mul_pos a.property.1 b.property.1, fits⟩
  else none

def Period.common (a b : Period) : Option Period :=
  let g := Index.gcdNat a.val b.val
    (lt_of_le_of_lt (Nat.gcd_le_left _ a.property.1) (by have := a.property.2; omega))
  have positive : 0 < g := Nat.gcd_pos_of_pos_left _ a.property.1
  let quotient := Index.divNat a.val g positive
  have quotientPos : 0 < quotient := Nat.div_pos (Nat.gcd_le_left _ a.property.1) positive
  multiply ⟨quotient, quotientPos, lt_of_le_of_lt (Nat.div_le_self ..) a.property.2⟩ b

theorem Period.multiply_some {a b result : Period} (h : multiply a b = some result) :
    result.val = a.val * b.val := by
  unfold multiply at h
  split at h
  · cases h; rfl
  · simp at h

theorem Period.common_some {a b result : Period} (h : common a b = some result) :
    result.val = Nat.lcm a.val b.val := by
  unfold common at h
  change result.val = (a.val * b.val) / Nat.gcd a.val b.val
  rw [multiply_some h]
  change (a.val / Nat.gcd a.val b.val) * b.val = (a.val * b.val) / Nat.gcd a.val b.val
  rw [Nat.mul_comm (a.val / Nat.gcd a.val b.val) b.val,
    ← Nat.mul_div_assoc b.val (Nat.gcd_dvd_left a.val b.val), Nat.mul_comm b.val a.val]

structure Edge where
  parentIndex : Loop
  parentMult : Period

structure LatticeInput where
  edges : Vector Edge 5

structure Lattice where
  ratios : Vector Period 6
  common : Period

def Lattice.Valid (lattice : Lattice) : Prop :=
  ∀ i : Loop, (lattice.ratios.get i).val ∣ lattice.common.val

structure LatticeOutput where
  ratios : Vector Period 6
  periods : Vector Period 6

def append (edges : Vector Edge 5) (previous : { l : Lattice // l.Valid }) (reverse : Fin 5) :
    Option { l : Lattice // l.Valid } := do
  let index : Fin 5 := ⟨Index.subNat 4 reverse.val (by have := reverse.isLt; omega),
    by unfold Index.subNat; omega⟩
  let edge := edges.get index
  let ratio ← (previous.val.ratios.get edge.parentIndex).multiply edge.parentMult
  match h : previous.val.common.common ratio with
  | none => none
  | some common =>
    let next : Lattice := ⟨previous.val.ratios.set index.val ratio (by have := index.isLt; omega), common⟩
    have valid : next.Valid := by
      intro i
      change (previous.val.ratios.set index.val ratio (by have := index.isLt; omega))[i.val].val ∣ common.val
      rw [Period.common_some h]
      by_cases same : index.val = i.val
      · obtain ⟨i, hi⟩ := i
        change index.val = i at same
        subst i
        rw [Vector.getElem_set_self]
        exact Nat.dvd_lcm_right _ _
      · rw [Vector.getElem_set_ne _ _ same]
        exact (previous.property i).trans (Nat.dvd_lcm_left _ _)
    pure ⟨next, valid⟩

def lattice (input : LatticeInput) : Option LatticeOutput := do
  let result ← Fin.foldl 5 (fun acc index => acc.bind fun prior => append input.edges prior index)
    (some ⟨⟨Vector.ofFn (fun (_ : Loop) => Period.one), Period.one⟩, by
      intro i
      change (Vector.ofFn (fun (_ : Loop) => Period.one))[i.val].val ∣ 1
      simp [Period.one]⟩)
  let periods := Vector.ofFn fun (index : Loop) =>
    let ratio := result.val.ratios.get index
    let common := result.val.common
    ⟨Index.divNat common.val ratio.val ratio.property.1,
      Nat.div_pos (Nat.le_of_dvd common.property.1 (result.property index)) ratio.property.1,
      lt_of_le_of_lt (Nat.div_le_self ..) common.property.2⟩
  pure ⟨result.val.ratios, periods⟩

structure CurrentEdge where
  input : Edge

structure Crossing where
  modulatedCycleCrossed : Bool

structure SelectInput where
  previous : Fin 5 → CurrentEdge
  requested : Fin 5 → Edge
  crossing : Loop → Crossing
  requireBoundaries : Bool

def select (input : SelectInput) : BitVec 5 :=
  Fin.foldl 5 (fun accepted index =>
    let before := (input.previous index).input
    let after := input.requested index
    let changed := before.parentIndex.val != after.parentIndex.val || before.parentMult.val != after.parentMult.val
    if changed && (!input.requireBoundaries ||
        ((input.crossing before.parentIndex).modulatedCycleCrossed &&
         (input.crossing after.parentIndex).modulatedCycleCrossed)) then
      accepted ||| ((1 : BitVec 5) <<< index.val)
    else accepted) 0

structure PeriodView where
  periodTicks : Period

structure BoundaryInput where
  loops : Loop → PeriodView
  unmodulated : Int
  previousUnmodulated : Int
  modulated : Int
  previousModulated : Int
  started : Bool

structure Boundaries where
  unmodulated : BitVec 6
  modulated : BitVec 6
  anyChange : Bool

def cycle (tick : Int) (period : Period) : Int :=
  Index.floorDiv tick period.toInt period.toInt_pos

def boundaries (input : BoundaryInput) : Boundaries :=
  Fin.foldl 6 (fun acc loop =>
    let period := (input.loops loop).periodTicks
    let bit := (1 : BitVec 6) <<< loop.val
    let unmodulated := if input.started || cycle input.unmodulated period != cycle input.previousUnmodulated period
      then acc.unmodulated ||| bit else acc.unmodulated
    let modulated := if input.started || cycle input.modulated period != cycle input.previousModulated period
      then acc.modulated ||| bit else acc.modulated
    { acc with unmodulated, modulated }) ⟨0, 0, input.started || input.modulated != input.previousModulated⟩

def resetCycles (period reset : Period) : Option Period :=
  if divisible : Index.modNat reset.val period.val period.property.1 = 0 then
    have dvd : period.val ∣ reset.val := Nat.dvd_of_mod_eq_zero divisible
    let count := Index.divNat reset.val period.val period.property.1
    some ⟨count, Nat.div_pos (Nat.le_of_dvd reset.property.1 dvd) period.property.1,
      lt_of_le_of_lt (Nat.div_le_self ..) reset.property.2⟩
  else none

def cyclicPosition (tick : Int) (period : Period) (reset : Option Period) : Int :=
  let position := cycle tick period
  match reset.bind (resetCycles period) with
  | some length => Index.floorMod position length.toInt length.toInt_pos
  | none => position

structure RhythmPositionInput where
  tick : Int
  period : Period
  reset : Option Period

def rhythmPosition (input : RhythmPositionInput) : Int :=
  cyclicPosition input.tick input.period input.reset

structure ResetCountInput where
  period : Period
  reset : Option Period

def resetCount (input : ResetCountInput) : Nat :=
  match input.reset.bind (resetCycles input.period) with
  | some count => count.val
  | none => 0

abbrev RhythmSize := { n : Int // 0 < n ∧ n ≤ 16 }

def rhythmSlot (position : Int) (size : RhythmSize) : Fin 16 :=
  let remainder := Index.floorMod position size.val size.property.1
  have lo : 0 ≤ remainder := Int.emod_nonneg _ (by have := size.property.1; omega)
  have hi : remainder < size.val := Int.emod_lt_of_pos _ size.property.1
  ⟨Index.toNat remainder lo, by
    unfold Index.toNat
    have := size.property.2
    omega⟩

structure RhythmSlotInput where
  position : Int
  size : RhythmSize

def rhythmSlotIndex (input : RhythmSlotInput) : Nat :=
  (rhythmSlot input.position input.size).val

structure Rhythm where
  resetLoopIndex : { i : Int // -1 ≤ i ∧ i < 6 }
  size : RhythmSize
  gate : Vector Bool 16

def gateAt (periods : Loop → Period) (rhythm : Rhythm) (tick : Int) (loop : Loop) : Bool :=
  let reset := rhythm.resetLoopIndex
  let resetPeriod := if h : 0 ≤ reset.val then
    let index : Loop := ⟨Index.toNat reset.val h, by
      unfold Index.toNat
      have := reset.property.2
      omega⟩
    some (periods index)
    else none
  let step := cyclicPosition tick (periods loop) resetPeriod
  rhythm.gate.get (rhythmSlot step rhythm.size)

end PhaseTime.TopologyRuntime
