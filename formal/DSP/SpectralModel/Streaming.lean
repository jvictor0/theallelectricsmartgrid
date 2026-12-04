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

structure Stream (R : Type) (ratio : Nat) where
  capture : Capture ratio
  hann : Vector Float32 4096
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
    write sample (read (← get) index sample)) PUnit.unit

private def windowed {R : Type} {ratio : Nat} (start : Fin 4096) : StateM (Stream R ratio) PUnit :=
  writeWindow start (fun state index sample => state.capture.history.get index * state.hann.get sample)
    fun sample value => modify fun state =>
      let transform := state.machine.model.extraction.transform
      let input := { transform.input with table := transform.input.table.set sample value }
      let extraction := { state.machine.model.extraction with transform := { transform with input } }
      { state with machine := { state.machine with model := { state.machine.model with extraction } } }

/-- Write a complete hop to the ring at the current engine sample. The frame
stays in the native IFFT output storage throughout the overlap-add loops. -/
def synthesize {R : Type} {ratio : Nat} [GatherScalars 4 R Float32] [OfNat R 0] [Add R] [Mul R]
    [Neg R] [OfScientific R] [FourierStorage.Transform Float32 4096 4096]
    [FourierStorage.Transform R 4096 (4096 * ratio)]
    (input : HopInput) : StateM (Stream R ratio) PUnit := do
  windowed (← get).capture.clock.hostIndex
  DSP.focus Stream.machine (fun state machine => { state with machine }) do
    DSP.focus PartialMachine.model (fun state model => { state with model }) <|
      DSP.focus Model.extraction (fun state extraction => { state with extraction }) <|
        DSP.focus Extraction.transform (fun state transform => { state with transform }) FourierStorage.fft
    hop input
    DSP.focus PartialMachine.transform (fun state transform => { state with transform }) FourierStorage.ifft
  OverlapAdd.writeWith (fun state => state.ola.index)
    (fun state index => state.machine.transform.output.table.get index)
    (fun index value =>
      DSP.focus Stream.ola (fun state ola => { state with ola }) (OverlapAdd.addSample index value))

instance {R : Type} {ratio : Nat} [GatherScalars 4 R Float32] [OfNat R 0] [Add R] [Mul R]
    [Neg R] [OfScientific R] [FourierStorage.Transform Float32 4096 4096]
    [FourierStorage.Transform R 4096 (4096 * ratio)] : StatefulProcessor (Stream R ratio) HopInput PUnit :=
  ⟨synthesize⟩

def willAnalyze4 (clock : Clock 4) : Bool := willAnalyze clock
def willAnalyze1 (clock : Clock 1) : Bool := willAnalyze clock
def capture4 (input : CaptureInput) : StateM (Capture 4) Bool := captureHost input
def capture1 (input : CaptureInput) : StateM (Capture 1) Bool := captureHost input

def frame4 {R : Type} [GatherScalars 4 R Float32] [OfNat R 0] [Add R] [Mul R]
    [Neg R] [OfScientific R] [FourierStorage.Transform Float32 4096 4096]
    [FourierStorage.Transform R 4096 16384]
    (input : HopInput) : StateM (Stream R 4) PUnit :=
  StatefulProcessor.process input

def frame1 {R : Type} [GatherScalars 4 R Float32] [OfNat R 0] [Add R] [Mul R]
    [Neg R] [OfScientific R] [FourierStorage.Transform Float32 4096 4096]
    [FourierStorage.Transform R 4096 4096]
    (input : HopInput) : StateM (Stream R 1) PUnit :=
  StatefulProcessor.process input

end DSP.SpectralModel
