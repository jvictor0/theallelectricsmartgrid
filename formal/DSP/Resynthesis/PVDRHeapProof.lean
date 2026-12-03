import DSP.Resynthesis.PVDRRoots
import DSP.Resynthesis.PVDRStorageProofs
import Mathlib.Data.Fintype.Card

namespace DSP.Resynthesis.PVDR

variable {R P Q RNG : Type} {n : Nat}

/-- The size behavior required of a heap, independent of its tie order. -/
structure QueueSize (queue : Queue R Q n) where
  size : Q → Nat
  empty : size queue.empty = 0
  push : ∀ heap entry, size (queue.push heap entry) = size heap + 1
  popSome : ∀ heap entry rest, queue.pop heap = (some entry, rest) →
    size heap = size rest + 1
  popNone : ∀ heap rest, queue.pop heap = (none, rest) → size heap = 0

private theorem attach_size [Sub R] [Add P] {queue : Queue R Q n} (law : QueueSize queue)
    (widen : R → P) (input : PVDRInput R P n) (parent : ActiveBin n)
    (neighbor : Option (ActiveBin n)) (work : Work P Q n) :
    let next := attach widen queue input parent neighbor work
    law.size next.queue + work.reverseOrder.length =
      law.size work.queue + next.reverseOrder.length := by
  cases neighbor with
  | none => rfl
  | some bin =>
    cases flag : work.computed.get bin
    · simp [attach, flag, pushCurrent, record, law.push]
      omega
    · simp [attach, flag]

private theorem visit_size [Sub R] [Add P] [Mul P] {queue : Queue R Q n} (law : QueueSize queue)
    (widen : R → P) (hop : P) (input : PVDRInput R P n) (entry : Entry R n) (work : Work P Q n) :
    let next := visit widen hop queue input entry work
    law.size next.queue + work.reverseOrder.length =
      law.size work.queue + next.reverseOrder.length := by
  cases previous : entry.previous
  · have above := attach_size law widen input entry.bin entry.bin.above work
    have below := attach_size law widen input entry.bin entry.bin.below
      (attach widen queue input entry.bin entry.bin.above work)
    simp only [visit, previous, Bool.false_eq_true, if_false]
    dsimp only at above below
    omega
  · cases flag : work.computed.get entry.bin
    · simp [visit, previous, flag, pushCurrent, record, law.push]
      omega
    · simp [visit, previous, flag]

/-- Each pop spends one unit of fuel. Any new current entry records a fresh
bin at the same time, so it uses one of the remaining unrecorded bins. -/
theorem drain_empty_of_fuel [Sub R] [Add P] [Mul P] {queue : Queue R Q n} (law : QueueSize queue)
    (widen : R → P) (hop : P) (input : PVDRInput R P n) (fuel : Nat) (work : Work P Q n)
    (recorded : work.Recorded)
    (enough : law.size work.queue + (n / 2 - 1) ≤ fuel + work.reverseOrder.length) :
    law.size (drain widen hop queue input fuel work).queue = 0 := by
  induction fuel generalizing work with
  | zero =>
    have bound := recorded.2.length_le_card
    simp only [Fintype.card_fin] at bound
    change law.size work.queue = 0
    omega
  | succ fuel ih =>
    rw [drain_succ]
    rcases popped : queue.pop work.queue with ⟨entry, rest⟩
    cases entry with
    | none => exact law.popNone _ _ popped
    | some entry =>
      have size := law.popSome _ _ _ popped
      have balance := visit_size law widen hop input entry {work with queue := rest}
      dsimp only at balance
      exact ih _ (visit_preserves_recorded widen hop queue input entry recorded) (by omega)

