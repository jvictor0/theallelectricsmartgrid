import DSP.AHD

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

abbrev Mode := Fin 5
def silent : Mode := 0
def known : Mode := 1
def waitingIdle : Mode := 2
def waitingHold : Mode := 3
def releasing : Mode := 4

/-- While waiting, endpoints count down relative to the current phase. -/
structure Envelope (R : Type) where
  mode : Mode
  coordinate : R
  previous : Option R
  next : Option R
  deriving Inhabited

structure Memory (R : Type) where
  envelope : Envelope R
  holdFactor : R
  lastCurve : Option (Curve R)

structure Sample (R : Type) where
  settings : Settings R
  deltas : PhaseDeltas R
  holdFactor : R
  forwardCrossing : Bool
  backwardCrossing : Bool
  trigger : Bool
  undoTrigger : Bool
  releaseRequested : Bool
  /-- Signed phase from the crossed boundary to this sample. -/
  subsampleTrigger : R

structure Output (R : Type) where
  level : R
  idle : Bool
  releasing : Bool

abbrev Recovery (R : Type) := (forward : Bool) → (duration : R) → Option R

section

variable {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Sub R] [Mul R] [Div R]
  [LT R] [LE R] [DecidableLT R] [DecidableLE R]

def initial : Memory R := ⟨⟨silent, 0, none, none⟩, 1, none⟩

def Settings.curve (settings : Settings R) (holdFactor : R) : Curve R :=
  let a := 1 / settings.attackIncrement
  let holdPhase := settings.holdLoops * holdFactor
  let h := a + (if 0 < holdPhase then holdPhase else 0)
  ⟨settings.attackIncrement, settings.decayIncrement, a, h, h + 1 / settings.decayIncrement⟩

def unitLevel (x : R) : R :=
  let lo := if x < 0 then 0 else x
  if 1 < lo then 1 else lo

def Envelope.level (e : Envelope R) (c : Curve R) : R :=
  if isStage e.mode known then
    unitLevel (if e.coordinate ≤ c.attackEnd then e.coordinate * c.attackIncrement
      else if e.coordinate ≤ c.holdEnd then 1 else 1 - (e.coordinate - c.holdEnd) * c.decayIncrement)
  else if isStage e.mode waitingHold then 1
  else if isStage e.mode releasing then unitLevel e.coordinate
  else 0

def atCoordinate (coordinate : R) : Envelope R := ⟨known, coordinate, none, none⟩

def planWaiting (c : Curve R) (query : Recovery R) (e : Envelope R) : Envelope R :=
  if isStage e.mode waitingIdle then ⟨waitingIdle, 0, query false c.decayEnd, none⟩
  else if isStage e.mode waitingHold then
    ⟨waitingHold, 0, query false c.attackEnd, query true c.holdEnd⟩
  else e

def forwardCell (c : Curve R) (query : Recovery R) (trigger : Bool) (e : Envelope R) :
    Envelope R :=
  if trigger then atCoordinate (e.level c / c.attackIncrement)
  else planWaiting c query e

def backwardCell (c : Curve R) (query : Recovery R) (undo : Bool) (e : Envelope R) :
    Envelope R :=
  if isStage e.mode releasing then e
  else if undo then
    let value := e.level c
    if value ≤ 0 then planWaiting c query ⟨waitingIdle, 0, none, none⟩
    else if 1 ≤ value then planWaiting c query ⟨waitingHold, 0, none, none⟩
    else atCoordinate (c.holdEnd + (1 - value) / c.decayIncrement)
  else planWaiting c query e

