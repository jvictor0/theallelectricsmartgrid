namespace DSP.Atomic

/-- An independently addressable atomic scalar. The Lean state actions describe
    its value in a sequential execution. A concurrent interpretation orders
    the individual loads and stores. -/
structure Cell (Value : Type) where
  value : Value

/-- A fixed-capacity column of independently addressable atomic scalars. -/
structure Buffer (Value : Type) (capacity : Nat) where
  values : Vector Value capacity

def load {Value : Type} : StateM (Cell Value) Value :=
  fun cell => (cell.value, cell)

def store {Value : Type} (value : Value) : StateM (Cell Value) PUnit :=
  fun _ => (⟨⟩, ⟨value⟩)

def loadAt {Value : Type} {capacity : Nat} (slot : Fin capacity) :
    StateM (Buffer Value capacity) Value :=
  fun buffer => (buffer.values.get slot, buffer)

def storeAt {Value : Type} {capacity : Nat} (slot : Fin capacity) (value : Value) :
    StateM (Buffer Value capacity) PUnit :=
  fun buffer => (⟨⟩, ⟨buffer.values.set slot.val value⟩)

@[simp] theorem load_run {Value : Type} (cell : Cell Value) :
    load.run cell = (cell.value, cell) := rfl

@[simp] theorem store_run {Value : Type} (cell : Cell Value) (value : Value) :
    (store value).run cell = (⟨⟩, ⟨value⟩) := rfl

@[simp] theorem loadAt_run {Value : Type} {capacity : Nat} (buffer : Buffer Value capacity)
    (slot : Fin capacity) : (loadAt slot).run buffer = (buffer.values.get slot, buffer) := rfl

@[simp] theorem storeAt_run {Value : Type} {capacity : Nat} (buffer : Buffer Value capacity)
    (slot : Fin capacity) (value : Value) :
    (storeAt slot value).run buffer = (⟨⟩, ⟨buffer.values.set slot.val value⟩) := rfl

end DSP.Atomic
