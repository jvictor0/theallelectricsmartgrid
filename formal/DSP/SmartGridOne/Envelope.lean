import DSP.SmartGridOne.FixedCurve
import DSP.AHD.Playback
import DSP.Channels.Gather
import DSP.TuningSpec
import Nonagon.Processor

namespace SmartGridOne.Envelope

open DSP

inductive Role where
  | amp
  | modulation
  | excitation

structure Ranges (R : Type) where
  attackMin : R
  attackLogRatio : R
  decayMin : R
  decayLogRatio : R
  holdLogBase : R
  holdDenominator : R

/-- Binary32 coefficients from the two existing AHD duration profiles. The
four-second reference cycle is independent of the audio sample rate. -/
def fixedRanges (R : Type) [OfScientific R] (excitation : Bool) : Ranges R :=
  ⟨1.60000002384185791015625,
    if excitation then 14.6096401214599609375 else 11.28771209716796875,
    if excitation then 1.60000002384185791015625 else 0.4000000059604644775390625,
    if excitation then 12.28771209716796875 else 9.9657840728759765625,
    9.90839290618896484375, 960.0⟩

section Curves

variable {R : Type} [OfNat R 0] [OfNat R 1] [OfNat R 16] [OfScientific R]
  [IfLess R] [LaneOps R] [UnitPhaseBounds R] [ParameterOrder R] [Mul R] [Div R] [Sub R] [DelayMath R]

def attackAt (r : Ranges R) (x : R) : R :=
  ParameterCurve.exponential r.attackMin r.attackLogRatio x

def decayAt (r : Ranges R) (x : R) : R :=
  ParameterCurve.exponential r.decayMin r.decayLogRatio x

def holdAt (r : Ranges R) (x : R) : R :=
  ParameterCurve.zeroedPrepared r.holdLogBase r.holdDenominator x * 16

open ParameterCurve in
structure RangesValid (r : Ranges R) : Prop where
  profile : ∃ excitation, r = fixedRanges R excitation
  zero : UnitPhaseBounds.contains (0 : R)
  reverse : ∀ k : KnobValue R, UnitPhaseBounds.contains (1 - k.val)
  attackMin : InBounds r.attackMin (lower r.attackMin (attackAt r 1)) (upper r.attackMin (attackAt r 1))
  decayMin : InBounds r.decayMin (lower r.decayMin (decayAt r 1)) (upper r.decayMin (decayAt r 1))
  holdZero : InBounds (0 : R) 0 (holdAt r 1)
  attack : ExpBounds r.attackMin r.attackLogRatio
  decay : ExpBounds r.decayMin r.decayLogRatio
  hold : ∀ x : KnobValue R, InBounds (holdAt r x.val) 0 (holdAt r 1)

variable (R) in
structure State where
  ranges : CertifiedSpec (Ranges R) RangesValid
  attack : ParameterCurve.ExpCache ranges.val.attackMin ranges.val.attackLogRatio
  hold : ZeroedExpParam.Fixed R (holdAt ranges.val 1)
  decay : ParameterCurve.ExpCache ranges.val.decayMin ranges.val.decayLogRatio

end Curves

/-- Both constructors use one of the two proved startup profiles. -/
class FixedProfiles (R : Type) [IfLess R] [UnitPhaseBounds R] [ParameterOrder R] [OfNat R 0] [OfNat R 1]
    [OfNat R 16] [OfScientific R] [DelayMath R] [Mul R] [Sub R] [Div R] : Prop where
  valid : ∀ excitation, RangesValid (fixedRanges R excitation)

structure Controls (R : Type) where
  attackIncrement : R
  holdLoops : R
  decayIncrement : R
  amplitude : R
  positivePolarity : Bool

structure Knobs (R : Type) [UnitPhaseBounds R] where
  attack : KnobValue R
  hold : KnobValue R
  decay : KnobValue R
  amplitude : KnobValue R
  positivePolarity : Bool

private def roleId (trio : Trio) (role : Role) (amp mod exc : Trio → EncoderId) : EncoderId :=
  match role with
  | .amp => amp trio
  | .modulation => mod trio
  | .excitation => exc trio

