import DSP.Codegen.Index
import DSP.Filters.OnePoleZOHLowPass
import DSP.Nonlinear
import DSP.TuningSpec
import DSP.UnitPhase
import DSP.Widening

namespace DSP.PolyXFader

abbrev MaxLoops := 6
abbrev maxMappedMult : Nat := 16

/-- The nominal range of the exponential Mult control. -/
def MappedMult {R : Type} [LE R] [OfNat R 1] [OfNat R maxMappedMult] (mult : R) : Prop :=
  1 ≤ mult ∧ mult ≤ OfNat.ofNat maxMappedMult

def fractional {R : Type} [Sub R] (floor : R → R) (phase : R) : R :=
  phase - floor phase

def minOf {R : Type} [IfLess R] (a b : R) : R := IfLess.ifLess a b a b

structure Clock32 where
  masterPhase : Float
  cycleRatios : Vector Float MaxLoops
  minWaveMultLimit : Float32
  waveMultLimits : Vector Float32 MaxLoops

def clock32 (phase period maxWaveCycles : Float) (ratios : Vector Float MaxLoops) : Clock32 :=
  let budget := maxWaveCycles * period
  let limits := Vector.ofFn fun i => (budget / ratios.get i).toFloat32
  let minimum := Fin.foldl MaxLoops (fun prior i => minOf prior (limits.get i)) (limits.get 0)
  ⟨phase, ratios, minimum, limits⟩

def maxOf {R : Type} [IfLess R] (a b : R) : R := IfLess.ifLess a b b a

def clamp {R : Type} [IfLess R] (lo hi x : R) : R := maxOf lo (minOf hi x)

/-- Clamp the phase of the curved shapes. The linear morph uses the original ramp. -/
private def curvesWith {R : Type} [OfNat R 0] [OfNat R 1] [OfScientific R] [IfLess R]
    [Add R] [Sub R] [Mul R] [Trig R] [SatSin R] (useSaturated : Bool) (ramp : R) : R × R :=
  let phase := clamp 0 1 ramp * 0.5 - 0.25
  let sine := (1 + Trig.sin2pi phase) * 0.5
  let saturated := if useSaturated then (1 + SatSin.sin2pi phase) * 0.5 else 0
  (sine, saturated)

def curves {R : Type} [OfNat R 0] [OfNat R 1] [OfScientific R] [IfLess R]
    [Add R] [Sub R] [Mul R] [Trig R] [SatSin R] : R → R × R := curvesWith true

structure MorphWeights (R : Type) where
  linear : R
  sine : R
  hard : R

def morphWeights {R : Type} [IfLess R] [OfNat R 0] [OfNat R 1] [OfNat R 2]
    [Sub R] [Mul R] (shape : R) : MorphWeights R :=
  let a := clamp 0 1 (shape * 2)
  let b := clamp 0 1 (shape * 2 - 1)
  ⟨1 - a, a - b, b⟩

def morph {R : Type} [Add R] [Mul R] (curves : R → R × R) (weights : MorphWeights R) (ramp : R) : R :=
  let (sine, hard) := curves ramp
  ramp * weights.linear + sine * weights.sine + hard * weights.hard

def shapeFloat32 (shape ramp : Float32) : Float32 :=
  let weights := morphWeights shape
  morph curves weights ramp

structure MorphControl where
  shape : Float32

def shapeRamp (control : MorphControl) (ramp : Float32) : Float32 :=
  shapeFloat32 control.shape ramp

structure Waveform (R : Type) where
  phaseShift : R
  mult : R
  attackFrac : R
  shape : R

structure PreparedMultiplier (R : Type) where
  mult : R
  floorMult : R
  partialAmp : R
  inversePartial : R

structure PreparedWaveform (P R : Type) where
  phaseShift : P
  multiplier : PreparedMultiplier R
  morph : MorphWeights R
  attack : R
  inverseAttack : R
  inverseDecay : R

def prepareMultiplierWith {R : Type} [OfNat R 0] [OfNat R 1] [IfLess R] [Sub R] [Div R]
    (floor : R → R) (mult : R) : PreparedMultiplier R :=
  let floorMult := floor mult
  let partialAmp := mult - floorMult
  ⟨mult, floorMult, partialAmp, 1 / IfLess.ifLess 0 partialAmp partialAmp 1⟩

def prepareWith {P R : Type} [OfNat R 0] [OfNat R 1] [OfScientific R]
    [IfLess R] [OfNat R 2] [Sub R] [Div R] [Mul R]
    (floor : R → R) (widen : R → P) (control : Waveform R) : PreparedWaveform P R :=
  let attack := clamp 0.001 0.999 control.attackFrac
  ⟨widen control.phaseShift, prepareMultiplierWith floor control.mult, morphWeights control.shape,
    attack, 1 / attack, 1 / (1 - attack)⟩

def rampAt {R : Type} [OfNat R 1] [IfLess R] [Sub R] [Mul R]
    (position attack inverseAttack inverseDecay : R) : R :=
  let rise := position * inverseAttack
  let decay := 1 - (position - attack) * inverseDecay
  IfLess.ifLess attack position decay rise

