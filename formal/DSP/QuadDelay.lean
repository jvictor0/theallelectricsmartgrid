import DSP.GrainManager
import DSP.Filters.ButterworthDownsampler
import DSP.Filters.StateResponse
import DSP.Filters.NormalizedTanh
import DSP.Widening
import DSP.StateFocus
import DSP.TapeHead
import DSP.DelayMath
import DSP.SmartGridOne.ParameterCurve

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

/-- Each phase must fit the signed integer conversion after scaling from
turns to quarter turns. The control mapper derives this from its closed
phase interval. -/
def RotationFits (phases : Vector Float32 4) : Prop :=
  ∀ lane, FloatFits (rotationAngle ⟨phases.get lane⟩).toFloat

theorem rotationFits_iff (phases : Vector Float32 4) :
    RotationFits phases ↔ ∀ lane, FloatFits ((phases.get lane * 4 : Float32).toFloat) := Iff.rfl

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

def rotate {R : Type} {lanes : Nat} [OfNat R 1] [Add R] [Sub R] [Mul R]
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

def dampingSpec {R : Type} [OfScientific R] [Mul R] [IfLess R] (base width : R) :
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

theorem rotationSmoothing_alpha (r : Float) :
    (rotationSmoothing ⟨r⟩).alpha =
      1.0 - DelayMath.exp2Float (-((1.0 / (48000.0 * r)) * 6.283185307179586476925286766559) *
        1.4426950408889634) := rfl

structure Knobs (R : Type) where
  writePhase : Float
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
  numerator : Fin 7
  denominator : Fin 6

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

def tapeSpeed (setting : Fin 16) : Float :=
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

