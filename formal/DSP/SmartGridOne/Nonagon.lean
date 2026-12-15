import DSP.SmartGridOne.TheoryOfTime
import DSP.SmartGridOne.NonagonSettings
import DSP.SmartGridOne.ExternalClock
import PhaseTime.TheoryOfTimeRuntime
import Nonagon.Runtime

namespace SmartGridOne.Nonagon

open DSP PhaseTime.InverseRuntime
open PhaseTime.TheoryOfTimeRuntime (Controls Core MidiEvents Sample Settings)

abbrev EncoderCache (R : Type := Float32) [UnitPhaseBounds R] := Encoders (Fin 3 → R)

structure Transport where
  running : Bool
  restart : Bool
  externalFrequency : Option Float
  seedPhase : Option Float
  engineSample : Float

/-- Live topology settings use the same field layout as the host controls.
The producer gives valid parent indices, positive multipliers and rhythm sizes. -/
structure RequestedClock where
  input : Fin 6 → PhaseTime.TopologyRuntime.Edge
  rhythm : Fin 6 → PhaseTime.TopologyRuntime.Rhythm

def RequestedClock.settings (request : RequestedClock) : Settings :=
  ⟨Vector.ofFn (fun loop : Fin 5 => request.input loop.castSucc), Vector.ofFn request.rhythm⟩

structure ClockInput where
  transport : Transport
  keepAlive : Bool
  frequency : Float
  controls : Controls Float

abbrev ClockState := PhaseTime.TheoryOfTimeRuntime.Runtime

structure ClockOutput where
  nominalIncrement : Float
  midi : MidiEvents
  polyXFader : DSP.PolyXFader.Clock32

structure SequencerClock where
  sample : Sample
  nominalIncrement : Float

private def ClockInput.frame (input : ClockInput) : PhaseTime.TheoryOfTimeRuntime.StepInput :=
  let transport := input.transport
  ⟨⟨true, input.controls, ⟨0, 1, 0, 0, 0, 0⟩⟩, input.frequency,
    transport.running || input.keepAlive, transport.restart, transport.seedPhase, transport.engineSample⟩

private def configureClock (requested : Settings) : StateM ClockState PUnit :=
  focus PhaseTime.TheoryOfTimeRuntime.Runtime.core (fun s core => {s with core}) <|
    focus Core.base (fun s base => {s with base})
      (PhaseTime.TheoryOfTimeRuntime.setSettings requested)

open PhaseTime.TheoryOfTimeRuntime (RampsValid stepCore HistoriesFit historyInput)

/-- The previous clock state and this sample's controls establish the same
lookup and inverse-writer preconditions as the standalone clock entry. -/
structure ClockBounds (input : ClockInput) (state : ClockState) : Prop where
  ramps : RampsValid input.frame state.core
  histories : HistoriesFit state.histories
    (historyInput input.frame (stepCore input.frame state.core ramps).2)

def stepClock (input : ClockInput) (state : ClockState) (bounds : ClockBounds input state) :
    ClockOutput × ClockState :=
  let (midi, next) := PhaseTime.TheoryOfTimeRuntime.step input.frame state bounds.ramps bounds.histories
  let observe : StateM ClockState ClockOutput := focus PhaseTime.TheoryOfTimeRuntime.Runtime.core (fun s core => {s with core}) do
    let budget ← readState (fun core : Core => core.configuration.maxWaveCycles)
    focus Core.base (fun s base => {s with base}) do
      let period ← readState PhaseTime.TheoryOfTimeRuntime.Base.globalPeriodSamples
      let phase ← readState (fun base : PhaseTime.TheoryOfTimeRuntime.Base => base.phaseClock.transportPhase)
      let ratios ← readState (fun base : PhaseTime.TheoryOfTimeRuntime.Base =>
        Vector.ofFn (PhaseTime.TheoryOfTimeRuntime.loopRatio base))
      pure ⟨1 / period, midi, DSP.PolyXFader.clock32 phase period budget ratios⟩
  observe.run next

instance : ModuleProcessor ClockState ClockInput ClockOutput where
  Valid := ClockBounds
  process := stepClock

structure PublishedNotes where
  voltPerOct : _root_.Nonagon.Voice → Float32
  extraTimbre : _root_.Nonagon.Voice → Fin 3 → Float32

