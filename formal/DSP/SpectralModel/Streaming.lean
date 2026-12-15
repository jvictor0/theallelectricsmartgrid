import DSP.SpectralModel.Synthesis
import DSP.OverlapAdd
import DSP.Processor

namespace DSP.SpectralModel

open Codegen.Index

structure Clock (ratio : Nat) where
  hostIndex : Fin 4096
  subSample : Fin ratio

private def nextHostIndex (index : Fin 4096) : Fin 4096 :=
  if h : index.val < 4095 then addFin index.val 1 4096 (by omega) else 0

private def isHop (index : Fin 4096) : Bool :=
  modNat index.val 1024 (by decide) == 0

def willAnalyze {ratio : Nat} (clock : Clock ratio) : Bool :=
  clock.subSample.val == ratio - 1 && isHop (nextHostIndex clock.hostIndex)

structure Capture (ratio : Nat) where
  clock : Clock ratio
  history : Vector Float32 4096

structure CaptureInput where
  filtered : Float32

/-- Return a frame event after appending the last decimated sample of the hop. -/
def captureHost {ratio : Nat} (input : CaptureInput) : StateM (Capture ratio) Bool := do
  let clock := (← get).clock
  if h : clock.subSample.val < ratio - 1 then
    modify fun state =>
      { state with clock := { clock with subSample := addFin clock.subSample.val 1 ratio (by omega) } }
    pure false
  else
    let next := nextHostIndex clock.hostIndex
    modify fun state =>
      { state with clock := ⟨next, ⟨0, Nat.zero_lt_of_lt clock.subSample.isLt⟩⟩
                   history := state.history.set clock.hostIndex input.filtered }
    pure (isHop next)

theorem captureHost_ready {ratio : Nat} (input : CaptureInput) (state : Capture ratio) :
    ((captureHost input).run state).1 = willAnalyze state.clock := by
  have inRange := state.clock.subSample.isLt
  have step : ((captureHost input).run state).1 =
      (if state.clock.subSample.val < ratio - 1 then false else isHop (nextHostIndex state.clock.hostIndex)) := by
    have getState (next : Capture ratio → StateM (Capture ratio) Bool) :
        ((get >>= next).run state) = (next state).run state := rfl
    unfold captureHost
    rw [getState]
    by_cases early : state.clock.subSample.val < ratio - 1
    · rw [dif_pos early, if_pos early]
      rfl
    · rw [dif_neg early, if_neg early]
      rfl
  rw [step]
  unfold willAnalyze
  by_cases early : state.clock.subSample.val < ratio - 1
  · have different : state.clock.subSample.val ≠ ratio - 1 := by omega
    simp [early, different]
  · have last : state.clock.subSample.val = ratio - 1 := by omega
    simp [last]

structure OwnedStream (R : Type) (ratio : Nat) where
  capture : Capture ratio
  machine : PartialMachine R (4096 * ratio)
  ola : OverlapAdd.Ring R (4096 * ratio) 0

def writeWindow {S : Type} (start : Fin 4096)
    (read : S → Fin 4096 → Fin 4096 → Float32)
    (write : Fin 4096 → Float32 → StateM S PUnit) : StateM S PUnit :=
  Fin.foldlM 4096 (fun _ sample => do
    have a := start.isLt
    have b := sample.isLt
    let offset := addNat start.val sample.val (by omega)
    let index : Fin 4096 := if h : offset < 4096 then ⟨offset, h⟩
      else ⟨subNat offset 4096 (by omega), by unfold subNat offset addNat; omega⟩
    let value ← DSP.readState fun state => read state index sample
    write sample value) PUnit.unit

def synthesizeOwned {R : Type} {ratio : Nat} [GatherScalars 4 R Float32] [OfNat R 0] [Add R] [Mul R]
    [Neg R] [OfScientific R] [FourierStorage.Transform Float32 4096 4096]
    [FourierStorage.Transform R 4096 (4096 * ratio)] (window : Vector Float32 4096)
    (kernel : HannTable) (binLogs : ResidualBinLogTable) (input : HopInput) :
    StateM (OwnedStream R ratio) PUnit := do
  let start ← DSP.readState fun state => state.capture.clock.hostIndex
  writeWindow start (fun state index sample => state.capture.history.get index * window.get sample)
    fun sample value => DSP.focus OwnedStream.machine (fun s machine => {s with machine}) <|
      DSP.focus PartialMachine.model (fun s model => {s with model}) <|
        DSP.focus Model.extraction (fun s extraction => {s with extraction}) <|
          DSP.focus Extraction.transform (fun s transform => {s with transform}) <|
            DSP.focus FourierStorage.Forward.input (fun s input => {s with input})
              (FourierStorage.OwnedSamples.put sample value)
  DSP.focus OwnedStream.machine (fun s machine => {s with machine}) do
    DSP.focus PartialMachine.model (fun s model => {s with model}) do
      DSP.focus Model.extraction (fun s extraction => {s with extraction}) <|
        DSP.focus Extraction.transform (fun s transform => {s with transform}) FourierStorage.forward
      analyzePartial kernel binLogs input.model
    renderOwned kernel binLogs input.synthesis
    DSP.focus PartialMachine.transform (fun s transform => {s with transform}) FourierStorage.inverse
  OverlapAdd.writeWithM (DSP.readState fun s => s.ola.index)
    (fun index => DSP.readState fun s => s.machine.transform.output.at index)
    (fun index value => DSP.focus OwnedStream.ola (fun s ola => {s with ola}) (OverlapAdd.addSample index value))

end DSP.SpectralModel
