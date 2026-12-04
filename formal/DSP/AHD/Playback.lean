import DSP.AHD
import DSP.AHD.History

namespace DSP.AHD.Playback

/-- Settings are live. The width used to convert hold loops to phase is captured
when a trigger starts an envelope. -/
structure Settings (R : Type) where
  attackIncrement : R
  holdLoops : R
  decayIncrement : R
  releaseFactor : R

/-- Recovery ramps run in the ordinary attack or decay stage. The extra state
supplies the plateau to resume when the ramp reaches zero or one in reverse. -/
structure Recovery (R : Type) where
  toIdle : Bool
  armed : Bool
  anchor : R
  startOutput : R

structure VoiceState (R : Type) where
  core : AHD.Memory R
  recovery : Option (Recovery R)

structure Memory (R : Type) where
  voice : VoiceState R
  history : History R

structure Sample (R : Type) where
  settings : Settings R
  deltas : PhaseDeltas R
  holdFactor : R
  forwardCrossing : Bool
  backwardCrossing : Bool
  trigger : Bool
  reverseTrigger : Bool
  releaseRequested : Bool
  subsampleTrigger : R
  edgePhase : R
  phase : R
  transportRunning : Bool
  started : Bool := false
  turnaroundPhase : Option R := none

structure Output (R : Type) where
  level : R
  idle : Bool
  releasing : Bool

structure PhaseTravel (R : Type) where
  input : AHD.Input R
  phase : R

-- The first five tags match the integrator's stages.
def idleTag : Stage := 0
def attackTag : Stage := 1
def holdTag : Stage := 2
def decayTag : Stage := 3
def releaseTag : Stage := 4
def attackToIdleTag : Stage := 5
def decayToHoldTag : Stage := 6
def silentTag : Stage := 7
def attackToSilenceTag : Stage := 8

def isTag (actual expected : Stage) : Bool := actual.val == expected.val

section

variable {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Sub R] [Mul R] [Div R]
  [Neg R] [LT R] [LE R] [DecidableLT R] [DecidableLE R]

def VoiceState.initial : VoiceState R :=
  ⟨⟨AHD.idle, 0, 0, 0, 1, 0, false⟩, none⟩

def initial [Inhabited R] : Memory R :=
  ⟨VoiceState.initial, History.empty⟩

def Sample.integratorInput (i : Sample R) (delta : R) : AHD.Input R :=
  ⟨delta, i.deltas.releaseDelta, i.holdFactor, i.settings.attackIncrement, i.settings.holdLoops,
    i.settings.decayIncrement, i.settings.releaseFactor, false, i.releaseRequested⟩

def Sample.phaseTravel (i : Sample R) (phase delta : R) : PhaseTravel R :=
  ⟨i.integratorInput delta, phase⟩

def nonnegative (x : R) : R := if x < 0 then 0 else x

def unitLevel (x : R) : R :=
  let lo := nonnegative x
  if 1 < lo then 1 else lo

def idleAt (core : AHD.Memory R) (armed : Bool) (anchor phase : R) : AHD.Memory R :=
  { core with
    stage := AHD.idle
    position := 0
    rawOutput := 0
    armed := armed
    idlePhase := if armed then nonnegative (phase - anchor) else 0 }

def holdAt (holdLoops : R) (core : AHD.Memory R) (anchor phase : R) : AHD.Memory R :=
  let duration := holdLoops * core.holdFactor
  { core with
    stage := AHD.hold
    rawOutput := 1
    armed := false
    position := if 0 < duration then unitLevel ((phase - anchor) / duration) else 0 }

def observe (voice : VoiceState R) (settings : Settings R) (phase : R) : Observation R :=
  let core := voice.core
  let (stage, anchor, startOutput) := match voice.recovery with
    | some pending =>
      (if pending.toIdle then
        if pending.armed then attackToIdleTag else attackToSilenceTag
      else decayToHoldTag, pending.anchor, pending.startOutput)
    | none =>
      let (stage, anchor) :=
        if AHD.isStage core.stage AHD.idle then
          if core.armed then (idleTag, phase - core.idlePhase) else (silentTag, 0)
        else if AHD.isStage core.stage AHD.hold then
          (holdTag, phase - core.position * (settings.holdLoops * core.holdFactor))
        else
          (⟨core.stage.val, Nat.lt_trans core.stage.isLt (by decide)⟩, 0)
      (stage, anchor, core.startOutput)
  ⟨phase, stage, anchor, core.holdFactor, startOutput⟩

