module
public import Batteries.Data.BinaryHeap
import all Batteries.Data.BinaryHeap.Basic

namespace Batteries.BinaryHeap

variable {n i j : Nat} {α β : Type} (f : α → β) {lt : α → α → Bool} {lt' : β → β → Bool}

private theorem map_swap (a : Vector α n) (hi : i < n) (hj : j < n) :
    (a.swap i j hi hj).map f = (a.map f).swap i j hi hj := by
  apply Vector.ext
  intro k hk
  simp only [Vector.getElem_map, Vector.getElem_swap]
  split <;> (try split) <;> rfl

variable (preserves : ∀ a b, lt' (f a) (f b) = lt a b)
include preserves

private theorem map_heapifyUp (a : Vector α n) (i : Fin n) :
    (heapifyUp lt a i).map f = heapifyUp lt' (a.map f) i := by
  induction a, i using heapifyUp.induct lt with
  | case1 => simp only [heapifyUp.eq_1]
  | case2 a i hi j h ih =>
    dsimp [j] at h
    simp only [heapifyUp.eq_2, Fin.getElem_fin, Vector.getElem_map, preserves, if_pos h, ← map_swap]
    exact ih
  | case3 a i hi j h =>
    dsimp [j] at h
    simp only [heapifyUp.eq_2, Fin.getElem_fin, Vector.getElem_map, preserves, if_neg h]

private theorem maxChild_map (a : Vector α n) (i : Fin n) :
    maxChild lt' (a.map f) i =
    maxChild lt a i := by
  unfold maxChild
  simp only [Vector.getElem_map, preserves]

omit preserves in
private theorem heapifyDown_none (a : Vector α n) (i : Fin n)
    (h : maxChild lt a i = none) : heapifyDown lt a i = a := by
  rw [heapifyDown.eq_1]
  split
  · rfl
  · rename_i k hk
    rw [h] at hk
    contradiction

omit preserves in
private theorem heapifyDown_some (a : Vector α n) (i j : Fin n)
    (h : maxChild lt a i = some j) :
    heapifyDown lt a i = if lt a[i] a[j] then heapifyDown lt (a.swap i j) j else a := by
  rw [heapifyDown.eq_1]
  split
  · rename_i hn
    rw [h] at hn
    contradiction
  · rename_i k hk
    have hkj : k = j := Option.some.inj (hk.symm.trans h)
    subst k
    rfl

private theorem map_heapifyDown (a : Vector α n) (i : Fin n) :
    (heapifyDown lt a i).map f = heapifyDown lt' (a.map f) i := by
  induction a, i using heapifyDown.induct lt with
  | case1 a i h =>
    rw [heapifyDown_none a i h, heapifyDown_none (a.map f) i ((maxChild_map f preserves a i).trans h)]
  | case2 a i j h _ hlt ih =>
    rw [heapifyDown_some a i j h, heapifyDown_some (a.map f) i j ((maxChild_map f preserves a i).trans h)]
    simp only [Fin.getElem_fin] at hlt
    simp only [Fin.getElem_fin, Vector.getElem_map, preserves, if_pos hlt, ← map_swap]
    exact ih
  | case3 a i j h _ hlt =>
    rw [heapifyDown_some a i j h, heapifyDown_some (a.map f) i j ((maxChild_map f preserves a i).trans h)]
    simp only [Fin.getElem_fin] at hlt
    simp only [Fin.getElem_fin, Vector.getElem_map, preserves, if_neg hlt]

omit preserves in
private theorem insert_vector (a : Vector α n) (x : α) :
    ((⟨a.toArray⟩ : BinaryHeap α lt).insert x).arr =
      (heapifyUp lt (a.push x) ⟨n, Nat.lt_succ_self _⟩).toArray := by
  rcases a with ⟨xs, rfl⟩
  rfl

omit preserves in
private theorem popMax_vector (a : Vector α n) :
    ((⟨a.toArray⟩ : BinaryHeap α lt).popMax).arr =
      if h0 : n = 0 then a.toArray
      else
        let v := (a.swap 0 (n - 1) (Nat.zero_lt_of_ne_zero h0) (Nat.pred_lt h0)).pop
        if h : 0 < n - 1 then (heapifyDown lt v ⟨0, h⟩).toArray else v.toArray := by
  rcases a with ⟨xs, rfl⟩
  simp only [popMax, size]
  split <;> try rfl
  split <;> rfl

public theorem map_insert_arr (heap : BinaryHeap α lt) (x : α) :
    (heap.insert x).arr.map f = ((⟨heap.arr.map f⟩ : BinaryHeap β lt').insert (f x)).arr := by
  change ((⟨heap.vector.toArray⟩ : BinaryHeap α lt).insert x).arr.map f =
    ((⟨heap.vector.toArray.map f⟩ : BinaryHeap β lt').insert (f x)).arr
  rw [← Vector.toArray_map, insert_vector, insert_vector, ← Vector.toArray_map, map_heapifyUp f preserves,
    Vector.map_push]

public theorem map_popMax_arr (heap : BinaryHeap α lt) :
    heap.popMax.arr.map f = ((⟨heap.arr.map f⟩ : BinaryHeap β lt').popMax).arr := by
  change ((⟨heap.vector.toArray⟩ : BinaryHeap α lt).popMax).arr.map f =
    ((⟨heap.vector.toArray.map f⟩ : BinaryHeap β lt').popMax).arr
  rw [← Vector.toArray_map, popMax_vector, popMax_vector]
  split
  · rw [Vector.toArray_map]
  · dsimp only
    split
    · rw [← Vector.toArray_map, map_heapifyDown f preserves, Vector.map_pop, map_swap]
    · rw [← Vector.toArray_map, Vector.map_pop, map_swap]

omit preserves in
public theorem map_max (heap : BinaryHeap α lt) :
    heap.max.map f = (⟨heap.arr.map f⟩ : BinaryHeap β lt').max :=
  Array.getElem?_map.symm

end Batteries.BinaryHeap
