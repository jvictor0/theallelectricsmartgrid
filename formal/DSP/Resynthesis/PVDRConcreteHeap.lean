import DSP.Resynthesis.Coverage
import DSP.Resynthesis.PVDRRoots
import DSP.Resynthesis.PVDRHeapOrder

namespace DSP.Resynthesis.PVDR

open Batteries (BinaryHeap)

private theorem siftUp_perm {A : Type} {size : Nat} (lt : A → A → Bool)
    (values : Vector A size) (i : Fin size) :
    (BinaryHeap.heapifyUp lt values i).toList.Perm values.toList := by
  fun_induction BinaryHeap.heapifyUp lt values i
  · exact List.Perm.refl _
  · rw [if_pos ‹_ = true›]
    exact (List.Perm.trans ‹_› (Vector.swap_perm _ _).toList)
  · rw [if_neg ‹¬_›]

private theorem siftDown_perm {A : Type} {size : Nat} (lt : A → A → Bool)
    (values : Vector A size) (i : Fin size) :
    (BinaryHeap.heapifyDown lt values i).toList.Perm values.toList := by
  fun_induction BinaryHeap.heapifyDown lt values i
  all_goals first | exact List.Perm.refl _ |
    exact List.Perm.trans ‹_› (Vector.swap_perm _ _).toList

private theorem insert_perm {A : Type} {lt : A → A → Bool}
    (heap : BinaryHeap A lt) (added : A) :
    (heap.insert added).arr.toList.Perm (added :: heap.arr.toList) := by
  have sift := siftUp_perm lt (heap.vector.push added) ⟨heap.size, Nat.lt_succ_self _⟩
  change (heap.insert added).arr.toList.Perm (heap.vector.push added).toList at sift
  rw [Vector.toList_push] at sift
  exact sift.trans (List.perm_append_singleton _ _)

private theorem pop_perm {A : Type} {lt : A → A → Bool}
    (heap : BinaryHeap A lt) {entry : A} (top : heap.max = some entry) :
    heap.arr.toList.Perm (entry :: heap.popMax.arr.toList) := by
  have positive := BinaryHeap.size_pos_of_max top
  have nonzero : heap.size ≠ 0 := Nat.ne_of_gt positive
  have last := Nat.pred_lt nonzero
  let swapped := heap.vector.swap 0 (heap.size - 1) positive last
  have value : heap.vector[0] = entry := by
    have h : 0 < heap.arr.size := positive
    change heap.arr[0] = entry
    simpa only [BinaryHeap.max, getElem?_def, dif_pos h, Option.some.injEq] using top
  have nonempty : swapped.toList ≠ [] := by
    intro empty
    have := congrArg List.length empty
    simp at this
    omega
  have lastValue : swapped.toList.getLast nonempty = entry := by
    rw [List.getLast_eq_getElem]
    simpa [swapped, Vector.getElem_swap_right] using value
  have splitLast : swapped.toList = swapped.pop.toList ++ [entry] := by
    rw [Vector.toList_pop, ← lastValue, List.dropLast_concat_getLast]
  have removed : heap.arr.toList.Perm (entry :: swapped.pop.toList) := by
    have swap : swapped.toList.Perm heap.vector.toList :=
      (Vector.swap_perm positive last).toList
    exact swap.symm.trans (splitLast ▸ List.perm_append_singleton _ _)
  refine removed.trans (List.Perm.cons _ ?_)
  unfold BinaryHeap.popMax
  rw [dif_neg nonzero]
  split
  · rename_i hasRest
    exact (siftDown_perm lt swapped.pop ⟨0, hasRest⟩).symm
  · exact List.Perm.refl _

/-- Insertion adds exactly one entry, and extraction removes exactly the
reported entry, even for arrays whose priorities are out of order. -/
def binaryQueueAccounting {R : Type} {n : Nat} (lt : R → R → Bool) :
    QueueAccounting (binaryQueue (n := n) lt) where
  contents heap := heap.arr.toList
  empty := rfl
  push := insert_perm
  popNone heap rest popped := by
    have top : heap.arr[0]? = none := congrArg Prod.fst popped
    have empty : heap.arr.size = 0 := by simpa [getElem?_def] using top
    exact congrArg Array.toList (Array.eq_empty_of_size_eq_zero empty)
  popSome heap entry rest popped := by
    have top : heap.max = some entry := congrArg Prod.fst popped
    have remaining : heap.popMax = rest := congrArg Prod.snd popped
    exact remaining ▸ pop_perm heap top

/-- Accounting supplies the weaker membership laws used by root soundness. -/
def QueueAccounting.toMembership {R Q : Type} {n : Nat} {queue : Queue R Q n}
    (law : QueueAccounting queue) : QueueMembership queue where
  contains q entry := entry ∈ law.contents q
  empty entry := by simp [law.empty]
  push q added entry mem := List.mem_cons.mp ((law.push q added).mem_iff.mp mem)
  popped q entry rest h := (law.popSome q entry rest h).mem_iff.mpr (by simp)
  rest q entry rest h other mem := (law.popSome q entry rest h).mem_iff.mpr (List.mem_cons_of_mem _ mem)

/-- Maximum priority on valid queues. Starting empty and using only queue
operations keeps the invariant, while accounting also holds on raw states. -/
structure QueueMaximum {Q : Type} {n : Nat} (queue : Queue ℝ Q n)
    extends QueueAccounting queue where
  Valid : Q → Prop
  validEmpty : Valid queue.empty
  validPush : ∀ q entry, Valid q → Valid (queue.push q entry)
  validPop : ∀ q entry rest, Valid q → queue.pop q = (some entry, rest) → Valid rest
  maximum : ∀ q entry rest, Valid q → queue.pop q = (some entry, rest) →
    ∀ other ∈ contents q, other.magnitude ≤ entry.magnitude

/-- The exact heap orders entries by magnitude only. Its valid states include
every heap obtained by inserting and extracting from empty. -/
noncomputable def binaryQueueMaximum {n : Nat} :
    QueueMaximum (binaryQueue (n := n) (fun a b : ℝ => decide (a < b))) where
  toQueueAccounting := binaryQueueAccounting _
  Valid := HeapOrder.OrderedHeap Entry.magnitude
  validEmpty := HeapOrder.ordered_empty _
  validPush heap entry valid := HeapOrder.ordered_insert _ heap valid entry
  validPop heap entry rest valid popped := by
    have remaining : heap.popMax = rest := congrArg Prod.snd popped
    exact remaining ▸ HeapOrder.ordered_popMax _ heap valid
  maximum heap entry rest valid popped other mem :=
    HeapOrder.max_ge_of_ordered _ heap valid (congrArg Prod.fst popped) mem

end DSP.Resynthesis.PVDR
