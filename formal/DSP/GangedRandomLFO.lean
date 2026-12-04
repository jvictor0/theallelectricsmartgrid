import DSP.Codegen.Index
import DSP.Channels.Gather
import DSP.IfLess
import DSP.StateFocus
import DSP.WanderingRandomLFO
import DSP.Widening

namespace DSP.GangedRandomLFO

def frameSize : Nat := 32
def frameSamples : Float := Float.ofNat frameSize

/-- `2^53 - 32 + 1`. Keep room for the right endpoint within the exactly
representable double-precision integer sample range. -/
def frameClockBound : Nat := 9007199254740961

abbrev FrameClock := Fin frameClockBound

private def firstFrame : FrameClock := ⟨0, by decide⟩
private def firstPosition : Fin frameSize := ⟨0, by decide⟩

def frameEndSample (start : FrameClock) : Nat :=
  Codegen.Index.addNat start.val frameSize (by
    have h := start.isLt
    have limit : frameClockBound + frameSize ≤ 2 ^ 64 := by decide
    omega)

abbrev Lane := Fin 4

structure Timing where
  muSeconds : Float
  sigmaSeconds : Float
  internalSigmaHz : Float

structure Parameters where
  waiting : Timing
  moving : Timing
  targetInternalSigma : Float32

structure RoundInput where
  parameters : Parameters
  sampleRate : Float
  count : Fin 5
  initial : Bool

structure RoundState where
  seed : UInt64
  source : Vector Float32 4
  target : Vector Float32 4
  shape : Vector Float32 4
  waitingIncrement : Vector Float 4
  movingIncrement : Vector Float 4
  waitingSamples : Vector Float 4
  laneEndSamples : Vector Float 4
  roundSamples : Float
  initialFrameStart : FrameClock
  initialPosition : Fin frameSize

def nonnegative (x : Float) : Float := if 0 < x then x else 0

def absolute (x : Float) : Float := if x < 0 then -x else x

def maximum (x y : Float) : Float := if x < y then y else x

def unit (x : Float) : Float := if x < 0 then 0 else if 1 < x then 1 else x

/-- Box–Muller on Wandering's open-interval uniform source. A zero spread
requires no draws. -/
def drawNormal (mean deviation : Float) (seed : UInt64) : Float × UInt64 :=
  if deviation == 0 then (mean, seed)
  else
    let (u, seed) := WanderingRandomLFO.drawUnit seed
    let (v, seed) := WanderingRandomLFO.drawUnit seed
    (mean + deviation * Float.sqrt (-2 * Float.log u) * Float.cos (6.283185307179586 * v), seed)

def normal (mean deviation : Float) : StateM RoundState Float :=
  modifyGet fun state =>
    let (sample, seed) := drawNormal mean deviation state.seed
    (sample, { state with seed })

def uniform : StateM RoundState Float :=
  modifyGet fun state =>
    let draw := WanderingRandomLFO.drawUnit state.seed
    (draw.1, { state with seed := draw.2 })

def forLanes (count : Fin 5) (step : Lane → StateM RoundState PUnit) :
    StateM RoundState PUnit :=
  Fin.foldlM count.val (fun _ i =>
    step ⟨i.val, by have := i.isLt; have := count.isLt; omega⟩) ⟨⟩

def sampleTiming (count : Fin 5) (sampleRate : Float) (timing : Timing)
    (waiting : Bool) : StateM RoundState PUnit := do
  let center ← normal timing.muSeconds (nonnegative timing.sigmaSeconds)
  let centerRate := 1 / maximum (1 / sampleRate) (absolute center)
  let epsilon := 1 / (sampleRate * 3600)
  forLanes count fun lane => do
    let rate ← normal centerRate (nonnegative timing.internalSigmaHz)
    let increment := maximum epsilon (absolute rate / sampleRate)
    modify fun state =>
      if waiting then { state with waitingIncrement := state.waitingIncrement.set lane.val increment lane.isLt }
      else { state with movingIncrement := state.movingIncrement.set lane.val increment lane.isLt }

def sampleTargets (count : Fin 5) (deviation : Float32) (source : Bool) :
    StateM RoundState PUnit := do
  let center ← uniform
  forLanes count fun lane => do
    let value ← normal center (nonnegative deviation.toFloat)
    let target := (unit value).toFloat32
    modify fun state =>
      if source then { state with source := state.source.set lane.val target lane.isLt }
      else { state with target := state.target.set lane.val target lane.isLt }

