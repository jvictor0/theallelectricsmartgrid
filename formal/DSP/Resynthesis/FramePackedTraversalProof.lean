import DSP.Resynthesis.FrameGraphColumnsProof
import DSP.Resynthesis.FrameQueueProof
import DSP.Resynthesis.FrameGraphProof

namespace DSP.Resynthesis.FrameRuntime

set_option maxRecDepth 512
set_option maxHeartbeats 80000

open SpectrumStorage (Lane Bin)
open FrameStorage (GraphHeap graphQueue graphQueueSize)
open PVDR (Entry Work)
open PVDR.Storage (Traversal)

variable {R P W G : Type} [LT R] [DecidableLT R]

def traversalInput (state : Frame R P W G) (lane : Lane) : PVDRInput R P 4096 :=
  ⟨BinTable.ofFn (readBin state.previousMagnitude lane), BinTable.ofFn (readBin state.analysisMagnitude lane),
    BinTable.ofFn (readBin state.analysisPhase lane), BinTable.ofFn (readBin state.omega lane)⟩

def traversalGraph (work : Work P (GraphHeap R) 4096) : PVDRGraph P 4096 :=
  ⟨work.reverseOrder.reverse, work.links⟩

/-- Packed state and functional traversal work agree at the selected lane. -/
structure TraversalMatches (state : Frame R P W G) (lane : Lane) (input : PVDRInput R P 4096)
    (work : Work P (GraphHeap R) 4096) (rng : G) : Prop where
  input_eq : traversalInput state lane = input
  gates : ∀ bin : Bin, (state.graph.gates.get lane).get bin.coefficient = work.gates.get bin
  graph : GraphMatches state.graph lane (traversalGraph work)
  queue : QueueMatches state.queue work.queue
  rng_eq : state.rng.get lane = rng
  recorded : work.Recorded

variable {state : Frame R P W G} {lane : Lane} {input : PVDRInput R P 4096}
  {work : Work P (GraphHeap R) 4096} {rng : G}
  (draw : G → R × G)

local notation "runtime" => traversal (W := W) (P := P) draw

theorem TraversalMatches.magnitude (related : TraversalMatches state lane input work rng) (bin : Bin) :
    ((runtime).magnitude lane bin).run state = (input.magnitude.get bin, state) := by
  rw [← related.input_eq]
  apply Prod.ext
  · change readBin state.analysisMagnitude lane bin =
      (BinTable.ofFn (readBin state.analysisMagnitude lane)).get bin
    exact (Vector.getElem_ofFn bin.isLt).symm
  · rfl

theorem TraversalMatches.previousMagnitude (related : TraversalMatches state lane input work rng) (bin : Bin) :
    ((runtime).previousMagnitude lane bin).run state = (input.prevMagnitude.get bin, state) := by
  rw [← related.input_eq]
  apply Prod.ext
  · change readBin state.previousMagnitude lane bin =
      (BinTable.ofFn (readBin state.previousMagnitude lane)).get bin
    exact (Vector.getElem_ofFn bin.isLt).symm
  · rfl

theorem TraversalMatches.phase (related : TraversalMatches state lane input work rng) (bin : Bin) :
    ((runtime).phase lane bin).run state = (input.phase.get bin, state) := by
  rw [← related.input_eq]
  apply Prod.ext
  · change readBin state.analysisPhase lane bin =
      (BinTable.ofFn (readBin state.analysisPhase lane)).get bin
    exact (Vector.getElem_ofFn bin.isLt).symm
  · rfl

theorem TraversalMatches.omega (related : TraversalMatches state lane input work rng) (bin : Bin) :
    ((runtime).omega lane bin).run state = (input.omega.get bin, state) := by
  rw [← related.input_eq]
  apply Prod.ext
  · change readBin state.omega lane bin =
      (BinTable.ofFn (readBin state.omega lane)).get bin
    exact (Vector.getElem_ofFn bin.isLt).symm
  · rfl