def readKnobs {R : Type} [UnitPhaseBounds R] (encoders : Encoders R) (trio : Trio) (role : Role) : Knobs R :=
  have bound := trio.isLt
  let attackKnob := encoders.getNormalized (roleId trio role .ampAHDAttack .modAHDAttack .pmahdAttack) (by
    cases role <;> simp [roleId, EncoderId.isBipolar, EncoderId.ampAHDAttack, EncoderId.modAHDAttack,
      EncoderId.pmahdAttack, Codegen.Index.addNat] <;> omega)
  let holdKnob := encoders.getNormalized (roleId trio role .ampAHDHold .modAHDHold .pmahdHold) (by
    cases role <;> simp [roleId, EncoderId.isBipolar, EncoderId.ampAHDHold, EncoderId.modAHDHold,
      EncoderId.pmahdHold, Codegen.Index.addNat] <;> omega)
  let decayKnob := encoders.getNormalized (roleId trio role .ampAHDDecay .modAHDDecay .pmahdDecay) (by
    cases role <;> simp [roleId, EncoderId.isBipolar, EncoderId.ampAHDDecay, EncoderId.modAHDDecay,
      EncoderId.pmahdDecay, Codegen.Index.addNat] <;> omega)
  let amplitude := encoders.getNormalized (roleId trio role .ampAmplitude .modAmplitude .pmAmplitude) (by
    cases role <;> simp [roleId, EncoderId.isBipolar, EncoderId.ampAmplitude, EncoderId.modAmplitude,
      EncoderId.pmAmplitude, Codegen.Index.addNat] <;> omega)
  let polarity := match role with | .modulation => true | _ => false
  ⟨attackKnob, holdKnob, decayKnob, amplitude, polarity⟩

section Tuning

variable {R : Type} [OfNat R 0] [OfNat R 1] [OfNat R 16] [OfScientific R]
  [IfLess R] [LaneOps R] [UnitPhaseBounds R] [ParameterOrder R] [Mul R] [Div R] [Sub R] [DelayMath R]

variable (R) in
structure Spec where
  ranges : CertifiedSpec (Ranges R) RangesValid
  attack : ParameterCurve.ExpRange ranges.val.attackMin ranges.val.attackLogRatio
  hold : InRange (0 : R) (holdAt ranges.val 1)
  decay : ParameterCurve.ExpRange ranges.val.decayMin ranges.val.decayLogRatio
  amplitude : KnobValue R
  positivePolarity : Bool

def tune (knobs : Knobs R) : StateM (State R) (Spec R) := do
  focusIndexed State.ranges State.attack (fun s attack => {s with attack}) fun r => do
    let k := knobs.attack
    let _ ← ParameterCurve.updateExpWith _ _ r.property.attack ⟨1 - k.val, r.property.reverse k⟩
    pure ⟨⟩
  focusIndexed State.ranges State.decay (fun s decay => {s with decay}) fun r => do
    let k := knobs.decay
    let _ ← ParameterCurve.updateExpWith _ _ r.property.decay ⟨1 - k.val, r.property.reverse k⟩
    pure ⟨⟩
  focusIndexed (Child := fun r : CertifiedSpec (Ranges R) RangesValid => ZeroedExpParam.Fixed R (holdAt r.val 1))
    State.ranges State.hold (fun s hold => {s with hold}) fun r =>
    letI : ZeroedExpParam.Profile R (holdAt r.val 1) :=
      ⟨r.val.holdLogBase, r.val.holdDenominator, some 16, r.property.hold⟩
    do
      let _ ← ZeroedExpParam.Fixed.update knobs.hold
      pure ⟨⟩
  readState fun s => ⟨s.ranges, s.attack.mapped, s.hold.mapped, s.decay.mapped, knobs.amplitude, knobs.positivePolarity⟩

end Tuning

structure Muting where
  enabled : Bool
  gate : Bool
  phaseDelta : Float

structure EventPayload (A : Type) where
  present : Bool
  value : A

structure HistoryChange where
  noteStarted : Nonagon.Voice → Bool
  crossings : Nonagon.Trio → EventPayload (Nonagon.SampleCrossing Float)
  started : Bool

/-- The native packet retains initialized payload fields when an event is
absent. The flags control whether playback observes a crossing or a note. -/
structure HistoryPacket where
  change : EventPayload HistoryChange
  controls : Nonagon.SampleControls Float

private def playbackFromPacket (packet : HistoryPacket) (voice : Nonagon.Voice)
    (settings : AHD.Playback.Settings Float) : AHD.Playback.Sample Float :=
  let trio := Nonagon.trioOf voice
  let lane : Fin 3 := ⟨Codegen.Index.modNat voice.val 3 (by decide), by
    exact Nat.mod_lt _ (by decide)⟩
  let control := packet.controls.ahd trio
  let change := packet.change
  let edge := change.value.crossings trio
  let crossed := change.present && edge.present
  let forward := crossed && decide (edge.value.direction = .forward)
  let backward := crossed && decide (edge.value.direction = .backward)
  ⟨settings, control.deltas, control.events.holdFactor, forward, backward, control.events.trigger lane,
    backward && change.value.noteStarted voice, control.events.release lane,
    control.events.subsampleTrigger, edge.value.phase, packet.controls.phase,
    packet.controls.transportRunning, change.present && change.value.started, control.turnaroundPhase⟩

