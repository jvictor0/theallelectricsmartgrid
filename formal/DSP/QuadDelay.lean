import DSP.GrainManager
import DSP.Filters.ButterworthDownsampler
import DSP.Filters.StateResponse
import DSP.Filters.NormalizedTanh
import DSP.Widening
import DSP.StateFocus
import DSP.TapeHead
import DSP.DelayMath

namespace DSP.QuadDelay

open Codegen.Index

structure Writer (R : Type) (ratio : Nat) where
  decimator : ButterworthDownsampler.FourSections (ButterworthDownsampler.Section R)
  subSample : Fin ratio
  tape : GrainManager.AudioRing R
  envelope : R

structure WriteInput (R : Type) where
  sample : R
  feedback : R
  tail : R
  hostSample : Fin (2 ^ 53)

private def lowpass {R : Type} [Add R] [Mul R] [FMA R] (sample : R) :
    StateM (ButterworthDownsampler.FourSections (ButterworthDownsampler.Section R)) R := do
  let filtered : ButterworthDownsampler.Sample R ← StatefulProcessor.process (ButterworthDownsampler.Sample.mk sample)
  pure filtered.x

/-- Scale the return and saturate at the engine rate, before the write filter.
The held envelope advances with the host-rate write clock. -/
def record {R : Type} {ratio : Nat} [OfScientific R] [Add R] [Mul R] [Div R] [Tanh R] [FMA R]
    [LaneOps R] (input : WriteInput R) : StateM (Writer R ratio) PUnit := do
  let saturated := NormalizedTanh.apply (NormalizedTanh.prepare ⟨0.5⟩)
    (input.sample + input.tail * input.feedback)
  let filtered ← if ratio = 1 then pure saturated else
    focus Writer.decimator (fun state decimator => {state with decimator}) (lowpass saturated)
  let clock ← focus Writer.subSample (fun state subSample => {state with subSample}) get
  if h : clock.val < ratio - 1 then
    focus Writer.subSample (fun state subSample => {state with subSample})
      (set (addFin clock.val 1 ratio (by omega)))
  else
    focus Writer.subSample (fun state subSample => {state with subSample})
      (set (⟨0, Nat.zero_lt_of_lt clock.isLt⟩ : Fin ratio))
    focus Writer.tape (fun state tape => {state with tape})
      (GrainManager.write ⟨filtered, input.hostSample⟩)
    focus Writer.envelope (fun state envelope => {state with envelope}) (set (LaneOps.abs filtered))

structure OutputFilter (R : Type) where
  state : TPTBaseWidth.Runtime.State R

instance {R : Type} : HasSnapshot (OutputFilter R) (TPTBaseWidth.Runtime.Snapshot R) :=
  ⟨fun s => HasSnapshot.snapshot s.state⟩

def dampingSnapshot {R : Type} (_ : PUnit.{1}) :
    StateM (OutputFilter R) (TPTBaseWidth.Runtime.Snapshot R) := do
  let state ← get
  pure (HasSnapshot.snapshot state)

structure ReturnInput (R : Type) where
  grain : R
  rotation : Vector Float32 4
  base : R
  width : R

structure Rotation where
  first : Fin 4
  second : Fin 4
  fraction : Float32

private def rotationAngle (phase : TuningQuantity .turns Float32) : Float32 := phase.value * 4

/-- The input setter smooths quarter-turn targets in [0, 1] from zero. The
native entry admits that same interval, so the scaled angle lies in [0, 4]. -/
def RotationFits (phases : Vector Float32 4) : Prop :=
  ∀ lane, FloatFits (rotationAngle ⟨phases.get lane⟩).toFloat

private def rotation (lane : Fin 4) (phase : Float32)
    (fits : FloatFits (rotationAngle ⟨phase⟩).toFloat) : Rotation :=
  let angle := rotationAngle ⟨phase⟩
  let whole := fromFloat angle.toFloat fits
  let offset := floorMod whole 4 (by decide)
  have h0 : 0 ≤ offset := Int.emod_nonneg _ (by decide)
  have h4 : offset < 4 := Int.emod_lt_of_pos _ (by decide)
  let slot := addNat lane.val (toNat offset h0) (by
    unfold toNat
    have := lane.isLt
    omega)
  let a := modNat slot 4 (by decide)
  let b := modNat (addNat a 1 (by unfold a modNat; omega)) 4 (by decide)
  ⟨⟨a, Nat.mod_lt _ (by decide)⟩, ⟨b, Nat.mod_lt _ (by decide)⟩,
    angle - (Int64.ofInt whole).toFloat.toFloat32⟩