theorem TraversalMatches.gate (related : TraversalMatches state lane input work rng) (bin : Bin) :
    ((runtime).gate lane bin).run state = (work.gates.get bin, state) :=
  Prod.ext (related.gates bin) rfl

theorem TraversalMatches.setGate (related : TraversalMatches state lane input work rng)
    (bin : Bin) (value : GateState) :
    TraversalMatches (((runtime).setGate lane bin value).run state).2 lane input
      { work with gates := work.gates.set bin value } rng := by
  refine ⟨related.input_eq, ?_, ?_, related.queue, related.rng_eq, related.recorded⟩
  swap
  · exact ⟨related.graph.size, related.graph.slots, related.graph.indices⟩
  intro found
  change (((state.graph.gates.set lane ((state.graph.gates.get lane).set bin.coefficient value)).get lane).get
    found.coefficient) = (work.gates.set bin value).get found
  by_cases same : found = bin
  · subst found
    simp [Vector.get, BinTable.get, BinTable.set]
  · have differentBin : bin.val ≠ found.val := fun eq => same (Fin.ext eq.symm)
    have differentCoefficient : bin.coefficient.val ≠ found.coefficient.val := by
      simpa [ActiveBin.coefficient, Codegen.Index.addFin] using differentBin
    simpa [Vector.get, BinTable.get, BinTable.set, differentBin, differentCoefficient] using related.gates found

theorem TraversalMatches.computed (related : TraversalMatches state lane input work rng) (bin : Bin) :
    ((runtime).computed lane bin).run state = (work.computed.get bin, state) := by
  change (FrameRuntime.computed lane bin).run state = _
  rw [computed_run]
  apply Prod.ext
  swap
  · rfl
  apply Bool.eq_iff_iff.mpr
  exact (related.graph.computed bin).trans
    ((related.recorded.1 bin).trans List.mem_reverse.symm).symm

theorem TraversalMatches.link (related : TraversalMatches state lane input work rng) {bin : Bin}
    (known : work.LinkInitialized bin) :
    ((runtime).link lane bin).run state = (work.links.get bin, state) := by
  change (FrameRuntime.link lane bin).run state = _
  rw [link_run]
  exact Prod.ext (related.graph.link (List.mem_iff_getElem?.mpr known)) rfl

theorem TraversalMatches.put (related : TraversalMatches state lane input work rng) {bin : Bin}
    (fresh : work.computed.get bin = false) (room : work.reverseOrder.length < 2047) (value : PhaseLink P 4096) :
    TraversalMatches (((runtime).put lane bin value).run state).2 lane input (PVDR.record work bin value) rng := by
  have capacity : (traversalGraph work).order.length < 2047 := by simpa [traversalGraph] using room
  have packedRoom : (state.graph.size.get lane).val < 2047 := by rwa [related.graph.size]
  have unlisted : bin ∉ (traversalGraph work).order := by
    intro member
    have known := (related.recorded.1 bin).mpr (List.mem_reverse.mp member)
    simp [fresh] at known
  refine ⟨?_, ?_, ?_, ?_, ?_, PVDR.record_preserves_recorded value related.recorded fresh⟩
  · change traversalInput ((FrameRuntime.put lane bin value).run state).2 lane = input
    rw [put_run lane bin value state packedRoom]
    exact related.input_eq
  · intro target
    change (((FrameRuntime.put lane bin value).run state).2.graph.gates.get lane).get target.coefficient = _
    rw [put_run lane bin value state packedRoom]
    exact related.gates target
  · change GraphMatches ((FrameRuntime.put lane bin value).run state).2.graph lane
      (traversalGraph (PVDR.record work bin value))
    simpa [traversalGraph, PVDR.record] using related.graph.put unlisted capacity value
  · change QueueMatches ((FrameRuntime.put lane bin value).run state).2.queue work.queue
    rw [put_run lane bin value state packedRoom]
    exact related.queue
  · change ((FrameRuntime.put lane bin value).run state).2.rng.get lane = rng
    rw [put_run lane bin value state packedRoom]
    exact related.rng_eq