structure PlaybackRequest where
  packet : BorrowedInput (Nonagon.ProcessOutput Float)
  voice : Nonagon.Voice
  settings : AHD.Playback.Settings Float

def playbackInput (input : PlaybackRequest) : AHD.Playback.Sample Float :=
  let packet := input.packet.value
  let change : HistoryChange := ⟨fun voice => packet.change.any (fun value => value.noteStarted voice),
    fun trio => let edge := packet.change.bind fun value => value.crossings trio
                ⟨edge.isSome, edge.getD ⟨0, .forward⟩⟩, packet.change.any (·.started)⟩
  playbackFromPacket ⟨⟨packet.change.isSome, change⟩, packet.controls⟩ input.voice input.settings

structure HistorySignal where
  packet : BorrowedInput HistoryPacket
  voice : Nonagon.Voice
  releaseFactor : Float

structure LaneSignal where
  history : HistorySignal
  standalone : BorrowedInput (AHD.Input Float)
  standaloneCrossed : Bool
  muting : Muting

structure Signal where
  useHistory : Bool
  lane : LaneSignal

structure Live (Signal : Type) where
  trio : Trio
  role : Role
  signal : Signal

structure Frame (R Signal : Type) [UnitPhaseBounds R] where
  encoders : Encoders R
  live : Live Signal

structure Observation where
  /-- Idle, running and release, in that order. -/
  stage : Fin 3
  changed : Bool
  triggered : Bool
  voiceCellCrossed : Bool
  endBeforeTrigger : Bool
  endAfterCrossing : Bool
  amplitude : Float32

private def initialObservation : Observation := ⟨0, false, false, false, false, false, 1⟩

structure Core where
  standalone : AHD.Memory Float
  mutingLevel : Float
  playback : AHD.Playback.Memory Float
  observation : Observation

structure ProcessorState (R Voices : Type) [OfNat R 0] [OfNat R 1] [OfNat R 16] [OfScientific R]
    [IfLess R] [LaneOps R] [UnitPhaseBounds R] [ParameterOrder R] [Mul R] [Div R] [Sub R] [DelayMath R] where
  spec : Controls R
  mapping : State R
  core : Voices

structure ModuleState (R Voices : Type) [OfNat R 0] [OfNat R 1] [OfNat R 16] [OfScientific R]
    [IfLess R] [LaneOps R] [UnitPhaseBounds R] [ParameterOrder R] [Mul R] [Div R] [Sub R] [DelayMath R] where
  processor : ProcessorState R Voices

structure Output where
  level : Float
  idle : Bool
  releasing : Bool
  sample : Float32
  amplitude : Float32
  muting : Float32

structure Events where
  triggered : Bool
  crossed : Bool

private def historyEvents (controls : Nonagon.SampleControls Float) (voice : Nonagon.Voice) : Events :=
  let lane : Fin 3 := ⟨Codegen.Index.modNat voice.val 3 (by decide), Nat.mod_lt _ (by decide)⟩
  let events := (controls.ahd (Nonagon.trioOf voice)).events
  ⟨events.trigger lane, events.voiceCellCrossed⟩

private def observe (output : Output) (events : Events) (recordRetrigger : Bool) : StateM Observation PUnit := do
  let previous ← readState Observation.stage
  let stage : Fin 3 := if output.idle then 0 else if output.releasing then 2 else 1
  set (⟨stage, previous.val != stage.val, events.triggered, events.crossed,
    recordRetrigger && events.triggered && (previous.val != 0),
    events.crossed && output.idle, output.amplitude⟩ : Observation)

private def observeVoice (output : Output) (events : Events) (recordRetrigger : Bool) : StateM Core PUnit :=
  focus Core.observation (fun s observation => {s with observation}) (observe output events recordRetrigger)

private def mute (signal : Muting) (ctrl : Controls Float32) : StateM Float Float32 := do
  let previous ← get
  if signal.enabled then
    let delta := if signal.phaseDelta < 0 then -signal.phaseDelta else signal.phaseDelta
    let next := if signal.gate then minValue 1 (previous + delta * ctrl.attackIncrement.toFloat)
      else maxValue 0 (previous - delta * ctrl.decayIncrement.toFloat)
    set next
    pure next.toFloat32
  else
    pure previous.toFloat32

