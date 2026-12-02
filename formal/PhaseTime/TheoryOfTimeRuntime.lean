import PhaseTime.ClockRuntime
import PhaseTime.TopologyRuntime
import DSP.PolyXFader
import DSP.DelayMath

namespace PhaseTime.TheoryOfTimeRuntime

open TopologyRuntime

set_option allowUnsafeReducibility true in
attribute [local reducible] DSP.Widening.Wide DSP.LaneOps.Scalar

@[reducible] local instance : DSP.LaneOps Float32 :=
  ⟨Float32, id, Float32.ofNat, (· != ·), (fun x => if x < 0 then -x else x), Float32.floor⟩

structure Settings where
  edges : Vector Edge 5
  rhythms : Vector Rhythm 6

structure TimeLoop where
  input : Edge
  rhythm : Rhythm
  cycleRatio : Period
  periodTicks : Period
  gate : Bool
  unmodulatedCycleCrossed : Bool
  modulatedCycleCrossed : Bool

structure Sample where
  unmodulatedPhase : Float
  modulatedPhase : Float
  modulatedPhaseIncrement : Float
  turnaroundPhase : Option Float
  unmodulatedGlobalTickPosition : Int
  modulatedGlobalTickPosition : Int
  previousModulatedGlobalTickPosition : Int
  loops : Vector TimeLoop 6
  running : Bool
  anyChange : Bool
  started : Bool
  rebased : Bool

structure Base where
  sample : Sample
  phaseClock : ClockRuntime.Continuous Float
  unmodulatedPhaseClock : ClockRuntime.Continuous Float
  globalPeriodSamples : Float
  requested : Settings

def initialRhythm : Rhythm := ⟨⟨-1, by decide⟩, ⟨2, by decide⟩, Vector.ofFn fun i => Nat.beq i.val 0⟩

def initialLoop (i : Loop) : TimeLoop :=
  let parent : Loop := if h : i.val < 5 then ⟨DSP.Codegen.Index.addNat i.val 1 (by omega), by
    unfold DSP.Codegen.Index.addNat
    omega⟩ else 0
  ⟨⟨parent, Period.one⟩, initialRhythm, Period.one, Period.one, false, false, false⟩

def initializeBase (period : Float) : Base :=
  let clock : ClockRuntime.Continuous Float := ⟨0, 0, 0, 0, 0, false⟩
  let requested : Settings := ⟨Vector.ofFn fun i =>
    ⟨(initialLoop ⟨i.val, Nat.lt_succ_of_lt i.isLt⟩).input.parentIndex, ⟨2, by decide⟩⟩,
    Vector.ofFn fun _ => initialRhythm⟩
  ⟨⟨0, 0, 0, none, 0, 0, 0, Vector.ofFn initialLoop, false, false, false, false⟩,
    clock, clock, period, requested⟩

structure BaseInitialization where
  period : Float

def initBase (input : BaseInitialization) : StateM Base PUnit :=
  set (initializeBase input.period)

def setSettings (input : Settings) : StateM Base PUnit :=
  modify fun s => { s with requested := input }

def editIndex (i : Fin 5) : Loop := ⟨i.val, Nat.lt_succ_of_lt i.isLt⟩

def install (input : LatticeInput) (result : LatticeOutput) : StateM Sample PUnit :=
  Fin.foldlM 6 (fun _ i => modify fun s =>
    let prior := s.loops.get i
    let edge := if h : i.val < 5 then input.edges.get ⟨i.val, h⟩ else prior.input
    let next := { prior with
      input := edge
      cycleRatio := result.ratios.get i
      periodTicks := result.periods.get i }
    { s with loops := s.loops.set i.val next i.isLt }) ⟨⟩

def onSample {A : Type} (action : StateM Sample A) : StateM Base A :=
  DSP.focus Base.sample (fun s sample => { s with sample }) action

def acceptTopology (requireBoundaries : Bool) : StateM Base Bool := do
  let accepted ← modifyGet fun s => (select ⟨
    fun i => ⟨(s.sample.loops.get (editIndex i)).input⟩,
    s.requested.edges.get, fun i => ⟨(s.sample.loops.get i).modulatedCycleCrossed⟩, requireBoundaries⟩, s)
  if accepted == 0 then
    return false
  let candidate ← modifyGet fun s => (LatticeInput.mk (Vector.ofFn fun i =>
    if accepted.getLsb i then s.requested.edges.get i else (s.sample.loops.get (editIndex i)).input), s)
  match lattice candidate with
  | none => return false
  | some result =>
    onSample (install candidate result)
    return true