omit [LT R] [DecidableLT R] in
private theorem TraversalMatches.replaceQueue (related : TraversalMatches state lane input work rng)
    (packed : PriorityQueueStorage.View R (Fin 4094) 4096) (heap : GraphHeap R)
    (queue : QueueMatches packed heap) :
    TraversalMatches { state with queue := packed } lane input { work with queue := heap } rng :=
  by
    refine ⟨?_, related.gates, related.graph, queue, related.rng_eq, related.recorded⟩
    have same : traversalInput { state with queue := packed } lane = traversalInput state lane := by
      unfold traversalInput
      rfl
    exact same.trans related.input_eq

theorem TraversalMatches.push (related : TraversalMatches state lane input work rng)
    (entry : Entry R 4096) (room : work.queue.size < 4096) :
    TraversalMatches (((runtime).push lane entry).run state).2 lane input
      { work with queue := graphQueue.push work.queue entry } rng := by
  change TraversalMatches ((FrameRuntime.push entry).run state).2 lane input
    { work with queue := graphQueue.push work.queue entry } rng
  have packedRoom : state.queue.size.val < 4096 := by rwa [related.queue.size]
  let packed := (PriorityQueueStorage.push.{0} (packEntry entry).priority (packEntry entry).payload
    state.queue packedRoom).2
  let heap := graphQueue.push work.queue entry
  have queue : QueueMatches packed heap := by
    have matching := push_matches state work.queue entry related.queue room
    rw [push_run state entry packedRoom] at matching
    exact matching
  rw [push_run state entry packedRoom]
  exact related.replaceQueue packed heap queue

theorem TraversalMatches.pop (related : TraversalMatches state lane input work rng) :
    (((runtime).pop lane).run state).1 = (graphQueue.pop work.queue).1 ∧
      TraversalMatches (((runtime).pop lane).run state).2 lane input
        { work with queue := (graphQueue.pop work.queue).2 } rng := by
  change (FrameRuntime.pop.run state).1 = (graphQueue.pop work.queue).1 ∧
    TraversalMatches (FrameRuntime.pop.run state).2 lane input
      { work with queue := (graphQueue.pop work.queue).2 } rng
  let packed := (PriorityQueueStorage.pop.run state.queue).2
  let heap := (graphQueue.pop work.queue).2
  obtain ⟨result, matching⟩ := pop_matches state work.queue related.queue
  refine ⟨result, ?_⟩
  have queue : QueueMatches packed heap := by
    rw [pop_run] at matching
    exact matching
  rw [pop_run]
  exact related.replaceQueue packed heap queue

theorem TraversalMatches.nextPhase (related : TraversalMatches state lane input work rng) :
    (((runtime).nextPhase lane).run state).1 = (draw rng).1 ∧
      TraversalMatches (((runtime).nextPhase lane).run state).2 lane input work (draw rng).2 := by
  refine ⟨?_, ⟨related.input_eq, related.gates, related.graph, related.queue, ?_, related.recorded⟩⟩
  · change (draw (state.rng.get lane)).1 = (draw rng).1
    rw [related.rng_eq]
  · change (state.rng.set lane (draw (state.rng.get lane)).2).get lane = (draw rng).2
    rw [related.rng_eq]
    simp [Vector.get]

section Visit

variable [Sub R] [Add P]
  {good : R → Prop}


