import DSP.Processor
import DSP.StateFocus
import DSP.SmartGridOne.EncoderIds
import DSP.UnitPhase

namespace SmartGridOne

/-- A continuous encoder value in the closed unit interval in each active lane. -/
abbrev KnobValue (R : Type) [DSP.UnitPhaseBounds R] :=
  { value : R // DSP.UnitPhaseBounds.contains value }

/-- Selecting a lane preserves the packed knob's normalization proof. -/
def KnobValue.lane {n : Nat} {R : Type} [DSP.UnitPhaseBounds R]
    (knob : KnobValue (Fin n → R)) (i : Fin n) : KnobValue R :=
  ⟨knob.val i, knob.property i⟩

/-- Continuous controls are normalized except for IDs decoded into signed values by the cache. -/
abbrev EncoderValue (R : Type) [DSP.UnitPhaseBounds R] (id : EncoderId) :=
  { value : R // (¬ id.isBipolar → DSP.UnitPhaseBounds.contains value) ∧
    (id.isBipolar → DSP.UnitPhaseBounds.containsSigned value) }

/-- The native input borrows the current engine sample's cache. -/
structure Encoders (R : Type) [DSP.UnitPhaseBounds R] where
  getValue : (id : EncoderId) → EncoderValue R id

/-- Read-only input storage borrowed for one module invocation. -/
structure BorrowedInput (A : Type) where
  value : A

/-- Use an existing state action as a read of somebody else's storage. -/
def BorrowedInput.observe {S A : Type} (input : BorrowedInput S)
    (read : (state : S) → state = input.value → A × S)
    (_ : (read input.value rfl).2 = input.value) : A :=
  (read input.value rfl).1

def Encoders.getNormalized {R : Type} [DSP.UnitPhaseBounds R] (encoders : Encoders R)
    (id : EncoderId) (normalized : ¬ id.isBipolar := by decide) : KnobValue R :=
  let value := encoders.getValue id
  ⟨value.val, value.property.1 normalized⟩

/-- The generated family has a finite index. Decide its domain once at elaboration. -/
def Encoders.getIndexed {n : Nat} {R : Type} [DSP.UnitPhaseBounds R] (encoders : Encoders R)
    (family : Fin n → EncoderId) (index : Fin n) (normalized : ∀ i, ¬ (family i).isBipolar := by decide) :
    KnobValue R :=
  encoders.getNormalized (family index) (normalized index)

abbrev Switches (lanes : Nat) := (id : SwitchId) → Fin lanes → Fin id.positions

class Module (E S I : Type) (PS Spec PI O : outParam Type) where
  Valid : E → I → Prop
  getProc : S → PS
  putProc : S → PS → S
  procInput : I → PI
  makeSpec : (encoders : E) → (input : I) → Valid encoders input → StateM S Spec

/-- Some kernels need a range on the installed coefficients, input and actual
processor state. The proof is supplied at the native entry and erased. -/
class ModuleProcessor (S I O : Type) where
  Valid : I → S → Prop
  process : (input : I) → (state : S) → Valid input state → O × S

instance (priority := low) {S I O : Type} [DSP.StatefulProcessor S I O] : ModuleProcessor S I O where
  Valid _ _ := True
  process input state _ := (DSP.StatefulProcessor.process input).run state

def Module.runValid {E S I PS Spec PI O : Type}
    [m : Module E S I PS Spec PI O]
    [DSP.SetsCoefficients PS Spec] [p : ModuleProcessor PS PI O]
    (encoders : E) (input : I) (valid : m.Valid encoders input) (state : S) : Prop :=
  let (spec, next) := (m.makeSpec encoders input valid).run state
  p.Valid (m.procInput input) (DSP.Processor.install spec (m.getProc next))

def runModule {E S I PS Spec PI O : Type}
    [m : Module E S I PS Spec PI O]
    [DSP.SetsCoefficients PS Spec] [p : ModuleProcessor PS PI O]
    (encoders : E) (input : I) (valid : m.Valid encoders input) (state : S)
    (bounds : Module.runValid encoders input valid state := by trivial) : O × S :=
  let prepared := (m.makeSpec encoders input valid).run state
  DSP.focusWith m.getProc m.putProc
    (fun child proof => p.process (m.procInput input) (DSP.Processor.install prepared.1 child) proof)
    prepared.2 bounds

/-- Give a processor whose kernel accepts inline settings a numerical tuning
state. Its processing instance receives the live input separately. -/
structure Configured (Core Spec : Type) where
  core : Core
  spec : Spec

instance {Core Spec : Type} : DSP.SetsCoefficients (Configured Core Spec) Spec :=
  ⟨fun spec => modify fun state => {state with spec}⟩

instance : DSP.SetsCoefficients PUnit PUnit := ⟨fun _ => pure ⟨⟩⟩

end SmartGridOne
