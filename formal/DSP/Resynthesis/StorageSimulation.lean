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
end DSP.Resynthesis