private theorem seed_size {queue : Queue R Q n} (law : QueueSize queue)
    (classify : R → R → R → GateState → GateState) (widen : R → P) (low trigger : R)
    (input : PVDRInput R P n) (draw : StateM RNG R)
    (bins : List (ActiveBin n)) (work : Work P Q n) (rng : RNG) :
    let next := ((bins.foldlM (Storage.modelSeedStep classify widen low trigger input queue draw)
      work).run rng).1
    law.size next.queue + next.reverseOrder.length =
      law.size work.queue + work.reverseOrder.length + bins.length := by
  induction bins generalizing work rng with
  | nil => simp only [List.foldlM_nil, StorageRun.runPure, List.length_nil, Nat.add_zero]
  | cons bin bins ih =>
    let step := Storage.modelSeedStep classify widen low trigger input queue draw
    have stepSize : law.size ((step work bin).run rng).1.queue +
        ((step work bin).run rng).1.reverseOrder.length =
        law.size work.queue + work.reverseOrder.length + 1 := by
      unfold step Storage.modelSeedStep
      dsimp only
      split
      · rw [StorageRun.runBind, StorageRun.runPure]
        simp only [record, List.length_cons]
        omega
      · rw [StorageRun.runPure]
        simp only [law.push]
        omega
    simp only [List.foldlM_cons, StorageRun.runBind]
    have restSize := ih (work := ((step work bin).run rng).1) (rng := ((step work bin).run rng).2)
    dsimp only [step] at stepSize restSize ⊢
    simp only [List.length_cons]
    omega

/-- At every invocation the bounded production traversal drains its heap,
provided the heap is empty and no bins have been recorded at entry. -/
theorem analyzeWith_empty [OfNat R 0] [Max R] [Sub R] [Add P] [Mul P]
    (classify : R → R → R → GateState → GateState) (widen : R → P) (hop : P)
    (thresholds : R → R × R) (state : Storage R P Q RNG n) (law : QueueSize state.queue)
    (empty : law.size state.work.queue = 0) (order : state.work.reverseOrder = [])
    (fresh : ∀ bin, state.work.computed.get bin = false) :
    law.size ((Storage.analyzeWith classify 0 widen hop thresholds).run state).2.work.queue = 0 := by
  let limits := thresholds (referenceMagnitude state.input)
  let bins := List.finRange (n / 2 - 1)
  let step := Storage.modelSeedStep classify widen limits.1 limits.2 state.input state.queue state.draw
  let seeded := ((bins.foldlM step state.work).run state.rng).1
  have recorded : seeded.Recorded := by
    refine foldlM_recorded step ?_ ?_ bins (List.nodup_finRange _) state.work state.rng ?_ ?_
    · intro work bin rng h clear
      unfold step Storage.modelSeedStep
      dsimp only
      split
      · rw [StorageRun.runBind]
        exact record_preserves_recorded _ h clear
      · exact h
    · intro work bin other rng different
      unfold step Storage.modelSeedStep
      dsimp only
      split
      · rw [StorageRun.runBind]
        have indices : bin.val ≠ other.val := fun eq => different (Fin.ext eq.symm)
        change (record _ bin _).computed.get other = work.computed.get other
        simp [record, BinTable.get, BinTable.set, indices]
      · rfl
    · simp [Work.Recorded, order, fresh]
    · intro bin _
      exact fresh bin
  have size := seed_size law classify widen limits.1 limits.2 state.input state.draw bins state.work state.rng
  change law.size seeded.queue + seeded.reverseOrder.length =
    law.size state.work.queue + state.work.reverseOrder.length + bins.length at size
  simp only [empty, order, List.length_nil, Nat.zero_add, bins, List.length_finRange] at size
  have drained := drain_empty_of_fuel law widen hop state.input (2 * (n / 2 - 1)) seeded recorded (by omega)
  simpa only [Storage.analyzeWith, Storage.Traversal.magnitude, Storage.Traversal.previousMagnitude,
    StorageRun.runBind, Storage.peak_run, Storage.seed_run,
    Storage.drain_run, limits, bins, step, seeded] using drained

/-- A link read can use a slot in the initialized append-order prefix. -/
def Work.LinkInitialized (work : Work P Q n) (bin : ActiveBin n) : Prop :=
  ∃ slot : Nat, work.reverseOrder.reverse[slot]? = some bin

theorem Work.Recorded.linkInitialized {work : Work P Q n} (recorded : work.Recorded)
    {bin : ActiveBin n} (computed : work.computed.get bin = true) : work.LinkInitialized bin := by
  exact List.mem_iff_getElem?.mp (List.mem_reverse.mpr ((recorded.1 bin).mp computed))

/-- The native reverse index only has to agree on the initialized prefix.
Slots left over from a previous traversal may have arbitrary values. -/
def ResultIndices (order : List (ActiveBin n)) (indices : ActiveBin n → Nat) : Prop :=
  ∀ slot bin, order[slot]? = some bin → indices bin = slot