/-- The signed conversion saturates at the representation boundary. The normal
    engine contract keeps the scaled, floored phase in the signed tick range. -/
def tickPosition (phase : Float) (period : Period) : Int :=
  (ClockRuntime.TickInput.scaled ⟨phase, period.toInt⟩).toInt64.toInt

theorem tickPosition_fits (phase : Float) (period : Period)
    (range : DSP.Codegen.Index.FloatFits (ClockRuntime.TickInput.scaled ⟨phase, period.toInt⟩)) :
    DSP.Codegen.Index.Fits (tickPosition phase period) := by
  unfold DSP.Codegen.Index.Fits tickPosition
  exact ⟨le_of_lt range.2.1, lt_trans range.2.2 (by decide)⟩

def Sample.period (s : Sample) : Period := (s.loops.get 5).periodTicks

def setPositions : StateM Sample PUnit := modify fun s =>
  { s with
    unmodulatedGlobalTickPosition := tickPosition s.unmodulatedPhase s.period
    modulatedGlobalTickPosition := tickPosition s.modulatedPhase s.period }

def setCrossings (previousUnmodulated previousModulated : Float) (started : Bool) :
    StateM Sample PUnit := do
  let s ← get
  let result := boundaries ⟨fun i => ⟨(s.loops.get i).periodTicks⟩,
    s.unmodulatedGlobalTickPosition, tickPosition previousUnmodulated s.period,
    s.modulatedGlobalTickPosition, tickPosition previousModulated s.period, started⟩
  modify fun s => { s with anyChange := result.anyChange }
  Fin.foldlM 6 (fun _ i => modify fun s =>
    let next := { s.loops.get i with
      unmodulatedCycleCrossed := result.unmodulated.getLsb i
      modulatedCycleCrossed := result.modulated.getLsb i }
    { s with loops := s.loops.set i.val next i.isLt }) ⟨⟩

def setGates (running : Bool) : StateM Base PUnit :=
  Fin.foldlM 6 (fun _ i => modify fun s =>
    let prior := s.sample.loops.get i
    if !running || prior.modulatedCycleCrossed then
      let rhythm := s.requested.rhythms.get i
      let next := { prior with
        rhythm := rhythm
        gate := running && gateAt (fun loop => (s.sample.loops.get loop).periodTicks)
          rhythm s.sample.modulatedGlobalTickPosition i
        modulatedCycleCrossed := running && prior.modulatedCycleCrossed
        unmodulatedCycleCrossed := running && prior.unmodulatedCycleCrossed }
      { s with sample := { s.sample with loops := s.sample.loops.set i.val next i.isLt } }
    else s) ⟨⟩

structure BaseInput where
  phase : Float
  offset : Float
  periodSamples : Float
  running : Bool
  restart : Bool

def stepSample (input : BaseInput) : StateM Base Bool := do
  let prior := (← get).sample
  let previousUnmodulated := prior.unmodulatedPhase
  let previousModulated := prior.modulatedPhase
  let wasRunning := prior.running
  let phases := ClockRuntime.samplePhases ⟨input.phase, input.offset, 1 / input.periodSamples,
    previousModulated, prior.modulatedPhaseIncrement, wasRunning, input.running, input.restart⟩
  onSample (modify fun s => { s with
    running := input.running
    started := phases.started
    rebased := false
    unmodulatedPhase := phases.unmodulated
    modulatedPhase := phases.modulated
    modulatedPhaseIncrement := phases.increment
    turnaroundPhase := phases.turnaround })
  if !input.running then
    let changed ← acceptTopology false
    onSample setPositions
    setGates false
    onSample (modify fun s => { s with anyChange := wasRunning || changed, previousModulatedGlobalTickPosition := 0 })
  else
    if phases.started then
      let _ ← acceptTopology false
    onSample setPositions
    onSample (setCrossings previousUnmodulated previousModulated phases.started)
    if !phases.started then
      if ← acceptTopology true then
        onSample setPositions
        onSample (modify fun s => { s with rebased := true, anyChange := true })
    onSample (modify fun s => { s with
      previousModulatedGlobalTickPosition := if phases.started then -1 else tickPosition previousModulated s.period })
    setGates true
  return phases.started