private def rotate {R : Type} {lanes : Nat} [OfNat R 1] [Add R] [Sub R] [Mul R]
    [BroadcastLane lanes R] [Gather lanes (R × R)] [GatherScalars lanes R Float32]
    (sample : R) (phases : Vector Float32 4) (fits : RotationFits phases) : R :=
  if h : lanes = 4 then
    let taps := Vector.ofFn fun lane : Fin 4 => rotation lane (phases.get lane) (fits lane)
    let (a, b) : R × R := Gather.gather (lanes := lanes) fun lane =>
      let tap := taps.get ⟨lane.val, by omega⟩
      (BroadcastLane.lane (lanes := lanes) sample ⟨tap.first.val, by omega⟩,
       BroadcastLane.lane (lanes := lanes) sample ⟨tap.second.val, by omega⟩)
    let weight : R := GatherScalars.gather (lanes := lanes) fun lane =>
      (taps.get ⟨lane.val, by omega⟩).fraction
    a * (1 - weight) + b * weight
  else sample

private def dampingSpec {R : Type} [OfScientific R] [Mul R] [IfLess R] (base width : R) :
    TPTBaseWidth.LogicalSpec R :=
  ⟨⟨minValue 0.499 base⟩, ⟨minValue 0.499 (base * width)⟩⟩

def returnStep {R : Type} {lanes : Nat} [OfNat R 0] [OfNat R 1] [OfScientific R] [LaneOps R]
    [Add R] [Sub R] [Mul R] [Div R] [Trig R] [IfLess R] [FMA R]
    [BroadcastLane lanes R] [Gather lanes (R × R)] [GatherScalars lanes R Float32]
    (input : ReturnInput R) (fits : RotationFits input.rotation)
    (valid : TPTBaseWidth.Runtime.validSpec (dampingSpec input.base input.width)) :
    StateM (OutputFilter R) R := do
  let rotated := rotate (lanes := lanes) input.grain input.rotation fits
  let sample : Sample R ← focus OutputFilter.state (fun s state => {s with state})
    (Processor.tuned (TPTBaseWidth.Runtime.CoefficientSpec.ofLogical (dampingSpec input.base input.width) valid)
      (Sample.mk rotated))
  pure sample.x

structure State (R : Type) (ratio frame hop : Nat) where
  writer : Writer R ratio
  playback : GrainManager.Playback R frame hop hop
  damping : OutputFilter R

structure Input (R : Type) where
  write : WriteInput R
  phaseModulation : R
  rotation : Vector Float32 4
  dampingBase : R
  dampingWidth : R
  playbackReady : Bool

def Input.DampingValid {R : Type} [OfNat R 0] [OfNat R 1] [OfScientific R] [Mul R] [IfLess R] [LaneOps R]
    (input : Input R) : Prop :=
  TPTBaseWidth.Runtime.validSpec (dampingSpec input.dampingBase input.dampingWidth)

/-- Decimate and write first, then read the finished OLA output. A launch
returned on this sample writes the next frame after that read. -/
private def process {R : Type} {lanes ratio frame hop : Nat}
    [OfNat R 0] [OfNat R 1] [OfScientific R] [Add R] [Sub R] [Mul R] [Div R]
    [Tanh R] [FMA R] [LaneOps R] [Trig R] [IfLess R]
    [BroadcastLane lanes R] [Gather lanes (R × R)] [GatherScalars lanes R Float32]
    (read : OverlapAdd.PhaseInput R → StateM (GrainManager.Playback R frame hop hop) (GrainManager.Played R))
    (input : Input R) (fits : RotationFits input.rotation) (valid : input.DampingValid) :
    StateM (State R ratio frame hop) (GrainManager.Played R) := do
  focus State.writer (fun state writer => {state with writer}) (record input.write)
  let played ← if input.playbackReady then
    focus State.playback (fun state playback => {state with playback}) (read ⟨input.phaseModulation⟩)
  else pure (GrainManager.Played.mk 0 false)
  let sample ← focus State.damping (fun state damping => {state with damping})
    (returnStep (lanes := lanes) ⟨played.sample, input.rotation, input.dampingBase, input.dampingWidth⟩ fits valid)
  pure ⟨sample, played.launch⟩

section
variable {R : Type} {lanes : Nat}
  [OfNat R 0] [OfNat R 1] [OfScientific R] [Add R] [Sub R] [Mul R] [Neg R] [Div R]
  [Tanh R] [FMA R] [LaneOps R] [Trig R] [IfLess R]
  [BroadcastLane lanes R] [Gather lanes (R × R)] [GatherScalars lanes R Float32]
  [DelayMath R] [DelayBuffer.SampleIndex R] [DelayBuffer.SampleAges lanes R] [Gather lanes (R × R × R × R)]

def step4 (input : Input R) (fits : RotationFits input.rotation) (valid : input.DampingValid) :
    StateM (State R 4 16384 4096) (GrainManager.Played R) :=
  process (lanes := lanes) (GrainManager.playPhase4 (lanes := lanes)) input fits valid

def step1 (input : Input R) (fits : RotationFits input.rotation) (valid : input.DampingValid) :
    StateM (State R 1 4096 1024) (GrainManager.Played R) :=
  process (lanes := lanes) (GrainManager.playPhase1 (lanes := lanes)) input fits valid
end