private def runStandalone (active : Bool) (input : AHD.Input Float) :
    StateM (AHD.Memory Float) (AHD.Playback.Output Float) := do
  let memory ← get
  if active || memory.armed || input.trigger then
    let status ← AHD.processFloat input
    let level ← readState AHD.Memory.rawOutput
    pure ⟨level, status.idle, status.releasing⟩
  else
    pure ⟨memory.rawOutput, true, false⟩

structure PreparedSignal where
  useHistory : Bool
  history : PlaybackRequest
  standalone : BorrowedInput (AHD.Input Float)
  standaloneCrossed : Bool
  amplitude : Float32
  positivePolarity : Bool
  muting : Muting
  mutingAttack : Float32
  mutingDecay : Float32

private def renderEnvelope {S : Type} (positivePolarity : Bool) (amplitude muting : Float32)
    (run : StateM S (AHD.Playback.Output Float)) : StateM S Output := do
  let result ← run
  let scaled := result.level * amplitude.toFloat
  let sample := (if positivePolarity then scaled else (1 - amplitude.toFloat) + scaled).toFloat32
  pure ⟨result.level, result.idle, result.releasing, sample, amplitude, muting⟩

private def preparedOutput {S : Type} (input : PreparedSignal) (mutingStep : StateM S Float32)
    (history standalone : StateM S (AHD.Playback.Output Float)) : StateM S Output := do
  let muting ← mutingStep
  let amplitude := if input.muting.enabled then 1 - (1 - input.amplitude) * muting else input.amplitude
  renderEnvelope input.positivePolarity amplitude muting (if input.useHistory then history else standalone)

private def keepLevel (level : Float) : StateM (AHD.Memory Float) PUnit :=
  modify fun state => {state with rawOutput := level}

private def playCore (input : AHD.Playback.Sample Float) : StateM Core (AHD.Playback.Output Float) := do
  let result ← focus Core.playback (fun s playback => {s with playback}) (AHD.Playback.processFloat input)
  focus Core.standalone (fun s standalone => {s with standalone}) (keepLevel result.level)
  pure result

private def preparedEvents (input : PreparedSignal) : Events :=
  if input.useHistory then historyEvents input.history.packet.value.controls input.history.voice
  else ⟨input.standalone.value.trigger, input.standaloneCrossed⟩

def preparedVoice (input : PreparedSignal) : StateM Core Output := do
  let output ← preparedOutput input (focus Core.mutingLevel (fun s mutingLevel => {s with mutingLevel})
    (mute input.muting ⟨input.mutingAttack, 0, input.mutingDecay, input.amplitude, input.positivePolarity⟩))
    (playCore (playbackInput input.history))
    (do
      let active ← readState fun state => state.observation.stage.val != 0
      focus Core.standalone (fun s standalone => {s with standalone}) (runStandalone active input.standalone.value))
  observeVoice output (preparedEvents input) input.muting.enabled
  pure output

private def historySample (ctrl : Controls Float32) (input : HistorySignal) : AHD.Playback.Sample Float :=
  let settings := AHD.Playback.Settings.mk ctrl.attackIncrement.toFloat ctrl.holdLoops.toFloat
    ctrl.decayIncrement.toFloat input.releaseFactor
  playbackFromPacket input.packet.value input.voice settings

private def runDirect (ctrl : Controls Float32) (input : AHD.Input Float) :
    StateM Core (AHD.Playback.Output Float) := do
  let active ← readState fun state => state.observation.stage.val != 0
  focus Core.standalone (fun s standalone => {s with standalone})
    (runStandalone active { input with
      attackIncrement := ctrl.attackIncrement.toFloat
      holdLoops := ctrl.holdLoops.toFloat
      decayIncrement := ctrl.decayIncrement.toFloat })

private def muteVoice (ctrl : Controls Float32) (signal : Muting) : StateM Core Float32 :=
  focus Core.mutingLevel (fun s mutingLevel => {s with mutingLevel}) (mute signal ctrl)

private def runEnvelope (ctrl : Controls Float32) (mutingSignal : Muting)
    (run : StateM Core (AHD.Playback.Output Float)) :
    StateM Core Output := do
  let muting ← muteVoice ctrl mutingSignal
  let amplitude := if mutingSignal.enabled then 1 - (1 - ctrl.amplitude) * muting else ctrl.amplitude
  renderEnvelope ctrl.positivePolarity amplitude muting run

