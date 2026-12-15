namespace DSP

/-- Read a projection without materializing the state that owns it. -/
def readState {S A : Type} (observe : S → A) : StateM S A :=
  modifyGet fun state => (observe state, state)

/-- Run an action on a child of the state. The common emitter recognizes
matching structure projections and updates as a borrow of that field. -/
def focus {S T A : Type} (getChild : S → T) (setChild : S → T → S)
    (action : StateM T A) : StateM S A :=
  modifyGet fun parent =>
    let (result, child) := action.run (getChild parent)
    (result, setChild parent child)

/-- Use a sibling field as read-only input while updating another field. -/
def focusWithRead {S T I : Type} (getChild : S → T) (setChild : S → T → S)
    (readInput : S → I) (action : I → StateM T PUnit) : StateM S PUnit :=
  fun state => focus getChild setChild (action (readInput state)) state

/-- Borrow a child whose type is indexed by a read-only sibling, such as a
curve cache indexed by its startup endpoints. -/
def focusIndexed {S I A : Type} {Child : I → Type} (index : S → I)
    (getChild : (s : S) → Child (index s)) (setChild : (s : S) → Child (index s) → S)
    (action : (i : I) → StateM (Child i) A) : StateM S A := fun s =>
  let (output, child) := (action (index s)).run (getChild s)
  (output, setChild s child)

def focusElement {T A : Type} {n : Nat} (index : Fin n) (action : StateM T A) : StateM (Vector T n) A :=
  modifyGet fun parent =>
    let (result, child) := action.run (parent.get index)
    (result, parent.set index child)

def focusFunctionElement {T A : Type} {n : Nat} (index : Fin n) (action : StateM T A) : StateM (Fin n → T) A :=
  modifyGet fun parent =>
    let (result, child) := action.run (parent index)
    (result, fun i => if i = index then child else parent i)

/-- Focus a child transition whose precondition depends on the selected child. -/
def focusWith {S T A : Type} {Pre : T → Prop}
    (getChild : S → T) (setChild : S → T → S)
    (action : (child : T) → Pre child → A × T)
    (parent : S) (proof : Pre (getChild parent)) : A × S :=
  let result := action (getChild parent) proof
  (result.1, setChild parent result.2)

/-- Fixed heterogeneous storage for a sequence of statically sized children. -/
def SizedFields (F : Nat → Type) : List Nat → Type
  | [] => PUnit
  | size :: rest => F size × SizedFields F rest

end DSP
