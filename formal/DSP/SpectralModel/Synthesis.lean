import DSP.SpectralModel.Model
import DSP.Nonlinear
import DSP.Channels.Gather
import DSP.Random

namespace DSP.SpectralModel

open Codegen.Index

structure SynthesisControls where
  base : Parameters
  width : Parameters
  volume : Parameters
  bassCutoff : Parameters
  azimuthFactor : Parameters
  feedback : Parameters
  unison : Parameters
  pitchDepth : Parameters
  pitch : Parameters
  azimuthOffset : Float

structure Quad where
  leftFront : Float32
  rightFront : Float32
  rightBack : Float32
  leftBack : Float32

structure PartialMachine (R : Type) (size : Nat) where
  model : Model Float
  transform : FourierStorage.View R 4096 size
  residualSeed : UInt64

structure SynthesisInput where
  controls : SynthesisControls
  linearFrequency : Parameters

def pow32 (base exponent : Float32) : Float32 :=
  (Float.exp (Float.log base.toFloat * exponent.toFloat)).toFloat32

def pitchRatio (controls : SynthesisControls) (lane : Lane) : Float32 :=
  pow32 (positiveParameter controls.pitchDepth lane) (linearParameter controls.pitch lane)

def reduction (controls : SynthesisControls) (frequency : Float32) (lane : Lane) : Float32 :=
  let base := positiveParameter controls.base lane
  let high := base * positiveParameter controls.width lane
  let below := if frequency < base then pow32 10 (-12 * log232 (base / frequency) / 20) else 1
  let above := if high < frequency then pow32 10 (-12 * log232 (frequency / high) / 20) else 1
  below * above * positiveParameter controls.volume lane

def radius (controls : SynthesisControls) (frequency : Float32) (lane : Lane) : Float32 :=
  let cutoff := positiveParameter controls.bassCutoff lane
  if frequency < cutoff then 0
  else if cutoff * 8 < frequency then 1
  else log232 (frequency / cutoff) / 3

private def azimuthAtLog (controls : SynthesisControls) (logFrequency : Float32) (lane : Lane) : Float32 :=
  let factor := (positiveParameter controls.azimuthFactor lane).toFloat
  let location := factor * logFrequency.toFloat + controls.azimuthOffset
  (location - Float.floor location).toFloat32

def azimuth (controls : SynthesisControls) (frequency : Float32) (lane : Lane) : Float32 :=
  azimuthAtLog controls (log232 frequency + 10) lane

private def wrap (phase : Float32) : Float32 := phase - Float32.floor phase

private def withPanCoordinates {A : Type} (angle radius : Float32) (use : Float32 → Float32 → A) : A :=
  let gain := 2 * radius
  let cosine := Trig.cos2pi angle
  let sine := Trig.sin2pi angle
  let scaledCosine := gain * cosine
  let scaledSine := gain * sine
  let x := 0.5 + 0.5 * Tanh.tanh scaledCosine
  let y := 0.5 + 0.5 * Tanh.tanh scaledSine
  use x y

private def withPanGains {A : Type} (x y : Float32) (use : Float32 → Float32 → Float32 → Float32 → A) : A :=
  let left := 1 - x
  let back := 1 - y
  let leftFront := Trig.sin2pi (left * y / 4)
  let rightFront := Trig.sin2pi (x * y / 4)
  let rightBack := Trig.sin2pi (x * back / 4)
  let leftBack := Trig.sin2pi (left * back / 4)
  use leftFront rightFront rightBack leftBack

def geometricFeedback {R : Type} [Mul R] [Div R] (log exp : R → R)
    (current target amount : R) : R :=
  current * exp (amount * log (target / current))

def feedbackMagnitude (current target amount : Float32) : Float32 :=
  geometricFeedback log232 DelayMath.exp2 current target amount

private def packedPan {R : Type} [GatherScalars 4 R Float32] (angle radius : Float32) : R :=
  withPanCoordinates angle radius fun x y =>
    withPanGains x y fun leftFront rightFront rightBack leftBack =>
      GatherScalars.gather fun (lane : Fin 4) =>
        if lane.val == 0 then leftFront
        else if lane.val == 1 then rightFront
        else if lane.val == 2 then rightBack
        else leftBack

