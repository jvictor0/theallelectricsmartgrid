namespace DSP

/-- Run at most `fuel` steps. A `done` step returns its value immediately. -/
def foldUntil {A : Type} : Nat → (A → ForInStep A) → A → A
  | 0, _, initial => initial
  | fuel + 1, step, initial =>
    match step initial with
    | .done result => result
    | .yield result => foldUntil fuel step result

def foldUntilM {M : Type → Type} {A : Type} [Monad M] :
    Nat → (A → M (ForInStep A)) → A → M A
  | 0, _, initial => pure initial
  | fuel + 1, step, initial => do
    match ← step initial with
    | .done result => pure result
    | .yield result => foldUntilM fuel step result

/-- A Boolean table that fits in one native word is nonempty if any of its bits is set. -/
def anyFlag {n : Nat} (flags : Fin n → Bool) (_ : n ≤ 64) : Bool :=
  Fin.foldl n (fun any i => any || flags i) false

/-- Replace one flag in a Boolean table that fits in one native word. -/
def setFlag {n : Nat} (flags : Fin n → Bool) (index : Fin n) (value : Bool) (_ : n ≤ 64) :
    Fin n → Bool :=
  fun i => if i = index then value else flags i

/-- A sequential read can establish that its first attempt succeeds. The
native reader can retry the same action when a publication intervenes. -/
def retryRead {S A : Type} (attempt : StateM S (Option A)) (state : S)
    (accepted : ((attempt.run state).1).isSome) : A × S :=
  let result := attempt.run state
  (result.1.get accepted, result.2)

end DSP