structure SequencerState where
  core : _root_.Nonagon.NonagonState Float Float
  packet : _root_.Nonagon.ProcessOutput Float
  settings : _root_.Nonagon.NonagonSettings Float
  change : _root_.Nonagon.TimeChange
  initialized : Bool
  running : Bool
  changed : Bool
  notes : PublishedNotes

structure SequencerLive where
  phase : Float
  modulatedIncrement : Float
  nominalIncrement : Float
  running : Bool
  clockRunning : Bool
  started : Bool
  turnaround : Option Float
  muted : _root_.Nonagon.Voice → Bool

private def acceptedPeriod (period : PhaseTime.TopologyRuntime.Period)
    (fits : period.val < 2 ^ 63 - _root_.Nonagon.arpHistory) : _root_.Nonagon.PeriodTicks :=
  ⟨period.val, period.property.1, fits⟩

private def acceptedRhythm (rhythm : PhaseTime.TopologyRuntime.Rhythm) : _root_.Nonagon.LoopRhythm :=
  let reset := rhythm.resetLoopIndex
  let loop := if positive : 0 ≤ reset.val then
    some (⟨Codegen.Index.toNat reset.val positive, by
      unfold Codegen.Index.toNat; have := reset.property.2; omega⟩ : Fin 6)
    else none
  let n := Codegen.Index.toNat rhythm.size.val (Int.le_of_lt rhythm.size.property.1)
  have sizes : 0 < n ∧ n ≤ 16 := by
    unfold n Codegen.Index.toNat
    have := rhythm.size.property
    omega
  ⟨⟨⟨n, sizes⟩, fun i => rhythm.gate.get i⟩, loop⟩

private def acceptedTime (clock : Sample)
    (periods : ∀ loop, (clock.loops.get loop).periodTicks.val < 2 ^ 63 - _root_.Nonagon.arpHistory) :
    _root_.Nonagon.TimeConfig :=
  ⟨fun loop => acceptedPeriod (clock.loops.get loop).periodTicks (periods loop),
    fun loop => acceptedRhythm (clock.loops.get loop).rhythm⟩

structure TimeBounds (clock : Sample) : Prop where
  periods : ∀ loop, (clock.loops.get loop).periodTicks.val < 2 ^ 63 - _root_.Nonagon.arpHistory
  current : _root_.Nonagon.ClockTick.Fits (acceptedTime clock periods).history
    (if clock.started then 0 else clock.modulatedGlobalTickPosition)
  previous : (clock.running && clock.anyChange) = true →
    _root_.Nonagon.ClockTick.Fits (acceptedTime clock periods).history clock.previousModulatedGlobalTickPosition

private def timeChange (clock : Sample) (bounds : TimeBounds clock) : _root_.Nonagon.TimeChange :=
  let time := acceptedTime clock bounds.periods
  ⟨time, ⟨if clock.started then 0 else clock.modulatedGlobalTickPosition, bounds.current⟩,
    if needs : clock.running && clock.anyChange then
      some ⟨clock.previousModulatedGlobalTickPosition, bounds.previous needs⟩
    else none⟩

/-- The existing transport, inverse histories and event sequencer consume binary64 time. -/
class ToClock (R : Type) where
  toTime : R → Float

instance : ToClock Float32 := ⟨Widening.widen⟩

structure SequencerInput (R : Type := Float32) [UnitPhaseBounds R] where
  clock : SequencerClock
  settings : RequestedSettings R
  arps : _root_.Nonagon.Voice → ArpKnobs R
  running : Bool
  hostFrame : Bool

structure SequencerChangedInput where
  clock : SequencerClock
  settings : _root_.Nonagon.NonagonSettings Float
  running : Bool

private def sequencerLive (clock : SequencerClock) (running : Bool) (muted : _root_.Nonagon.Voice → Bool) : SequencerLive :=
  let sample := clock.sample
  ⟨sample.modulatedPhase, sample.modulatedPhaseIncrement, clock.nominalIncrement, running,
    sample.running, sample.started, sample.turnaroundPhase, muted⟩

