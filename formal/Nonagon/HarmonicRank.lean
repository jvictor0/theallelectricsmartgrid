import Nonagon.Pitch
import DSP.Codegen.Control
import Mathlib.Data.Finset.Card
import Mathlib.Data.Fintype.EquivFin

namespace Nonagon

open DSP.Codegen

namespace HarmonicRank

abbrev Slot := Fin 64

def increment (n : BitVec 7) : BitVec 7 :=
  BitVec.ofNat 7 (Index.addNat n.toNat 1 (by have := n.isLt; omega))

private theorem increment_toNat (n : BitVec 7) (fits : n.toNat + 1 < 128) :
    (increment n).toNat = n.toNat + 1 := by
  simpa [increment, Index.addNat] using Nat.mod_eq_of_lt fits

private def countValue {n : Nat} (predicate : Fin n → Bool) : Nat :=
  (Fin.foldl n (fun count i => if predicate i then increment count else count) (0 : BitVec 7)).toNat

private theorem foldl_count {A : Type} (predicate : A → Bool) (slots : List A) (start : BitVec 7)
    (fits : start.toNat + slots.length < 128) :
    (slots.foldl (fun n i => if predicate i then increment n else n) start).toNat =
      start.toNat + (slots.filter predicate).length := by
  induction slots generalizing start with
  | nil => simp
  | cons i slots ih =>
    simp only [List.length_cons] at fits
    cases answer : predicate i
    · simp only [List.foldl_cons, answer, Bool.false_eq_true, if_false, List.filter_cons]
      exact ih start (by omega)
    · have step := increment_toNat start (by omega)
      simp only [List.foldl_cons, answer, if_true, List.filter_cons, List.length_cons]
      rw [ih (increment start) (by rw [step]; omega), step]
      omega

private theorem countValue_eq_length {n : Nat} (predicate : Fin n → Bool) (fits : n < 128) :
    countValue predicate = ((List.finRange n).filter predicate).length := by
  unfold countValue
  rw [Fin.foldl_eq_finRange_foldl, foldl_count]
  · simp
  · simpa using fits

/-- Count selected members of a fixed table, with enough bits for every prefix. -/
def countFin {n : Nat} (predicate : Fin n → Bool) (fits : n < 128) : Fin (n + 1) :=
  ⟨countValue predicate, by
    rw [countValue_eq_length predicate fits]
    have bounded : ((List.finRange n).filter predicate).length ≤ (List.finRange n).length :=
      List.length_filter_le ..
    exact Nat.lt_succ_of_le (by simpa using bounded)⟩

def count (predicate : Slot → Bool) : Nat := (countFin predicate (by decide)).val

theorem count_eq_length (predicate : Slot → Bool) :
    count predicate = ((List.finRange 64).filter predicate).length :=
  countValue_eq_length predicate (by decide)

def preceding (before : Slot → Slot → Bool) (i : Slot) : Finset Slot :=
  Finset.univ.filter (fun j => before j i = true)

theorem count_eq_card (before : Slot → Slot → Bool) (i : Slot) :
    count (before · i) = (preceding before i).card := by
  rw [count_eq_length]
  have unique := (List.nodup_finRange 64).filter (before · i)
  rw [← List.toFinset_card_of_nodup unique]
  congr 1
  ext j
  simp [preceding]

def rank (before : Slot → Slot → Bool) (irrefl : ∀ i, before i i = false) (i : Slot) : Slot :=
  ⟨count (before · i), by
    rw [count_eq_card]
    have proper : preceding before i ⊂ (Finset.univ : Finset Slot) := by
      apply Finset.ssubset_iff_subset_ne.mpr
      refine ⟨Finset.subset_univ _, ?_⟩
      intro same
      have member : i ∈ preceding before i := by rw [same]; exact Finset.mem_univ _
      simp [preceding, irrefl i] at member
    simpa using Finset.card_lt_card proper⟩

theorem rank_lt (before : Slot → Slot → Bool) (irrefl : ∀ i, before i i = false)
    (trans : ∀ i j k, before i j = true → before j k = true → before i k = true)
    {i j : Slot} (ordered : before i j = true) :
    (rank before irrefl i).val < (rank before irrefl j).val := by
  change count (before · i) < count (before · j)
  rw [count_eq_card, count_eq_card]
  apply Finset.card_lt_card
  apply Finset.ssubset_iff_subset_ne.mpr
  constructor
  · intro k member
    simp only [preceding, Finset.mem_filter, Finset.mem_univ, true_and] at *
    exact trans k i j member ordered
  · intro same
    have member : i ∈ preceding before j := by simp [preceding, ordered]
    rw [← same] at member
    simp [preceding, irrefl i] at member

/-- Scatter each index into its exact rank. The bounded all-pairs count runs
once on a cache rebuild, with a single pass over the result during playback. -/
def order (before : Slot → Slot → Bool) (irrefl : ∀ i, before i i = false) :
    Vector Slot 64 :=
  Fin.foldl 64 (fun result i => result.set (rank before irrefl i).val i) (Vector.ofFn id)

private theorem lookup_fold (key : Slot → Slot) (injective : Function.Injective key)
    (slots : List Slot) (start : Vector Slot 64) (i : Slot) :
    (slots.foldl (fun result j => result.set (key j).val j) start).get (key i) =
      if i ∈ slots then i else start.get (key i) := by
  induction slots generalizing start with
  | nil => simp
  | cons j slots ih =>
    rw [List.foldl_cons, ih]
    by_cases has : i ∈ slots
    · simp [has]
    · by_cases same : i = j
      · subst j
        simp [has, Vector.get]
      · have different : (key j).val ≠ (key i).val :=
          fun equal => same (injective (Fin.ext equal)).symm
        simp [has, same, Vector.get, different]

theorem order_correct (before : Slot → Slot → Bool) (irrefl : ∀ i, before i i = false)
    (trans : ∀ i j k, before i j = true → before j k = true → before i k = true)
    (total : ∀ i j, i ≠ j → before i j = true ∨ before j i = true) :
    Function.Bijective (order before irrefl).get ∧
      (∀ i j : Slot, i.val < j.val →
        before ((order before irrefl).get i) ((order before irrefl).get j) = true) := by
  have injective : Function.Injective (rank before irrefl) := by
    intro i j equal
    by_contra distinct
    rcases total i j distinct with earlier | later
    · exact (Nat.ne_of_lt (rank_lt before irrefl trans earlier)) (congrArg Fin.val equal)
    · exact (Nat.ne_of_lt (rank_lt before irrefl trans later)) (congrArg Fin.val equal.symm)
  have lookup (i : Slot) : (order before irrefl).get (rank before irrefl i) = i := by
    unfold order
    rw [Fin.foldl_eq_finRange_foldl, lookup_fold _ injective]
    simp
  have onto := Finite.surjective_of_injective injective
  refine ⟨⟨?_, fun i => ⟨_, lookup i⟩⟩, ?_⟩
  · intro i j equal
    obtain ⟨a, rfl⟩ := onto i
    obtain ⟨b, rfl⟩ := onto j
    rw [lookup, lookup] at equal
    rw [equal]
  · intro i j increasing
    obtain ⟨a, rfl⟩ := onto i
    obtain ⟨b, rfl⟩ := onto j
    rw [lookup, lookup]
    have distinct : a ≠ b := by
      intro equal
      rw [equal] at increasing
      exact (Nat.lt_irrefl _) increasing
    rcases total a b distinct with ab | ba
    · exact ab
    · exact False.elim (Nat.not_lt_of_ge increasing.le (rank_lt before irrefl trans ba))

end HarmonicRank

end Nonagon