/-- Resolve a scheduled stage edge and carry the phase past it into the stage.
The rendered value is still emitted once, at the sample position. -/
def travel (c : Curve R) (delta : R) (e : Envelope R) : Envelope R :=
  if isStage e.mode known then atCoordinate (e.coordinate + delta)
  else if isStage e.mode waitingIdle || isStage e.mode waitingHold then
    let hold := isStage e.mode waitingHold
    let forward := below 0 delta
    let remaining := if forward then e.next else e.previous
    match remaining with
    | some distance =>
      if (if forward then atMost 0 distance && atMost distance delta
          else atMost delta distance && atMost distance 0) && (!forward || hold) then
        let endpoint := if forward then c.holdEnd else if hold then c.attackEnd else c.decayEnd
        atCoordinate (endpoint + (delta - distance))
      else { e with previous := e.previous.map (· - delta), next := e.next.map (· - delta) }
    | none => { e with previous := e.previous.map (· - delta), next := e.next.map (· - delta) }
  else e

def release (c : Curve R) (delta : R) (e : Envelope R) : Envelope R :=
  ⟨releasing, unitLevel (e.level c - delta * c.decayIncrement), none, none⟩

/-- Keep normalized progress through the current stage when a knob moves. -/
def retime (before after : Curve R) (e : Envelope R) : Envelope R :=
  if !isStage e.mode known then e
  else
    let p := e.coordinate
    if p ≤ before.attackEnd then
      if before.attackEnd ≤ after.attackEnd && after.attackEnd ≤ before.attackEnd then e
      else atCoordinate (p * before.attackIncrement / after.attackIncrement)
    else if p ≤ before.holdEnd then
      let oldHold := before.holdEnd - before.attackEnd
      let newHold := after.holdEnd - after.attackEnd
      if oldHold ≤ 0 then atCoordinate after.holdEnd
      else if before.attackEnd ≤ after.attackEnd && after.attackEnd ≤ before.attackEnd &&
          oldHold ≤ newHold && newHold ≤ oldHold then e
      else atCoordinate (after.attackEnd + ((p - before.attackEnd) / oldHold) * newHold)
    else if p ≤ before.decayEnd then
      if before.holdEnd ≤ after.holdEnd && after.holdEnd ≤ before.holdEnd &&
          before.decayEnd ≤ after.decayEnd && after.decayEnd ≤ before.decayEnd then e
      else atCoordinate (after.holdEnd + (p - before.holdEnd) * before.decayIncrement / after.decayIncrement)
    else if before.decayEnd ≤ after.decayEnd && after.decayEnd ≤ before.decayEnd then e
    else atCoordinate (after.decayEnd + (p - before.decayEnd))

def advance (c : Curve R) (delta : R) (e : Envelope R) : Envelope R :=
  if delta < 0 || 0 < delta then travel c delta e else e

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

/-- Advance to the accepted boundary, apply the crossing there, and carry the
remaining phase into the new cell. Recovery offsets are relative to the
boundary. Only the final level is emitted. -/
def step (i : Sample R) (query : Recovery R) (s : Memory R) : Memory R × Output R :=
  let curve := i.settings.curve s.holdFactor
  let e := match s.lastCurve with
    | none => s.envelope
    | some before => retime before curve s.envelope
  let (e, holdFactor, curve) :=
    if !i.trigger && (i.releaseRequested || isStage e.mode releasing) then
      (release curve (i.deltas.releaseDelta * i.settings.releaseFactor) e, s.holdFactor, curve)
    else if i.backwardCrossing || i.forwardCrossing || i.trigger then
      let after := i.afterCrossing
      let atEdge := advance curve (i.deltas.deltaPhase - after) e
      if i.trigger then
        let captured := i.settings.curve i.holdFactor
        let attack := atCoordinate (atEdge.level curve / captured.attackIncrement)
        (advance captured after attack, i.holdFactor, captured)
      else
        let atEdge := if i.backwardCrossing then backwardCell curve query i.undoTrigger atEdge
          else if i.forwardCrossing then forwardCell curve query false atEdge
          else atEdge
        (advance curve after atEdge, s.holdFactor, curve)
    else (advance curve i.deltas.deltaPhase e, s.holdFactor, curve)
  let y := e.level curve
  let idle := if isStage e.mode known then
    below e.coordinate 0 || atMost curve.decayEnd e.coordinate else atMost y 0
  (⟨e, holdFactor, some curve⟩, ⟨y, idle, isStage e.mode releasing && 0 < y⟩)

end
end DSP.AHD.Playback
