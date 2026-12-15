import DSP.Channels.Gather
import DSP.AdaptiveWaveTable
import DSP.DelayBuffer.Quad
import DSP.FourierStorage
import DSP.StateFocus

namespace DSP.Tests.PackedStorage

structure Object (R : Type) where
  samples : Vector R 1024

structure GatherState (R : Type) where
  table : Fin 25 → Object R
  indexed : Vector (Object R) 25

structure GatherInput (R : Type) (lanes : Nat) where
  level : Fin lanes → Fin 25
  sample : Fin lanes → Fin 1024
  selectedLane : Fin lanes
  age : R

structure GatherOutput (R : Type) (lanes : Nat) where
  fromFunction : R
  fromVector : R
  broadcast : R
  ages : DelayBuffer.PackedAges lanes

def gatherObjects {R : Type} {lanes : Nat} [Gather lanes R] [BroadcastLane lanes R]
    [DelayBuffer.SampleAges lanes R] (input : GatherInput R lanes) :
    StateM (GatherState R) (GatherOutput R lanes) := do
  let state ← get
  let fromFunction := Gather.gather fun lane =>
    (state.table (input.level lane)).samples.get (input.sample lane)
  let fromVector := Gather.gather fun lane =>
    (state.indexed.get (input.level lane)).samples.get (input.sample lane)
  return ⟨fromFunction, fromVector, BroadcastLane.lane fromFunction input.selectedLane,
    DelayBuffer.SampleAges.toAges (lanes := lanes) input.age⟩

structure GuardedSources (R : Type) where
  samples : Fin 3 → R

structure GuardedInput (R : Type) where
  enabled : Fin 3 → Bool
  positive : Fin 3 → R
  negative : Fin 3 → R

structure GuardedState (R : Type) where
  retained : R

def gatherRetainingSource {R : Type} [Gather 3 R] (input : GuardedInput R) :
    StateM (GuardedState R) R := do
  let reads : GuardedSources R :=
    ⟨fun lane => if input.enabled lane then input.positive lane else input.negative lane⟩
  modify fun _ => ⟨reads.samples 0⟩
  pure (Gather.gather reads.samples)

structure SnapshotState where
  values : Fin 2 → Float32

structure SnapshotInput where
  index : Fin 2
  replacement : Float32

def replaceAfterRead (input : SnapshotInput) : StateM SnapshotState Float32 := do
  let before := (← get).values input.index
  modify fun _ => ⟨fun _ => input.replacement⟩
  return before

structure TransformInput (R : Type) (m : Nat) where
  inverse : Bool
  dcAdjustment : R
  adjustedSample : Fin m
  sampleAdjustment : R

structure TransformState (R : Type) (n m : Nat) where
  ports : FourierStorage.View R n m

def transform {R : Type} {m : Nat} [Add R] [FourierStorage.Transform R 1024 m]
    (input : TransformInput R m) : StateM (TransformState R 1024 m) PUnit :=
  focus TransformState.ports (fun state ports => { state with ports }) do
    if input.inverse then
      modify fun ports =>
        let real := ports.synthesis.real.set 0
          (ports.synthesis.real.get 0 + input.dcAdjustment) (by decide)
        { ports with synthesis := { ports.synthesis with real } }
      FourierStorage.ifft
      modify fun ports =>
        let table := ports.output.table.set input.adjustedSample.val
          (ports.output.table.get input.adjustedSample + input.sampleAdjustment) input.adjustedSample.isLt
        { ports with output := ⟨table⟩ }
    else
      FourierStorage.fft

def sameGrid {R : Type} [Add R] [FourierStorage.Transform R 1024 1024]
    (input : TransformInput R 1024) : StateM (TransformState R 1024 1024) PUnit := transform input

def expandedGrid {R : Type} [Add R] [FourierStorage.Transform R 1024 2048]
    (input : TransformInput R 2048) : StateM (TransformState R 1024 2048) PUnit := transform input

structure WavetableInput (lanes : Nat) where
  levels : PackedIndex lanes 25
  samples : PackedIndex lanes 1024

structure WavetableState (R : Type) (lanes : Nat) [OfNat R 0] where
  banks : Fin lanes → AdaptiveWaveTable.Bank R

def gatherWavetable {R : Type} {lanes : Nat} [LaneOps R] [ReadLane lanes R (ScalarType R)]
    [OfNat R 0] [GatherScalars lanes R (ScalarType R)] (input : WavetableInput lanes) :
    StateM (WavetableState R lanes) R := do
  return AdaptiveWaveTable.gatherSamples (← get).banks input.levels input.samples

end DSP.Tests.PackedStorage
