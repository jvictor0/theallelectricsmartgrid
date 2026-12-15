import PhaseTime.InverseCodegen

namespace PhaseTime.InverseRuntime

open DSP.Codegen

private theorem runBind {S A B : Type} (action : StateM S A) (next : A → StateM S B) (s : S) :
    (action >>= next).run s = (next (action.run s).1).run (action.run s).2 := rfl

private theorem runIf {S A : Type} (p : Prop) [Decidable p] (yes no : StateM S A) (s : S) :
    (if p then yes else no).run s = if p then yes.run s else no.run s := by
  split <;> rfl

private theorem runMap {S A B : Type} (f : A → B) (action : StateM S A) (s : S) :
    (f <$> action).run s = (f (action.run s).1, (action.run s).2) := rfl

private theorem readSeed_unchanged {n : Nat} (s : AtomicPayload n) :
    (AtomicState.readSeed.run s).2 = s := by
  unfold AtomicState.readSeed
  simp only [runBind, runIf]
  split <;> rfl

private theorem loadAtomicInterval_unchanged {n : Nat} (index : Int) (origin query missing : Float)
    (decode : Float → Float32 → Option Float) (positive : 0 < n) (fits : n ≤ 2 ^ 52)
    (s : AtomicState n) :
    (letI := AtomicState.access positive fits missing
     (loadIntervalM index origin query decode).run s).2 = s := by
  let raw := AtomicState.access positive fits missing
  have cut : ((raw.cut index).run s).2 = s := rfl
  have seed : (raw.seed.run s).2 = s := by
    change { s with payload := (AtomicState.readSeed.run s.payload).2 } = s
    rw [readSeed_unchanged]
  unfold loadIntervalM
  simp only [runBind, cut, runIf]
  split
  · rfl
  · rw [seed]
    rfl

/-- The payload read only loads fields, even on an empty or undecodable snapshot. -/
theorem readAtomicFloorPayloadM_unchanged {n : Nat} (input : ReadInput)
    (range : Index.FloatFits input.phase.floor)
    (positive : 0 < n) (fits : n ≤ 2 ^ 52) (s : AtomicState n) :
    ((readAtomicFloorPayloadM input range positive fits).run s).2 = s := by
  let raw := AtomicState.access positive fits input.missing
  have frontier : (raw.frontier.run s).2 = s := rfl
  have base : ∀ i, ((raw.base i).run s).2 = s := fun _ => rfl
  unfold readAtomicFloorPayloadM readFloorM readPayloadUsingM
  simp only [runMap, runBind, frontier, runIf]
  split
  · rfl
  · rw [base]
    split
    · rw [runBind, loadAtomicInterval_unchanged]
      rfl
    · rfl

theorem readAtomicPayloadM_unchanged {n : Nat} (input : ReadInput) (range : PhaseInGrid input.phase)
    (positive : 0 < n) (fits : n ≤ 2 ^ 52) (s : AtomicState n) :
    ((readAtomicPayloadM input range positive fits).run s).2 = s :=
  readAtomicFloorPayloadM_unchanged input range.floorFits positive fits s

/-- A single-state read of an even published revision accepts the snapshot and
    leaves the state unchanged. -/
theorem readAtomicFloor_committed {n : Nat} (input : ReadInput) (s : AtomicState n)
    (range : Index.FloatFits input.phase.floor) (positive : 0 < n) (fits : n ≤ 2 ^ 52)
    (even : s.payload.revision.value &&& 1 = 0) :
    (readAtomicFloor input s range positive fits).1.isSome ∧
      (readAtomicFloor input s range positive fits).2 = s := by
  have load (t : AtomicState n) : AtomicState.loadRevision t = (t.payload.revision.value, t) := rfl
  change ((checkedReadM AtomicState.loadRevision (readAtomicFloorPayloadM input range positive fits)) s).1.isSome = true ∧ _
  have readOnly : ((readAtomicFloorPayloadM input range positive fits) s).2 = s :=
    readAtomicFloorPayloadM_unchanged input range positive fits s
  obtain ⟨value, payload⟩ : ∃ value, readAtomicFloorPayloadM input range positive fits s = (value, s) :=
    ⟨_, Prod.ext rfl readOnly⟩
  simp [readAtomicFloor, checkedReadM, Bind.bind, StateT.bind, Pure.pure, StateT.pure, StateT.run, load, even, payload]

theorem readAtomicFloat_committed {n : Nat} (input : ReadInput) (s : AtomicState n)
    (range : PhaseInGrid input.phase) (positive : 0 < n) (fits : n ≤ 2 ^ 52)
    (even : s.payload.revision.value &&& 1 = 0) :
    (readAtomicFloat input s range positive fits).1.isSome ∧
      (readAtomicFloat input s range positive fits).2 = s :=
  readAtomicFloor_committed input s range.floorFits positive fits even

end PhaseTime.InverseRuntime