theorem TraversalMatches.attach (related : TraversalMatches state lane input work rng)
    (widen : R → P) (parent : Bin) (neighbor : Option Bin)
    (safe : PVDR.attachSafe (graphQueueSize R) good input parent neighbor work) :
    TraversalMatches ((@PVDR.Storage.attach (Frame R P W G) R P 4096 runtime _ _ lane widen parent neighbor).run state).2
      lane input (PVDR.attach widen graphQueue input parent neighbor work) rng := by
  cases neighbor with
  | none => exact related
  | some bin =>
    simp only [PVDR.Storage.attach, PVDR.attach, StorageRun.runBind, related.computed draw bin]
    cases tested : work.computed.get bin
    · simp only [Bool.false_eq_true, if_false, StorageRun.runBind]
      obtain ⟨parentKnown, room, queueRoom, _⟩ := safe bin rfl tested
      rw [related.link draw parentKnown, related.phase draw bin, related.phase draw parent]
      simp only [Nat.beq_eq, ← Fin.ext_iff]
      let root := work.links.get parent
      let delta := if root.root = parent then widen (input.phase.get bin - input.phase.get parent)
        else widen (input.phase.get bin - input.phase.get parent) + root.delta
      let value : PhaseLink P 4096 := ⟨root.root, delta, false⟩
      have added := related.put draw tested room value
      rw [added.magnitude draw bin]
      exact added.push draw (PVDR.makeEntry input bin false) (by
        change work.queue.size < 4096
        change work.queue.size < 4094 at queueRoom
        omega)
    · simp only [if_true]
      exact related

theorem TraversalMatches.visit [Mul P] (related : TraversalMatches state lane input work rng)
    (widen : R → P) (hop : P) (entry : Entry R 4096)
    (safe : PVDR.visitSafe (graphQueueSize R) good widen input entry work) :
    TraversalMatches ((@PVDR.Storage.visit (Frame R P W G) R P 4096 runtime _ _ _ lane widen hop entry).run state).2
      lane input (PVDR.visit widen hop graphQueue input entry work) rng := by
  cases previous : entry.previous
  · simp only [PVDR.visitSafe, previous, Bool.false_eq_true, if_false] at safe
    simp only [PVDR.Storage.visit, PVDR.visit, previous, Bool.false_eq_true, if_false,
      StorageRun.runBind]
    exact (related.attach draw widen entry.bin entry.bin.above safe.1).attach draw widen
      entry.bin entry.bin.below safe.2
  · simp only [PVDR.visitSafe, previous, if_true] at safe
    simp only [PVDR.Storage.visit, PVDR.visit, previous, if_true, StorageRun.runBind,
      related.computed draw entry.bin]
    cases tested : work.computed.get entry.bin
    · simp only [Bool.false_eq_true, if_false, StorageRun.runBind]
      obtain ⟨room, queueRoom, _⟩ := safe tested
      rw [related.omega draw entry.bin]
      have added := related.put draw tested room
        ⟨entry.bin, input.omega.get entry.bin * hop, false⟩
      rw [added.magnitude draw entry.bin]
      exact added.push draw (PVDR.makeEntry input entry.bin false) (by
        change work.queue.size < 4096
        change work.queue.size < 4094 at queueRoom
        omega)
    · simp only [if_true]
      exact related

end Visit

theorem traversalMatches_empty (state : Frame R P W G) (lane : Lane)
    (links : BinTable (PhaseLink P 4096) 4096) (queueEmpty : state.queue.size.val = 0) :
    let cleared := ((clearOrder lane).run state).2
    let gates := BinTable.ofFn fun bin : Bin => (state.graph.gates.get lane).get bin.coefficient
    TraversalMatches cleared lane (traversalInput state lane)
      ⟨gates, BinTable.ofFn (fun _ => false), links, [], graphQueue.empty⟩ (state.rng.get lane) := by
  dsimp only
  refine ⟨rfl, ?_, clearOrder_matches lane state links, QueueMatches.empty state.queue queueEmpty, rfl, ?_⟩
  · intro bin
    let gate (bin : Bin) := (state.graph.gates.get lane).get bin.coefficient
    change gate bin = (BinTable.ofFn gate).get bin
    exact (Vector.getElem_ofFn bin.isLt).symm
  · simp [PVDR.Work.Recorded, BinTable.get, BinTable.ofFn]

section Seed