/-- Snap the completion sample to the renderer's frame grid, using the same
multiplication test the voice uses near an integer reciprocal. -/
def laneEnd (wait increment : Float) : Float :=
  let candidate := Float.ceil ((wait + Float.ceil (1 / increment)) / frameSamples) * frameSamples
  let later := if (candidate - wait) * increment < 1 then candidate + frameSamples else candidate
  if 1 ≤ (later - frameSamples - wait) * increment then later - frameSamples else later

structure LaneCount where
  count : Fin 5

def measureRound (input : LaneCount) : StateM RoundState PUnit := do
  modify fun state => { state with
    roundSamples := 0
    initialFrameStart := firstFrame
    initialPosition := firstPosition }
  forLanes input.count fun lane => do
    modify fun state =>
      let wait := Float.ceil (1 / state.waitingIncrement.get lane)
      let ending := laneEnd wait (state.movingIncrement.get lane)
      { state with
        waitingSamples := state.waitingSamples.set lane.val wait lane.isLt
        laneEndSamples := state.laneEndSamples.set lane.val ending lane.isLt
        roundSamples := maximum state.roundSamples ending }

/-- Select the frame and the position within it using a uniform phase. The
floor and minimum operations can be interpreted over exact arithmetic. -/
def startupCoordinates {N : Type} [OfNat N 1] [Sub N] [Mul N] [Div N]
    (floor : N → N) (minimum : N → N → N) (width phase duration : N) : N × N :=
  let elapsed := minimum (floor (phase * duration)) (duration - 1)
  let start := floor (elapsed / width) * width
  (start, elapsed - start)

/-- Publish the two checked coordinates together. An out-of-range native
clock starts at the first sample of the round. -/
def boundedStartup (start position : Nat) : FrameClock × Fin frameSize :=
  if hs : start < frameClockBound then
    if hp : position < frameSize then (⟨start, hs⟩, ⟨position, hp⟩)
    else (firstFrame, firstPosition)
  else (firstFrame, firstPosition)

private def integralSample (samples : Float) : Nat :=
  Codegen.Index.saturatingToNat samples.toInt64.toInt

def startupFloatCoordinates (phase duration : Float) : Nat × Nat :=
  let (start, position) := startupCoordinates Float.floor
    (fun a b => if a < b then a else b) frameSamples phase duration
  (integralSample start, integralSample position)

def setInitialPosition (phase : Float) : StateM RoundState PUnit :=
  modify fun state =>
    let (start, position) := startupFloatCoordinates phase state.roundSamples
    let (start, position) := boundedStartup start position
    { state with initialFrameStart := start, initialPosition := position }

def sampleShapes (count : Fin 5) : StateM RoundState PUnit :=
  forLanes count fun lane => do
    let shape ← uniform
    modify fun state => { state with shape := state.shape.set lane.val shape.toFloat32 lane.isLt }

def prepareRoundWith (initial : Bool)
    (sampleSource copySource wait move target shapes measure startup : StateM RoundState PUnit) :
    StateM RoundState PUnit := do
  if initial then sampleSource else copySource
  wait
  move
  target
  shapes
  measure
  if initial then startup

/-- Generate all lane parameters and measure the new gang before playback. -/
def prepareRound (input : RoundInput) : StateM RoundState PUnit :=
  prepareRoundWith input.initial
    (sampleTargets input.count input.parameters.targetInternalSigma true)
    (modify fun state => { state with source := state.target })
    (sampleTiming input.count input.sampleRate input.parameters.waiting true)
    (sampleTiming input.count input.sampleRate input.parameters.moving false)
    (sampleTargets input.count input.parameters.targetInternalSigma false)
    (sampleShapes input.count) (measureRound ⟨input.count⟩)
    (do
      let phase ← uniform
      setInitialPosition phase)

section Playback

variable {R : Type} [Widening R] [LaneOps R] [LaneOps (WideType R)]
  [OfNat R 1] [OfScientific R] [Add R] [Sub R] [Mul R] [Trig R]
  [OfNat (WideType R) 0] [OfNat (WideType R) 1]
  [Sub (WideType R)] [Mul (WideType R)] [IfLess (WideType R)]

structure Segment (R : Type) [Widening R] where
  source : R
  target : R
  shape : R
  waitingSamples : WideType R
  movingIncrement : WideType R

