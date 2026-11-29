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

structure Curve (R : Type) where
  attackIncrement : R
  decayIncrement : R
  attackEnd : R
  holdEnd : R
  decayEnd : R

def isStage (current expected : Stage) : Bool := current.val == expected.val

def silent : Stage := 0
def known : Stage := 1
def releasing : Stage := 2
def attackToIdle : Stage := 3
def decayToHold : Stage := 4
def attackToSilence : Stage := 5
def attack : Stage := 6
def hold : Stage := 7
def decay : Stage := 8

/-- Known coordinates continue through the silent tail. Recovery ramps carry
the entry phase of the plateau they are approaching. -/
structure Envelope (R : Type) where
  mode : Stage
  coordinate : R
  targetEntry : R

structure VoiceState (R : Type) where
  envelope : Envelope R
  holdFactor : R
  lastCurve : Option (Curve R)
  lowestPhase : Option R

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

structure Output (R : Type) where
  level : R
  idle : Bool
  releasing : Bool

section

variable {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Sub R] [Mul R] [Div R]
  [LT R] [LE R] [DecidableLT R] [DecidableLE R]

def VoiceState.initial : VoiceState R := ⟨⟨silent, 0, 0⟩, 1, none, none⟩

def initial [Inhabited R] : Memory R :=
  ⟨VoiceState.initial, History.empty⟩

def Settings.curve (settings : Settings R) (holdFactor : R) : Curve R :=
  let a := 1 / settings.attackIncrement
  let holdPhase := settings.holdLoops * holdFactor
  let h := a + (if 0 < holdPhase then holdPhase else 0)
  ⟨settings.attackIncrement, settings.decayIncrement, a, h, h + 1 / settings.decayIncrement⟩

def nonnegative (x : R) : R := if x < 0 then 0 else x

def unitLevel (x : R) : R :=
  let lo := nonnegative x
  if 1 < lo then 1 else lo

def Envelope.onCurve (e : Envelope R) : Bool :=
  isStage e.mode known || isStage e.mode attackToIdle ||
    isStage e.mode decayToHold || isStage e.mode attackToSilence

def Envelope.level (e : Envelope R) (c : Curve R) : R :=
  if e.onCurve then
    unitLevel (if e.coordinate ≤ c.attackEnd then e.coordinate * c.attackIncrement
      else if e.coordinate ≤ c.holdEnd then 1 else 1 - (e.coordinate - c.holdEnd) * c.decayIncrement)
  else if isStage e.mode releasing then unitLevel e.coordinate
  else 0

def atCoordinate (coordinate : R) : Envelope R := ⟨known, coordinate, 0⟩

def idleAt (c : Curve R) (entry phase travel : R) : Envelope R :=
  atCoordinate (c.decayEnd + nonnegative (phase - entry) + travel)

def holdAt (c : Curve R) (entry phase travel : R) : Envelope R :=
  let age := nonnegative (phase - entry)
  let duration := c.holdEnd - c.attackEnd
  let elapsed := if duration < age then duration else age
  atCoordinate (c.attackEnd + elapsed + travel)

def observe (e : Envelope R) (c : Curve R) (holdFactor phase : R) : Observation R :=
  if isStage e.mode known then
    if e.coordinate < 0 then ⟨phase, silent, 0, holdFactor⟩
    else if e.coordinate < c.attackEnd then ⟨phase, attack, 0, holdFactor⟩
    else if e.coordinate < c.holdEnd then
      ⟨phase, hold, phase - (e.coordinate - c.attackEnd), holdFactor⟩
    else if e.coordinate < c.decayEnd then ⟨phase, decay, 0, holdFactor⟩
    else ⟨phase, known, phase - (e.coordinate - c.decayEnd), holdFactor⟩
  else ⟨phase, e.mode, e.targetEntry, holdFactor⟩

/-- Resume the recorded stage at the present level. A ramp into a plateau
remembers its historical entry phase until the level reaches that plateau. -/
def restore (c : Curve R) (entry : RecordedStage R) (phase value : R) : Envelope R :=
  let a := value / c.attackIncrement
  let d := c.holdEnd + (1 - value) / c.decayIncrement
  if isStage entry.stage attack then atCoordinate a
  else if isStage entry.stage decay then atCoordinate d
  else if isStage entry.stage releasing then ⟨releasing, value, 0⟩
  else if isStage entry.stage hold || isStage entry.stage decayToHold then
    if 1 ≤ value then holdAt c entry.anchor phase 0 else ⟨decayToHold, d, entry.anchor⟩
  else if isStage entry.stage known || isStage entry.stage attackToIdle then
    if value ≤ 0 then idleAt c entry.anchor phase 0 else ⟨attackToIdle, a, entry.anchor⟩
  else if value ≤ 0 then ⟨silent, 0, 0⟩ else ⟨attackToSilence, a, 0⟩

/-- Phase is the destination of this segment. Carry any travel beyond a
recovery endpoint into the restored stage. -/
def advance (c : Curve R) (phase delta : R) (e : Envelope R) : Envelope R :=
  if isStage e.mode known then atCoordinate (e.coordinate + delta)
  else if isStage e.mode attackToIdle || isStage e.mode attackToSilence then
    let next := e.coordinate + delta
    if below delta 0 && atMost next 0 then
      if isStage e.mode attackToSilence then ⟨silent, 0, 0⟩
      else idleAt c e.targetEntry (phase - next) next
    else if c.attackEnd < next then atCoordinate next
    else { e with coordinate := next }
  else if isStage e.mode decayToHold then
    let next := e.coordinate + delta
    if below delta 0 && atMost next c.holdEnd then
      let rest := next - c.holdEnd
      holdAt c e.targetEntry (phase - rest) rest
    else if c.decayEnd < next then atCoordinate next
    else { e with coordinate := next }
  else e

