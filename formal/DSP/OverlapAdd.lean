import DSP.Channels.Gather
import DSP.Codegen.Index
import DSP.DelayBuffer.Quad
import DSP.FourierStorage

namespace DSP.OverlapAdd

open Codegen.Index

/-- Interleaved output with an independently advancing write clock. The extra
slots retain the phase reader's history. Frames are already windowed. -/
structure Ring (R : Type) (frame latency : Nat) where
  buffer : Vector R (frame + 2 * latency)
  index : Fin (frame + 2 * latency)

private def wrapOnce (value size : Nat) (bound : value < 2 * size) : Fin size :=
  if h : value < size then ⟨value, h⟩
  else ⟨subNat value size (by omega), by unfold subNat; omega⟩

private def advance {R : Type} [OfNat R 0] {frame latency : Nat}
    (storageFits : frame + 2 * latency < 2 ^ 63) : StateM (Ring R frame latency) PUnit := do
  let state ← get
  let retired := wrapOnce (addNat state.index.val frame (by have := state.index.isLt; omega))
    (frame + 2 * latency) (by unfold addNat; have := state.index.isLt; omega)
  let next := wrapOnce (addNat state.index.val 1 (by have := state.index.isLt; omega))
    (frame + 2 * latency) (by unfold addNat; have := state.index.isLt; omega)
  modify fun state => { state with buffer := state.buffer.set retired 0, index := next }

def read {R : Type} [OfNat R 0] {frame : Nat} : StateM (Ring R frame 0) R := do
  let state ← get
  let result := state.buffer.get state.index
  let next := if h : state.index.val < frame - 1 then
      addFin state.index.val 1 (frame + 2 * 0) (by omega)
    else ⟨0, by have := state.index.isLt; omega⟩
  modify fun state => { state with buffer := state.buffer.set state.index 0, index := next }
  pure result

/-- Split the frame into its two contiguous spans at the ring boundary.
The source can be borrowed from another field in the same state. -/
def writeWithM {S R : Type} {frame latency : Nat}
    (cursor : StateM S (Fin (frame + 2 * latency))) (sample : Fin frame → StateM S R)
    (mix : Fin (frame + 2 * latency) → R → StateM S PUnit) : StateM S PUnit := do
  let start ← cursor
  let remaining := subNat (frame + 2 * latency) start.val (by have := start.isLt; omega)
  let split := if remaining < frame then remaining else frame
  have splitFrame : split ≤ frame := by unfold split; split <;> omega
  have splitRing : split ≤ remaining := by unfold split; split <;> omega
  Fin.foldlM split (fun _ i => do
    have iBound := i.isLt
    let input : Fin frame := ⟨i.val, by omega⟩
    let index := addFin start.val i.val (frame + 2 * latency)
      (by unfold remaining at splitRing; unfold subNat at splitRing; have := start.isLt; omega)
    mix index (← sample input)) PUnit.unit
  let tail := subNat frame split splitFrame
  Fin.foldlM tail (fun _ i => do
    have iBound := i.isLt
    let input := addFin split i.val frame (by unfold tail subNat at iBound; omega)
    let index : Fin (frame + 2 * latency) := ⟨i.val, by unfold tail subNat at iBound; omega⟩
    mix index (← sample input)) PUnit.unit

def writeWith {S R : Type} {frame latency : Nat}
    (cursor : S → Fin (frame + 2 * latency)) (sample : S → Fin frame → R)
    (mix : Fin (frame + 2 * latency) → R → StateM S PUnit) : StateM S PUnit :=
  writeWithM (do pure (cursor (← get))) (fun i => do pure (sample (← get) i)) mix

def addSample {R : Type} [Add R] {frame latency : Nat} (index : Fin (frame + 2 * latency))
    (sample : R) : StateM (Ring R frame latency) PUnit :=
  modify fun state => { state with buffer := state.buffer.set index (state.buffer.get index + sample) }

