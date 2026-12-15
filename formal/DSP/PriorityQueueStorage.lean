import Batteries.Data.BinaryHeap

namespace DSP.PriorityQueueStorage

structure Item (R A : Type) where
  priority : R
  payload : A

/-- The live heap is the prefix of length `size`. Equal priorities have
unspecified order. Push requires space in the fixed-capacity heap. -/
structure View (R A : Type) (capacity : Nat) where
  entries : Vector (Item R A) capacity
  size : Fin (capacity + 1)

/-- Borrow a fresh empty heap for one action. Its inactive entries are never read. -/
def withEmpty {S R A B : Type} {capacity : Nat}
    (getQueue : S → View R A capacity) (setQueue : S → View R A capacity → S)
    (inactive : Item R A) (action : StateM S B) : StateM S B := fun state =>
  let empty : View R A capacity := ⟨Vector.ofFn (fun _ => inactive), 0⟩
  let (result, next) := action.run (setQueue state empty)
  (result, setQueue next (getQueue state))

private def fromHeap {R A : Type} {capacity : Nat} {lt : Item R A → Item R A → Bool}
    (old : View R A capacity) (heap : Batteries.BinaryHeap (Item R A) lt)
    (fits : heap.arr.size ≤ capacity) : View R A capacity :=
  ⟨Vector.ofFn (fun i => heap.arr[i.val]?.getD (old.entries.get i)),
    ⟨heap.arr.size, by omega⟩⟩

/-- The entries visible to the queue operations. -/
def active {R A : Type} {capacity : Nat} (view : View R A capacity) : Array (Item R A) :=
  view.entries.toArray.extract 0 view.size.val

def priorityLT {R A : Type} [LT R] [DecidableLT R] (a b : Item R A) : Bool :=
  decide (a.priority < b.priority)

def toHeap {R A : Type} {capacity : Nat} [LT R] [DecidableLT R]
    (view : View R A capacity) : Batteries.BinaryHeap (Item R A) priorityLT :=
  ⟨active view⟩

@[simp] theorem active_size {R A : Type} {capacity : Nat} (view : View R A capacity) :
    (active view).size = view.size.val := by
  simp [active, Nat.min_eq_left (Nat.le_of_lt_succ view.size.isLt)]

@[simp] theorem toHeap_size {R A : Type} {capacity : Nat} [LT R] [DecidableLT R]
    (view : View R A capacity) : (toHeap view).size = view.size.val := by
  exact active_size view

private theorem active_fromHeap {R A : Type} {capacity : Nat} {lt : Item R A → Item R A → Bool}
    (old : View R A capacity) (heap : Batteries.BinaryHeap (Item R A) lt)
    (fits : heap.arr.size ≤ capacity) : active (fromHeap old heap fits) = heap.arr := by
  apply Array.ext
  · exact active_size (fromHeap old heap fits)
  · intro i hi hiHeap
    have hiCapacity : i < capacity := Nat.lt_of_lt_of_le hiHeap fits
    unfold active
    rw [Array.getElem_extract]
    simp only [Nat.zero_add]
    change (Vector.ofFn (fun j : Fin capacity =>
      heap.arr[j.val]?.getD (old.entries.get j))).get ⟨i, hiCapacity⟩ = heap.arr[i]
    change (Array.ofFn (fun j : Fin capacity =>
      heap.arr[j.val]?.getD (old.entries.get j)))[i]'(by simpa using hiCapacity) = heap.arr[i]
    rw [Array.getElem_ofFn]
    exact congrArg (fun item => item.getD (old.entries.get ⟨i, hiCapacity⟩))
      (getElem?_pos heap.arr i hiHeap)

def push {R A : Type} {capacity : Nat} [LT R] [DecidableLT R]
    (priority : R) (payload : A) (view : View R A capacity)
    (room : view.size.val < capacity) : PUnit × View R A capacity :=
  (⟨⟩, fromHeap view ((toHeap view).insert ⟨priority, payload⟩) (by
    show ((toHeap view).insert _).size ≤ capacity
    rw [Batteries.BinaryHeap.size_insert, toHeap_size]
    omega))

def pop {R A : Type} {capacity : Nat} [LT R] [DecidableLT R] :
    StateM (View R A capacity) (Option (Item R A)) :=
  modifyGet fun view =>
    let heap := toHeap view
    (heap.max, fromHeap view heap.popMax (by
      change (toHeap view).popMax.size ≤ capacity
      rw [Batteries.BinaryHeap.size_popMax, toHeap_size]
      have := view.size.isLt
      omega))

theorem push_active {R A : Type} {capacity : Nat} [LT R] [DecidableLT R]
    (priority : R) (payload : A) (view : View R A capacity)
    (room : view.size.val < capacity) :
    active (push priority payload view room).2 = ((toHeap view).insert ⟨priority, payload⟩).arr := by
  simp only [push, active_fromHeap]

theorem pop_active {R A : Type} {capacity : Nat} [LT R] [DecidableLT R]
    (view : View R A capacity) :
    active ((pop.run view).2) = (toHeap view).popMax.arr := by
  simp only [pop, StateT.run, modifyGet, MonadStateOf.modifyGet, StateT.modifyGet,
    pure, active_fromHeap]

theorem pop_result {R A : Type} {capacity : Nat} [LT R] [DecidableLT R]
    (view : View R A capacity) : (pop.run view).1 = (toHeap view).max := rfl

theorem pop_none_iff {R A : Type} {capacity : Nat} [LT R] [DecidableLT R]
    (view : View R A capacity) : (pop.run view).1 = none ↔ view.size.val = 0 := by
  rw [pop_result, Batteries.BinaryHeap.max, Array.getElem?_eq_none_iff]
  change (toHeap view).size ≤ 0 ↔ _
  rw [toHeap_size]
  exact Nat.le_zero

theorem push_size {R A : Type} {capacity : Nat} [LT R] [DecidableLT R]
    (priority : R) (payload : A) (view : View R A capacity)
    (room : view.size.val < capacity) :
    (push priority payload view room).2.size.val = view.size.val + 1 := by
  rw [← active_size (push priority payload view room).2, push_active]
  change ((toHeap view).insert _).size = _
  rw [Batteries.BinaryHeap.size_insert, toHeap_size]

theorem pop_size {R A : Type} {capacity : Nat} [LT R] [DecidableLT R]
    (view : View R A capacity) :
    (pop.run view).2.size.val = view.size.val - 1 := by
  rw [← active_size (pop.run view).2, pop_active]
  change (toHeap view).popMax.size = _
  rw [Batteries.BinaryHeap.size_popMax, toHeap_size]

end DSP.PriorityQueueStorage