def release (c : Curve R) (delta : R) (e : Envelope R) : Envelope R :=
  ⟨releasing, unitLevel (e.level c - delta * c.decayIncrement), 0⟩

/-- Keep normalized progress through the current stage when a knob moves. -/
def retime (before after : Curve R) (e : Envelope R) : Envelope R :=
  if !e.onCurve then e
  else
    let p := e.coordinate
    let next :=
      if p ≤ before.attackEnd then
        if before.attackEnd ≤ after.attackEnd && after.attackEnd ≤ before.attackEnd then p
        else p * before.attackIncrement / after.attackIncrement
      else if p ≤ before.holdEnd then
        let oldHold := before.holdEnd - before.attackEnd
        let newHold := after.holdEnd - after.attackEnd
        if oldHold ≤ 0 then after.holdEnd
        else if before.attackEnd ≤ after.attackEnd && after.attackEnd ≤ before.attackEnd &&
            oldHold ≤ newHold && newHold ≤ oldHold then p
        else after.attackEnd + ((p - before.attackEnd) / oldHold) * newHold
      else if p ≤ before.decayEnd then
        if before.holdEnd ≤ after.holdEnd && after.holdEnd ≤ before.holdEnd &&
            before.decayEnd ≤ after.decayEnd && after.decayEnd ≤ before.decayEnd then p
        else after.holdEnd + (p - before.holdEnd) * before.decayIncrement / after.decayIncrement
      else if before.decayEnd ≤ after.decayEnd && after.decayEnd ≤ before.decayEnd then p
      else after.decayEnd + (p - before.decayEnd)
    { e with coordinate := next }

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

def rememberLow (old : Option R) (phase : R) : R :=
  match old with
  | some value => if value < phase then value else phase
  | none => phase

def crossHistory (i : Sample R) (voice : VoiceState R) (edge : Envelope R)
    (curve : Curve R) : StateM (History R) (Option (RecordedStage R)) := do
  if !i.transportRunning then
    History.clear
    return none
  else if i.forwardCrossing || i.backwardCrossing then
    History.trim (rememberLow voice.lowestPhase i.edgePhase)
    let history ← get
    if i.forwardCrossing then
      let replace := if present : 0 < history.count.val then
        atMost i.edgePhase (history.read (history.lastIndex present)).phase
        else false
      History.append (observe edge curve voice.holdFactor i.edgePhase) replace
      return none
    else if i.reverseTrigger then return history.newestStage
    else return none
  else return none

/-- Observe and prune only on cell crossings. During travel within a cell a
scalar remembers the discarded branch so a turnaround cannot revive it. -/
def process (i : Sample R) : StateM (Memory R) (Output R) := do
  if i.started then
    DSP.focus (·.history) (fun s history => { s with history }) History.clear
  let oldVoice ← DSP.focus (·.voice) (fun s voice => { s with voice }) get
  let voice := if i.started then VoiceState.initial else oldVoice
  let curve := i.settings.curve voice.holdFactor
  let e := match voice.lastCurve with
    | none => voice.envelope
    | some before => retime before curve voice.envelope
  let after := i.afterCrossing
  let before := i.deltas.deltaPhase - after
  let edge := if i.forwardCrossing || i.backwardCrossing || i.trigger then
    advance curve (i.phase - after) before e else e
  let trigger := i.transportRunning && i.trigger
  let prior ← DSP.focus (·.history) (fun s history => { s with history })
    (crossHistory i voice edge curve)
  let releaseNow := !trigger && (i.releaseRequested || (prior.isNone && isStage e.mode releasing))
  let (e, factor, curve) :=
    if releaseNow then
      (release curve (i.deltas.releaseDelta * i.settings.releaseFactor) e, voice.holdFactor, curve)
    else if trigger then
      let captured := i.settings.curve i.holdFactor
      let starting := atCoordinate (edge.level curve / captured.attackIncrement)
      (advance captured i.phase after starting, i.holdFactor, captured)
    else if let some saved := prior then
      let restored := i.settings.curve saved.holdFactor
      let starting := restore restored saved i.edgePhase (edge.level curve)
      (advance restored i.phase after starting, saved.holdFactor, restored)
    else if i.forwardCrossing || i.backwardCrossing then
      (advance curve i.phase after edge, voice.holdFactor, curve)
    else (advance curve i.phase i.deltas.deltaPhase e, voice.holdFactor, curve)
  let previousLow := if i.forwardCrossing || i.backwardCrossing then none else voice.lowestPhase
  let low := if !i.transportRunning then none
    else if i.deltas.deltaPhase < 0 then some (rememberLow previousLow i.phase)
    else previousLow
  DSP.focus (·.voice) (fun s voice => { s with voice })
    (set (⟨e, factor, some curve, low⟩ : VoiceState R))
  let y := e.level curve
  let idle := if isStage e.mode known then
    below e.coordinate 0 || atMost curve.decayEnd e.coordinate else atMost y 0
  return ⟨y, idle, isStage e.mode releasing && 0 < y⟩

def processFloat := process (R := Float)

end
end DSP.AHD.Playback