theorem resultIndices_clear (indices : ActiveBin n → Nat) : ResultIndices [] indices := by
  simp [ResultIndices]

/-- `Put` appends one fresh record and changes only its bin's reverse index. -/
theorem resultIndices_put {order : List (ActiveBin n)} {indices : ActiveBin n → Nat}
    (valid : ResultIndices order indices) {bin : ActiveBin n} (fresh : bin ∉ order) :
    ResultIndices (order ++ [bin]) (Function.update indices bin order.length) := by
  intro slot found read
  by_cases inside : slot < order.length
  · rw [List.getElem?_append_left inside] at read
    have other : found ≠ bin := fun eq => fresh (eq ▸ List.mem_iff_getElem?.mpr ⟨slot, read⟩)
    simpa only [Function.update_of_ne other] using valid slot found read
  · rw [List.getElem?_append_right (by omega)] at read
    have tail := List.getElem?_eq_some_iff.mp read
    have sameSlot : slot = order.length := by
      have := tail.1
      simp at this
      omega
    subst slot
    simp only [Nat.sub_self, List.getElem?_cons_zero, Option.some.injEq] at read
    subst found
    exact Function.update_self _ _ _

/-- The bounds-and-bin check in `Computed` rejects a stale index. A successful
check also identifies the initialized slot used by `Link`. -/
theorem resultIndices_computed {order : List (ActiveBin n)} {indices : ActiveBin n → Nat}
    (valid : ResultIndices order indices) (bin : ActiveBin n) :
    (indices bin < order.length ∧ order[indices bin]? = some bin) ↔ bin ∈ order := by
  constructor
  · rintro ⟨_, read⟩
    exact List.mem_iff_getElem?.mpr ⟨_, read⟩
  · intro member
    obtain ⟨slot, read⟩ := List.mem_iff_getElem?.mp member
    rw [valid slot bin read]
    exact ⟨(List.getElem?_eq_some_iff.mp read).1, read⟩

/-- Preconditions immediately before writing a graph record and pushing the
associated current entry. The put does not change the queue size. -/
def Work.CanRecordAndPush {queue : Queue R Q n} (sizes : QueueSize queue)
    (good : R → Prop) (input : PVDRInput R P n) (work : Work P Q n) (bin : ActiveBin n) : Prop :=
  work.reverseOrder.length < n / 2 - 1 ∧ sizes.size work.queue < 2 * (n / 2 - 1) ∧
    good (input.magnitude.get bin)

def attachSafe {queue : Queue R Q n} (sizes : QueueSize queue)
    (good : R → Prop) (input : PVDRInput R P n) (parent : ActiveBin n)
    (neighbor : Option (ActiveBin n)) (work : Work P Q n) : Prop :=
  ∀ bin, neighbor = some bin → work.computed.get bin = false →
    work.LinkInitialized parent ∧ work.CanRecordAndPush sizes good input bin

def visitSafe [Sub R] [Add P] {queue : Queue R Q n} (sizes : QueueSize queue)
    (good : R → Prop) (widen : R → P) (input : PVDRInput R P n)
    (entry : Entry R n) (work : Work P Q n) : Prop :=
  if entry.previous then
    work.computed.get entry.bin = false → work.CanRecordAndPush sizes good input entry.bin
  else
    attachSafe sizes good input entry.bin entry.bin.above work ∧
      attachSafe sizes good input entry.bin entry.bin.below
        (attach widen queue input entry.bin entry.bin.above work)

/-- Operation preconditions along the same pop/visit recurrence as the drain.
A successful native pop reads a nonempty prefix, and an empty pop exits. -/
def drainSafe [Sub R] [Add P] [Mul P] {queue : Queue R Q n} (sizes : QueueSize queue)
    (good : R → Prop) (widen : R → P) (hop : P) (input : PVDRInput R P n) :
    Nat → Work P Q n → Prop
  | 0, _ => True
  | fuel + 1, work =>
    sizes.size work.queue ≤ 2 * (n / 2 - 1) ∧
      match queue.pop work.queue with
      | (none, _) => sizes.size work.queue = 0
      | (some entry, rest) =>
        0 < sizes.size work.queue ∧
        visitSafe sizes good widen input entry {work with queue := rest} ∧
        drainSafe sizes good widen hop input fuel
          (visit widen hop queue input entry {work with queue := rest})