def rampPreparedWith {P R : Type} [OfScientific P] [Add P] [Sub P]
    [OfNat R 1] [IfLess R] [Add R] [Sub R] [Mul R]
    (floorPhase : P → P) (floorRamp : R → R) (narrow : P → R)
    (p : PreparedWaveform P R) (loopPhase : P) : R × R :=
  let m := p.multiplier
  let t := narrow (fractional floorPhase (loopPhase + p.phaseShift + 0.75)) * m.mult
  let position := IfLess.ifLess m.floorMult t
    ((t - m.floorMult) * m.inversePartial) (fractional floorRamp t)
  let amplitude := IfLess.ifLess m.floorMult t m.partialAmp 1
  (rampAt position p.attack p.inverseAttack p.inverseDecay, amplitude)

def shapePreparedWith {P R : Type} [OfScientific P] [Add P] [Sub P]
    [OfNat R 1] [IfLess R] [Add R] [Sub R] [Mul R]
    (floorPhase : P → P) (floorRamp : R → R) (narrow : P → R) (curves : R → R × R)
    (p : PreparedWaveform P R) (loopPhase : P) : R :=
  let (ramp, amplitude) := rampPreparedWith floorPhase floorRamp narrow p loopPhase
  amplitude * morph curves p.morph ramp

private def shapeUnitRamp {R : Type} [UnitPhaseBounds R] [UnitTrig R] [OfNat R 0] [OfNat R 1]
    [OfScientific R] [Add R] [Sub R] [Mul R] (useSaturated : Bool)
    (weights : MorphWeights R) (ramp : UnitPhase R) : R :=
  let sine := (1 - UnitTrig.cosPi ramp) * 0.5
  let saturated := if useSaturated then (1 + UnitTrig.satNegCosPi ramp) * 0.5 else 0
  ramp.val * weights.linear + sine * weights.sine + saturated * weights.hard

def prepare := prepareWith Float32.floor Float32.toFloat

def shapeSingle (control : Waveform Float32) (loopPhase : Float)
    (bounded : UnitPhaseBounds.contains
      (rampPreparedWith Float.floor Float32.floor Float.toFloat32 (prepare control) loopPhase).1) :
    Float32 :=
  let prepared := prepare control
  let wave := rampPreparedWith Float.floor Float32.floor Float.toFloat32 prepared loopPhase
  wave.2 * shapeUnitRamp (prepared.morph.hard != 0) prepared.morph ⟨wave.1, bounded⟩

structure Input (R : Type) [Widening R] [LaneOps R] [LaneOps (WideType R)] where
  size : Fin (MaxLoops + 1)
  masterPhase : ScalarType (WideType R)
  cycleRatio : Vector (ScalarType (WideType R)) MaxLoops
  phaseShift : R
  mult : R
  minWaveMultLimit : ScalarType R
  waveMultLimits : Vector (ScalarType R) MaxLoops
  attackFrac : R
  shape : R
  slope : R
  center : R
  externalWeights : Vector R MaxLoops
  trig : R
  shFade : R
  amplitude : R

structure State (R : Type) [Widening R] [LaneOps R] where
  size : Fin (MaxLoops + 1)
  slope : R
  center : R
  totalWeight : R
  weights : Vector R MaxLoops
  values : Vector R MaxLoops
  holdAlpha : ScalarType R
  heldValue : R
  heldOutput : R
  rawOutput : R
  output : R

structure WeightControls (R : Type) where
  size : Fin (MaxLoops + 1)
  slope : R
  center : R

def activeIndex (count : Fin (MaxLoops + 1)) (i : Fin count.val) : Fin MaxLoops :=
  ⟨i.val, Nat.lt_of_lt_of_le i.isLt (Nat.le_of_lt_succ count.isLt)⟩

def waveMultiplier {R : Type} [IfLess R] (requested limit : R) : R :=
  minOf requested limit

section Runtime

variable {R : Type} [Widening R] [LaneOps R] [LaneOps (WideType R)]
    [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfScientific R]
    [IfLess R] [Add R] [Sub R] [Mul R] [Div R] [FMA R]
    [OfScientific (WideType R)] [Add (WideType R)] [Sub (WideType R)]
    [Mul (ScalarType (WideType R))]
    [UnitPhaseBounds R] [UnitTrig R]

def weight (size : Fin (MaxLoops + 1)) (index : Fin size.val) (slope center : R) : R :=
  let distance := LaneOps.abs (LaneOps.splatNat index.val - center)
  let tapered := maxOf 0 (1 - maxOf 0 (distance - 0.25) * slope)
  -- Both edge rules apply for a one-loop mix.
  let first := if Nat.beq index.val 0 then IfLess.ifLess center 0.25 1 tapered else tapered
  let last := DSP.Codegen.Index.subNat size.val 1 (by have h := index.isLt; omega)
  if Nat.beq index.val last then
    IfLess.ifLess center (LaneOps.splatNat size.val - 0.25) first 1
  else first