private def selectedPitchShift (setting : Fin 10) : {shift : PitchShift // 0 < shift.denominator.val} :=
  let n := setting.val
  if n == 0 then ⟨⟨1, 2⟩, by decide⟩
  else if n == 1 then ⟨⟨2, 3⟩, by decide⟩
  else if n == 2 then ⟨⟨3, 4⟩, by decide⟩
  else if n == 3 then ⟨⟨3, 5⟩, by decide⟩
  else if n == 4 then ⟨⟨4, 5⟩, by decide⟩
  else if n == 5 then ⟨⟨5, 4⟩, by decide⟩
  else if n == 6 then ⟨⟨5, 3⟩, by decide⟩
  else if n == 7 then ⟨⟨4, 3⟩, by decide⟩
  else if n == 8 then ⟨⟨3, 2⟩, by decide⟩
  else ⟨⟨2, 1⟩, by decide⟩

private def pitchShift (setting : Fin 10) : PitchShift :=
  let chosen := selectedPitchShift setting
  let numerator := chosen.val.numerator.val
  let denominator := chosen.val.denominator.val
  -- Main reduces the selected pitch ratio when it installs the knob targets.
  let divisor := gcdNat numerator denominator
    (Nat.lt_of_le_of_lt (Nat.gcd_le_right _ chosen.property) (by have := chosen.val.denominator.isLt; omega))
  have positive : 0 < divisor := Nat.gcd_pos_of_pos_right _ chosen.property
  ⟨⟨divNat numerator divisor positive, Nat.lt_of_le_of_lt (Nat.div_le_self ..) chosen.val.numerator.isLt⟩,
    ⟨divNat denominator divisor positive, Nat.lt_of_le_of_lt (Nat.div_le_self ..) chosen.val.denominator.isLt⟩⟩

private def loop (setting : TapeHead.Loop) : TapeHead.Loop :=
  ⟨subNat 5 setting.val (by have := setting.isLt; omega), by unfold subNat; omega⟩

structure MappingScales (R : Type) where
  dampingMinimum : R
  phaseModulation : R

private def mapKnobsWith {R : Type} [DelayMath R] [LaneOps R]
    [OfNat R 1] [OfNat R 3] [OfNat R 8] [OfNat R 10] [OfNat R 11] [OfNat R 19]
    [OfScientific R] [Sub R] [Mul R] [Div R] [IfLess R]
    (shiftFor : Fin 10 → PitchShift) (input : Knobs R) (scales : MappingScales R) :
    StateM RotationFilter (Mapped R) := do
  let old ← get
  let phases := Vector.ofFn fun lane =>
    OnePoleZOHLowPass.onePoleStep old.alpha
      (Float.ofNat (input.rotateSwitch.get lane).val * 0.25) (old.phases.get lane)
  set { old with phases }
  let dampingBase := SmartGridOne.ParameterCurve.exponential scales.dampingMinimum 10 input.dampingBase
  let dampingWidth := DelayMath.exp2 (11 * input.dampingWidth)
  let feedback := SmartGridOne.ParameterCurve.zeroedPrepared 3.169925001442312 8 input.feedback * 1.25
  let detune := DelayMath.exp2 (input.unison * input.unisonLog2Base)
  let unison := minValue 1 (input.unison * LaneOps.splatNat 3)
  let gain := SmartGridOne.ParameterCurve.zeroedPrepared 4.321928094887363 19 unison
  let slew := IfLess.ifLess input.slew 0.05 0.5
    (SmartGridOne.ParameterCurve.exponential 0.000244140625 11 (1 - input.slew))
  let phaseModulation := input.phaseModulation * scales.phaseModulation
  return {
    relativeWrite := (input.writePhase - input.writePhase.floor).toFloat32
    requestedLoop := Vector.ofFn fun lane => loop (input.loopSwitch.get lane)
    speed := Vector.ofFn fun lane => tapeSpeed (input.speedSwitch.get lane)
    shift := Vector.ofFn fun lane => shiftFor (input.shiftSwitch.get lane)
    rotation := Vector.ofFn fun lane => (phases.get lane).toFloat32
    base := dampingBase
    width := dampingWidth
    feedback
    unisonDetune := detune
    unisonGain := gain
    slew
    phaseModulation }

def mapKnobsWithScales {R : Type} [DelayMath R] [LaneOps R]
    [OfNat R 1] [OfNat R 3] [OfNat R 8] [OfNat R 10] [OfNat R 11] [OfNat R 19]
    [OfScientific R] [Sub R] [Mul R] [Div R] [IfLess R]
    (input : Knobs R) (scales : MappingScales R) : StateM RotationFilter (Mapped R) :=
  mapKnobsWith pitchShift input scales

theorem mapKnobsWithScales_rotation_run {R : Type} [DelayMath R] [LaneOps R]
    [OfNat R 1] [OfNat R 3] [OfNat R 8] [OfNat R 10] [OfNat R 11] [OfNat R 19]
    [OfScientific R] [Sub R] [Mul R] [Div R] [IfLess R]
    (input : Knobs R) (scales : MappingScales R) (old : RotationFilter) :
    let result := (mapKnobsWithScales input scales).run old
    let phases := Vector.ofFn fun lane =>
      OnePoleZOHLowPass.onePoleStep old.alpha
        (Float.ofNat (input.rotateSwitch.get lane).val * 0.25) (old.phases.get lane)
    result.2 = { old with phases } ∧ result.1.rotation = Vector.ofFn fun lane =>
      (phases.get lane).toFloat32 := ⟨rfl, rfl⟩

theorem mapKnobsWithScales_speed_run {R : Type} [DelayMath R] [LaneOps R]
    [OfNat R 1] [OfNat R 3] [OfNat R 8] [OfNat R 10] [OfNat R 11] [OfNat R 19]
    [OfScientific R] [Sub R] [Mul R] [Div R] [IfLess R]
    (input : Knobs R) (scales : MappingScales R) (old : RotationFilter) :
    ((mapKnobsWithScales input scales).run old).1.speed =
      Vector.ofFn (fun lane => tapeSpeed (input.speedSwitch.get lane)) := rfl

end DSP.QuadDelay
