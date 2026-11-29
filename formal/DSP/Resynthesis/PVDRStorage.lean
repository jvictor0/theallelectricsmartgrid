import DSP.Resynthesis.PVDR

namespace DSP.Resynthesis.PVDR

/-- The state of a single graph traversal, including its immutable input and
the interpretations of the queue and random source. -/
structure Storage (R P Q RNG : Type) (n : Nat) where
  input : PVDRInput R P n
  queue : Queue R Q n
  draw : StateM RNG R
  rng : RNG
  work : Work P Q n

namespace Storage

class Access (S : Type) (R P Q RNG : outParam Type) (n : outParam Nat) where
  project : S → Fin 4 → Storage R P Q RNG n
  replace : S → Fin 4 → Storage R P Q RNG n → S

instance {R P Q RNG : Type} {n : Nat} : Access (Storage R P Q RNG n) R P Q RNG n :=
  ⟨fun state _ => state, fun _ _ next => next⟩

variable {S R P Q RNG : Type} {n : Nat} [Access S R P Q RNG n]

abbrev inTraversal {A : Type} (lane : Fin 4)
    (action : StateM (Storage R P Q RNG n) A) : StateM S A :=
  fun state =>
    let result := action (Access.project state lane)
    (result.1, Access.replace state lane result.2)

abbrev readTraversal {A : Type} (lane : Fin 4)
    (read : Storage R P Q RNG n → A) : StateM S A :=
  fun state => (read (Access.project state lane), state)

def magnitude (lane : Fin 4) (bin : ActiveBin n) : StateM S R :=
  readTraversal lane fun state => state.input.magnitude.get bin

def previousMagnitude (lane : Fin 4) (bin : ActiveBin n) : StateM S R :=
  readTraversal lane fun state => state.input.prevMagnitude.get bin

def phase (lane : Fin 4) (bin : ActiveBin n) : StateM S R :=
  readTraversal lane fun state => state.input.phase.get bin

def omega (lane : Fin 4) (bin : ActiveBin n) : StateM S P :=
  readTraversal lane fun state => state.input.omega.get bin

def gate (lane : Fin 4) (bin : ActiveBin n) : StateM S GateState :=
  readTraversal lane fun state => state.work.gates.get bin

def setGate (lane : Fin 4) (bin : ActiveBin n) (gate : GateState) : StateM S PUnit :=
  inTraversal lane fun state => (⟨⟩, { state with work.gates := state.work.gates.set bin gate })

def computed (lane : Fin 4) (bin : ActiveBin n) : StateM S Bool :=
  readTraversal lane fun state => state.work.computed.get bin

def link (lane : Fin 4) (bin : ActiveBin n) : StateM S (PhaseLink P n) :=
  readTraversal lane fun state => state.work.links.get bin

/-- Append one visited bin and its associated link to the traversal graph. -/
def put (lane : Fin 4) (bin : ActiveBin n) (link : PhaseLink P n) : StateM S PUnit :=
  inTraversal lane fun state => (⟨⟩, { state with work := record state.work bin link })

def push (lane : Fin 4) (entry : Entry R n) : StateM S PUnit :=
  inTraversal lane fun state => (⟨⟩, { state with work.queue := state.queue.push state.work.queue entry })

def pop (lane : Fin 4) : StateM S (Option (Entry R n)) :=
  inTraversal lane fun state => match state.queue.pop state.work.queue with
  | (none, _) => (none, state)
  | (some entry, rest) => (some entry, { state with work.queue := rest })

def nextPhase (lane : Fin 4) : StateM S R :=
  inTraversal lane fun state =>
    let next := state.draw.run state.rng
    (next.1, { state with rng := next.2 })

def attach [Sub R] [Add P] (lane : Fin 4) (widen : R → P) (parent : ActiveBin n)
    (neighbor : Option (ActiveBin n)) : StateM S PUnit := do
  match neighbor with
  | none => pure ⟨⟩
  | some bin =>
    if ← computed lane bin then pure ⟨⟩
    else
      let root ← link lane parent
      let newPhase ← phase lane bin
      let oldPhase ← phase lane parent
      let offset := widen (newPhase - oldPhase)
      let delta := if Nat.beq root.root.val parent.val then offset else offset + root.delta
      put lane bin ⟨root.root, delta, false⟩
      let priority ← magnitude lane bin
      push lane ⟨bin, false, priority⟩

def visit [Sub R] [Add P] [Mul P] (lane : Fin 4) (widen : R → P) (hop : P)
    (entry : Entry R n) : StateM S PUnit := do
  let bin := entry.bin
  if entry.previous then
    if ← computed lane bin then pure ⟨⟩
    else
      let frequency ← omega lane bin
      put lane bin ⟨bin, frequency * hop, false⟩
      let priority ← magnitude lane bin
      push lane ⟨bin, false, priority⟩
  else
    attach lane widen bin bin.above
    attach lane widen bin bin.below

def initializeBinWith (classify : R → R → R → GateState → GateState)
    (lane : Fin 4) (widen : R → P) (low trigger : R) (bin : ActiveBin n) : StateM S PUnit := do
  let current ← magnitude lane bin
  let old ← gate lane bin
  let next := classify low trigger current old
  setGate lane bin next
  match next with
  | .low =>
    let delta ← nextPhase lane
    put lane bin ⟨bin, widen delta, true⟩
  | .triggered | .high =>
    let priority ← previousMagnitude lane bin
    push lane ⟨bin, true, priority⟩

def initializeBin [OfNat R 0] [LT R] [LE R] [DecidableLT R] [DecidableLE R]
    (lane : Fin 4) (widen : R → P) (low trigger : R) (bin : ActiveBin n) : StateM S PUnit :=
  initializeBinWith updateGate lane widen low trigger bin

def drain [Sub R] [Add P] [Mul P] (lane : Fin 4) (widen : R → P) (hop : P) (fuel : Nat) :
    StateM S PUnit :=
  foldUntilM fuel (fun acc => do
    match ← pop lane with
    | none => pure (.done acc)
    | some entry =>
      visit lane widen hop entry
      pure (.yield acc)) (⟨⟩ : PUnit)

def analyzeWith [OfNat R 0] [Max R] [Sub R] [Add P] [Mul P]
    (classify : R → R → R → GateState → GateState)
    (lane : Fin 4) (widen : R → P) (hop : P) (thresholds : R → R × R) :
    StateM S PUnit := do
  let peak ← Fin.foldlM (n / 2 - 1) (fun peak bin => do
    let current ← magnitude lane bin
    let previous ← previousMagnitude lane bin
    pure (max (max peak current) previous)) 0
  let limits := thresholds peak
  let _ ← Fin.foldlM (n / 2 - 1) (fun _ bin => initializeBinWith classify lane widen limits.1 limits.2 bin) (⟨⟩ : PUnit)
  drain lane widen hop (2 * (n / 2 - 1))

def analyze [OfNat R 0] [LT R] [LE R] [DecidableLT R] [DecidableLE R]
    [Max R] [Sub R] [Add P] [Mul P]
    (lane : Fin 4) (widen : R → P) (hop : P) (thresholds : R → R × R) :
    StateM S PUnit :=
  analyzeWith updateGate lane widen hop thresholds

/-- The historical fixed-floor experiment has no triggered state. -/
def classify [OfNat R 0] [LT R] [LE R] [DecidableLT R] [DecidableLE R]
    (schmitt : Bool) (low trigger magnitude : R) (gate : GateState) : GateState :=
  if schmitt then updateGate low trigger magnitude gate
  else if magnitude < low then .low else .high

end Storage
end DSP.Resynthesis.PVDR
