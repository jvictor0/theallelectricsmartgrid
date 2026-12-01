module
import all Batteries.Data.BinaryHeap.Basic
public import Batteries.Data.BinaryHeap.Basic
public import Mathlib.Data.Real.Basic

public section
open Batteries (BinaryHeap)

namespace DSP.Resynthesis.HeapOrder

variable {A : Type} {size : Nat} (weight : A → ℝ)

private def parent (i : Nat) : Nat := (i - 1) / 2

private theorem parent_lt {i : Nat} (positive : 0 < i) : parent i < i := by
  unfold parent
  omega

private def Ordered (values : Vector A size) : Prop :=
  ∀ (k : Nat) (hk : k < size) (positive : 0 < k),
    weight values[k] ≤ weight (values[parent k]'(Nat.lt_trans (parent_lt positive) hk))

/-- While moving an entry, the parent still bounds the hole's children. -/
private def Bridge (values : Vector A size) (hole : Fin size) : Prop :=
  ∀ (k : Nat) (hk : k < size) (positive : 0 < hole.val), parent k = hole.val →
    weight values[k] ≤ weight (values[parent hole.val]'(Nat.lt_trans (parent_lt positive) hole.isLt))

/-- Sift-up can violate the incoming edge at the moving entry. -/
private def Up (values : Vector A size) (hole : Fin size) : Prop :=
  (∀ (k : Nat) (hk : k < size) (positive : 0 < k), k ≠ hole.val →
    weight values[k] ≤ weight (values[parent k]'(Nat.lt_trans (parent_lt positive) hk))) ∧
  Bridge weight values hole

/-- Sift-down can violate the outgoing edges at the moving entry. -/
private def Down (values : Vector A size) (hole : Fin size) : Prop :=
  (∀ (k : Nat) (hk : k < size) (positive : 0 < k), parent k ≠ hole.val →
    weight values[k] ≤ weight (values[parent k]'(Nat.lt_trans (parent_lt positive) hk))) ∧
  Bridge weight values hole

private theorem up_swap (values : Vector A size) (i : Fin size) (hi : 0 < i.val)
    (ready : Up weight values i)
    (lt : weight (values[parent i.val]'(Nat.lt_trans (parent_lt hi) i.isLt)) < weight values[i.val]) :
    Up weight (values.swap i.val (parent i.val) i.isLt (Nat.lt_trans (parent_lt hi) i.isLt))
      ⟨parent i.val, Nat.lt_trans (parent_lt hi) i.isLt⟩ := by
  let p := parent i.val
  have hp : p < i.val := parent_lt hi
  change Up weight (values.swap i.val p i.isLt (Nat.lt_trans hp i.isLt))
    ⟨p, Nat.lt_trans hp i.isLt⟩
  constructor
  · intro k hk positive kp
    change k ≠ p at kp
    have hpk := parent_lt positive
    by_cases ki : k = i.val
    · subst k
      change weight (values.swap i.val p)[i.val] ≤ weight (values.swap i.val p)[p]
      simpa using le_of_lt lt
    · by_cases pi : parent k = i.val
      · have ip : parent k ≠ p := by omega
        simpa [Vector.getElem_swap, ki, kp, pi, Ne.symm (Nat.ne_of_lt hp)] using ready.2 k hk hi pi
      · by_cases pp : parent k = p
        · have old := ready.1 k hk positive ki
          simp only [pp] at old
          simpa [Vector.getElem_swap, ki, kp, pp, Nat.ne_of_lt hp] using le_trans old (le_of_lt lt)
        · simpa [Vector.getElem_swap, ki, kp, pi, pp] using ready.1 k hk positive ki
  · intro k hk positive child
    change 0 < p at positive
    change parent k = p at child
    have gp := parent_lt positive
    have old := ready.1 p (Nat.lt_trans hp i.isLt) positive (Nat.ne_of_lt hp)
    have gpi : parent p ≠ i.val := by omega
    have gpp : parent p ≠ p := by omega
    have kpos : 0 < k := by
      cases k with
      | zero => simp [parent] at child; omega
      | succ k => omega
    have kp : k ≠ p := by have := parent_lt kpos; omega
    by_cases ki : k = i.val
    · subst k
      simpa [Vector.getElem_swap, gpi, gpp] using old
    · have edge := ready.1 k hk kpos ki
      simp only [child] at edge
      simpa [Vector.getElem_swap, ki, kp, gpi, gpp] using le_trans edge old

private theorem up_ordered (values : Vector A size) (i : Fin size)
    (ready : Up weight values i) :
    Ordered weight (BinaryHeap.heapifyUp (fun a b => decide (weight a < weight b)) values i) := by
  fun_induction BinaryHeap.heapifyUp (fun a b => decide (weight a < weight b)) values i
  case case1 =>
    intro k hk positive
    exact ready.1 k hk positive (by simpa using Nat.ne_of_gt positive)
  case case2 a k hk p test ih =>
    rw [if_pos test]
    exact ih (up_swap weight a ⟨k + 1, hk⟩ (Nat.zero_lt_succ _) ready (of_decide_eq_true test))
  case case3 a k hk p test =>
    rw [if_neg test]
    intro j hj positive
    by_cases eq : j = k + 1
    · subst j
      have notLt : ¬weight a[p] < weight a[k + 1] := fun h => test (decide_eq_true h)
      exact le_of_not_gt notLt
    · exact ready.1 j hj positive eq

private theorem parent_children {i k : Nat} (positive : 0 < k) :
    parent k = i ↔ k = 2 * i + 1 ∨ k = 2 * i + 2 := by
  unfold parent
  omega

private theorem maxChild_none (values : Vector A size) (i : Fin size)
    (none : Batteries.BinaryHeap.maxChild (fun a b => decide (weight a < weight b)) values i = none)
    {k : Nat} (hk : k < size) (pos : 0 < k) : parent k ≠ i.val := by
  intro child
  unfold Batteries.BinaryHeap.maxChild at none
  dsimp only at none
  split at none
  · split at none
    · split at none <;> contradiction
    · contradiction
  · rcases (parent_children pos).mp child with h | h <;> omega

private theorem maxChild_some (values : Vector A size) (i j : Fin size)
    (some : Batteries.BinaryHeap.maxChild (fun a b => decide (weight a < weight b)) values i = .some j) :
    parent j.val = i.val ∧
      ∀ (k : Nat) (hk : k < size) (_ : 0 < k), parent k = i.val → weight values[k] ≤ weight values[j.val] := by
  unfold Batteries.BinaryHeap.maxChild at some
  dsimp only at some
  split at some
  · rename_i left
    split at some
    · rename_i right
      split at some
      · rename_i lt
        cases some
        refine ⟨(parent_children (by simp)).mpr (Or.inr rfl), ?_⟩
        intro k hk pos child
        rcases (parent_children pos).mp child with h | h
        · subst k
          exact le_of_lt (of_decide_eq_true lt)
        · subst k
          exact le_refl _
      · rename_i notLt
        cases some
        refine ⟨(parent_children (by simp)).mpr (Or.inl rfl), ?_⟩
        intro k hk pos child
        rcases (parent_children pos).mp child with h | h
        · subst k
          exact le_refl _
        · subst k
          exact le_of_not_gt (fun h => notLt (decide_eq_true h))
    · rename_i noRight
      cases some
      refine ⟨(parent_children (by simp)).mpr (Or.inl rfl), ?_⟩
      intro k hk pos child
      rcases (parent_children pos).mp child with h | h
      · subst k
        exact le_refl _
      · omega
  · contradiction

private theorem down_swap (values : Vector A size) (i j : Fin size)
    (ready : Down weight values i) (ij : i.val < j.val) (child : parent j.val = i.val)
    (largest : ∀ (k : Nat) (hk : k < size) (_ : 0 < k), parent k = i.val →
      weight values[k] ≤ weight values[j.val])
    (lt : weight values[i.val] < weight values[j.val]) :
    Down weight (values.swap i.val j.val i.isLt j.isLt) j := by
  constructor
  · intro k hk pos ppj
    have pk := parent_lt pos
    have ni : i.val ≠ j.val := Nat.ne_of_lt ij
    by_cases ki : k = i.val
    · subst k
      have pi : parent i.val ≠ i.val := Nat.ne_of_lt pk
      simpa [Vector.getElem_swap, pi, ppj] using ready.2 j.val j.isLt pos child
    · by_cases kj : k = j.val
      · subst k
        simpa [Vector.getElem_swap, child, ni, Ne.symm ni] using le_of_lt lt
      · by_cases pki : parent k = i.val
        · simpa [Vector.getElem_swap, ki, kj, pki] using largest k hk pos pki
        · simpa [Vector.getElem_swap, ki, kj, pki, ppj] using ready.1 k hk pos pki
  · intro k hk positive pkj
    have pos : 0 < k := by
      cases k with
      | zero => simp [parent] at pkj; omega
      | succ k => omega
    have pk := parent_lt pos
    have ki : k ≠ i.val := by
      change parent k = j.val at pkj
      omega
    have kj : k ≠ j.val := by
      change parent k = j.val at pkj
      omega
    have pki : parent k ≠ i.val := by
      change parent k = j.val at pkj
      omega
    have edge := ready.1 k hk pos pki
    simp only [pkj] at edge
    simpa [Vector.getElem_swap, ki, kj, child] using edge

private theorem down_ordered (values : Vector A size) (i : Fin size)
    (ready : Down weight values i) :
    Ordered weight (BinaryHeap.heapifyDown (fun a b => decide (weight a < weight b)) values i) := by
  fun_induction BinaryHeap.heapifyDown (fun a b => decide (weight a < weight b)) values i
  case case1 a i noChild =>
    exact fun k hk pos => ready.1 k hk pos (maxChild_none weight a i noChild hk pos)
  case case2 a i j someChild ij test ih =>
    obtain ⟨child, largest⟩ := maxChild_some weight a i j someChild
    exact ih (down_swap weight a i j ready ij child largest (of_decide_eq_true test))
  case case3 a i j someChild ij test =>
    obtain ⟨_, largest⟩ := maxChild_some weight a i j someChild
    intro k hk pos
    by_cases child : parent k = i.val
    · have edge : weight a[k] ≤ weight a[i.val] := le_trans (largest k hk pos child)
        (le_of_not_gt (fun h => test (decide_eq_true h)))
      simpa only [child] using edge
    · exact ready.1 k hk pos child

/-- Every non-root entry is bounded by its parent. -/
def OrderedHeap (heap : BinaryHeap A (fun a b => decide (weight a < weight b))) : Prop :=
  Ordered weight heap.vector

private theorem ordered_vector (values : Vector A size) :
    OrderedHeap weight ⟨values.toArray⟩ ↔ Ordered weight values := by
  rcases values with ⟨array, rfl⟩
  rfl

theorem ordered_empty : OrderedHeap weight (BinaryHeap.empty _) :=
  fun _ h _ => by cases h

theorem ordered_insert (heap : BinaryHeap A (fun a b => decide (weight a < weight b)))
    (valid : OrderedHeap weight heap) (entry : A) :
    OrderedHeap weight (heap.insert entry) := by
  rw [BinaryHeap.insert, ordered_vector]
  apply up_ordered
  constructor
  · intro k hk pos ne
    change k ≠ heap.size at ne
    have h : k < heap.size := by omega
    simpa only [Vector.getElem_push_lt h, Vector.getElem_push_lt (Nat.lt_trans (parent_lt pos) h)]
      using valid k h pos
  · intro k hk pos child
    change 0 < heap.size at pos
    change parent k = heap.size at child
    have kp : 0 < k := by
      cases k with
      | zero => simp [parent] at child; omega
      | succ k => omega
    have := parent_lt kp
    omega

theorem ordered_popMax (heap : BinaryHeap A (fun a b => decide (weight a < weight b)))
    (valid : OrderedHeap weight heap) : OrderedHeap weight heap.popMax := by
  unfold BinaryHeap.popMax
  split
  · exact valid
  · rename_i nonzero
    have pos := Nat.zero_lt_of_ne_zero nonzero
    have last := Nat.pred_lt nonzero
    let trimmed := (heap.vector.swap 0 (heap.size - 1) pos last).pop
    split
    · rename_i remaining
      change OrderedHeap weight ⟨(BinaryHeap.heapifyDown _ trimmed ⟨0, remaining⟩).toArray⟩
      rw [ordered_vector]
      apply down_ordered
      constructor
      · intro k hk kp p0
        change parent k ≠ 0 at p0
        have pk := parent_lt kp
        have kl : k ≠ heap.size - 1 := by omega
        have pl : parent k ≠ heap.size - 1 := by omega
        simpa only [trimmed, Vector.getElem_pop, Vector.getElem_swap_of_ne (Nat.ne_of_gt kp) kl,
          Vector.getElem_swap_of_ne p0 pl] using valid k (Nat.lt_trans hk last) kp
      · intro _ _ positive _
        exact (Nat.lt_irrefl 0 positive).elim
    · rename_i noneLeft
      change OrderedHeap weight ⟨trimmed.toArray⟩
      rw [ordered_vector]
      intro k hk _
      change k < heap.size - 1 at hk
      omega

private theorem root_upper_bound (values : Vector A size) (valid : Ordered weight values)
    (positive : 0 < size) (k : Nat) (hk : k < size) : weight values[k] ≤ weight values[0] := by
  by_cases zero : k = 0
  · subst k
    exact le_refl _
  · have kp := Nat.zero_lt_of_ne_zero zero
    have hp := Nat.lt_trans (parent_lt kp) hk
    exact le_trans (valid k hk kp) (root_upper_bound values valid positive (parent k) hp)
termination_by k
decreasing_by exact parent_lt (Nat.zero_lt_of_ne_zero zero)

theorem max_ge_of_ordered (heap : BinaryHeap A (fun a b => decide (weight a < weight b)))
    (valid : OrderedHeap weight heap) {entry other : A} (top : heap.max = some entry)
    (inHeap : other ∈ heap.arr.toList) : weight other ≤ weight entry := by
  have positive := BinaryHeap.size_pos_of_max top
  have value : heap.vector[0] = entry := by
    have h : 0 < heap.arr.size := positive
    change heap.arr[0] = entry
    simpa only [BinaryHeap.max, getElem?_def, dif_pos h, Option.some.injEq] using top
  obtain ⟨k, hk, eq⟩ := List.mem_iff_getElem.mp inHeap
  have h : k < heap.size := by simpa [BinaryHeap.size] using hk
  have member : heap.vector[k] = other := by
    change heap.arr[k] = other
    exact (Array.getElem_toList hk).symm.trans eq
  exact member ▸ value ▸ root_upper_bound weight heap.vector valid positive k h

end DSP.Resynthesis.HeapOrder
