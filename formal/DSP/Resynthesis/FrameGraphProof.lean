import DSP.Resynthesis.FrameStorage
import DSP.Resynthesis.PVDRHeapProof
import DSP.Resynthesis.PVDRConcreteHeap
import DSP.Resynthesis.Real
import Mathlib.Tactic.NormNum

namespace DSP.Resynthesis.FrameStorage

open SpectrumStorage (Lane forLanes)

def installGraphResult {R P : Type} (state : Scene R P) (lane : Lane)
    (result : (BinTable GateState 4096 × PVDRGraph P 4096) × Nat) : Scene R P :=
  { state with
    spectrum.gates := Function.update state.spectrum.gates lane result.1.1
    spectrum.graph := Function.update state.spectrum.graph lane result.1.2
    rng := state.rng.set lane result.2 }

/-- Pure graph analysis and resulting random state in the exact interpretation. -/
noncomputable def exactGraphResult {S Q : Type}
    (queue : PVDR.Queue ℝ Q 4096) (draw : StateM S ℝ) (gates : BinTable GateState 4096)
    (input : PVDRInput ℝ ℝ 4096) (rng : S) : (BinTable GateState 4096 × PVDRGraph ℝ 4096) × S :=
  (PVDR.analyze id (exactMath.natPhase 1024) exactMath.thresholds queue draw gates input).run rng

private theorem trackLane_storage {R P : Type}
    [OfNat R 0] [Max R] [Sub R] [LT R] [LE R] [DecidableLT R] [DecidableLE R]
    [OfNat P 0] [Add P] [Mul P] [OfScientific P]
    (state : Scene R P) (lane : Lane) (widen : R → P) (narrow : P → R) (hop : P)
    (schmitt : Bool) (fixedFloor : P) :
    let next := ((PVDR.Storage.analyzeWith (PVDR.Storage.classify schmitt) 0 widen hop
      (graphThresholds widen narrow schmitt fixedFloor)).run (startTraversal state lane)).2
    ((trackLane widen narrow hop schmitt fixedFloor lane).run state).2 =
      installTraversal state state.spectrum lane next := by
  let embed := installTraversal state state.spectrum lane
  have simulation := PVDR.Storage.analyzeWith_storageRun
    (embed := embed) (lane := lane) (fun _ => rfl) (fun prior updated => by
      change installTraversal (embed prior) state.spectrum lane updated = embed updated
      simp only [embed, installTraversal, Vector.set_set])
    (PVDR.Storage.classify schmitt) widen hop (graphThresholds widen narrow schmitt fixedFloor)
    (startTraversal state lane)
  exact congrArg Prod.snd simulation

def graphQueueSize (R : Type) [LT R] [DecidableLT R] :
    PVDR.QueueSize (graphQueue (R := R)) where
  size := Array.size
  empty := rfl
  push heap entry := by
    let q : Batteries.BinaryHeap (PVDR.Entry R 4096) (fun a b => decide (a.magnitude < b.magnitude)) :=
      ⟨heap⟩
    simpa only [q, Batteries.BinaryHeap.size, graphQueue, PVDR.binaryQueue] using
      Batteries.BinaryHeap.size_insert q entry
  popSome heap entry rest popped := by
    let q : Batteries.BinaryHeap (PVDR.Entry R 4096) (fun a b => decide (a.magnitude < b.magnitude)) :=
      ⟨heap⟩
    have top : q.max = some entry := congrArg Prod.fst popped
    have size : q.popMax.size = rest.size := congrArg (fun value => value.2.size) popped
    rw [Batteries.BinaryHeap.size_popMax] at size
    have positive := Batteries.BinaryHeap.size_pos_of_max top
    change heap.size = rest.size + 1
    change 0 < heap.size at positive
    change heap.size - 1 = rest.size at size
    omega
  popNone heap rest popped := by
    have top : heap[0]? = none := congrArg Prod.fst popped
    simpa [getElem?_def] using top

private theorem graphQueue_pop {R : Type} [LT R] [DecidableLT R]
    {heap rest : GraphHeap R} {entry : Option (PVDR.Entry R 4096)}
    (popped : graphQueue.pop heap = (entry, rest)) :
    (PVDR.binaryQueue (fun (a b : R) => decide (a < b))).pop ⟨heap⟩ = (entry, ⟨rest⟩) :=
  congrArg (fun (result : Option (PVDR.Entry R 4096) × GraphHeap R) =>
    (result.1, Batteries.BinaryHeap.mk result.2)) popped