attribute [local irreducible] traversal traversalInput FrameStorage.graphQueue
  PriorityQueueStorage.push PriorityQueueStorage.pop

variable {good : R → Prop}

private theorem TraversalMatches.seedLow (related : TraversalMatches state lane input work rng)
    (widen : R → P) (bin : Bin)
    (room : work.reverseOrder.length < 2047) (fresh : work.computed.get bin = false) :
    TraversalMatches ((do
      let delta ← (runtime).nextPhase lane
      (runtime).put lane bin ⟨bin, widen delta, true⟩).run state).2 lane input
      (PVDR.record work bin ⟨bin, widen (draw rng).1, true⟩) (draw rng).2 := by
  have drawn := related.nextPhase draw
  rw [StorageRun.runBind, drawn.1]
  exact drawn.2.put draw fresh room _

private theorem TraversalMatches.seedEnqueue (related : TraversalMatches state lane input work rng)
    (bin : Bin) (room : work.queue.size < 4096) :
    TraversalMatches ((do
      let priority ← (runtime).previousMagnitude lane bin
      (runtime).push lane ⟨bin, true, priority⟩).run state).2 lane input
      { work with queue := graphQueue.push work.queue (PVDR.makeEntry input bin true) } rng := by
  rw [StorageRun.runBind, related.previousMagnitude draw bin]
  exact related.push draw (PVDR.makeEntry input bin true) room

private theorem TraversalMatches.seedGate (related : TraversalMatches state lane input work rng)
    (widen : R → P) (bin : Bin) (next : GateState)
    (safe : if next == .low then work.reverseOrder.length < 2047 ∧ work.computed.get bin = false
      else work.queue.size < 2047 ∧ good (input.prevMagnitude.get bin)) :
    let updated := { work with gates := work.gates.set bin next }
    let model : StateM G (Work P (GraphHeap R) 4096) :=
      if next == .low then do
        let delta ← draw
        pure (PVDR.record updated bin ⟨bin, widen delta, true⟩)
      else
        pure { updated with queue := graphQueue.push updated.queue (PVDR.makeEntry input bin true) }
    TraversalMatches ((@PVDR.Storage.finishSeed (Frame R P W G) R P 4096 runtime
      lane widen bin next).run state).2 lane input (model.run rng).1 (model.run rng).2 := by
  revert safe
  cases next with
  | low =>
    intro safe
    have permit : work.reverseOrder.length < 2047 ∧ work.computed.get bin = false := safe
    exact (related.setGate draw bin .low).seedLow draw widen bin permit.1 permit.2
  | triggered =>
    intro safe
    have permit : work.queue.size < 2047 ∧ good (input.prevMagnitude.get bin) := safe
    have room : work.queue.size < 4096 := by have := permit.1; omega
    exact (related.setGate draw bin .triggered).seedEnqueue draw bin room
  | high =>
    intro safe
    have permit : work.queue.size < 2047 ∧ good (input.prevMagnitude.get bin) := safe
    have room : work.queue.size < 4096 := by have := permit.1; omega
    exact (related.setGate draw bin .high).seedEnqueue draw bin room

theorem TraversalMatches.seedStep (related : TraversalMatches state lane input work rng)
    (classify : R → R → R → GateState → GateState) (widen : R → P) (low trigger : R) (bin : Bin)
    (safe : if classify low trigger (input.magnitude.get bin) (work.gates.get bin) == .low then
      work.reverseOrder.length < 2047 ∧ work.computed.get bin = false
      else work.queue.size < 2047 ∧ good (input.prevMagnitude.get bin)) :
    let next := (PVDR.Storage.modelSeedStep classify widen low trigger input graphQueue draw work bin).run rng
    TraversalMatches ((@PVDR.Storage.initializeBinWith (Frame R P W G) R P 4096 runtime
      classify lane widen low trigger bin).run state).2 lane input next.1 next.2 := by
  unfold PVDR.Storage.initializeBinWith PVDR.Storage.modelSeedStep
  rw [StorageRun.runBind, related.magnitude draw bin]
  rw [StorageRun.runBind, related.gate draw bin]
  exact related.seedGate draw widen bin
    (classify low trigger (input.magnitude.get bin) (work.gates.get bin)) safe