def write {R : Type} [Add R] {frame latency : Nat}
    (samples : FourierStorage.Samples R frame) : StateM (Ring R frame latency) PUnit :=
  writeWith Ring.index (fun _ index => samples.table.get index) addSample

structure ClearInput (lanes : Nat) where
  channel : Fin lanes

def clearChannel {R : Type} {lanes frame latency : Nat} [Gather lanes R] [OfNat R 0]
    (input : ClearInput lanes) : StateM (Ring R frame latency) PUnit :=
  Fin.foldlM (frame + 2 * latency) (fun _ index => do
    let sample := (← get).buffer.get index
    let cleared : R := Gather.gather (lanes := lanes) fun lane => if lane.val == input.channel.val then 0 else sample
    modify fun state => { state with buffer := state.buffer.set index cleared }) PUnit.unit

structure PhaseInput (R : Type) where
  phaseModulation : R

/-- Match the evaluation order of the OLA's Catmull–Rom interpolation. -/
def interpolate {R : Type} [OfScientific R] [Neg R] [Add R] [Sub R] [Mul R]
    (y0 y1 y2 y3 fraction : R) : R :=
  let a0 := y0 * (-0.5) + y1 * 1.5 - y2 * 1.5 + y3 * 0.5
  let a1 := y0 - y1 * 2.5 + y2 * 2.0 - y3 * 0.5
  let a2 := y0 * (-0.5) + y2 * 0.5
  ((a0 * fraction + a1) * fraction + a2) * fraction + y1

/-- A phase reader has at least two retained samples on either side of its
nominal latency. The host admits finite offsets in ±(latency - 2). -/
def readPhase {R : Type} {lanes frame latency : Nat} [OfNat R 0] [OfScientific R]
    [Add R] [Sub R] [Mul R] [Neg R] [DelayMath R] [DelayBuffer.SampleIndex R]
    [DelayBuffer.SampleAges lanes R] [Gather lanes (R × R × R × R)]
    (margin : 2 ≤ latency) (storageFits : frame + 2 * latency < 2 ^ 63)
    (input : PhaseInput R) : StateM (Ring R frame latency) R := do
  let state ← get
  let capacity := frame + 2 * latency
  let (whole, fraction) := DelayBuffer.fractionalPosition
    (DelayBuffer.SampleIndex.ofWord (UInt64.ofNat latency) - input.phaseModulation)
  let ages := DelayBuffer.SampleAges.toAges (lanes := lanes) whole
  let (y0, y1, y2, y3) := Gather.gather fun lane =>
    let requested := (ages.lane lane).val
    let age := if requested < 2 * latency then requested else subNat (2 * latency) 2 (by omega)
    have ageBound : age < 2 * latency := by
      unfold age
      split
      · assumption
      · unfold subNat; omega
    have cursorBound := state.index.isLt
    let center : Fin capacity :=
      if h : age ≤ state.index.val then ⟨subNat state.index.val age h, by unfold subNat; omega⟩
      else
        let rest := subNat capacity age (by unfold capacity; omega)
        addFin state.index.val rest (frame + 2 * latency) (by unfold rest subNat capacity; omega)
    have centerBound := center.isLt
    let older : Fin capacity :=
      if h : 0 < center.val then ⟨subNat center.val 1 h, by unfold subNat; omega⟩
      else ⟨subNat capacity 1 (by unfold capacity; omega), by unfold subNat capacity; omega⟩
    let newer := wrapOnce (addNat center.val 1 (by omega)) capacity (by unfold addNat capacity; omega)
    let newest := wrapOnce (addNat center.val 2 (by omega)) capacity (by unfold addNat capacity; omega)
    (state.buffer.get older, state.buffer.get center, state.buffer.get newer, state.buffer.get newest)
  let result := interpolate y0 y1 y2 y3 fraction
  advance storageFits
  pure result

def readPlain {R : Type} [OfNat R 0] (_ : PUnit.{1}) : StateM (Ring R 16384 0) R :=
  read

def writePlain {R : Type} [Add R] (samples : FourierStorage.Samples R 16384) :
    StateM (Ring R 16384 0) PUnit :=
  write samples