def updateWeights (input : WeightControls R) : StateM (State R) PUnit := do
  let before ← get
  if !Nat.beq input.size.val before.size.val || LaneOps.anyDifferent input.slope before.slope ||
      LaneOps.anyDifferent input.center before.center then
    let count := input.size
    let size : R := LaneOps.splatNat count.val
    let center := input.center * size
    let preSlope := input.slope * size
    let slope := IfLess.ifLess preSlope 0.5 2 (1 / maxOf preSlope 0.5)
    let total ← Fin.foldlM count.val (fun sum i => do
      let index := activeIndex count i
      let weights := weight count i slope center
      modify fun s => { s with weights := s.weights.set index.val weights index.isLt }
      return sum + weights
    ) 0
    modify fun s => { s with
      size := count, slope := input.slope, center := input.center, totalWeight := total }

instance : SetsCoefficients (State R) (WeightControls R) := ⟨updateWeights⟩

def prepareInput (input : Input R) : PreparedWaveform (WideType R) R :=
  prepareWith LaneOps.floor (Widening.widen (R := R))
    ⟨input.phaseShift, input.mult, input.attackFrac, input.shape⟩

def loopWave (input : Input R) (prepared : PreparedWaveform (WideType R) R)
    (index : Fin MaxLoops) (limitMults : Bool) : R × R :=
  let mult := if limitMults then waveMultiplier input.mult (LaneOps.splat (input.waveMultLimits.get index))
    else input.mult
  let multiplier := if limitMults && LaneOps.anyDifferent mult input.mult then
    prepareMultiplierWith LaneOps.floor mult
  else prepared.multiplier
  let loopPhase : WideType R := LaneOps.splat (input.masterPhase * input.cycleRatio.get index)
  rampPreparedWith LaneOps.floor LaneOps.floor Widening.narrow
    { prepared with multiplier } loopPhase

/-- Lookup contract for the attack/decay ramp after phase wrapping and
fractional-lobe shaping. The native lookup checks the range in debug builds. -/
def Input.BoundedRamps (input : Input R) : Prop :=
  ∀ (index : Fin MaxLoops) (limitMults : Bool),
    UnitPhaseBounds.contains (loopWave input (prepareInput input) index limitMults).1

/-- Inactive loops preserve the previous diagnostic value. -/
def mix (input : Input R) (bounded : input.BoundedRamps) (limitMults : Bool) :
    StateM (State R) R := do
  let prepared := prepareInput input
  let useSaturated := LaneOps.anyDifferent prepared.morph.hard 0
  let count := input.size
  let sum ← Fin.foldlM count.val (fun acc i => do
    let state ← get
    let index := activeIndex count i
    let weights := state.weights.get index
    if !LaneOps.anyDifferent weights 0 then
      return acc
    let wave := loopWave input prepared index limitMults
    let ramp : UnitPhase R := ⟨wave.1, bounded index limitMults⟩
    let values := wave.2 * shapeUnitRamp useSaturated prepared.morph ramp
    let ext := input.externalWeights.get index
    modify fun s => { s with values := s.values.set index.val values index.isLt }
    return acc + values * weights * ext
  ) 0
  let total := (← get).totalWeight
  let divisor := IfLess.ifLess 0 total total 1
  return sum / divisor

structure SlewResult (R : Type) where
  latched : R
  held : R
  raw : R
  output : R

def holdAndBlend {R : Type} [OfNat R 0] [OfNat R 1] [OfScientific R] [IfLess R]
    [Add R] [Sub R] [Mul R] [FMA R] (trigger live latched held alpha fade amplitude : R) : SlewResult R :=
  let latched := IfLess.ifLess 0 trigger live latched
  let held := OnePoleZOHLowPass.onePoleStep alpha latched held
  let raw := held * fade + live * (1 - fade)
  ⟨latched, held, raw, raw * amplitude + (1 - amplitude) * 0.5⟩

def updateOutputs (input : Input R) (live : R) : StateM (State R) PUnit := do
  let state ← get
  let values := holdAndBlend input.trig live state.heldValue
    state.heldOutput (LaneOps.splat state.holdAlpha) input.shFade input.amplitude
  set { state with
    heldValue := values.latched, heldOutput := values.held, rawOutput := values.raw, output := values.output }

def processConfigured (input : Input R) (bounded : input.BoundedRamps) : StateM (State R) PUnit := do
  if !Nat.beq input.size.val 0 then
    let limitMults := LaneOps.anyDifferent (waveMultiplier input.mult (LaneOps.splat input.minWaveMultLimit))
      input.mult
    if limitMults then
      updateOutputs input (← mix input bounded true)
    else
      updateOutputs input (← mix input bounded false)

instance : StatefulProcessor (State R) (CertifiedSpec (Input R) Input.BoundedRamps) PUnit :=
  ⟨fun input => processConfigured input.val input.property⟩

def process (input : Input R) (bounded : input.BoundedRamps) : StateM (State R) PUnit :=
  Processor.tuned (WeightControls.mk input.size input.slope input.center)
    (⟨input, bounded⟩ : CertifiedSpec (Input R) Input.BoundedRamps)

end Runtime

end DSP.PolyXFader