end Seed

theorem TraversalMatches.drain [Sub R] [Add P] [Mul P] {good : R → Prop}
    (related : TraversalMatches state lane input work rng) (widen : R → P) (hop : P) (fuel : Nat)
    (safe : PVDR.drainSafe (graphQueueSize R) good widen hop input fuel work) :
    TraversalMatches ((@PVDR.Storage.drain (Frame R P W G) R P 4096 runtime _ _ _
      lane widen hop fuel).run state).2
      lane input (PVDR.drain widen hop graphQueue input fuel work) rng := by
  induction fuel generalizing state work with
  | zero => exact related
  | succ fuel ih =>
    have popped := related.pop draw
    rw [PVDR.drain_succ]
    rcases popEq : graphQueue.pop work.queue with ⟨entry, rest⟩
    rw [popEq] at popped
    have safeNext := (show (graphQueueSize R).size work.queue ≤ 4094 ∧ _ from safe).2
    simp only [popEq] at safeNext
    simp only [PVDR.Storage.drain, foldUntilM, StorageRun.runBind, popped.1]
    cases entry with
    | none =>
      have empty : work.queue = #[] := Array.eq_empty_of_size_eq_zero safeNext
      have restEmpty : rest = #[] := by
        rw [empty] at popEq
        exact (congrArg Prod.snd popEq).symm
      have unchanged : { work with queue := rest } = work := by rw [restEmpty, ← empty]
      rw [unchanged] at popped
      exact popped.2
    | some entry =>
      have stepped := popped.2.visit draw widen hop entry safeNext.2.1
      let nextWork := PVDR.visit widen hop graphQueue input entry { work with queue := rest }
      exact ih (work := nextWork) stepped safeNext.2.2

theorem TraversalMatches.seed {good : R → Prop}
    (related : TraversalMatches state lane input work rng)
    (classify : R → R → R → GateState → GateState) (widen : R → P) (low trigger : R)
    (bins : List Bin)
    (safe : PVDR.seedSafe (graphQueueSize R) good classify widen low trigger input draw bins work rng) :
    let step := PVDR.Storage.modelSeedStep classify widen low trigger input graphQueue draw
    let next := (bins.foldlM step work).run rng
    TraversalMatches ((bins.foldlM (fun _ bin => @PVDR.Storage.initializeBinWith (Frame R P W G) R P 4096
      runtime classify lane widen low trigger bin) PUnit.unit).run state).2 lane input next.1 next.2 := by
  induction bins generalizing state work rng with
  | nil => exact related
  | cons bin bins ih =>
    simp only [PVDR.seedSafe] at safe
    simp only [List.foldlM_cons, StorageRun.runBind]
    let next := (PVDR.Storage.modelSeedStep classify widen low trigger input graphQueue draw work bin).run rng
    exact ih (work := next.1) (rng := next.2) (related.seedStep draw classify widen low trigger bin safe.1) safe.2

omit [LT R] [DecidableLT R] in
private theorem seedDrainSafe {Q : Type} {n : Nat} [OfNat R 0] [Max R] [Sub R] [Add P] [Mul P]
    (model : PVDR.Storage R P Q G n) (sizes : PVDR.QueueSize model.queue) (good : R → Prop)
    (classify : R → R → R → GateState → GateState) (widen : R → P) (hop : P)
    (thresholds : R → R × R)
    (safe : model.OperationsSafe sizes good classify widen hop thresholds) :
    let limits := thresholds (PVDR.referenceMagnitude model.input)
    let bins := List.finRange (n / 2 - 1)
    let seeded := (bins.foldlM
      (PVDR.Storage.modelSeedStep classify widen limits.1 limits.2 model.input model.queue model.draw)
      model.work).run model.rng
    PVDR.seedSafe sizes good classify widen limits.1 limits.2 model.input model.draw bins model.work model.rng ∧
      PVDR.drainSafe sizes good widen hop model.input (2 * (n / 2 - 1)) seeded.1 := by
  simpa only [PVDR.Storage.OperationsSafe, PVDR.Storage.seed_run] using safe