def stepBase (input : BaseInput) : StateM Base PUnit := do
  let started ← stepSample input
  let s ← get
  let nominal := 1 / input.periodSamples
  DSP.focus Base.phaseClock (fun s phaseClock => { s with phaseClock })
    (ClockRuntime.advance ⟨s.sample.modulatedPhase, nominal, input.running, started⟩)
  let s ← get
  DSP.focus Base.unmodulatedPhaseClock (fun s unmodulatedPhaseClock => { s with unmodulatedPhaseClock })
    (ClockRuntime.advance ⟨s.sample.unmodulatedPhase, nominal, input.running, started⟩)
  modify fun s => { s with globalPeriodSamples := input.periodSamples }

structure Controls (R : Type) where
  skew : R
  mult : R
  shape : R
  center : R
  slope : R
  depth : R

structure ModulatorSettings where
  useTargets : Bool
  targets : Controls Float
  mapped : Controls Float32

structure Configuration where
  engineRate : Float
  maxSlewCycles : Float
  slewDoublings : Fin 3
  slewStepScale : Float
  controlAlpha : Float
  holdAlpha : Float32

structure ModulatorMemory where
  smooth : Controls Float
  multBase : Float32
  mappedMult : Float32
  depthBase : Float32
  mappedDepth : Float32

structure Modulator where
  memory : ModulatorMemory
  lfo : DSP.PolyXFader.State Float32

def initialLFO (holdAlpha : Float32) : DSP.PolyXFader.State Float32 :=
  ⟨0, 0, 0, 0, Vector.ofFn fun _ => 0, Vector.ofFn fun _ => 0, 0, holdAlpha, 0, 0, 0, 0⟩

def initialModulator (holdAlpha : Float32) : Modulator :=
  ⟨⟨⟨0, 0, 0, 0, 0, 0⟩, 0, 1, 0, 0⟩, initialLFO holdAlpha⟩

structure ModulatorInitialization where
  holdAlpha : Float32

def initModulator (input : ModulatorInitialization) : StateM Modulator PUnit :=
  set (initialModulator input.holdAlpha)

def smoothControls (alpha : Float) (target prior : Controls Float) : Controls Float :=
  ⟨DSP.OnePoleZOHLowPass.onePoleStep alpha target.skew prior.skew,
    DSP.OnePoleZOHLowPass.onePoleStep alpha target.mult prior.mult,
    DSP.OnePoleZOHLowPass.onePoleStep alpha target.shape prior.shape,
    DSP.OnePoleZOHLowPass.onePoleStep alpha target.center prior.center,
    DSP.OnePoleZOHLowPass.onePoleStep alpha target.slope prior.slope,
    DSP.OnePoleZOHLowPass.onePoleStep alpha target.depth prior.depth⟩

def mappedDepth (depth : Float32) : Float32 :=
  ((DSP.DelayMath.exp2Float32 (depth * (Float.log2 225).toFloat32)) - 1) / 224

def controlState (settings : ModulatorSettings) (alpha : Float) (s : ModulatorMemory) : ModulatorMemory :=
  if settings.useTargets then
    let smooth := smoothControls alpha settings.targets s.smooth
    let mult := smooth.mult.toFloat32
    let depth := smooth.depth.toFloat32
    { s with
      smooth := smooth
      multBase := mult
      mappedMult := if mult != s.multBase then DSP.DelayMath.exp2Float32 (mult * 4) else s.mappedMult
      depthBase := depth
      mappedDepth := if depth != s.depthBase then mappedDepth depth else s.mappedDepth }
  else s

def currentControls (settings : ModulatorSettings) (s : ModulatorMemory) : Controls Float32 :=
  if settings.useTargets then
    ⟨s.smooth.skew.toFloat32, s.mappedMult, s.smooth.shape.toFloat32,
      (1 - s.smooth.center).toFloat32, s.smooth.slope.toFloat32, s.mappedDepth⟩
  else settings.mapped

/-- Narrow a positive multiplier ceiling toward zero. Binary64 arithmetic
    supplies the half-ulp step even when the binary32 result is subnormal. -/
def narrowLimit (limit : Float) : Float32 :=
  let rounded := limit.toFloat32
  let wide := rounded.toFloat
  if wide > limit then
    let step := wide * 0.000000059604644775390625
    let least := 1.40129846432481707092372958328991613e-45
    (wide - (if step < least then least else step)).toFloat32
  else rounded

def loopRatio (s : Base) (i : Loop) : Float :=
  (Int64.ofInt (s.sample.loops.get i).cycleRatio.toInt).toFloat