structure RotationFilter where
  alpha : Float
  phases : Vector Float 4

structure SmoothingInput where
  ratio : Float

structure SmoothingOutput where
  alpha : Float

def rotationSmoothing (input : SmoothingInput) : SmoothingOutput :=
  let omega := (1.0 / (48000.0 * input.ratio)) * 6.283185307179586476925286766559
  ⟨1.0 - DelayMath.exp2Float (-omega * 1.4426950408889634)⟩

structure Knobs (R : Type) where
  writePhase : Float
  ratio : Float32
  rotateSwitch : Vector (Fin 5) 4
  loopSwitch : Vector TapeHead.Loop 4
  speedSwitch : Vector (Fin 16) 4
  shiftSwitch : Vector (Fin 10) 4
  dampingBase : R
  dampingWidth : R
  feedback : R
  unison : R
  slew : R
  phaseModulation : R
  unisonLog2Base : R

structure PitchShift where
  numerator : Nat
  denominator : Nat

structure Mapped (R : Type) where
  relativeWrite : Float32
  requestedLoop : Vector TapeHead.Loop 4
  speed : Vector Float 4
  shift : Vector PitchShift 4
  rotation : Vector Float32 4
  base : R
  width : R
  feedback : R
  unisonDetune : R
  unisonGain : R
  slew : R
  phaseModulation : R

private def tapeSpeed (setting : Fin 16) : Float :=
  let n := setting.val
  if n == 0 then -4.0
  else if n == 1 then -3.0
  else if n == 2 then -2.0
  else if n == 3 then -1.5
  else if n == 4 then -4.0 / 3.0
  else if n == 5 then -1.0
  else if n == 6 then -0.5
  else if n == 7 then -0.25
  else if n == 8 then 0.25
  else if n == 9 then 0.5
  else if n == 10 then 1.0
  else if n == 11 then 4.0 / 3.0
  else if n == 12 then 1.5
  else if n == 13 then 2.0
  else if n == 14 then 3.0
  else 4.0

private def pitchShift (setting : Fin 10) : PitchShift :=
  let n := setting.val
  if n == 0 then ⟨1, 2⟩
  else if n == 1 then ⟨2, 3⟩
  else if n == 2 then ⟨3, 4⟩
  else if n == 3 then ⟨3, 5⟩
  else if n == 4 then ⟨4, 5⟩
  else if n == 5 then ⟨5, 4⟩
  else if n == 6 then ⟨5, 3⟩
  else if n == 7 then ⟨4, 3⟩
  else if n == 8 then ⟨3, 2⟩
  else ⟨2, 1⟩

private def loop (setting : TapeHead.Loop) : TapeHead.Loop :=
  ⟨subNat 5 setting.val (by have := setting.isLt; omega), by unfold subNat; omega⟩

def mapKnobs {R : Type} {lanes : Nat} [GatherScalars lanes R Float32] [DelayMath R]
    [OfNat R 1] [OfNat R 3] [OfNat R 8] [OfNat R 10] [OfNat R 11] [OfNat R 19]
    [OfScientific R] [Sub R] [Mul R] [Div R] [IfLess R]
    (input : Knobs R) : StateM RotationFilter (Mapped R) := do
  let old ← get
  let phases := Vector.ofFn fun lane =>
    OnePoleZOHLowPass.onePoleStep old.alpha
      (Float.ofNat (input.rotateSwitch.get lane).val * 0.25) (old.phases.get lane)
  set { old with phases }
  let pack := fun x : Float32 => GatherScalars.gather (lanes := lanes) (fun _ => x)
  let dampingBase := DelayMath.exp2 (10 * input.dampingBase) * pack (1 / (2048 * input.ratio))
  let dampingWidth := DelayMath.exp2 (11 * input.dampingWidth)
  let feedback := ((DelayMath.exp2 (3.169925001442312 * input.feedback) - 1) / 8) * 1.25
  let detune := DelayMath.exp2 (input.unison * input.unisonLog2Base)
  let unison := minValue 1 (input.unison * 3)
  let gain := (DelayMath.exp2 (4.321928094887363 * unison) - 1) / 19
  let slew := IfLess.ifLess input.slew 0.05 0.5
    (DelayMath.exp2 (11 * (1 - input.slew)) * 0.000244140625)
  let phaseModulation := input.phaseModulation * pack (1024 * input.ratio - 2)
  return {
    relativeWrite := (input.writePhase - input.writePhase.floor).toFloat32
    requestedLoop := Vector.ofFn fun lane => loop (input.loopSwitch.get lane)
    speed := Vector.ofFn fun lane => tapeSpeed (input.speedSwitch.get lane)
    shift := Vector.ofFn fun lane => pitchShift (input.shiftSwitch.get lane)
    rotation := Vector.ofFn fun lane => (phases.get lane).toFloat32
    base := dampingBase
    width := dampingWidth
    feedback
    unisonDetune := detune
    unisonGain := gain
    slew
    phaseModulation }

end DSP.QuadDelay