omit [LT R] [DecidableLT R] in
private theorem modelAnalyzeWith_run {Q : Type} {n : Nat} [OfNat R 0] [Max R] [Sub R] [Add P] [Mul P]
    (model : PVDR.Storage R P Q G n)
    (classify : R → R → R → GateState → GateState) (widen : R → P) (hop : P)
    (thresholds : R → R × R) :
    let limits := thresholds (PVDR.referenceMagnitude model.input)
    let seeded := ((List.finRange (n / 2 - 1)).foldlM
      (PVDR.Storage.modelSeedStep classify widen limits.1 limits.2 model.input model.queue model.draw)
      model.work).run model.rng
    ((PVDR.Storage.analyzeWith classify 0 widen hop thresholds).run model).2 =
      { model with
        work := PVDR.drain widen hop model.queue model.input (2 * (n / 2 - 1)) seeded.1
        rng := seeded.2 } := by
  simp only [PVDR.Storage.analyzeWith, PVDR.Storage.Traversal.magnitude,
    PVDR.Storage.Traversal.previousMagnitude, StorageRun.runBind, PVDR.Storage.peak_run,
    PVDR.Storage.seed_run, PVDR.Storage.drain_run]

attribute [local irreducible] Fin.foldlM Fin.foldl List.finRange List.foldlM DSP.foldUntilM DSP.foldUntil
  PVDR.seedSafe PVDR.drainSafe traversal