def prepareLFO (cfg : Configuration) (base : Base) (control : Controls Float32)
    (period : Float) (running restart : Bool) : DSP.PolyXFader.Input Float32 :=
  let budget := cfg.maxSlewCycles * period
  let limits := Vector.ofFn fun i => narrowLimit (budget / loopRatio base i)
  let minimum := Fin.foldl 6 (fun prior i => DSP.PolyXFader.minOf prior (limits.get i)) 3.402823466e38
  let controls := ClockRuntime.modulatorControls ⟨
    fun i => ⟨(base.sample.loops.get i).cycleRatio.toInt⟩,
    control.skew, base.unmodulatedPhaseClock.transportPhase, base.sample.running, running, restart⟩
  { size := 6
    masterPhase := controls.phase
    phaseTravel := 1 / period
    maxSlewCycles := cfg.maxSlewCycles
    slewDoublings := cfg.slewDoublings
    slewStepScale := cfg.slewStepScale
    cycleRatio := Vector.ofFn (loopRatio base)
    phaseShift := -0.75
    mult := control.mult
    minWaveMultLimit := minimum
    waveMultLimits := limits
    attackFrac := controls.attack
    shape := control.shape
    slope := control.slope
    center := control.center
    externalWeights := controls.weights
    trig := 0
    shFade := 0
    amplitude := 1 }

def processMono (input : DSP.PolyXFader.Input Float32) (range : input.BoundedRamps) :
    StateM (DSP.PolyXFader.State Float32) PUnit :=
  DSP.PolyXFader.process input range

structure MidiState where
  divisions : Float
  lastPhase : Float

structure MidiEvents where
  start : Bool
  stop : Bool
  clock : Bool

def midiDivisions (engineRate frequency : Float) : Float :=
  if frequency ≤ 0 then 24 else
  let fractional := (54 / engineRate / frequency) / 24
  let logarithm := Float.log2 (if fractional < 1 then 1 else fractional)
  let floor := logarithm.floor
  let power := if logarithm - floor < 0.5 then floor else floor + 1
  let candidate := 24 * DSP.DelayMath.exp2Float power
  let lower := 36 / engineRate
  let upper := 72 / engineRate
  if frequency * candidate < lower then 2 * candidate
  else if frequency * candidate > upper && power > 0 then candidate / 2
  else candidate

structure MidiInput where
  engineRate : Float
  frequency : Float
  phase : Float
  wasRunning : Bool
  running : Bool
  started : Bool

def stepMidi (input : MidiInput) : StateM MidiState MidiEvents := do
  let s ← get
  let divisions := if input.started then midiDivisions input.engineRate input.frequency else s.divisions
  let previous := if input.started then 0 else s.lastPhase
  let clock := input.running && (input.phase * divisions).floor != (previous * divisions).floor
  if input.running then
    set (MidiState.mk divisions input.phase)
  return ⟨input.started, !input.running && input.wasRunning, clock⟩

structure Core where
  configuration : Configuration
  base : Base
  modulator : Modulator
  midi : MidiState

structure StepInput where
  controls : ModulatorSettings
  frequency : Float
  running : Bool
  restart : Bool
  seedPhase : Option Float
  engineSample : Float

structure ModulatorUpdate where
  memory : ModulatorMemory
  lfo : DSP.PolyXFader.Input Float32
  depth : Float32
  holdAlpha : Float32
  smooth : Bool
  restart : Bool

def modulatorUpdate (input : StepInput) (s : Core) : ModulatorUpdate :=
  let cfg := s.configuration
  let memory := controlState input.controls cfg.controlAlpha s.modulator.memory
  let controls := currentControls input.controls memory
  let lfo := prepareLFO cfg s.base controls (1 / input.frequency) input.running input.restart
  ⟨memory, lfo, controls.depth, cfg.holdAlpha, input.controls.useTargets, input.restart⟩

def prepareModulator (input : ModulatorUpdate) : StateM Modulator PUnit := do
  if input.smooth then
    modify fun s => { s with memory := input.memory }
  if input.restart then
    modify fun s => { s with lfo := initialLFO input.holdAlpha }

def stepModulator (input : ModulatorUpdate) (s : Modulator)
    (range : input.lfo.BoundedRamps) : Float × Modulator :=
  let ready := (prepareModulator input).run s
  let written := DSP.focusWith Modulator.lfo (fun s lfo => { s with lfo })
    (fun state proof => (processMono input.lfo proof).run state) ready.2 range
  let after := ((get : StateM Modulator Modulator).run written.2).1
  (ClockRuntime.modulationOffset ⟨input.depth, after.lfo.rawOutput, input.restart⟩, written.2)