private theorem visit_storage_safe [Sub R] [Add P] {queue : Queue R Q n} (sizes : QueueSize queue)
    (good : R → Prop) (widen : R → P) (input : PVDRInput R P n)
    (allGood : ∀ bin, good (input.magnitude.get bin)) (entry : Entry R n) (work : Work P Q n)
    (recorded : work.Recorded) (ready : entry.previous = false → work.computed.get entry.bin = true)
    (room : sizes.size work.queue < (n / 2 - 1) + work.reverseOrder.length) :
    visitSafe sizes good widen input entry work := by
  have permits (w : Work P Q n) (valid : w.Recorded)
      (space : sizes.size w.queue < (n / 2 - 1) + w.reverseOrder.length)
      (bin : ActiveBin n) (fresh : w.computed.get bin = false) :
      w.CanRecordAndPush sizes good input bin := by
    have next := (record_preserves_recorded (w.links.get bin) valid fresh).2.length_le_card
    simp only [record, List.length_cons, Fintype.card_fin] at next
    exact ⟨by omega, by omega, allGood bin⟩
  cases previous : entry.previous
  · have parent := ready previous
    let next := attach widen queue input entry.bin entry.bin.above work
    have balance := attach_size sizes widen input entry.bin entry.bin.above work
    change sizes.size next.queue + work.reverseOrder.length =
      sizes.size work.queue + next.reverseOrder.length at balance
    have nextRoom : sizes.size next.queue < (n / 2 - 1) + next.reverseOrder.length := by omega
    have nextRecorded : next.Recorded := attach_preserves_recorded widen queue input _ _ recorded
    simp only [visitSafe, previous, Bool.false_eq_true, if_false]
    exact ⟨fun bin _ fresh => ⟨recorded.linkInitialized parent, permits work recorded room bin fresh⟩,
      fun bin _ fresh => ⟨nextRecorded.linkInitialized
        (attach_preserves_computed widen queue input _ _ parent), permits next nextRecorded nextRoom bin fresh⟩⟩
  · simpa only [visitSafe, previous, if_true] using permits work recorded room entry.bin

private theorem visit_ready [Sub R] [Add P] [Mul P] {queue : Queue R Q n} (mem : QueueMembership queue)
    (widen : R → P) (hop : P) (input : PVDRInput R P n) (entry : Entry R n)
    (work : Work P Q n) (ready : work.EntriesReady mem) :
    (visit widen hop queue input entry work).EntriesReady mem := by
  cases previous : entry.previous
  · simpa only [visit, previous, Bool.false_eq_true, if_false] using
      attach_entries_ready mem widen input entry.bin entry.bin.below
        (attach_entries_ready mem widen input entry.bin entry.bin.above ready)
  · cases flag : work.computed.get entry.bin
    · simpa only [visit, previous, flag, if_true, Bool.false_eq_true, if_false] using
        record_push_entries_ready mem input entry.bin ⟨entry.bin, input.omega.get entry.bin * hop, false⟩ ready
    · simpa [visit, previous, flag] using ready

theorem drain_storage_safe [Sub R] [Add P] [Mul P] {queue : Queue R Q n}
    (sizes : QueueSize queue) (mem : QueueMembership queue) (good : R → Prop)
    (widen : R → P) (hop : P) (input : PVDRInput R P n)
    (allGood : ∀ bin, good (input.magnitude.get bin)) (fuel : Nat) (work : Work P Q n)
    (recorded : work.Recorded) (ready : work.EntriesReady mem)
    (bound : sizes.size work.queue ≤ (n / 2 - 1) + work.reverseOrder.length) :
    drainSafe sizes good widen hop input fuel work := by
  induction fuel generalizing work with
  | zero => trivial
  | succ fuel ih =>
    have orderBound := recorded.2.length_le_card
    simp only [Fintype.card_fin] at orderBound
    refine ⟨by omega, ?_⟩
    rcases popped : queue.pop work.queue with ⟨entry, rest⟩
    cases entry with
    | none => exact sizes.popNone _ _ popped
    | some entry =>
      have size := sizes.popSome _ _ _ popped
      let poppedWork := {work with queue := rest}
      have room : sizes.size poppedWork.queue < (n / 2 - 1) + poppedWork.reverseOrder.length := by
        dsimp [poppedWork]
        omega
      have remaining : poppedWork.EntriesReady mem :=
        fun entry inRest => ready entry (mem.rest _ _ _ popped entry inRest)
      have balance := visit_size sizes widen hop input entry poppedWork
      dsimp only at balance
      refine ⟨by omega, visit_storage_safe sizes good widen input allGood entry poppedWork recorded
        (ready entry (mem.popped _ _ _ popped)) room, ?_⟩
      have nextBound : sizes.size (visit widen hop queue input entry poppedWork).queue ≤
          (n / 2 - 1) + (visit widen hop queue input entry poppedWork).reverseOrder.length := by omega
      exact ih _ (visit_preserves_recorded widen hop queue input entry recorded)
        (visit_ready mem widen hop input entry poppedWork remaining) nextBound