private def sampleTime (input : SequencerLive) : StateM SequencerState (_root_.Nonagon.SampleTime Float) := do
  let turnaround ← if input.running then
    match input.turnaround with
    | none => pure none
    | some phase => focus SequencerState.packet (fun s packet => {s with packet}) do
      let prior := (← get).controls
      pure (if prior.transportRunning then
        some ⟨phase, fun trio => (prior.ahd trio).events.voiceCellCrossed⟩ else none)
  else pure none
  pure ⟨input.phase, ⟨input.modulatedIncrement, input.nominalIncrement⟩,
    input.running, input.clockRunning, input.started, turnaround⟩

private def steadyPacket (sample : _root_.Nonagon.SampleTime Float) (muted : _root_.Nonagon.Voice → Bool) :
    StateM (_root_.Nonagon.NonagonState Float Float) (_root_.Nonagon.ProcessOutput Float) := do
  let state ← get
  pure ⟨none, _root_.Nonagon.processSample state.gateBounds state.preGateBounds sample muted none⟩

theorem steadyPacket_eq_process (settings : _root_.Nonagon.NonagonSettings Float)
    (change : _root_.Nonagon.TimeChange) (sample : _root_.Nonagon.SampleTime Float) :
    steadyPacket sample settings.routing.muted = _root_.Nonagon.Runtime.process ⟨settings, false, change, sample⟩ := rfl

def stepSequencerSteady (input : SequencerLive) : StateM SequencerState PUnit := do
  let sample ← sampleTime input
  focus SequencerState.settings (fun s settings => {s with settings}) <|
    focus _root_.Nonagon.NonagonSettings.routing (fun s routing => {s with routing}) <|
      modify fun routing => {routing with muted := input.muted}
  let packet ← focus SequencerState.core (fun s core => {s with core}) (steadyPacket sample input.muted)
  modify fun s => {s with packet, running := input.running, changed := false}

/-- The published note values persist until another note starts on that voice.
The recorder uses the packet's start bits to observe the values for this sample. -/
private def publishNotes (change : _root_.Nonagon.NonagonChange Float) : StateM SequencerState PUnit :=
  Fin.foldlM 9 (fun (_ : PUnit) voice => do
    if change.noteStarted voice then
      let note ← focus SequencerState.core (fun s core => {s with core}) <|
        readState fun core => _root_.Nonagon.Runtime.note ⟨core.heldNote voice⟩
      focus SequencerState.notes (fun s notes => {s with notes}) do
        focus PublishedNotes.voltPerOct (fun notes voltPerOct => {notes with voltPerOct}) <|
          focusFunctionElement voice (set note.volts.toFloat32)
        focus PublishedNotes.extraTimbre (fun notes extraTimbre => {notes with extraTimbre}) <|
          focusFunctionElement voice (set fun axis => (note.timbre axis).toFloat32)) PUnit.unit

def stepSequencerChanged (input : SequencerChangedInput) (bounds : TimeBounds input.clock.sample) :
    StateM SequencerState PUnit := do
  let live := sequencerLive input.clock input.running input.settings.routing.muted
  let initialized ← focus SequencerState.initialized (fun s initialized => {s with initialized}) get
  let settings := input.settings
  let change := timeChange input.clock.sample bounds
  focus SequencerState.settings (fun s settings => {s with settings}) (set settings)
  focus SequencerState.change (fun s change => {s with change}) (set change)
  if !initialized then
    focus SequencerState.core (fun s core => {s with core}) (set (_root_.Nonagon.Runtime.init ⟨settings.matrix⟩))
  let sample ← sampleTime live
  let packet ← focus SequencerState.core (fun s core => {s with core})
    (StatefulProcessor.process (_root_.Nonagon.Runtime.ProcessInput.mk settings true change sample))
  modify fun s => {s with packet, initialized := true, running := input.running, changed := true}
  match packet.change with
  | some change => publishNotes change
  | none => pure ⟨⟩

def stepSequencer {R : Type} [UnitPhaseBounds R] [OfNat R 0] [Add R] [Sub R] [Mul R] [ToClock R]
    (input : SequencerInput R) (bounds : TimeBounds input.clock.sample) :
    StateM SequencerState PUnit := do
  let initialized ← focus SequencerState.initialized (fun s initialized => {s with initialized}) get
  if input.clock.sample.anyChange || !initialized || (!input.running && input.hostFrame) then
    stepSequencerChanged ⟨input.clock, input.settings.acceptWith ToClock.toTime input.arps, input.running⟩ bounds
  else
    stepSequencerSteady (sequencerLive input.clock input.running input.settings.routing.value.mute.get)