instance {R Voices : Type} [OfNat R 0] [OfNat R 1] [OfNat R 16] [OfScientific R]
    [IfLess R] [LaneOps R] [UnitPhaseBounds R] [ParameterOrder R] [Mul R] [Div R] [Sub R] [DelayMath R] :
    SetsCoefficients (ProcessorState R Voices) (Spec R) where
  setCoefficients spec := do
    modify fun state => {state with spec := ⟨spec.attack.val, spec.hold.val, spec.decay.val,
      spec.amplitude.val, spec.positivePolarity⟩}

def voiceGain {R : Type} [OfNat R 1] [OfNat R 9] [OfScientific R] [Mul R] [Div R] [Sub R]
    [DelayMath R] (enabled : Bool) (sample : R) : R :=
  if enabled then ParameterCurve.zeroedPrepared 3.321928094887362 9 sample else sample

structure MonoOutput where
  voice : Output
  voiceGain : Float32

def monoSample {R : Type} [OfNat R 0] [OfNat R 1] [OfNat R 16] [OfScientific R]
    [IfLess R] [LaneOps R] [UnitPhaseBounds R] [ParameterOrder R] [Mul R] [Div R] [Sub R] [DelayMath R]
    (toSample : R → Float32) (signal : Signal) : StateM (ProcessorState R Core) MonoOutput := do
  let c ← readState ProcessorState.spec
  let controls := Controls.mk (toSample c.attackIncrement) (toSample c.holdLoops) (toSample c.decayIncrement)
    (toSample c.amplitude) c.positivePolarity
  let output ← focus ProcessorState.core (fun s core => {s with core}) do
    let lane := signal.lane
    let output ← if signal.useHistory then
        runEnvelope controls lane.muting (playCore (historySample controls lane.history))
      else runEnvelope controls lane.muting (runDirect controls lane.standalone.value)
    let events := if signal.useHistory then historyEvents lane.history.packet.value.controls lane.history.voice
      else ⟨lane.standalone.value.trigger, lane.standaloneCrossed⟩
    observeVoice output events lane.muting.enabled
    pure output
  pure ⟨output, voiceGain signal.lane.muting.enabled output.sample⟩

@[reducible] private def envelopeModule {R Voices Signal Output : Type}
    [OfNat R 0] [OfNat R 1] [OfNat R 16] [OfScientific R]
    [IfLess R] [LaneOps R] [UnitPhaseBounds R] [ParameterOrder R] [Mul R] [Div R] [Sub R] [DelayMath R] :
    Module (Encoders R) (ModuleState R Voices) (Live Signal)
      (ProcessorState R Voices) (Spec R) Signal Output where
  Valid _ _ := True
  getProc := ModuleState.processor
  putProc s processor := {s with processor}
  procInput := Live.signal
  makeSpec encoders input _ :=
    focus ModuleState.processor (fun s processor => {s with processor}) <|
      focus ProcessorState.mapping (fun s mapping => {s with mapping}) (tune (readKnobs encoders input.trio input.role))

instance {R : Type} [OfNat R 0] [OfNat R 1] [OfNat R 16] [OfScientific R]
    [IfLess R] [LaneOps R] [UnitPhaseBounds R] [ParameterOrder R] [Mul R] [Div R] [Sub R] [DelayMath R] :
    Module (Encoders R) (ModuleState R Core) (Live Signal) (ProcessorState R Core) (Spec R) Signal MonoOutput :=
  envelopeModule

def runMono {R : Type} [OfNat R 0] [OfNat R 1] [OfNat R 16] [OfScientific R]
    [IfLess R] [LaneOps R] [UnitPhaseBounds R] [ParameterOrder R] [Mul R] [Div R] [Sub R] [DelayMath R]
    (toSample : R → Float32) (frame : Frame R Signal) : StateM (ModuleState R Core) MonoOutput :=
  letI : StatefulProcessor (ProcessorState R Core) Signal MonoOutput := ⟨monoSample toSample⟩
  fun state => runModule frame.encoders frame.live trivial state

def process (frame : Frame Float32 Signal) : StateM (ModuleState Float32 Core) MonoOutput :=
  runMono id frame

structure LocalVoice where
  standalone : AHD.Memory Float
  mutingLevel : Float
  observation : Observation

structure TrioVoices where
  localVoices : Fin 3 → LocalVoice
  historyVoices : Fin 3 → AHD.Playback.Memory Float

private def localLane {A : Type} (lane : Fin 3) (step : StateM LocalVoice A) :
    StateM TrioVoices A :=
  focus TrioVoices.localVoices (fun s localVoices => {s with localVoices}) (focusFunctionElement lane step)

