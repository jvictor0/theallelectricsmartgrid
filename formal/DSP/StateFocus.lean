namespace DSP

/-- Run an action on a child of the state. The common emitter recognizes
matching structure projections and updates as a borrow of that field. -/
def focus {S T A : Type} (getChild : S → T) (setChild : S → T → S)
    (action : StateM T A) : StateM S A :=
  modifyGet fun parent =>
    let (result, child) := action.run (getChild parent)
    (result, setChild parent child)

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