/-- The frame's raw array represents the active prefix of the same Batteries heap. -/
def graphQueueAccounting (R : Type) [LT R] [DecidableLT R] :
    PVDR.QueueAccounting (graphQueue (R := R)) where
  contents := Array.toList
  empty := rfl
  push heap entry :=
    (PVDR.binaryQueueAccounting (fun (a b : R) => decide (a < b))).push ⟨heap⟩ entry
  popNone heap rest popped :=
    (PVDR.binaryQueueAccounting (fun (a b : R) => decide (a < b))).popNone ⟨heap⟩ ⟨rest⟩
      (graphQueue_pop popped)
  popSome heap entry rest popped :=
    (PVDR.binaryQueueAccounting (fun (a b : R) => decide (a < b))).popSome ⟨heap⟩ entry ⟨rest⟩
      (graphQueue_pop popped)

noncomputable def graphQueueMembership : PVDR.QueueMembership (graphQueue (R := ℝ)) :=
  (graphQueueAccounting ℝ).toMembership

/-- The frame array is ordered on every heap reached from the empty array by
the frame's actual push and pop operations. -/
noncomputable def graphQueueMaximum : PVDR.QueueMaximum (graphQueue (R := ℝ)) where
  toQueueAccounting := graphQueueAccounting ℝ
  Valid heap := (PVDR.binaryQueueMaximum (n := 4096)).Valid ⟨heap⟩
  validEmpty := PVDR.binaryQueueMaximum.validEmpty
  validPush heap entry valid := PVDR.binaryQueueMaximum.validPush ⟨heap⟩ entry valid
  validPop heap entry rest valid popped :=
    PVDR.binaryQueueMaximum.validPop ⟨heap⟩ entry ⟨rest⟩ valid (graphQueue_pop popped)
  maximum heap entry rest valid popped other mem :=
    PVDR.binaryQueueMaximum.maximum ⟨heap⟩ entry ⟨rest⟩ valid
      (graphQueue_pop popped) other mem