private def standaloneLane {A : Type} (lane : Fin 3) (step : StateM (AHD.Memory Float) A) :
    StateM TrioVoices A :=
  localLane lane (focus LocalVoice.standalone (fun s standalone => {s with standalone}) step)

private def historyLane {A : Type} (lane : Fin 3) (step : StateM (AHD.Playback.Memory Float) A) :
    StateM TrioVoices A :=
  focus TrioVoices.historyVoices (fun s historyVoices => {s with historyVoices}) (focusFunctionElement lane step)

private def playLane (lane : Fin 3) (input : AHD.Playback.Sample Float) :
    StateM TrioVoices (AHD.Playback.Output Float) := do
  let result ← historyLane lane (AHD.Playback.processFloat input)
  standaloneLane lane (keepLevel result.level)
  pure result

private def muteLane (lane : Fin 3) (signal : Muting) (ctrl : Controls Float32) :
    StateM TrioVoices Float32 :=
  localLane lane (focus LocalVoice.mutingLevel (fun s mutingLevel => {s with mutingLevel}) (mute signal ctrl))

private def observeLane (lane : Fin 3) (output : Output) (events : Events) (recordRetrigger : Bool) :
    StateM TrioVoices PUnit :=
  localLane lane (focus LocalVoice.observation (fun s observation => {s with observation})
    (observe output events recordRetrigger))

structure LiveEnvelope where
  deltaPhase : Float
  releaseDelta : Float
  holdFactor : Float
  releaseFactor : Float32
  trig : Bool
  release : Bool
  voiceCellCrossed : Bool

structure TrioSignal where
  useHistory : Bool
  history : BorrowedInput HistoryPacket
  envelopes : BorrowedInput (Fin 3 → LiveEnvelope)
  firstVoice : Fin 7
  mutingGates : Vector Bool 3
  mutingPhaseDelta : Float
  useVoiceGain : Bool

structure TrioOutput (R : Type) where
  first : Output
  second : Output
  third : Output
  voiceGain : R

instance {R : Type} [OfNat R 0] [OfNat R 1] [OfNat R 16] [OfScientific R]
    [IfLess R] [LaneOps R] [UnitPhaseBounds R] [ParameterOrder R] [Mul R] [Div R] [Sub R] [DelayMath R] : Module (Encoders R) (ModuleState R TrioVoices)
    (Live TrioSignal) (ProcessorState R TrioVoices) (Spec R) TrioSignal (TrioOutput R) :=
  envelopeModule

variable {R : Type} [LaneOps R] [ParameterOrder R] [GatherScalars 3 R Float32]
  [reader : ReadLane 3 R Float32]
  [OfNat R 0] [OfNat R 16] [IfLess R] [UnitPhaseBounds R]

private def controlsAt (controls : Controls R) (lane : Fin 3) : Controls Float32 :=
  let read := fun value => @ReadLane.read 3 R Float32 reader value lane
  ⟨read controls.attackIncrement, read controls.holdLoops, read controls.decayIncrement,
    read controls.amplitude, controls.positivePolarity⟩

private def runTrio [OfNat R 1] [OfNat R 9] [OfScientific R] [Mul R] [Div R] [Sub R] [DelayMath R]
    (controls : Controls R) (signal : TrioSignal) (events : Fin 3 → Events)
    (run : Fin 3 → Controls Float32 → StateM TrioVoices (AHD.Playback.Output Float)) :
    StateM TrioVoices (TrioOutput R) := do
  let stepMute : Fin 3 → StateM TrioVoices Float32 := fun lane =>
    muteLane lane ⟨signal.useVoiceGain, signal.mutingGates.get lane, signal.mutingPhaseDelta⟩
      (controlsAt controls lane)
  let firstMute ← stepMute 0
  let secondMute ← stepMute 1
  let thirdMute ← stepMute 2
  let amplitudes := if signal.useVoiceGain then
    let levels : R := GatherScalars.gather (lanes := 3) fun lane =>
      if lane.val == 0 then firstMute else if lane.val == 1 then secondMute else thirdMute
    1 - (1 - controls.amplitude) * levels
  else controls.amplitude
  let step : Fin 3 → Float32 → StateM TrioVoices Output := fun lane muting => do
    let ctrl := controlsAt controls lane
    let amplitude := @ReadLane.read 3 R Float32 reader amplitudes lane
    let output ← renderEnvelope ctrl.positivePolarity amplitude muting (run lane ctrl)
    observeLane lane output (events lane) signal.useVoiceGain
    pure output
  let first ← step 0 firstMute
  let second ← step 1 secondMute
  let third ← step 2 thirdMute
  let packed := GatherScalars.gather (lanes := 3) (R := R) fun lane =>
    if lane.val == 0 then first.sample else if lane.val == 1 then second.sample else third.sample
  pure ⟨first, second, third, voiceGain signal.useVoiceGain packed⟩