private def distribute {R : Type} [GatherScalars 4 R Float32] [Mul R]
    (value : ComplexValue Float32) (gains : R) : ComplexValue R :=
  let real : R := GatherScalars.gather fun (_ : Fin 4) => value.real
  let imag : R := GatherScalars.gather fun (_ : Fin 4) => value.imag
  ⟨real * gains, imag * gains⟩

private def withSpectrum {R : Type} {size : Nat} (action : StateM (FourierStorage.Spectrum R 4096) PUnit) :
    StateM (PartialMachine R size) PUnit :=
  DSP.focus PartialMachine.transform (fun state transform => { state with transform }) <|
    DSP.focus FourierStorage.View.synthesis (fun state synthesis => { state with synthesis }) action

private def addBin {R : Type} [Add R] (bin : Bin) (value : ComplexValue R) :
    StateM (FourierStorage.Spectrum R 4096) PUnit := do
  modify fun state => { state with real := state.real.set bin (state.real.get bin + value.real) }
  modify fun state => { state with imag := state.imag.set bin (state.imag.get bin + value.imag) }

private def clear {R : Type} [OfNat R 0] : StateM (FourierStorage.Spectrum R 4096) PUnit :=
  Fin.foldlM 2048 (fun _ bin => do
    modify fun state => { state with real := state.real.set bin 0 }
    modify fun state => { state with imag := state.imag.set bin 0 }) PUnit.unit

private def writePartial {R : Type} {size : Nat} [GatherScalars 4 R Float32] [Add R] [Mul R]
    (frequency phase amplitude : Float32) (gains : R) : StateM (PartialMachine R size) PUnit := do
  let exactBin := frequency * 4096
  let center := centerBin exactBin
  let carrier := polar amplitude phase
  Fin.foldlM 17 (fun _ tap => do
    match tapBin center tap with
    | some bin =>
      let tap := hannKernel (← get).model.extraction.hann (exactBin - Float32.ofNat bin.val)
      let value := distribute (ComplexValue.mul carrier tap) gains
      withSpectrum (addBin bin value)
    | none => pure ()) PUnit.unit

private def writeResidual {R : Type} [Add R] [Mul R] [Neg R] [OfScientific R]
    (bin : Bin) (value : ComplexValue R) : StateM (FourierStorage.Spectrum R 4096) PUnit := do
  addBin bin (ComplexValue.scale 0.5 value)
  let side := ComplexValue.scale (-0.25) value
  if previous : 1 < bin.val then
    addBin ⟨subNat bin.val 1 (by omega), by unfold subNat; omega⟩ side
  if next : bin.val < 2047 then
    addBin (addFin bin.val 1 2048 (by omega)) side

private def renderAtom {R : Type} {size : Nat} [GatherScalars 4 R Float32] [Add R] [Mul R]
    (input : SynthesisInput) (index : TrackIndex) : StateM (PartialMachine R size) PUnit := do
  let atom := (← get).model.atoms.entries.get ⟨index.val, by omega⟩
  let controls := input.controls
  let lane := atom.lane
  let shift := pitchRatio controls lane
  let shifted := atom.frequency * shift
  let amplitude := atom.magnitude * reduction controls atom.frequency lane
  let distance := radius controls atom.frequency lane
  let angle := azimuth controls atom.frequency lane
  let unison := linearParameter controls.unison lane
  let first := min 1 (2 * unison)
  let second := min 1 unison
  let g1 := (DelayMath.exp2 (first * 2) - 1) / 3
  let g2 := (DelayMath.exp2 (second * 2) - 1) / 3
  let rms := Float32.sqrt (1 + g1 * g1 + g1 * g1 + g2 * g2 + g2 * g2)
  Fin.foldlM 5 (fun _ voice => do
    let gain := if voice.val == 0 then 1 else if voice.val ≤ 2 then g1 else g2
    if !(gain == 0) then
      let extent := if voice.val == 0 then 0 else if voice.val ≤ 2 then first else second
      let signed := if voice.val == 1 || voice.val == 3 then -extent else extent
      let offset := signed / (if voice.val ≤ 2 then 8 else 4)
      let detune := pow32 1.06 signed
      let phase := (atom.payload * detune.toFloat * shift.toFloat).toFloat32
      let voiceAngle := wrap (angle + offset)
      let gains : R := packedPan voiceAngle distance
      writePartial (shifted * detune) phase (amplitude * (gain / rms)) gains) PUnit.unit
  let feedback := linearParameter controls.feedback lane
  let next := { atom with
    magnitude := feedbackMagnitude atom.magnitude (max deathMagnitude amplitude) feedback
    payload := atom.payload + (1024 * atom.frequency).toFloat }
  modify fun state =>
    let atoms := ⟨state.model.atoms.entries.set index.val next (by omega)⟩
    { state with model := { state.model with atoms } }