def stepCore (input : StepInput) (s : Core) (range : (modulatorUpdate input s).lfo.BoundedRamps) : MidiEvents × Core :=
  let before := ((get : StateM Core Core).run s).1
  let phase := input.seedPhase.getD before.base.sample.unmodulatedPhase
  let timing := ClockRuntime.prepare ⟨phase, input.frequency, input.running, input.restart⟩
  let wasRunning := before.base.sample.running
  let engineRate := before.configuration.engineRate
  let lfo := modulatorUpdate input before
  let (offset, next) := DSP.focusWith Core.modulator (fun s modulator => { s with modulator })
    (stepModulator lfo) s range
  let (_, next) := (DSP.focus Core.base (fun s base => { s with base })
    (stepBase ⟨timing.phase, offset, timing.periodSamples, input.running, input.restart⟩)).run next
  let after := ((get : StateM Core Core).run next).1
  let tick := MidiInput.mk engineRate input.frequency after.base.sample.unmodulatedPhase
    wasRunning input.running after.base.sample.started
  (DSP.focus Core.midi (fun s midi => { s with midi }) (stepMidi tick)).run next

def initCore (input : Configuration) : StateM Core PUnit := do
  modify fun s => { s with configuration := input, midi := ⟨1, 0⟩ }
  DSP.focus Core.modulator (fun s modulator => { s with modulator }) (initModulator ⟨input.holdAlpha⟩)

structure ScopeAxis where
  origin : Float
  period : Float

def scopeAxis (s : Core) : ScopeAxis :=
  let common := Fin.foldl 6 (fun (prior : { n : Nat // n < 2 ^ 63 }) i =>
    let ratio := (s.base.sample.loops.get i).cycleRatio
    if i.val < s.modulator.lfo.size.val && s.modulator.lfo.weights.get i != 0 then
      have fits : Nat.gcd prior.val ratio.val < 2 ^ 63 :=
        lt_of_le_of_lt (Nat.gcd_le_right _ ratio.property.1) ratio.property.2
      ⟨DSP.Codegen.Index.gcdNat prior.val ratio.val (by omega), fits⟩
    else prior) ⟨0, by decide⟩
  let period := if common.val == 0 then 1 else
    let count := DSP.Codegen.Index.ofNat common.val (by
      change -(2 ^ 63 : Int) ≤ (common.val : Int) ∧ (common.val : Int) < 2 ^ 63
      exact ⟨by omega, by exact_mod_cast common.property⟩)
    1 / (Int64.ofInt count).toFloat
  ⟨s.base.unmodulatedPhaseClock.transportOrigin, period⟩

def scopeDisplacement (s : Sample) : Float32 :=
  (s.modulatedPhase - s.unmodulatedPhase).toFloat32

structure Runtime where
  core : Core
  histories : ClockRuntime.Histories

def historyInput (input : StepInput) (core : Core) : ClockRuntime.HistoryInput :=
  ⟨core.base.phaseClock.phase, core.base.unmodulatedPhaseClock.phase, input.engineSample⟩

def historyObservation (input : StepInput) : StateM Core ClockRuntime.HistoryInput :=
  return historyInput input (← get)

open InverseRuntime in
def HistoriesFit (histories : ClockRuntime.Histories) (input : ClockRuntime.HistoryInput) : Prop :=
  (WriteInput.mk input.modulatedPhase input.engineSample).InRange histories.modulated.model ∧
  (WriteInput.mk input.unmodulatedPhase input.engineSample).InRange histories.unmodulated.model

def step (input : StepInput) (s : Runtime) (range : (modulatorUpdate input s.core).lfo.BoundedRamps)
    (fits : HistoriesFit s.histories (historyInput input (stepCore input s.core range).2)) : MidiEvents × Runtime :=
  let phase := DSP.focusWith Runtime.core (fun s core => { s with core }) (stepCore input) s range
  let next := phase.2
  let read := (DSP.focus Runtime.core (fun s core => { s with core }) (historyObservation input)).run next
  let observe := read.1
  let written := DSP.focusWith Runtime.histories (fun s histories => { s with histories })
    (fun histories (proof : HistoriesFit histories observe) =>
      ClockRuntime.record observe histories proof.1 proof.2) read.2 fits
  (phase.1, written.2)

end PhaseTime.TheoryOfTimeRuntime