instance {R : Type} [UnitPhaseBounds R] [OfNat R 0] [Add R] [Sub R] [Mul R] [ToClock R] :
    ModuleProcessor SequencerState (SequencerInput R) PUnit where
  Valid input _ := TimeBounds input.clock.sample
  process input state bounds := (stepSequencer input bounds).run state

structure Live (R : Type := Float32) [UnitPhaseBounds R] [ParameterOrder R] [IfLess R]
    [OfNat R 0] [OfNat R 1] [OfNat R 8] [OfScientific R] [DelayMath R] [Div R] where
  transport : Transport
  externalClock : Option ExternalClock.Signal
  requested : BorrowedInput RequestedClock
  settings : RequestedSettings R
  hostFrame : Bool
  minFrequency : TheoryOfTime.Minimum R

structure Frame (R : Type := Float32) [UnitPhaseBounds R] [ParameterOrder R] [IfLess R]
    [OfNat R 0] [OfNat R 1] [OfNat R 8] [OfScientific R] [DelayMath R] [Div R] where
  encoders : EncoderCache R
  live : Live R

structure Spec (R : Type := Float32) [UnitPhaseBounds R] [ParameterOrder R] [OfNat R 0] [OfScientific R] where
  frequency : InRange (0 : R) 0.5
  clock : TheoryOfTime.Modulation R
  arps : _root_.Nonagon.Voice → ArpKnobs R

structure CoreState where
  clock : ClockState
  sequencer : SequencerState
  externalClock : ExternalClock.ModuleState

structure TriggerInput where
  voice : _root_.Nonagon.Voice
  triggered : Bool

private def setTrigger (input : TriggerInput) : StateM SequencerState PUnit :=
  let lane : Fin 3 := ⟨Codegen.Index.modNat input.voice.val 3 (by decide), by
    exact Nat.mod_lt _ (by decide)⟩
  focus SequencerState.packet (fun s packet => {s with packet}) <|
    focus _root_.Nonagon.ProcessOutput.controls (fun s controls => {s with controls}) <|
    focus _root_.Nonagon.SampleControls.ahd (fun s ahd => {s with ahd}) <|
    focusFunctionElement (_root_.Nonagon.trioOf input.voice) <|
    focus AHD.Control.events (fun s events => {s with events}) <|
    focus AHD.Events.trigger (fun s trigger => {s with trigger}) <|
      modify fun flags => setFlag flags lane input.triggered (by decide)

instance : SetsCoefficients SequencerState PUnit := ⟨fun _ => pure ⟨⟩⟩

instance : StatefulProcessor SequencerState TriggerInput PUnit := ⟨setTrigger⟩

instance : Module PUnit CoreState TriggerInput SequencerState PUnit TriggerInput PUnit where
  Valid _ _ := True
  getProc := CoreState.sequencer
  putProc s sequencer := {s with sequencer}
  procInput := id
  makeSpec _ _ _ := pure ⟨⟩

abbrev ProcessorState (R : Type := Float32) [UnitPhaseBounds R] [ParameterOrder R] [OfNat R 0] [OfScientific R] :=
  Configured CoreState (Spec R)

structure State (R : Type := Float32) [UnitPhaseBounds R] [ParameterOrder R] [IfLess R] [OfNat R 0]
    [OfNat R 1] [OfNat R 8] [OfScientific R] [DelayMath R] [Div R] [Mul R] where
  processor : Configured CoreState (Spec R)
  tempo : TheoryOfTime.TempoParam R

def replaceTrigger (input : TriggerInput) : StateM State PUnit :=
  focus State.processor (fun s processor => {s with processor}) <|
    focus Configured.core (fun s core => {s with core}) <|
      fun core => runModule PUnit.unit input trivial core

def externalCommand (input : ExternalClock.CommandInput) : StateM State PUnit :=
  focus State.processor (fun s processor => {s with processor}) <|
    focus Configured.core (fun s core => {s with core}) <|
    focus CoreState.externalClock (fun s externalClock => {s with externalClock})
      (ExternalClock.applyCommand input)

