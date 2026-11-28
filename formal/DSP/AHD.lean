import DSP.Codegen.Control

namespace DSP.AHD

abbrev Stage := Fin 5

def idle : Stage := 0
def attack : Stage := 1
def hold : Stage := 2
def decay : Stage := 3
def release : Stage := 4

def isStage (current expected : Stage) : Bool :=
  if current.val = expected.val then true else false

structure Memory (R : Type) where
  stage : Stage
  position : R
  startOutput : R
  rawOutput : R
  holdFactor : R
  idlePhase : R
  armed : Bool
  retireBeforeStart : Bool

structure Input (R : Type) where
  deltaPhase : R
  releaseDelta : R
  holdFactor : R
  attackIncrement : R
  holdLoops : R
  decayIncrement : R
  releaseFactor : R
  trigger : Bool
  reverseTrigger : Bool
  phaseSinceForwardStart : R
  releaseRequested : Bool

structure PhaseDeltas (R : Type) where
  deltaPhase : R
  releaseDelta : R

structure Events (R : Type) (n : Nat) where
  trigger : Fin n → Bool
  release : Fin n → Bool
  holdFactor : R
  voiceCellCrossed : Bool
  /-- Signed phase from the crossed boundary to the end of the sample. -/
  subsampleTrigger : R

structure Control (R : Type) (n : Nat) where
  events : Events R n
  deltas : PhaseDeltas R

def Events.withDeltas {R : Type} {n : Nat} (events : Events R n) (deltas : PhaseDeltas R) :
    Control R n :=
  ⟨events, deltas⟩

structure Status where
  idle : Bool
  releasing : Bool

structure Travel (R : Type) where
  delta : R
  attackIncrement : R
  holdPhase : R
  decayIncrement : R

section Ordered

variable {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Sub R] [Mul R] [Div R] [Neg R]
  [LT R] [LE R] [DecidableLT R] [DecidableLE R]

def below (a b : R) : Bool := if a < b then true else false
def atMost (a b : R) : Bool := if a <= b then true else false

def advanceIdle (s : Memory R) (delta : R) : R := s.idlePhase + delta

def finishDecay (s : Memory R) (remaining : R) : Memory R :=
  { s with
    stage := idle
    position := 0
    rawOutput := 0
    idlePhase := remaining
    armed := true }

def resumeDecay (s : Memory R) : Memory R :=
  { s with stage := decay, position := 1, rawOutput := 0, armed := false }

def reverseEnvelopePhase (i : Input R) : R :=
  let holdPhase := i.holdLoops * i.holdFactor
  let holdDuration := if 0 < holdPhase then holdPhase else 0
  1 / i.attackIncrement + holdDuration + 1 / i.decayIncrement

def prepareReverse (s : Memory R) (i : Input R) : Memory R :=
  { s with
    stage := idle
    rawOutput := 0
    startOutput := 0
    holdFactor := i.holdFactor
    idlePhase := i.phaseSinceForwardStart - reverseEnvelopePhase i
    armed := true
    retireBeforeStart := true }

def stageOutput (s : Memory R) : R :=
  if isStage s.stage attack then s.position
  else if isStage s.stage hold then 1
  else if isStage s.stage decay then 1 - s.position
  else 0

def advanceOne (travel : Travel R) (delta : R) : StateM (Memory R) (ForInStep R) := do
  if atMost delta 0 && atMost 0 delta then
    return .done 0
  let s ← get
  let forward := below 0 delta
  let holdPhase := travel.holdPhase
  if isStage s.stage hold && atMost holdPhase 0 then
    set { s with stage := if forward then decay else attack
                 position := if forward then 0 else 1 }
    return .yield delta
  let increment := if isStage s.stage attack then travel.attackIncrement
    else if isStage s.stage hold then 1 / holdPhase else travel.decayIncrement
  if increment <= 0 then
    return .done 0
  let position := s.position + delta * increment
  if !forward && isStage s.stage attack then
    if below position s.startOutput then
      if s.retireBeforeStart then
        set { s with stage := idle, position := 0, armed := false }
      else
        set { s with position := s.startOutput }
    else
      set { s with position }
    return .done 0
  if (if forward then below position 1 else below 0 position) then
    set { s with position }
    return .done 0
  let boundary := if forward then 1 else 0
  let rest := delta - (boundary - s.position) / increment
  let remaining := if forward then (if rest < 0 then 0 else rest)
    else (if 0 < rest then 0 else rest)
  if forward && isStage s.stage decay then
    set (finishDecay s remaining)
    return .done 0
  let next := if isStage s.stage hold then (if forward then decay else attack) else hold
  set { s with stage := next, position := if forward then 0 else 1 }
  return .yield remaining

def advance (round : R → R) (travel : Travel R) : StateM (Memory R) PUnit := do
  -- A signed step can visit at most three stages, including a skipped zero hold.
  let _ ← DSP.foldUntilM 3 (advanceOne travel) travel.delta
  modify fun s => { s with rawOutput := round (stageOutput s) }

def advancePhase (step : Travel R → StateM (Memory R) PUnit) (i : Input R) :
    StateM (Memory R) PUnit := do
  let s ← get
  if isStage s.stage idle && !s.armed then
    return ⟨⟩
  let travel := fun delta => ⟨delta, i.attackIncrement, i.holdLoops * s.holdFactor, i.decayIncrement⟩
  if isStage s.stage idle then
    let delta := advanceIdle s i.deltaPhase
    if delta < 0 then
      set (resumeDecay s)
      step (travel delta)
    else
      set { s with idlePhase := delta }
  else
    step (travel i.deltaPhase)

def advanceRelease (i : Input R) : StateM (Memory R) PUnit := do
  let s ← get
  let delta := i.releaseDelta * i.releaseFactor
  let value := s.rawOutput - i.decayIncrement * delta
  if value <= 0 then
    set { s with stage := idle, rawOutput := 0 }
  else
    set { s with rawOutput := value }

def applyEvents (round : R → R) (i : Input R) (before : Memory R) : Memory R :=
  if i.trigger then
    let start := round before.rawOutput
    { before with stage := attack, position := start, startOutput := start
                  holdFactor := i.holdFactor, armed := false, retireBeforeStart := false }
  else if i.reverseTrigger then
    prepareReverse before i
  else if i.releaseRequested then
    { before with armed := false
                  stage := if isStage before.stage idle then idle else release }
  else before

def process (round : R → R) (phaseStep : Input R → StateM (Memory R) PUnit) (i : Input R) :
    StateM (Memory R) Status := do
  modify (applyEvents round i)
  if isStage (← get).stage release then
    advanceRelease i
  else
    -- Trigger offsets already describe this sample, after its phase delta.
    phaseStep (if i.trigger || i.reverseTrigger then { i with deltaPhase := 0 } else i)
  let after ← get
  return { idle := isStage after.stage idle, releasing := isStage after.stage release }

end Ordered

def roundOutput (x : Float) : Float := x.toFloat32.toFloat
def advanceFloat := advance roundOutput
def advancePhaseFloat := advancePhase advanceFloat
def processFloat := process roundOutput advancePhaseFloat

end DSP.AHD
