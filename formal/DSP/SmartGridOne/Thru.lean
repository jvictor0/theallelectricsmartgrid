import DSP.Codegen.Index
import DSP.SmartGridOne.Module

namespace SmartGridOne.Thru

structure ProcessorInput (R : Type := Float32) where
  channels : BorrowedInput (Fin 4 → R)
  available : Bool
  channel : Int

structure Input (R : Type := Float32) where
  signal : ProcessorInput R

structure State where
  processor : PUnit

/-- An unassigned voice is silent. Channel selection is saved as a signed pad index. -/
def readChannel {R : Type} [OfNat R 0] (input : ProcessorInput R) : R :=
  if input.available then
    if h : 0 ≤ input.channel ∧ input.channel < 4 then
      input.channels.value ⟨DSP.Codegen.Index.toNat input.channel h.1, by
        unfold DSP.Codegen.Index.toNat
        omega⟩
    else 0
  else 0

instance {R : Type} [OfNat R 0] : DSP.StatefulProcessor PUnit (ProcessorInput R) R :=
  ⟨fun input => pure (readChannel input)⟩

instance {R : Type} : Module PUnit State (Input R) PUnit PUnit (ProcessorInput R) R where
  Valid _ _ := True
  getProc := State.processor
  putProc := fun s processor => {s with processor}
  procInput := Input.signal
  makeSpec _ _ _ := pure ⟨⟩

def sampleWith {R : Type} [OfNat R 0] (input : Input R) : R :=
  (runModule (S := State) (PUnit.unit : PUnit) input trivial ⟨PUnit.unit⟩).1

def sample (input : Input) : Float32 := sampleWith input

end SmartGridOne.Thru