structure PlaybackState (R : Type) [Widening R] where
  source : R
  target : R
  shape : R
  waitingSamples : WideType R
  movingIncrement : WideType R
  frameStart : R
  frameEnd : R
  frameDelta : R
  output : R
  framePosition : Fin (frameSize + 1)
  frameStartSamples : FrameClock
  roundSamples : Float
  sampleRate : Float
  hasRound : Bool

structure Install (R : Type) [Widening R] where
  source : R
  target : R
  shape : R
  waitingSamples : WideType R
  movingIncrement : WideType R
  frameStartSamples : FrameClock
  position : Fin frameSize
  roundSamples : Float

structure Sample where
  period : Float

private def curve (source target shape phase : R) : R :=
  let smooth := 0.5 - Trig.cos2pi (phase * 0.5) * 0.5
  let weight := shape * smooth + (1 - shape) * phase
  target * weight + source * (1 - weight)

def evaluate (segment : Segment R) (elapsed : WideType R) : R :=
  let t := elapsed - segment.waitingSamples
  let moving := IfLess.ifLess t 0 0 t
  let progress := moving * segment.movingIncrement
  let phase := Widening.narrow (IfLess.ifLess 1 progress 1 progress)
  curve segment.source segment.target segment.shape phase

def interpolateFrame {N : Type} [Add N] [Mul N] (left delta fraction : N) : N :=
  left + delta * fraction

def evaluateAt (segment : Segment R) (elapsed : Nat) : R :=
  evaluate segment (LaneOps.splatNat elapsed)

/-- Install the frame containing the shared start position, including its two
endpoints and their difference. -/
def install (input : Install R) : StateM (PlaybackState R) PUnit := do
  let state : PlaybackState R ← get
  let segment : Segment R := ⟨input.source, input.target, input.shape,
    input.waitingSamples, input.movingIncrement⟩
  let start := input.frameStartSamples
  let left := evaluateAt segment start.val
  let right := evaluateAt segment (frameEndSample start)
  set { state with
    source := input.source
    target := input.target
    shape := input.shape
    waitingSamples := input.waitingSamples
    movingIncrement := input.movingIncrement
    frameStart := left
    frameEnd := right
    frameDelta := right - left
    output := left
    framePosition := ⟨input.position.val, Nat.lt_succ_of_lt input.position.isLt⟩
    frameStartSamples := start
    roundSamples := input.roundSamples
    hasRound := true }

/-- Advance the exhausted frame, or request a new random round. The frame
clock is a shared scalar, including the comparison with the round end. -/
def renewFrame (input : Sample) : StateM (PlaybackState R) Bool := do
  let state : PlaybackState R ← get
  let start := frameEndSample state.frameStartSamples
  let rate := 1 / input.period
  if h : start < frameClockBound then
    if state.hasRound = true ∧ Float.ofNat start < state.roundSamples then
      let segment : Segment R := ⟨state.source, state.target, state.shape,
        state.waitingSamples, state.movingIncrement⟩
      let start : FrameClock := ⟨start, h⟩
      let left := state.frameEnd
      let right := evaluateAt segment (frameEndSample start)
      set { state with
        frameStart := left
        frameEnd := right
        frameDelta := right - left
        framePosition := 0
        frameStartSamples := start
        sampleRate := rate }
      pure false
    else
      set { state with sampleRate := rate }
      pure true
  else
    set { state with sampleRate := rate }
    pure true

def renderFrameSample (index : Fin frameSize) : StateM (PlaybackState R) PUnit := do
  let fraction : R := LaneOps.splatNat index.val * 0.03125
  let next := Codegen.Index.addNat index.val 1 (by have := index.isLt; unfold frameSize at this; omega)
  modify fun state => { state with
    output := interpolateFrame state.frameStart state.frameDelta fraction
    framePosition := ⟨next, Nat.succ_lt_succ index.isLt⟩ }

/-- Return false when the caller needs to renew the frame. A rendered sample
only writes its output and advances the bounded scalar cursor. -/
def tick (_ : PUnit.{1}) : StateM (PlaybackState R) Bool := do
  let state : PlaybackState R ← get
  let index := state.framePosition.val
  if h : index < frameSize then
    renderFrameSample ⟨index, h⟩
    pure true
  else
    pure false

end Playback

section Processor

open DSP