structure InitialTempo (R : Type) [ParameterOrder R] [IfLess R] [OfNat R 0] [OfNat R 1] [OfNat R 8]
    [OfScientific R] [DelayMath R] [Div R] where
  minimum : TheoryOfTime.Minimum R
  externalFrequency : Float

def init {P S : Type} [GatherScalars 1 P S] [UnitPhaseBounds S] [ParameterOrder S] [IfLess S]
    [OfNat S 0] [OfNat S 1] [OfNat S 8] [OfScientific S] [DelayMath S] [Div S] [Mul S] [Sub S]
    [ParameterCurve.IntervalLaws S] (input : InitialTempo S) : StateM (State S) PUnit := do
  modify fun s => {s with tempo := TheoryOfTime.initial input.minimum}
  focus State.processor (fun s processor => {s with processor}) <|
    focus Configured.core (fun s core => {s with core}) <|
    focus CoreState.externalClock (fun s externalClock => {s with externalClock}) <|
    focus ExternalClock.ModuleState.processor (fun s processor => {s with processor})
      (ExternalClock.setup input.externalFrequency)

structure Output where
  midi : MidiEvents
  running : Bool
  restart : Bool
  previousPhase : Float
  frequency : Float
  polyXFader : DSP.PolyXFader.Clock32

variable {R : Type} [UnitPhaseBounds R] [ParameterOrder R] [OfNat R 0] [OfScientific R]

def Spec.clockTargetsWith {S : Type} (s : Spec R) (convert : R → S) : Controls S :=
  ⟨convert s.clock.skew.val, convert s.clock.mult.val, convert s.clock.shape.val,
    convert s.clock.center.val, convert s.clock.slope.val, convert s.clock.depth.val⟩

def Spec.clockTargets [Widening R] (s : Spec R) : Controls (WideType R) :=
  s.clockTargetsWith Widening.widen

variable [IfLess R] [OfNat R 1] [OfNat R 8] [DelayMath R] [Div R] [Mul R] [Add R] [Sub R] [ToClock R]

private def prepareClockInput (spec : Spec R) (transport : Transport) : StateM CoreState ClockInput :=
  focus CoreState.sequencer (fun s sequencer => {s with sequencer}) do
    let running ← focus SequencerState.running (fun s running => {s with running}) get
    let controls ← focus SequencerState.packet (fun s packet => {s with packet}) get
    let restarted := transport.running && (transport.restart || !running)
    let frequency := transport.externalFrequency.getD (ToClock.toTime spec.frequency.val)
    pure ⟨{transport with restart := restarted}, DSP.anyFlag controls.controls.gate (by decide),
      frequency, spec.clockTargetsWith ToClock.toTime⟩

private def readClock {A : Type} (read : Sample → A) : StateM CoreState A :=
  focus CoreState.clock (fun s clock => {s with clock}) <|
    focus PhaseTime.TheoryOfTimeRuntime.Runtime.core (fun s core => {s with core}) <|
      focus Core.base (fun s base => {s with base}) <|
        DSP.readState fun base => read base.sample

private def readExternalMode : StateM CoreState ExternalClock.Mode :=
  focus CoreState.externalClock (fun s externalClock => {s with externalClock}) <|
    focus ExternalClock.ModuleState.processor (fun s processor => {s with processor}) <|
      DSP.readState ExternalClock.State.mode

private def runExternal (event : ExternalClock.Event) (input : event.Input) (state : CoreState)
    (fits : Codegen.Index.Fits (state.externalClock.processor.samplesSinceLastClock + 1)) :
    ExternalClock.Output × CoreState :=
  focusWith CoreState.externalClock (fun s externalClock => {s with externalClock})
    (ExternalClock.process event input) state fits