def seedSafe {queue : Queue R Q n} (sizes : QueueSize queue) (good : R → Prop)
    (classify : R → R → R → GateState → GateState) (widen : R → P) (low trigger : R)
    (input : PVDRInput R P n) (draw : StateM RNG R) :
    List (ActiveBin n) → Work P Q n → RNG → Prop
  | [], _, _ => True
  | bin :: bins, work, rng =>
    (if classify low trigger (input.magnitude.get bin) (work.gates.get bin) == .low then
      work.reverseOrder.length < n / 2 - 1 ∧ work.computed.get bin = false
    else sizes.size work.queue < n / 2 - 1 ∧ good (input.prevMagnitude.get bin)) ∧
    let step := ((Storage.modelSeedStep classify widen low trigger input queue draw work bin).run rng)
    seedSafe sizes good classify widen low trigger input draw bins step.1 step.2

private theorem seed_storage_safe {queue : Queue R Q n} (sizes : QueueSize queue) (mem : QueueMembership queue)
    (good : R → Prop) (classify : R → R → R → GateState → GateState)
    (widen : R → P) (low trigger : R) (input : PVDRInput R P n) (draw : StateM RNG R)
    (allGood : ∀ bin, good (input.prevMagnitude.get bin)) (bins : List (ActiveBin n))
    (unique : bins.Nodup) (work : Work P Q n) (rng : RNG) (recorded : work.Recorded)
    (ready : work.EntriesReady mem) (fresh : ∀ bin ∈ bins, work.computed.get bin = false)
    (bound : sizes.size work.queue + work.reverseOrder.length + bins.length ≤ n / 2 - 1) :
    let out := ((bins.foldlM (Storage.modelSeedStep classify widen low trigger input queue draw) work).run rng).1
    seedSafe sizes good classify widen low trigger input draw bins work rng ∧
      out.Recorded ∧ out.EntriesReady mem := by
  induction bins generalizing work rng with
  | nil => exact ⟨trivial, recorded, ready⟩
  | cons bin bins ih =>
    let step := Storage.modelSeedStep classify widen low trigger input queue draw
    let next := (step work bin).run rng
    have size := seed_size sizes classify widen low trigger input draw [bin] work rng
    change sizes.size next.1.queue + next.1.reverseOrder.length =
      sizes.size work.queue + work.reverseOrder.length + 1 at size
    have nextValid : next.1.Recorded ∧ next.1.EntriesReady mem ∧
        (∀ other ∈ bins, next.1.computed.get other = false) := by
      unfold next step Storage.modelSeedStep
      dsimp only
      split
      · rw [StorageRun.runBind, StorageRun.runPure]
        refine ⟨record_preserves_recorded _ recorded (fresh bin (by simp)), ?_, ?_⟩
        · intro entry present current
          have known := ready entry present current
          by_cases same : entry.bin = bin
          · simp [record, BinTable.get, BinTable.set, same]
          · have different : bin.val ≠ entry.bin.val := fun eq => same (Fin.ext eq.symm)
            simpa [record, BinTable.get, BinTable.set, different] using known
        · intro other member
          have different : bin.val ≠ other.val := fun eq =>
            (List.nodup_cons.mp unique).1 ((Fin.ext eq : bin = other).symm ▸ member)
          simpa [record, BinTable.get, BinTable.set, different] using fresh other (by simp [member])
      · refine ⟨recorded, ?_, fun other member => fresh other (List.mem_cons_of_mem _ member)⟩
        intro entry present current
        rcases mem.push _ _ _ present with rfl | old
        · cases current
        · exact ready entry old current
    have tail := ih (List.nodup_cons.mp unique).2 next.1 next.2 nextValid.1 nextValid.2.1 nextValid.2.2
      (by simp only [List.length_cons] at bound; omega)
    have headSafe :
        if classify low trigger (input.magnitude.get bin) (work.gates.get bin) == .low then
          work.reverseOrder.length < n / 2 - 1 ∧ work.computed.get bin = false
        else sizes.size work.queue < n / 2 - 1 ∧ good (input.prevMagnitude.get bin) := by
      simp only [List.length_cons] at bound
      split
      · exact ⟨by omega, fresh bin (by simp)⟩
      · exact ⟨by omega, allGood bin⟩
    simpa only [seedSafe, List.foldlM_cons, StorageRun.runBind, step, next] using
      And.intro (And.intro headSafe tail.1) tail.2