instance [OfNat R 1] [OfNat R 9] [OfScientific R] [Mul R] [Div R] [Sub R] [DelayMath R] :
    StatefulProcessor (ProcessorState R TrioVoices) TrioSignal (TrioOutput R) where
  process signal := do
    let controls ← focus ProcessorState.spec (fun s spec => {s with spec}) get
    focus ProcessorState.core (fun s core => {s with core}) <|
      if signal.useHistory then
        let voice := fun (lane : Fin 3) => Codegen.Index.addFin signal.firstVoice.val lane.val 9 (by omega)
        runTrio controls signal (fun lane => historyEvents signal.history.value.controls (voice lane)) fun lane ctrl =>
          playLane lane (historySample ctrl ⟨signal.history, voice lane, (signal.envelopes.value lane).releaseFactor.toFloat⟩)
      else
        runTrio controls signal (fun lane =>
          let envelope := signal.envelopes.value lane
          ⟨envelope.trig, envelope.voiceCellCrossed⟩) fun lane ctrl => do
          let active ← localLane lane (readState fun state => state.observation.stage.val != 0)
          let envelope := signal.envelopes.value lane
          standaloneLane lane (runStandalone active ⟨envelope.deltaPhase, envelope.releaseDelta, envelope.holdFactor,
            ctrl.attackIncrement.toFloat, ctrl.holdLoops.toFloat, ctrl.decayIncrement.toFloat,
            envelope.releaseFactor.toFloat, envelope.trig, envelope.release⟩)

def processTrio [OfNat R 1] [OfNat R 9] [OfScientific R]
    [Mul R] [Div R] [Sub R] [DelayMath R] (frame : Frame R TrioSignal) :
    StateM (ModuleState R TrioVoices) (TrioOutput R) :=
  fun state => runModule frame.encoders frame.live trivial state

instance {R Voices : Type} [LaneOps R] [OfNat R 0] [OfNat R 1] [OfNat R 16] [OfScientific R]
    [IfLess R] [UnitPhaseBounds R] [ParameterOrder R] [Mul R] [Div R] [Sub R] [DelayMath R] :
    SetsCoefficients (ProcessorState R Voices) PUnit := ⟨fun _ => pure ⟨⟩⟩

instance : StatefulProcessor (ProcessorState Float32 Core) PreparedSignal MonoOutput where
  process signal := do
    let output ← focus ProcessorState.core (fun s core => {s with core}) (preparedVoice signal)
    pure ⟨output, voiceGain signal.muting.enabled output.sample⟩

instance : Module PUnit (ModuleState Float32 Core) PreparedSignal
    (ProcessorState Float32 Core) PUnit PreparedSignal MonoOutput where
  Valid _ _ := True
  getProc := ModuleState.processor
  putProc s processor := {s with processor}
  procInput := id
  makeSpec _ _ _ := pure ⟨⟩

def preparedMono (input : PreparedSignal) : StateM (ModuleState Float32 Core) MonoOutput :=
  fun state => runModule PUnit.unit input trivial state

structure PreparedTrio where
  first : PreparedSignal
  second : PreparedSignal
  third : PreparedSignal
  useVoiceGain : Bool

private def preparedLane (lane : Fin 3) (input : PreparedSignal) : StateM TrioVoices Output := do
  let output ← preparedOutput input
    (muteLane lane input.muting ⟨input.mutingAttack, 0, input.mutingDecay, input.amplitude, input.positivePolarity⟩)
    (playLane lane (playbackInput input.history))
    (do
      let active ← localLane lane (readState fun state => state.observation.stage.val != 0)
      standaloneLane lane (runStandalone active input.standalone.value))
  observeLane lane output (preparedEvents input) input.muting.enabled
  pure output

instance [OfNat R 1] [OfNat R 9] [OfScientific R] [Mul R] [Div R] [Sub R] [DelayMath R] :
    StatefulProcessor (ProcessorState R TrioVoices) PreparedTrio (TrioOutput R) where
  process signal := focus ProcessorState.core (fun s core => {s with core}) do
    let first ← preparedLane 0 signal.first
    let second ← preparedLane 1 signal.second
    let third ← preparedLane 2 signal.third
    let packed := GatherScalars.gather (lanes := 3) (R := R) fun lane =>
      if lane.val == 0 then first.sample else if lane.val == 1 then second.sample else third.sample
    pure ⟨first, second, third, voiceGain signal.useVoiceGain packed⟩