private def stepExternal (signal : ExternalClock.Signal) (state : CoreState)
    (bounds : ExternalClock.ValidFrame signal.clockTick state.externalClock.processor) :
    ExternalClock.Output × CoreState :=
  let mode := readExternalMode.run state
  if signal.clockTick then
    if mode.1 = .armed then
      runExternal .firstTick PUnit.unit mode.2 bounds.increment
    else
      let loop := ExternalClock.loopIndex signal.switchPosition
      if mode.1 = .running then
        let observed := (readClock fun sample => ExternalClock.RunningTick.mk
          (sample.unmodulatedPhase * ExternalClock.cycleRatio sample 5) (ExternalClock.cycleRatio sample loop)).run mode.2
        runExternal .runningTick observed.1 observed.2 bounds.increment
      else
        let observed := (readClock fun sample => ExternalClock.cycleRatio sample loop).run mode.2
        runExternal .stoppedTick observed.1 observed.2 bounds.increment
  else
    runExternal .waiting PUnit.unit mode.2 bounds.increment

private def ExternalBounds (input : Live R) (state : CoreState) : Prop :=
  ∀ signal, input.externalClock = some signal →
    ExternalClock.ValidFrame signal.clockTick state.externalClock.processor

private def prepareTransport (input : Live R) (state : CoreState) (bounds : ExternalBounds input state) :
    Transport × CoreState :=
  match h : input.externalClock with
  | none => (input.transport, state)
  | some signal =>
    let external := stepExternal signal state (bounds signal h)
    let transport := {input.transport with
      running := external.1.running
      restart := input.transport.restart || external.1.restart
      externalFrequency := some external.1.frequency}
    (transport, external.2)

private def prepareFrame (spec : Spec R) (input : Live R) (state : CoreState) (bounds : ExternalBounds input state) :
    ClockInput × CoreState :=
  let transport := prepareTransport input state bounds
  let prepare : StateM CoreState ClockInput := do
    let frame ← prepareClockInput spec transport.1
    focus CoreState.clock (fun s clock => {s with clock}) (configureClock input.requested.value.settings)
    pure frame
  prepare.run transport.2

structure StepBounds (input : Live R) (state : ProcessorState R) : Prop where
  external : ExternalBounds input state.core
  clock : let frame := prepareFrame state.spec input state.core external
          ClockBounds frame.1 frame.2.clock
  time : let frame := prepareFrame state.spec input state.core external
         TimeBounds (stepClock frame.1 frame.2.clock clock).2.core.base.sample

private def tick (spec : Spec R) (input : Live R) (state : CoreState)
    (bounds : StepBounds input ⟨state, spec⟩) : Output × CoreState :=
  let frame := prepareFrame spec input state bounds.external
  let previous := (focus CoreState.clock (fun s clock => {s with clock})
    (focus PhaseTime.TheoryOfTimeRuntime.Runtime.core (fun s core => {s with core})
      (do pure (← get).base.sample.unmodulatedPhase))).run frame.2
  let clock := focusWith CoreState.clock (fun s clock => {s with clock})
    (ModuleProcessor.process (O := ClockOutput) frame.1) previous.2 bounds.clock
  let sample := (readClock id).run clock.2
  let seqInput : SequencerInput R := ⟨⟨sample.1, clock.1.nominalIncrement⟩, input.settings, spec.arps,
    frame.1.transport.running, input.hostFrame⟩
  let sequencer := focusWith CoreState.sequencer (fun s sequencer => {s with sequencer})
    (ModuleProcessor.process (O := PUnit) seqInput) sample.2 bounds.time
  (⟨clock.1.midi, frame.1.transport.running, frame.1.transport.restart, previous.1, frame.1.frequency,
      clock.1.polyXFader⟩,
    sequencer.2)

instance : ModuleProcessor (ProcessorState R) (Live R) Output where
  Valid := StepBounds
  process input state bounds :=
    let spec := (focus Configured.spec (fun s spec => {s with spec}) get).run state
    focusWith Configured.core (fun s core => {s with core}) (tick spec.1 input) spec.2 bounds

private def clockEncoders {R : Type} [UnitPhaseBounds R] (encoders : EncoderCache R) : Encoders R :=
  ⟨fun id => ⟨(encoders.getValue id).val 0, fun h => (encoders.getValue id).property.1 h 0,
    fun h => (encoders.getValue id).property.2 h 0⟩⟩