theorem TraversalMatches.analyzeWith [OfNat R 0] [Max R] [Sub R] [Add P] [Mul P]
    {good : R → Prop} (related : TraversalMatches state lane input work rng)
    (classify : R → R → R → GateState → GateState) (widen : R → P) (hop : P)
    (thresholds : R → R × R)
    (safe : (⟨input, graphQueue, draw, rng, work⟩ : PVDR.Storage R P (GraphHeap R) G 4096).OperationsSafe
      (graphQueueSize R) good classify widen hop thresholds) :
    TraversalMatches ((@PVDR.Storage.analyzeWith (Frame R P W G) R P 4096 runtime
      _ _ _ _ _ classify lane widen hop thresholds).run state).2 lane input
      ((PVDR.Storage.analyzeWith classify 0 widen hop thresholds).run
        (⟨input, graphQueue, draw, rng, work⟩ : PVDR.Storage R P (GraphHeap R) G 4096)).2.work
      ((PVDR.Storage.analyzeWith classify 0 widen hop thresholds).run
        (⟨input, graphQueue, draw, rng, work⟩ : PVDR.Storage R P (GraphHeap R) G 4096)).2.rng := by
  let peakStep (acc : R) (bin : Bin) : StateM (Frame R P W G) R := do
    let current ← (runtime).magnitude lane bin
    let previous ← (runtime).previousMagnitude lane bin
    pure (max (max acc current) previous)
  let limits := thresholds (PVDR.referenceMagnitude input)
  have peak : (Fin.foldlM (4096 / 2 - 1) peakStep 0).run state = (PVDR.referenceMagnitude input, state) := by
    let referenceStep (acc : R) (bin : Bin) : StateM (PVDRInput R P 4096) R :=
      fun i => (max (max acc (i.magnitude.get bin)) (i.prevMagnitude.get bin), i)
    let paired : Frame R P W G → PVDRInput R P 4096 → Prop := fun native i => native = state ∧ i = input
    have step (acc : R) (bin : Bin) : RelatedRun paired (peakStep acc bin) (referenceStep acc bin) := by
      rintro _ _ ⟨rfl, rfl⟩
      simp only [peakStep, StorageRun.runBind, related.magnitude draw bin,
        related.previousMagnitude draw bin]
      exact ⟨rfl, rfl, rfl⟩
    have folded := RelatedRun.finFold step (0 : R) state input ⟨rfl, rfl⟩
    have evaluated : (Fin.foldlM (4096 / 2 - 1) referenceStep 0).run input =
        (PVDR.referenceMagnitude input, input) :=
      PVDR.Storage.foldlM_read_run (4096 / 2 - 1) _ _ _
    exact Prod.ext (folded.1.trans (congrArg Prod.fst evaluated)) folded.2.1
  let model : PVDR.Storage R P (GraphHeap R) G 4096 := ⟨input, graphQueue, draw, rng, work⟩
  obtain ⟨seedSafe, drainSafe⟩ := seedDrainSafe model (graphQueueSize R) good classify widen hop thresholds safe
  have seeded := related.seed (good := good) draw classify widen limits.1 limits.2 (List.finRange (4096 / 2 - 1)) seedSafe
  let packedSeed := ((List.finRange (4096 / 2 - 1)).foldlM
    (fun _ bin => @PVDR.Storage.initializeBinWith (Frame R P W G) R P 4096 runtime
      classify lane widen limits.1 limits.2 bin) PUnit.unit).run state
  have packedRun : ((@PVDR.Storage.analyzeWith (Frame R P W G) R P 4096 runtime
        _ _ _ _ _ classify lane widen hop thresholds).run state).2 =
      ((@PVDR.Storage.drain (Frame R P W G) R P 4096 runtime _ _ _
        lane widen hop (2 * (4096 / 2 - 1))).run packedSeed.2).2 := by
    unfold PVDR.Storage.analyzeWith
    rw [StorageRun.runBind, peak, StorageRun.runBind, PVDR.Storage.foldlM_finRange]
  rw [packedRun, modelAnalyzeWith_run model classify widen hop thresholds]
  exact seeded.drain (good := good) draw widen hop (2 * (4096 / 2 - 1)) drainSafe

theorem TraversalMatches.analyzeWith_empty [OfNat R 0] [Max R] [Sub R] [Add P] [Mul P]
    (related : TraversalMatches state lane input work rng)
    (classify : R → R → R → GateState → GateState) (widen : R → P) (hop : P)
    (thresholds : R → R × R) (empty : work.queue = graphQueue.empty)
    (order : work.reverseOrder = []) (fresh : ∀ bin, work.computed.get bin = false) :
    let model : PVDR.Storage R P (GraphHeap R) G 4096 := ⟨input, graphQueue, draw, rng, work⟩
    let final := ((PVDR.Storage.analyzeWith classify 0 widen hop thresholds).run model).2
    let packed := ((@PVDR.Storage.analyzeWith (Frame R P W G) R P 4096 runtime
      _ _ _ _ _ classify lane widen hop thresholds).run state).2
    TraversalMatches packed lane input final.work final.rng ∧ packed.queue.size.val = 0 := by
  let model : PVDR.Storage R P (GraphHeap R) G 4096 := ⟨input, graphQueue, draw, rng, work⟩
  have safe : model.OperationsSafe (graphQueueSize R) (fun _ => True) classify widen hop thresholds :=
    PVDR.analyzeWith_storage_safe classify widen hop thresholds model
      (graphQueueSize R) (FrameStorage.graphQueueAccounting R).toMembership
      (fun _ => True) (fun _ => trivial) (fun _ => trivial) empty order fresh
  have refined := related.analyzeWith draw classify widen hop thresholds safe
  refine ⟨refined, refined.queue.size.trans ?_⟩
  exact PVDR.analyzeWith_empty classify widen hop thresholds model (graphQueueSize R)
    (by change work.queue.size = 0; rw [empty]; rfl) order fresh

end DSP.Resynthesis.FrameRuntime