/-- The queue uses at most two entries per active bin in aggregate, and the
graph uses at most one record per active bin. Push reads its priority from the
supplied magnitude tables. Link reads refer to an initialized record. -/
def Storage.OperationsSafe [OfNat R 0] [Max R] [Sub R] [Add P] [Mul P]
    (state : Storage R P Q RNG n) (sizes : QueueSize state.queue) (good : R → Prop)
    (classify : R → R → R → GateState → GateState) (widen : R → P) (hop : P)
    (thresholds : R → R × R) : Prop :=
    let limits := thresholds (referenceMagnitude state.input)
    let bins := List.finRange (n / 2 - 1)
    let seeded := ((Fin.foldlM (n / 2 - 1)
      (fun _ bin => Storage.initializeBinWith classify 0 widen limits.1 limits.2 bin)
      PUnit.unit).run state).2
    seedSafe sizes good classify widen limits.1 limits.2 state.input state.draw bins state.work state.rng ∧
      drainSafe sizes good widen hop state.input (2 * (n / 2 - 1)) seeded.work

theorem analyzeWith_storage_safe [OfNat R 0] [Max R] [Sub R] [Add P] [Mul P]
    (classify : R → R → R → GateState → GateState) (widen : R → P) (hop : P)
    (thresholds : R → R × R) (state : Storage R P Q RNG n)
    (sizes : QueueSize state.queue) (mem : QueueMembership state.queue) (good : R → Prop)
    (current : ∀ bin, good (state.input.magnitude.get bin))
    (previous : ∀ bin, good (state.input.prevMagnitude.get bin))
    (empty : state.work.queue = state.queue.empty) (order : state.work.reverseOrder = [])
    (fresh : ∀ bin, state.work.computed.get bin = false) :
    state.OperationsSafe sizes good classify widen hop thresholds := by
  unfold Storage.OperationsSafe
  dsimp only
  rw [Storage.seed_run]
  let limits := thresholds (referenceMagnitude state.input)
  let bins := List.finRange (n / 2 - 1)
  let step := Storage.modelSeedStep classify widen limits.1 limits.2 state.input state.queue state.draw
  let work := ((bins.foldlM step state.work).run state.rng).1
  have ready : state.work.EntriesReady mem := fun entry present => by
    rw [empty] at present
    exact (mem.empty entry present).elim
  have recorded : state.work.Recorded := by simp [Work.Recorded, order, fresh]
  have seeded := seed_storage_safe sizes mem good classify widen limits.1 limits.2 state.input state.draw
    previous bins (List.nodup_finRange _) state.work state.rng recorded ready
    (fun bin _ => fresh bin) (by simp [empty, sizes.empty, order, bins])
  have balance := seed_size sizes classify widen limits.1 limits.2 state.input state.draw bins state.work state.rng
  change sizes.size work.queue + work.reverseOrder.length =
    sizes.size state.work.queue + state.work.reverseOrder.length + bins.length at balance
  simp only [empty, sizes.empty, order, List.length_nil, Nat.zero_add, bins, List.length_finRange] at balance
  have bound : sizes.size work.queue ≤ (n / 2 - 1) + work.reverseOrder.length := by omega
  exact ⟨seeded.1, drain_storage_safe sizes mem good widen hop state.input current _
    work seeded.2.1 seeded.2.2 bound⟩

end DSP.Resynthesis.PVDR