/-- Seed, record, link read, push, and pop preconditions in each lane of the
generated frame traversal. For native precision, use `Float32.isFinite` or
`Float.isFinite` as the priority predicate. -/
theorem trackLane_storage_safe {R P : Type}
    [OfNat R 0] [Max R] [Sub R] [LT R] [LE R] [DecidableLT R] [DecidableLE R]
    [OfNat P 0] [Add P] [Mul P] [OfScientific P]
    (state : Scene R P) (lane : Lane) (widen : R → P) (narrow : P → R) (hop : P)
    (schmitt : Bool) (fixedFloor : P) (good : R → Prop)
    (current : ∀ bin, good ((state.spectrum.input lane).magnitude.get bin))
    (previous : ∀ bin, good ((state.spectrum.input lane).prevMagnitude.get bin))
    (empty : traversalHeap state = #[]) :
    (startTraversal state lane).OperationsSafe (graphQueueSize R) good
      (PVDR.Storage.classify schmitt) widen hop (graphThresholds widen narrow schmitt fixedFloor) :=
  PVDR.analyzeWith_storage_safe (PVDR.Storage.classify schmitt) widen hop
    (graphThresholds widen narrow schmitt fixedFloor) (startTraversal state lane) (graphQueueSize R)
    (graphQueueAccounting R).toMembership good current previous empty rfl
    (by intro bin; simp [startTraversal, BinTable.get, BinTable.ofFn])

/-- The next lane can reuse the heap after every traversal, including the
fixed-floor analysis mode. -/
theorem trackLane_heap_empty {R P : Type}
    [OfNat R 0] [Max R] [Sub R] [LT R] [LE R] [DecidableLT R] [DecidableLE R]
    [OfNat P 0] [Add P] [Mul P] [OfScientific P]
    (state : Scene R P) (lane : Lane) (widen : R → P) (narrow : P → R) (hop : P)
    (schmitt : Bool) (fixedFloor : P) (empty : traversalHeap state = #[]) :
    traversalHeap ((trackLane widen narrow hop schmitt fixedFloor lane).run state).2 = #[] := by
  rw [trackLane_storage]
  apply Array.eq_empty_of_size_eq_zero
  exact PVDR.analyzeWith_empty (PVDR.Storage.classify schmitt) widen hop
    (graphThresholds widen narrow schmitt fixedFloor) (startTraversal state lane) (graphQueueSize R)
    (by change (traversalHeap state).size = 0; rw [empty]; rfl) rfl
    (by intro bin; simp [startTraversal, BinTable.get, BinTable.ofFn])

theorem trackLanes_heap_empty {R P : Type}
    [OfNat R 0] [Max R] [Sub R] [LT R] [LE R] [DecidableLT R] [DecidableLE R]
    [OfNat P 0] [Add P] [Mul P] [OfScientific P]
    (state : Scene R P) (count : Fin 5) (widen : R → P) (narrow : P → R) (hop : P)
    (schmitt : Bool) (fixedFloor : P) (empty : traversalHeap state = #[]) :
    traversalHeap ((forLanes count (trackLane widen narrow hop schmitt fixedFloor)).run state).2 =
      #[] := by
  unfold forLanes
  rw [Fin.foldlM_eq_foldlM_finRange]
  generalize List.finRange count.val = lanes
  induction lanes generalizing state with
  | nil => simpa only [List.foldlM_nil, StorageRun.runPure] using empty
  | cons lane lanes ih =>
    rw [List.foldlM_cons, StorageRun.runBind]
    exact ih _ (trackLane_heap_empty state _ widen narrow hop schmitt fixedFloor empty)

/-- The production traversal on the frame storage agrees with the pure
Schmitt-trigger graph, with the unused traversal scratch retained separately. -/
theorem trackLane_run_exact (state : Scene ℝ ℝ) (lane : Lane)
    (empty : traversalHeap state = #[]) :
    let final := ((trackLane id id 1024 true 0 lane).run state).2
    let result := exactGraphResult graphQueue state.draw (state.spectrum.gates lane)
      (state.spectrum.input lane) (state.rng.get lane)
    final = {installGraphResult state lane result with traversal := final.traversal} := by
  let embed := installTraversal state state.spectrum lane
  let next := ((PVDR.Storage.analyze 0 id (1024 : ℝ) exactMath.thresholds).run
    (startTraversal state lane)).2
  have step : ((trackLane id id 1024 true 0 lane).run state).2 = embed next :=
    trackLane_storage state lane id id 1024 true 0
  have comparison := PVDR.Storage.analyze_run id (1024 : ℝ) exactMath.thresholds
    graphQueue state.draw (state.rng.get lane) (state.spectrum.input lane) (state.spectrum.gates lane)
  have result : exactGraphResult graphQueue state.draw (state.spectrum.gates lane)
      (state.spectrum.input lane) (state.rng.get lane) =
      ((next.work.gates, ⟨next.work.reverseOrder.reverse, next.work.links⟩), next.rng) := by
    have hop : exactMath.natPhase 1024 = (1024 : ℝ) := by norm_num [exactMath]
    have fresh : startTraversal state lane =
        ⟨state.spectrum.input lane, graphQueue, state.draw, state.rng.get lane,
          ⟨state.spectrum.gates lane, BinTable.ofFn fun _ => false,
            BinTable.ofFn fun bin => ⟨bin, 0, true⟩, [], graphQueue.empty⟩⟩ := by
      simp only [startTraversal, empty]
      rfl
    dsimp only [next, exactGraphResult]
    rw [fresh, hop]
    exact comparison
  simp only [step, result]
  rfl

def graphBoundsAndRoots (graph : PVDRGraph ℝ 4096) : Prop :=
  graph.order.length ≤ 2047 ∧
    ∀ bin ∈ graph.order,
      let root := (graph.link.get bin).root
      root ∈ graph.order ∧ (graph.link.get root).root = root

/-- The pure graph has at most one entry per active bin and each visited bin points
to a self root. Queue membership is the only queue law needed for the root claim. -/
theorem exactGraph_bounds_and_roots {S Q : Type}
    (queue : PVDR.Queue ℝ Q 4096) (law : PVDR.QueueMembership queue)
    (draw : StateM S ℝ) (gates : BinTable GateState 4096) (input : PVDRInput ℝ ℝ 4096)
    (rng : S) :
    graphBoundsAndRoots (exactGraphResult queue draw gates input rng).1.2 := by
  unfold graphBoundsAndRoots exactGraphResult
  let graph := ((PVDR.analyze id (exactMath.natPhase 1024) exactMath.thresholds queue
    draw gates input).run rng).1.2
  change graph.order.length ≤ 2047 ∧ _
  have nodup : graph.order.Nodup :=
    PVDR.analyze_order_nodup id (exactMath.natPhase 1024) exactMath.thresholds queue draw gates input rng
  have roots := PVDR.analyze_roots (exactMath.natPhase 1024) exactMath.thresholds queue law draw gates input rng
  refine ⟨?_, ?_⟩
  · simpa using nodup.length_le_card
  · intro bin mem
    exact ⟨(roots bin mem).1, (roots bin mem).2.1⟩

end DSP.Resynthesis.FrameStorage
