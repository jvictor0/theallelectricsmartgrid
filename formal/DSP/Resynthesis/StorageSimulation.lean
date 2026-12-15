import Batteries.Data.Fin.Fold
import DSP.Codegen.Control

namespace DSP.Resynthesis

variable {S T A B : Type} {embed : T → S}

/-- Running the borrowed action agrees with running the standalone action and
reinstalling its resulting state. -/
def StorageRun (embed : T → S) (borrowed : StateM S A) (standalone : StateM T A) : Prop :=
  ∀ state, borrowed.run (embed state) = ((standalone.run state).1, embed (standalone.run state).2)

namespace StorageRun

theorem runBind (action : StateM S A) (next : A → StateM S B) (state : S) :
    (action >>= next).run state = (next (action.run state).1).run (action.run state).2 := rfl

theorem runPure (value : A) (state : S) : (Pure.pure value : StateM S A).run state = (value, state) := rfl

theorem pure (value : A) :
    StorageRun embed (Pure.pure value) (Pure.pure value) := fun _ => rfl

theorem bind {left : StateM S A} {right : StateM T A}
    {nextLeft : A → StateM S B} {nextRight : A → StateM T B}
    (first : StorageRun embed left right)
    (next : ∀ value, StorageRun embed (nextLeft value) (nextRight value)) :
    StorageRun embed (left >>= nextLeft) (right >>= nextRight) := by
  intro state
  change (nextLeft (left.run (embed state)).1).run (left.run (embed state)).2 = _
  rw [first state]
  exact next _ _

theorem finFold {n : Nat} {left : A → Fin n → StateM S A}
    {right : A → Fin n → StateM T A}
    (step : ∀ acc i, StorageRun embed (left acc i) (right acc i)) (initial : A) :
    StorageRun embed (Fin.foldlM n left initial) (Fin.foldlM n right initial) := by
  induction n generalizing initial with
  | zero => simpa only [Fin.foldlM_zero] using (pure (embed := embed) initial)
  | succ n ih =>
    rw [Fin.foldlM_succ, Fin.foldlM_succ]
    exact bind (step initial 0) (fun acc => ih (fun value i => step value i.succ) acc)

theorem foldUntil {left : A → StateM S (ForInStep A)}
    {right : A → StateM T (ForInStep A)}
    (step : ∀ acc, StorageRun embed (left acc) (right acc)) (fuel : Nat) (initial : A) :
    StorageRun embed (foldUntilM fuel left initial) (foldUntilM fuel right initial) := by
  induction fuel generalizing initial with
  | zero => exact pure initial
  | succ fuel ih =>
    apply bind (step initial)
    intro stop
    cases stop with
    | done value => exact pure value
    | yield value => exact ih value

end StorageRun

/-- Two state actions return the same result and preserve a representation relation. -/
def RelatedRun (related : S → T → Prop) (left : StateM S A) (right : StateM T A) : Prop :=
  ∀ s t, related s t →
    (left.run s).1 = (right.run t).1 ∧ related (left.run s).2 (right.run t).2

namespace RelatedRun

variable {related : S → T → Prop}

theorem pure (value : A) : RelatedRun related (Pure.pure value) (Pure.pure value) :=
  fun _ _ h => ⟨rfl, h⟩

theorem bind {left : StateM S A} {right : StateM T A}
    {leftNext : A → StateM S B} {rightNext : A → StateM T B}
    (step : RelatedRun related left right)
    (next : ∀ v, RelatedRun related (leftNext v) (rightNext v)) :
    RelatedRun related (left >>= leftNext) (right >>= rightNext) := by
  intro s t h
  obtain ⟨value, state⟩ := step s t h
  rw [StorageRun.runBind, StorageRun.runBind, value]
  exact next _ _ _ state

theorem finFold {n : Nat} {left : A → Fin n → StateM S A} {right : A → Fin n → StateM T A}
    (step : ∀ acc i, RelatedRun related (left acc i) (right acc i)) (initial : A) :
    RelatedRun related (Fin.foldlM n left initial) (Fin.foldlM n right initial) := by
  induction n generalizing initial with
  | zero => simpa only [Fin.foldlM_zero] using pure (related := related) initial
  | succ n ih =>
    rw [Fin.foldlM_succ, Fin.foldlM_succ]
    exact bind (step initial 0) (fun acc => ih (fun value i => step value i.succ) acc)

theorem foldUntil {left : A → StateM S (ForInStep A)} {right : A → StateM T (ForInStep A)}
    (step : ∀ acc, RelatedRun related (left acc) (right acc)) (fuel : Nat) (initial : A) :
    RelatedRun related (foldUntilM fuel left initial) (foldUntilM fuel right initial) := by
  induction fuel generalizing initial with
  | zero => exact pure initial
  | succ fuel ih =>
    apply bind (step initial)
    intro stop
    cases stop with
    | done value => exact pure value
    | yield value => exact ih value

end RelatedRun

/-- The action preserves the part of its state exposed by the observation. -/
def Preserves {S V A : Type} (observe : S → V) (action : StateM S A) : Prop :=
  ∀ state, observe (action.run state).2 = observe state

namespace Preserves

variable {S V A B : Type} {observe : S → V}

theorem pure (value : A) : Preserves observe (Pure.pure value) := fun _ => rfl

theorem bind {action : StateM S A} {next : A → StateM S B}
    (first : Preserves observe action) (rest : ∀ a, Preserves observe (next a)) :
    Preserves observe (action >>= next) := by
  intro state
  rw [StorageRun.runBind, rest, first]

theorem finFold {n : Nat} {step : A → Fin n → StateM S A}
    (each : ∀ acc i, Preserves observe (step acc i)) (initial : A) :
    Preserves observe (Fin.foldlM n step initial) := by
  induction n generalizing initial with
  | zero => simpa only [Fin.foldlM_zero] using pure (observe := observe) initial
  | succ n ih =>
    rw [Fin.foldlM_succ]
    exact bind (each initial 0) (fun acc => ih (fun a i => each a i.succ) acc)

theorem foldUntil {step : A → StateM S (ForInStep A)}
    (each : ∀ acc, Preserves observe (step acc)) (fuel : Nat) (initial : A) :
    Preserves observe (foldUntilM fuel step initial) := by
  induction fuel generalizing initial with
  | zero => exact pure initial
  | succ fuel ih =>
    apply bind (each initial)
    intro result
    cases result with
    | done value => exact pure value
    | yield value => exact ih value

end Preserves

end DSP.Resynthesis
