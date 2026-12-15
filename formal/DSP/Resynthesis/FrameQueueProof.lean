import DSP.PriorityQueueHeapMap
import DSP.Resynthesis.FrameRuntime

namespace DSP.Resynthesis.FrameRuntime

open PriorityQueueStorage (active priorityLT toHeap)
open FrameStorage (GraphHeap graphQueue)

variable {R P W G : Type}

theorem unpackEntry_packEntry (entry : PVDR.Entry R 4096) : unpackEntry (packEntry entry) = entry := by
  rcases entry with ⟨bin, previous, magnitude⟩
  have binBound : bin.val < 2047 := bin.isLt
  cases previous
  · have belowOffset : ¬2047 ≤ bin.val := by omega
    simp [packEntry, unpackEntry, belowOffset]
  · have atOffset : 2047 ≤ bin.val + 2047 := by omega
    simp [packEntry, unpackEntry, Codegen.Index.addFin, atOffset, Codegen.Index.subNat]

theorem packEntry_unpackEntry (item : PriorityQueueStorage.Item R (Fin 4094)) :
    packEntry (unpackEntry item) = item := by
  rcases item with ⟨priority, payload⟩
  by_cases atOffset : 2047 ≤ payload.val
  · simp [unpackEntry, atOffset, packEntry, Codegen.Index.addFin, Codegen.Index.subNat,
      Nat.sub_add_cancel atOffset]
  · simp [unpackEntry, atOffset, packEntry]

/-- The packed queue holds exactly the abstract heap's entries in heap order. -/
def QueueMatches (view : PriorityQueueStorage.View R (Fin 4094) 4096) (heap : GraphHeap R) : Prop :=
  active view = heap.map packEntry

theorem QueueMatches.size {view : PriorityQueueStorage.View R (Fin 4094) 4096}
    {heap : GraphHeap R} (matching : QueueMatches view heap) : view.size.val = heap.size := by
  simpa using congrArg Array.size matching

theorem QueueMatches.empty (view : PriorityQueueStorage.View R (Fin 4094) 4096)
    (empty : view.size.val = 0) : QueueMatches view #[] := by
  simp only [QueueMatches, Array.map_empty]
  exact Array.eq_empty_of_size_eq_zero ((PriorityQueueStorage.active_size view).trans empty)

private def entryLT [LT R] [DecidableLT R] (a b : PVDR.Entry R 4096) : Bool :=
  decide (a.magnitude < b.magnitude)

private theorem packEntry_preservesLT [LT R] [DecidableLT R] (a b : PVDR.Entry R 4096) :
    priorityLT (packEntry a) (packEntry b) = entryLT a b := rfl

theorem push_run [LT R] [DecidableLT R] (state : Frame R P W G) (entry : PVDR.Entry R 4096)
    (room : state.queue.size.val < 4096) :
    (push entry).run state =
      (⟨⟩, { state with queue := (PriorityQueueStorage.push.{0}
        (packEntry entry).priority (packEntry entry).payload state.queue room).2 }) := by
  change (let result := if room : state.queue.size.val < 4096 then
      PriorityQueueStorage.push.{0} (packEntry entry).priority (packEntry entry).payload state.queue room
    else (⟨⟩, state.queue)
    (result.1, { state with queue := result.2 })) = _
  rw [dif_pos room]

theorem pop_run {samples : Nat} {owned : Bool} [LT R] [DecidableLT R] (state : Frame R P W G samples owned) :
    pop.run state =
      let result := PriorityQueueStorage.pop.run state.queue
      (result.1.map unpackEntry, { state with queue := result.2 }) := by
  change ((match (PriorityQueueStorage.pop.run state.queue).1 with
    | none => pure none
    | some item => pure (some (unpackEntry item)) : StateM (Frame R P W G samples owned) _).run
        { state with queue := (PriorityQueueStorage.pop.run state.queue).2 }) = _
  dsimp only
  cases (PriorityQueueStorage.pop.run state.queue).1 <;> rfl

theorem push_matches [LT R] [DecidableLT R] (state : Frame R P W G) (heap : GraphHeap R)
    (entry : PVDR.Entry R 4096) (matching : QueueMatches state.queue heap) (room : heap.size < 4096) :
    QueueMatches ((push entry).run state).2.queue (graphQueue.push heap entry) := by
  have queueRoom : state.queue.size.val < 4096 := by simpa only [matching.size] using room
  let reference : Batteries.BinaryHeap (PVDR.Entry R 4096) entryLT := ⟨heap⟩
  change active ((push entry).run state).2.queue = (reference.insert entry).arr.map packEntry
  rw [push_run state entry queueRoom, PriorityQueueStorage.push_active.{0},
    Batteries.BinaryHeap.map_insert_arr packEntry packEntry_preservesLT reference entry]
  change ((⟨active state.queue⟩ : Batteries.BinaryHeap _ priorityLT).insert (packEntry entry)).arr = _
  exact congrArg (fun entries =>
    ((⟨entries⟩ : Batteries.BinaryHeap _ priorityLT).insert (packEntry entry)).arr) matching

theorem pop_matches [LT R] [DecidableLT R] (state : Frame R P W G) (heap : GraphHeap R)
    (matching : QueueMatches state.queue heap) :
    (pop.run state).1 = (graphQueue.pop heap).1 ∧
      QueueMatches (pop.run state).2.queue (graphQueue.pop heap).2 := by
  let reference : Batteries.BinaryHeap (PVDR.Entry R 4096) entryLT := ⟨heap⟩
  have packedHeap : toHeap state.queue = ⟨reference.arr.map packEntry⟩ := congrArg
    (Batteries.BinaryHeap.mk (lt := priorityLT)) matching
  rw [pop_run]
  constructor
  · change (PriorityQueueStorage.pop.run state.queue).1.map unpackEntry = reference.max
    rw [PriorityQueueStorage.pop_result, packedHeap,
      ← Batteries.BinaryHeap.map_max packEntry reference, Option.map_map]
    have roundTrip : unpackEntry (R := R) ∘ packEntry = id := funext unpackEntry_packEntry
    rw [roundTrip, Option.map_id_apply]
  · change active (PriorityQueueStorage.pop.run state.queue).2 = reference.popMax.arr.map packEntry
    rw [PriorityQueueStorage.pop_active, packedHeap,
      Batteries.BinaryHeap.map_popMax_arr packEntry packEntry_preservesLT reference]

end DSP.Resynthesis.FrameRuntime
