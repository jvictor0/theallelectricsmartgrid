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
  simpa only [Storage.analyzeWith, StorageRun.runBind, Storage.peak_run, Storage.seed_run,
    Storage.drain_run, limits, bins, step, seeded] using drained

end DSP.Resynthesis.PVDR