/-- Both the exact and native clocks receive the same widened controls and per-voice knobs. -/
def prepareSpec {R : Type} [UnitPhaseBounds R] [ParameterOrder R] [LaneOps R] [IfLess R] [OfNat R 0]
    [OfNat R 1] [OfNat R 8] [OfScientific R] [Div R] [Mul R] [DelayMath R]
    (encoders : EncoderCache R) (minimum : TheoryOfTime.Minimum R) : StateM (TheoryOfTime.TempoParam R) (Spec R) := do
  let tempo ← TheoryOfTime.prepare ⟨clockEncoders encoders, minimum⟩
  let arps := fun voice : _root_.Nonagon.Voice =>
    let trio := _root_.Nonagon.trioOf voice
    let lane : Fin 3 := ⟨Codegen.Index.modNat voice.val 3 (by decide), by
      unfold Codegen.Index.modNat; exact Nat.mod_lt _ (by decide)⟩
    let knob (family : SmartGridOne.Trio → EncoderId) (normalized : ∀ i, ¬ (family i).isBipolar := by decide) :
        KnobValue R :=
      KnobValue.lane (encoders.getIndexed family trio normalized) lane
    ⟨knob EncoderId.seqZoneHeight, knob EncoderId.seqZoneOverlap, knob EncoderId.seqOffset,
     knob EncoderId.seqInterval, knob EncoderId.seqPageInterval⟩
  pure ⟨tempo.frequency, tempo.lfo, arps⟩

instance {R : Type} [UnitPhaseBounds R] [ParameterOrder R] [LaneOps R] [IfLess R] [OfNat R 0]
    [OfNat R 1] [OfNat R 8] [OfScientific R] [Div R] [Mul R] [DelayMath R] :
    Module (EncoderCache R) (State R) (Live R) (Configured CoreState (Spec R)) (Spec R) (Live R) Output where
  Valid _ _ := True
  getProc := State.processor
  putProc s processor := {s with processor}
  procInput := id
  makeSpec encoders input _ :=
    focus State.tempo (fun s tempo => {s with tempo}) (prepareSpec encoders input.minFrequency)

def processWith [LaneOps R] (frame : Frame R) (state : State R)
    (bounds : Module.runValid frame.encoders frame.live trivial state) : Output × State R :=
  runModule frame.encoders frame.live trivial state bounds

def process (frame : Frame) (state : State)
    (bounds : Module.runValid frame.encoders frame.live trivial state) : Output × State :=
  processWith frame state bounds

structure AcceptedInput where
  settings : RequestedSettings
  running : Bool
  hostFrame : Bool

private def acceptedClock : StateM CoreState SequencerClock :=
  focus CoreState.clock (fun s clock => {s with clock}) <|
    focus PhaseTime.TheoryOfTimeRuntime.Runtime.core (fun s core => {s with core}) do
      let core ← get
      pure ⟨core.base.sample, 1 / core.base.globalPeriodSamples⟩

private def sequenceAccepted (input : AcceptedInput) (state : CoreState)
    (bounds : TimeBounds (acceptedClock.run state).1.sample) : PUnit × CoreState :=
  let accepted := acceptedClock.run state
  let knobs := input.settings.arps.value
  let arps := fun voice => ArpKnobs.mk (knobs.zoneHeight.get voice) (knobs.zoneOverlap.get voice)
    (knobs.offset.get voice) (knobs.interval.get voice) (knobs.pageInterval.get voice)
  let frame : SequencerInput := ⟨accepted.1, input.settings, arps, input.running, input.hostFrame⟩
  focusWith CoreState.sequencer (fun s sequencer => {s with sequencer})
    (ModuleProcessor.process (O := PUnit) frame) accepted.2 bounds

instance : ModuleProcessor ProcessorState AcceptedInput PUnit where
  Valid _ state := TimeBounds (acceptedClock.run state.core).1.sample
  process input state bounds :=
    focusWith Configured.core (fun s core => {s with core}) (sequenceAccepted input) state bounds

instance : SetsCoefficients ProcessorState PUnit := ⟨fun _ => pure ⟨⟩⟩

instance : Module PUnit State AcceptedInput ProcessorState PUnit AcceptedInput PUnit where
  Valid _ _ := True
  getProc := State.processor
  putProc s processor := {s with processor}
  procInput := id
  makeSpec _ _ _ := pure ⟨⟩

def processAccepted (input : AcceptedInput) (state : State)
    (bounds : Module.runValid PUnit.unit input trivial state) : PUnit × State :=
  runModule PUnit.unit input trivial state bounds

end SmartGridOne.Nonagon