def clearPlain {R : Type} {lanes : Nat} [Gather lanes R] [OfNat R 0] (input : ClearInput lanes) :
    StateM (Ring R 16384 0) PUnit :=
  clearChannel input

def readDelayed {R : Type} {lanes : Nat} [OfNat R 0] [OfScientific R]
    [Add R] [Sub R] [Mul R] [Neg R] [DelayMath R] [DelayBuffer.SampleIndex R]
    [DelayBuffer.SampleAges lanes R] [Gather lanes (R × R × R × R)] (input : PhaseInput R) :
    StateM (Ring R 16384 4096) R :=
  readPhase (lanes := lanes) (by decide) (by decide) input

def writeDelayed {R : Type} [Add R] (samples : FourierStorage.Samples R 16384) :
    StateM (Ring R 16384 4096) PUnit :=
  write samples

def clearDelayed {R : Type} {lanes : Nat} [Gather lanes R] [OfNat R 0] (input : ClearInput lanes) :
    StateM (Ring R 16384 4096) PUnit :=
  clearChannel input

def readPlainHost {R : Type} [OfNat R 0] (_ : PUnit.{1}) : StateM (Ring R 4096 0) R :=
  read

def writePlainHost {R : Type} [Add R] (samples : FourierStorage.Samples R 4096) :
    StateM (Ring R 4096 0) PUnit :=
  write samples

def clearPlainHost {R : Type} {lanes : Nat} [Gather lanes R] [OfNat R 0] (input : ClearInput lanes) :
    StateM (Ring R 4096 0) PUnit :=
  clearChannel input

def readDelayedHost {R : Type} {lanes : Nat} [OfNat R 0] [OfScientific R]
    [Add R] [Sub R] [Mul R] [Neg R] [DelayMath R] [DelayBuffer.SampleIndex R]
    [DelayBuffer.SampleAges lanes R] [Gather lanes (R × R × R × R)] (input : PhaseInput R) :
    StateM (Ring R 4096 1024) R :=
  readPhase (lanes := lanes) (by decide) (by decide) input

def writeDelayedHost {R : Type} [Add R] (samples : FourierStorage.Samples R 4096) :
    StateM (Ring R 4096 1024) PUnit :=
  write samples

def clearDelayedHost {R : Type} {lanes : Nat} [Gather lanes R] [OfNat R 0] (input : ClearInput lanes) :
    StateM (Ring R 4096 1024) PUnit :=
  clearChannel input

/- Small storage instantiations exercise wrap paths in native unit tests. -/
def readPlainSmall {R : Type} [OfNat R 0] (_ : PUnit.{1}) : StateM (Ring R 16 0) R :=
  read

def writePlainSmall {R : Type} [Add R] (samples : FourierStorage.Samples R 16) :
    StateM (Ring R 16 0) PUnit :=
  write samples

def clearPlainSmall {R : Type} {lanes : Nat} [Gather lanes R] [OfNat R 0] (input : ClearInput lanes) :
    StateM (Ring R 16 0) PUnit :=
  clearChannel input

def readDelayedSmall {R : Type} {lanes : Nat} [OfNat R 0] [OfScientific R]
    [Add R] [Sub R] [Mul R] [Neg R] [DelayMath R] [DelayBuffer.SampleIndex R]
    [DelayBuffer.SampleAges lanes R] [Gather lanes (R × R × R × R)] (input : PhaseInput R) :
    StateM (Ring R 32 8) R :=
  readPhase (lanes := lanes) (by decide) (by decide) input

def writeDelayedSmall {R : Type} [Add R] (samples : FourierStorage.Samples R 32) :
    StateM (Ring R 32 8) PUnit :=
  write samples

def clearDelayedSmall {R : Type} {lanes : Nat} [Gather lanes R] [OfNat R 0] (input : ClearInput lanes) :
    StateM (Ring R 32 8) PUnit :=
  clearChannel input

end DSP.OverlapAdd
