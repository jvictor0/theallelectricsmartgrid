import DSP.Codegen.Index
import DSP.Filters.OnePoleZOHLowPass
import DSP.Nonlinear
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
  phaseTravel : ScalarType (WideType R)
  maxSlewCycles : ScalarType (WideType R)
  slewDoublings : Fin 3
  slewStepScale : ScalarType (WideType R)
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
  mixOutput : WideType R
  holdAlpha : ScalarType R
  heldValue : R
  heldOutput : R
  rawOutput : R
  output : R

def activeIndex (count : Fin (MaxLoops + 1)) (i : Fin count.val) : Fin MaxLoops :=
  ⟨i.val, Nat.lt_of_lt_of_le i.isLt (Nat.le_of_lt_succ count.isLt)⟩

structure Mix (R : Type) [Widening R] where
  signal : R
  maxSpeed : WideType R

def waveMultiplier {R : Type} [IfLess R] (requested limit : R) : R :=
  minOf requested limit

def includeLoopSpeed {R : Type} [OfNat R 0] [IfLess R] (weight speed fastest : R) : R :=
  IfLess.ifLess 0 weight (maxOf fastest speed) fastest

section Runtime

variable {R : Type} [Widening R] [LaneOps R] [LaneOps (WideType R)]
    [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfNat R 6] [OfNat R 24] [OfNat R 120] [OfNat R 720]
    [OfScientific R] [Neg R]
    [IfLess R] [Add R] [Sub R] [Mul R] [Div R] [FMA R]
    [OfNat (WideType R) 0] [OfNat (WideType R) 1] [OfNat (WideType R) 8] [OfScientific (WideType R)]
    [IfLess (WideType R)] [Add (WideType R)] [Sub (WideType R)]
    [Mul (WideType R)] [FMA (WideType R)] [Mul (ScalarType (WideType R))]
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

def updateWeights (input : Input R) : StateM (State R) PUnit := do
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

def prepareInput (input : Input R) : PreparedWaveform (WideType R) R :=
  prepareWith LaneOps.floor (Widening.widen (R := R))
    ⟨input.phaseShift, input.mult, input.attackFrac, input.shape⟩

def loopWave (input : Input R) (prepared : PreparedWaveform (WideType R) R)
    (index : Fin MaxLoops) (limitMults : Bool) : R × R × R :=
  let mult := if limitMults then waveMultiplier input.mult (LaneOps.splat (input.waveMultLimits.get index))
    else input.mult
  let multiplier := if limitMults && LaneOps.anyDifferent mult input.mult then
    prepareMultiplierWith LaneOps.floor mult
  else prepared.multiplier
  let loopPhase : WideType R := LaneOps.splat (input.masterPhase * input.cycleRatio.get index)
  let (ramp, amplitude) := rampPreparedWith LaneOps.floor LaneOps.floor Widening.narrow
    { prepared with multiplier } loopPhase
  (mult, ramp, amplitude)

/-- Lookup contract for the attack/decay ramp after phase wrapping and
fractional-lobe shaping. The native lookup checks the range in debug builds. -/
def Input.BoundedRamps (input : Input R) : Prop :=
  ∀ (index : Fin MaxLoops) (limitMults : Bool),
    UnitPhaseBounds.contains (loopWave input (prepareInput input) index limitMults).2.1

/-- Inactive loops preserve the previous diagnostic value. This cache does not
feed the mix. The cutoff depends on the geometric weights, including when
an external weight mutes a geometrically active loop. -/
def mix (input : Input R) (bounded : input.BoundedRamps) (limitMults : Bool) :
    StateM (State R) (Mix R) := do
  let prepared := prepareInput input
  let useSaturated := LaneOps.anyDifferent prepared.morph.hard 0
  let count := input.size
  let sums ← Fin.foldlM count.val (fun acc i => do
    let state ← get
    let index := activeIndex count i
    let weights := state.weights.get index
    if !LaneOps.anyDifferent weights 0 then
      return acc
    let ratio := input.cycleRatio.get index
    let wave := loopWave input prepared index limitMults
    let mult := wave.1
    let ramp : UnitPhase R := ⟨wave.2.1, bounded index limitMults⟩
    let values := wave.2.2 * shapeUnitRamp useSaturated prepared.morph ramp
    let ext := input.externalWeights.get index
    let speed : WideType R := if limitMults then LaneOps.splat ratio * Widening.widen mult else LaneOps.splat ratio
    modify fun s => { s with values := s.values.set index.val values index.isLt }
    return ⟨acc.signal + values * weights * ext,
      includeLoopSpeed (Widening.widen weights) speed acc.maxSpeed⟩
  ) (⟨0, 0⟩ : Mix R)
  let total := (← get).totalWeight
  let divisor := IfLess.ifLess 0 total total 1
  -- A uniform multiplier factors out of the maximum when no loop clips.
  let maxSpeed := if limitMults then sums.maxSpeed else sums.maxSpeed * Widening.widen input.mult
  return ⟨sums.signal / divisor, maxSpeed⟩

def slewCycles {R : Type} [OfNat R 8] [Mul R] [IfLess R]
    (limit speed travel : R) : R :=
  minOf (8 * speed * travel) limit

/-- The degree-six Taylor polynomial for `1 - exp(-omega)`. The cutoff cap
puts the whole executable interval below `omega = 0.3`. -/
def slewAlpha {R : Type} [OfNat R 1] [OfNat R 2] [OfNat R 6]
    [OfNat R 24] [OfNat R 120] [OfNat R 720] [Div R] [Neg R] [Mul R] [FMA R]
    (omega : R) : R :=
  let p := FMA.fma (-(1 / 720)) omega (1 / 120)
  let p := FMA.fma p omega (-(1 / 24))
  let p := FMA.fma p omega (1 / 6)
  let p := FMA.fma p omega (-(1 / 2))
  omega * FMA.fma p omega 1

/-- Compose the decay for two equal intervals. At the production rate the
interval already fits the polynomial's range, so no composition is needed. -/
def doubleSlewAlpha {R : Type} [OfNat R 2] [Sub R] [Mul R] (alpha : R) : R :=
  alpha * (2 - alpha)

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

def filterMix (input : Input R) (mixed : Mix R) : StateM (State R) PUnit := do
  let state ← get
  let cycles := slewCycles (LaneOps.splat input.maxSlewCycles) mixed.maxSpeed (LaneOps.splat input.phaseTravel)
  let stepCycles : R := Widening.narrow (cycles * LaneOps.splat input.slewStepScale)
  let stepAlpha := slewAlpha (stepCycles * 6.283185307179586)
  let alpha := Widening.widen (Fin.foldl input.slewDoublings.val (fun a _ => doubleSlewAlpha a) stepAlpha)
  let live := OnePoleZOHLowPass.onePoleStep alpha (Widening.widen mixed.signal) state.mixOutput
  let values := holdAndBlend input.trig (Widening.narrow live) state.heldValue
    state.heldOutput (LaneOps.splat state.holdAlpha) input.shFade input.amplitude
  set { state with
    mixOutput := live,
    heldValue := values.latched, heldOutput := values.held, rawOutput := values.raw, output := values.output }

def process (input : Input R) (bounded : input.BoundedRamps) : StateM (State R) PUnit := do
  updateWeights input
  if !Nat.beq input.size.val 0 then
    let limitMults := LaneOps.anyDifferent (waveMultiplier input.mult (LaneOps.splat input.minWaveMultLimit))
      input.mult
    if limitMults then
      filterMix input (← mix input bounded true)
    else
      filterMix input (← mix input bounded false)

end Runtime

end DSP.PolyXFader