variable {R : Type} {lanes : Nat} [Widening R] [LaneOps R] [LaneOps (WideType R)]
  [OfNat R 1] [OfScientific R] [Add R] [Sub R] [Mul R] [Trig R]
  [OfNat (WideType R) 0] [OfNat (WideType R) 1]
  [Sub (WideType R)] [Mul (WideType R)] [IfLess (WideType R)]
  [GatherScalars lanes R Float32] [GatherScalars lanes (WideType R) Float]

structure ProcessorState (R : Type) [Widening R] where
  playback : PlaybackState R
  round : RoundState

structure ProcessorInput where
  parameters : Parameters
  period : Float
  count : Fin 5

private def packed {P S : Type} [GatherScalars lanes P S] [OfNat S 0] (values : Vector S 4) : P :=
  GatherScalars.gather (lanes := lanes) fun lane =>
    if h : lane.val < 4 then values.get ⟨lane.val, h⟩ else 0

private def loadPrepared (round : RoundState) : StateM (PlaybackState R) PUnit :=
  install ⟨packed (lanes := lanes) round.source, packed (lanes := lanes) round.target,
    packed (lanes := lanes) round.shape, packed (lanes := lanes) round.waitingSamples,
    packed (lanes := lanes) round.movingIncrement, round.initialFrameStart, round.initialPosition,
    round.roundSamples⟩

private def processWith {A : Type} (input : ProcessorInput)
    (observe : Bool → StateM (ProcessorState R) A) : StateM (ProcessorState R) A := do
  if !input.period.isFinite || input.period ≤ 0 then observe false
  else if ← focus ProcessorState.playback (fun s playback => { s with playback }) (tick ⟨⟩) then observe false
  else
    let newRound ← focus ProcessorState.playback (fun s playback => { s with playback }) (renewFrame ⟨input.period⟩)
    if newRound then
      let playback := (← get).playback
      let roundInput := ⟨input.parameters, playback.sampleRate, input.count, !playback.hasRound⟩
      focus ProcessorState.round (fun s round => { s with round }) (prepareRound roundInput)
      let round := (← get).round
      focus ProcessorState.playback (fun s playback => { s with playback }) (loadPrepared (lanes := lanes) round)
    focus ProcessorState.playback (fun s playback => { s with playback }) do
      let index := (← get).framePosition.val
      if h : index < frameSize then renderFrameSample ⟨index, h⟩
    observe newRound

def process (input : ProcessorInput) : StateM (ProcessorState R) Bool :=
  processWith (lanes := lanes) input pure

def nextValue (input : ProcessorInput) : StateM (ProcessorState R) R :=
  processWith (lanes := lanes) input fun _ => do pure (← get).playback.output

@[reducible] def processor : StatefulProcessor (ProcessorState R) ProcessorInput Bool := ⟨process (lanes := lanes)⟩

@[reducible] def valueProcessor : StatefulProcessor (ProcessorState R) ProcessorInput R :=
  ⟨nextValue (lanes := lanes)⟩

end Processor

structure ForecastSample where
  source : Float32
  target : Float32
  shape : Float32
  progress : Float

/-- History and the UI forecast clamp the recorded shape and the computed
progress. With zero as the first max operand, unordered values map to zero. -/
def forecast (input : ForecastSample) : Float32 :=
  let phase := (minValue 1 (maxValue 0 input.progress)).toFloat32
  let shape := minValue 1 (maxValue 0 input.shape)
  curve input.source input.target shape phase

structure HistorySample where
  source : Float32
  target : Float32
  shape : Float32
  waitingSamples : Float
  movingIncrement : Float
  elapsed : Float

/-- Reconstruct a frame at a fractional sample position from recorded timing.
Keep the frame coordinates in double precision, including negative positions
used when a UI query looks back before the selected round. -/
def evaluateHistory (input : HistorySample) : Float32 :=
  let start := Float.floor (input.elapsed / frameSamples) * frameSamples
  let atEndpoint := fun elapsed =>
    forecast ⟨input.source, input.target, input.shape,
      (elapsed - input.waitingSamples) * input.movingIncrement⟩
  let left := atEndpoint start
  let right := atEndpoint (start + frameSamples)
  let fraction := ((input.elapsed - start) / frameSamples).toFloat32
  interpolateFrame left (right - left) fraction

def forecastFloat (input : ForecastSample) : Float32 :=
  forecast input

def evaluateHistoryFloat (input : HistorySample) : Float32 :=
  evaluateHistory input
end DSP.GangedRandomLFO