def restore (settings : Settings R) (entry : RecordedStage R) (phase : R)
    (voice : VoiceState R) : VoiceState R :=
  let value := voice.core.rawOutput
  let core := { voice.core with
    holdFactor := entry.holdFactor
    startOutput := entry.startOutput
    armed := false }
  let (next, recovery) :=
    if isTag entry.stage attackTag then
      let floor := if value < core.startOutput then value else core.startOutput
      ({ core with stage := AHD.attack, position := value, startOutput := floor }, none)
    else if isTag entry.stage decayTag then ({ core with stage := AHD.decay, position := 1 - value }, none)
    else if isTag entry.stage releaseTag then ({ core with stage := AHD.release }, none)
    else if isTag entry.stage holdTag || isTag entry.stage decayToHoldTag then
      if 1 ≤ value then (holdAt settings.holdLoops core entry.anchor phase, none)
      else ({ core with stage := AHD.decay, position := 1 - value },
        some ⟨false, false, entry.anchor, entry.startOutput⟩)
    else
      let armed := isTag entry.stage idleTag || isTag entry.stage attackToIdleTag
      if value ≤ 0 then (idleAt core armed entry.anchor phase, none)
      else ({ core with stage := AHD.attack, position := value, startOutput := 0 },
        some ⟨true, armed, entry.anchor, entry.startOutput⟩)
  { voice with core := next, recovery }

def runIntegrator (step : AHD.Input R → StateM (AHD.Memory R) PUnit) (input : AHD.Input R) :
    StateM (VoiceState R) PUnit :=
  DSP.focus (·.core) (fun s core => { s with core }) (step input)

/-- Only recovery can redirect the ordinary phase step at a ramp endpoint. -/
def travel (step : AHD.Input R → StateM (AHD.Memory R) PUnit)
    (leg : PhaseTravel R) : StateM (VoiceState R) PUnit := do
  let voice ← get
  let core := voice.core
  if AHD.isStage core.stage AHD.release then
    return ⟨⟩
  let input := leg.input
  let delta := input.deltaPhase
  match voice.recovery with
  | none => runIntegrator step input
  | some recovery =>
    let increment := if recovery.toIdle then input.attackIncrement else input.decayIncrement
    if AHD.below delta 0 && AHD.below 0 increment && AHD.atMost (core.position + delta * increment) 0 then
      let remaining := delta - (0 - core.position) / increment
      let overshoot := if 0 < remaining then 0 else remaining
      let atEdge := leg.phase - overshoot
      let core := { core with startOutput := recovery.startOutput }
      let restored := if recovery.toIdle then idleAt core recovery.armed recovery.anchor atEdge
        else holdAt input.holdLoops core recovery.anchor atEdge
      set { voice with core := restored, recovery := none }
      runIntegrator step { input with deltaPhase := overshoot }
    else
      runIntegrator step input
      let after ← get
      if !AHD.isStage after.core.stage core.stage then
        set { after with recovery := none }

def start (round : R → R) (i : Sample R) : StateM (VoiceState R) PUnit := do
  let voice ← get
  let input := { i.integratorInput 0 with trigger := true }
  set { voice with core := AHD.applyEvents round input voice.core, recovery := none }

def releaseVoice (i : Sample R) : StateM (VoiceState R) PUnit := do
  let voice ← get
  let input := i.integratorInput i.deltas.deltaPhase
  let core := AHD.applyEvents id input voice.core
  set { voice with core, recovery := none }
  if AHD.isStage core.stage AHD.release then runIntegrator AHD.advanceRelease input

/-- The segment after the crossing. Synthetic transport events can report an
edge outside the sample's travel. In that case, use the arriving sample for
forward events and the departing sample for backward events. -/
def Sample.afterCrossing (i : Sample R) : R :=
  let delta := i.deltas.deltaPhase
  let after := i.subsampleTrigger
  if i.backwardCrossing then
    if delta ≤ after ∧ after ≤ 0 then after else delta
  else if i.forwardCrossing then
    if 0 ≤ after ∧ after ≤ delta then after else 0
  else 0

def Sample.crossingCutoff (i : Sample R) : R :=
  match i.turnaroundPhase with
  | some phase => if phase < i.edgePhase then phase else i.edgePhase
  | none => i.edgePhase