private def drawResidualPhase {R : Type} {size : Nat} : StateM (PartialMachine R size) Float32 :=
  modifyGet fun state =>
    let (phase, next) := Random.unit32 state.residualSeed
    (phase, { state with residualSeed := next })

private def renderResidual {R : Type} {size : Nat} [GatherScalars 4 R Float32] [Add R] [Mul R] [Neg R] [OfScientific R]
    (input : SynthesisInput) : StateM (PartialMachine R size) PUnit :=
  Fin.foldlM 2047 (fun _ index => do
    let bin := addFin index.val 1 2048 (by omega)
    let envelope := (← get).model.residual.get bin
    if 0 < envelope then
      let frequency := binFrequency bin
      let logFrequency := (← get).model.binLogFrequencies.get bin
      let lane := laneAt input.linearFrequency logFrequency
      let amplitude := envelope * reduction input.controls frequency lane
      let angle := azimuthAtLog input.controls logFrequency lane
      let distance := radius input.controls frequency lane
      let gains : R := packedPan angle distance
      let phase ← drawResidualPhase
      let value := polar amplitude phase
      let panned := distribute value gains
      withSpectrum (writeResidual bin panned)
      let floor := min deathMagnitude envelope
      let feedback := linearParameter input.controls.feedback lane
      let next := feedbackMagnitude envelope (max floor amplitude) feedback
      modify fun state =>
        let residual := state.model.residual.set bin next
        { state with model := { state.model with residual } }) PUnit.unit

def render {R : Type} {size : Nat} [GatherScalars 4 R Float32] [OfNat R 0] [Add R] [Mul R] [Neg R] [OfScientific R]
    (input : SynthesisInput) : StateM (PartialMachine R size) PUnit := do
  withSpectrum clear
  let count := (← get).model.count
  Fin.foldlM count.val (fun _ i => renderAtom input ⟨i.val, by have := i.isLt; omega⟩) PUnit.unit
  renderResidual input

structure HopInput where
  model : ModelInput
  synthesis : SynthesisInput

def hop {R : Type} {size : Nat} [GatherScalars 4 R Float32] [OfNat R 0] [Add R] [Mul R] [Neg R] [OfScientific R]
    (input : HopInput) : StateM (PartialMachine R size) PUnit := do
  DSP.focus PartialMachine.model (fun state model => { state with model }) (analyze input.model)
  render input.synthesis

def render32 {R : Type} [GatherScalars 4 R Float32] [OfNat R 0] [Add R] [Mul R]
    [Neg R] [OfScientific R] (input : SynthesisInput) : StateM (PartialMachine R 16384) PUnit :=
  render input

structure GeometryInput where
  controls : SynthesisControls
  frequency : Float32
  lane : Lane

structure Geometry where
  reduction : Float32
  radius : Float32
  azimuth : Float32
  pitchRatio : Float32

def geometry (input : GeometryInput) : Geometry :=
  ⟨reduction input.controls input.frequency input.lane, radius input.controls input.frequency input.lane,
    azimuth input.controls input.frequency input.lane, pitchRatio input.controls input.lane⟩

structure PanInput where
  angle : Float32
  radius : Float32

structure PanView where
  x : Float32
  y : Float32
  quad : Quad

def panView (input : PanInput) : PanView :=
  withPanCoordinates input.angle input.radius fun x y =>
    withPanGains x y fun leftFront rightFront rightBack leftBack =>
      ⟨x, y, ⟨leftFront, rightFront, rightBack, leftBack⟩⟩

end DSP.SpectralModel