instance [OfNat R 1] [OfScientific R] [Mul R] [Div R] [Sub R] [DelayMath R] :
    Module PUnit (ModuleState R TrioVoices) PreparedTrio
    (ProcessorState R TrioVoices) PUnit PreparedTrio (TrioOutput R) where
  Valid _ _ := True
  getProc := ModuleState.processor
  putProc s processor := {s with processor}
  procInput := id
  makeSpec _ _ _ := pure ⟨⟩

def preparedTrio [OfNat R 1] [OfNat R 9] [OfScientific R] [Mul R] [Div R] [Sub R] [DelayMath R]
    (input : PreparedTrio) : StateM (ModuleState R TrioVoices) (TrioOutput R) :=
  fun state => runModule PUnit.unit input trivial state

private def initHistory : StateM (AHD.Playback.Memory Float) PUnit :=
  focus AHD.Playback.Memory.voice (fun s voice => {s with voice}) <|
    focus AHD.Playback.VoiceState.core (fun s core => {s with core}) <|
      modify fun s => {s with holdFactor := 1}

def initVoice (_ : PUnit.{1}) : StateM Core PUnit := do
  focus Core.observation (fun s observation => {s with observation}) (set initialObservation)
  focus Core.playback (fun s playback => {s with playback}) initHistory

structure Init where
  excitation : Bool

private def initMapping {R Voices : Type} [LaneOps R] [OfNat R 0] [OfNat R 1] [OfNat R 16] [OfScientific R]
    [IfLess R] [UnitPhaseBounds R] [ParameterOrder R] [Mul R] [Div R] [Sub R] [DelayMath R]
    (r : Ranges R) (valid : RangesValid r) : StateM (ProcessorState R Voices) PUnit :=
  modify fun s => {s with mapping := ⟨⟨r, valid⟩, ⟨⟨0, valid.zero⟩, r.attackMin, valid.attackMin⟩,
    ⟨⟨0, valid.zero⟩, 0, valid.holdZero⟩, ⟨⟨0, valid.zero⟩, r.decayMin, valid.decayMin⟩⟩}

def initMonoProcessor {S : Type} [LaneOps S] [OfNat S 0] [OfNat S 1]
    [OfNat S 16] [OfScientific S] [IfLess S] [UnitPhaseBounds S] [ParameterOrder S] [Mul S] [Div S] [Sub S]
    [DelayMath S] [FixedProfiles S] (input : Init) : StateM (ProcessorState S Core) PUnit := do
  initMapping (fixedRanges S input.excitation) (FixedProfiles.valid _)
  focus ProcessorState.core (fun s core => {s with core}) (initVoice PUnit.unit)

def initTrioProcessor {R : Type} [LaneOps R] [OfNat R 0] [OfNat R 1] [OfNat R 16]
    [OfScientific R] [IfLess R] [UnitPhaseBounds R] [ParameterOrder R] [Mul R] [Div R] [Sub R] [DelayMath R]
    [FixedProfiles R] (input : Init) :
    StateM (ProcessorState R TrioVoices) PUnit := do
  initMapping (fixedRanges R input.excitation) (FixedProfiles.valid _)
  focus ProcessorState.core (fun s core => {s with core}) <|
    Fin.foldlM 3 (fun (_ : PUnit) lane => do
      localLane lane (focus LocalVoice.observation (fun s observation => {s with observation}) (set initialObservation))
      historyLane lane initHistory) PUnit.unit

def initMono {P : Type} [LaneOps P] {S : Type} [GatherScalars 1 P S] [LaneOps S] [OfNat S 0] [OfNat S 1]
    [OfNat S 16] [OfScientific S] [IfLess S] [UnitPhaseBounds S] [ParameterOrder S] [Mul S] [Div S] [Sub S]
    [DelayMath S] [FixedProfiles S] (input : Init) : StateM (ModuleState S Core) PUnit :=
  focus ModuleState.processor (fun s processor => {s with processor}) (initMonoProcessor input)

def initTrio {R : Type} {_lanes : Nat} [LaneOps R] [OfNat R 0] [OfNat R 1] [OfNat R 16]
    [OfScientific R] [IfLess R] [UnitPhaseBounds R] [ParameterOrder R] [Mul R] [Div R] [Sub R] [DelayMath R]
    [FixedProfiles R] (input : Init) :
    StateM (ModuleState R TrioVoices) PUnit :=
  focus ModuleState.processor (fun s processor => {s with processor}) (initTrioProcessor input)

end SmartGridOne.Envelope