def crossHistory (i : Sample R) (atEdge : VoiceState R) :
    StateM (History R) (Option (RecordedStage R)) := do
  if !i.transportRunning then
    History.clear
    return none
  else if i.forwardCrossing || i.backwardCrossing then
    History.trim i.crossingCutoff
    let history ← get
    if i.forwardCrossing then
      let replace := if present : 0 < history.count.val then
        AHD.atMost i.edgePhase (history.read (history.lastIndex present)).phase
        else false
      History.append (observe atEdge i.settings i.edgePhase) replace
      return none
    else if i.reverseTrigger then return history.newestStage
    else return none
  else
    if let some phase := i.turnaroundPhase then History.trim phase
    return none

def withVoice {A : Type} (step : StateM (VoiceState R) A) : StateM (Memory R) A :=
  DSP.focus (·.voice) (fun s voice => { s with voice }) step

/-- Observe a forward edge before applying its trigger. When it has no
envelope event, keep the ordinary single phase step for the rendered sample. -/
def sampleEvents (round : R → R) (go : PhaseTravel R → StateM (VoiceState R) PUnit)
    (i : Sample R) : StateM (Memory R) PUnit := do
  let before ← withVoice get
  let after := i.afterCrossing
  let edge := i.phase - after
  let toEdge := i.deltas.deltaPhase - after
  if i.forwardCrossing then
    withVoice (go (i.phaseTravel edge toEdge))
  let atEdge ← withVoice get
  let prior ← DSP.focus (·.history) (fun s history => { s with history }) (crossHistory i atEdge)
  if i.transportRunning && i.trigger then
    if !i.forwardCrossing then withVoice (go (i.phaseTravel edge toEdge))
    withVoice (start round i)
    withVoice (go (i.phaseTravel i.phase after))
  else if i.releaseRequested || (prior.isNone && AHD.isStage before.core.stage AHD.release) then
    if i.forwardCrossing then withVoice (set before)
    withVoice (releaseVoice i)
  else if let some saved := prior then
    withVoice (go (i.phaseTravel edge toEdge))
    withVoice (modify (restore i.settings saved i.edgePhase))
    if AHD.isStage (← withVoice get).core.stage AHD.release then
      withVoice (releaseVoice i)
    else withVoice (go (i.phaseTravel i.phase after))
  else
    if i.forwardCrossing then withVoice (set before)
    withVoice (go (i.phaseTravel i.phase i.deltas.deltaPhase))

def output (voice : VoiceState R) : Output R :=
  let core := voice.core
  ⟨core.rawOutput, AHD.isStage core.stage AHD.idle, AHD.isStage core.stage AHD.release⟩

def processEvents (round : R → R) (go : PhaseTravel R → StateM (VoiceState R) PUnit)
    (i : Sample R) : StateM (Memory R) (Output R) := do
  if i.started then
    DSP.focus (·.history) (fun s history => { s with history }) History.clear
    withVoice (set (VoiceState.initial (R := R)))
  sampleEvents round go i
  return output (← withVoice get)

def Sample.ordinary (i : Sample R) (voice : VoiceState R) : Bool :=
  i.transportRunning && !i.started && !i.forwardCrossing && !i.backwardCrossing &&
    !i.trigger && !i.releaseRequested && !AHD.isStage voice.core.stage AHD.release &&
    voice.recovery.isNone && i.turnaroundPhase.isNone

/-- Ordinary samples run the shared stage integrator directly. Crossings,
transport events, release, and recovery use the event processor. -/
def process (step : AHD.Input R → StateM (AHD.Memory R) PUnit)
    (events : Sample R → StateM (Memory R) (Output R)) (i : Sample R) : StateM (Memory R) (Output R) := do
  let voice ← withVoice get
  if i.ordinary voice then
    withVoice (runIntegrator step (i.integratorInput i.deltas.deltaPhase))
    return output (← withVoice get)
  else
    events i

def travelFloat := travel AHD.advancePhaseFloat
def processEventsFloat := processEvents AHD.roundOutput travelFloat
def processFloat := process AHD.advancePhaseFloat processEventsFloat

instance : StatefulProcessor (Memory Float) (Sample Float) (Output Float) := ⟨processFloat⟩

end
end DSP.AHD.Playback
