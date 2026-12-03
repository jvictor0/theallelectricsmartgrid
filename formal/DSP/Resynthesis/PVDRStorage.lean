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

/-- State operations used by both graph traversal implementations. -/
class Traversal (S : Type) (R P : outParam Type) (n : outParam Nat) where
  magnitude : Fin 4 → ActiveBin n → StateM S R
  previousMagnitude : Fin 4 → ActiveBin n → StateM S R
  phase : Fin 4 → ActiveBin n → StateM S R
  omega : Fin 4 → ActiveBin n → StateM S P
  gate : Fin 4 → ActiveBin n → StateM S GateState
  setGate : Fin 4 → ActiveBin n → GateState → StateM S PUnit
  computed : Fin 4 → ActiveBin n → StateM S Bool
  link : Fin 4 → ActiveBin n → StateM S (PhaseLink P n)
  put : Fin 4 → ActiveBin n → PhaseLink P n → StateM S PUnit
  push : Fin 4 → Entry R n → StateM S PUnit
  pop : Fin 4 → StateM S (Option (Entry R n))
  nextPhase : Fin 4 → StateM S R

instance modelTraversal : Traversal S R P n where
  magnitude := Storage.magnitude
  previousMagnitude := Storage.previousMagnitude
  phase := Storage.phase
  omega := Storage.omega
  gate := Storage.gate
  setGate := Storage.setGate
  computed := Storage.computed
  link := Storage.link
  put := Storage.put
  push := Storage.push
  pop := Storage.pop
  nextPhase := Storage.nextPhase

variable [Traversal S R P n]

def attach [Sub R] [Add P] (lane : Fin 4) (widen : R → P) (parent : ActiveBin n)
    (neighbor : Option (ActiveBin n)) : StateM S PUnit := do
  match neighbor with
  | none => pure ⟨⟩
  | some bin =>
    if ← Traversal.computed lane bin then pure ⟨⟩
    else
      let root ← Traversal.link lane parent
      let newPhase ← Traversal.phase lane bin
      let oldPhase ← Traversal.phase lane parent
      let offset := widen (newPhase - oldPhase)
      let delta := if Nat.beq root.root.val parent.val then offset else offset + root.delta
      Traversal.put lane bin ⟨root.root, delta, false⟩
      let priority ← Traversal.magnitude lane bin
      Traversal.push lane ⟨bin, false, priority⟩

def visit [Sub R] [Add P] [Mul P] (lane : Fin 4) (widen : R → P) (hop : P)
    (entry : Entry R n) : StateM S PUnit := do
  let bin := entry.bin
  if entry.previous then
    if ← Traversal.computed lane bin then pure ⟨⟩
    else
      let frequency ← Traversal.omega lane bin
      Traversal.put lane bin ⟨bin, frequency * hop, false⟩
      let priority ← Traversal.magnitude lane bin
      Traversal.push lane ⟨bin, false, priority⟩
  else
    attach lane widen bin bin.above
    attach lane widen bin bin.below

def finishSeed (lane : Fin 4) (widen : R → P) (bin : ActiveBin n) (next : GateState) :
    StateM S PUnit := do
  Traversal.setGate lane bin next
  match next with
  | .low =>
    let delta ← Traversal.nextPhase lane
    Traversal.put lane bin ⟨bin, widen delta, true⟩
  | .triggered | .high =>
    let priority ← Traversal.previousMagnitude lane bin
    Traversal.push lane ⟨bin, true, priority⟩

def initializeBinWith (classify : R → R → R → GateState → GateState)
    (lane : Fin 4) (widen : R → P) (low trigger : R) (bin : ActiveBin n) : StateM S PUnit := do
  let current ← Traversal.magnitude lane bin
  let old ← Traversal.gate lane bin
  finishSeed lane widen bin (classify low trigger current old)

def initializeBin [OfNat R 0] [LT R] [LE R] [DecidableLT R] [DecidableLE R]
    (lane : Fin 4) (widen : R → P) (low trigger : R) (bin : ActiveBin n) : StateM S PUnit :=
  initializeBinWith updateGate lane widen low trigger bin

def drain [Sub R] [Add P] [Mul P] (lane : Fin 4) (widen : R → P) (hop : P) (fuel : Nat) :
    StateM S PUnit :=
  foldUntilM fuel (fun acc => do
    match ← Traversal.pop lane with
    | none => pure (.done acc)
    | some entry =>
      visit lane widen hop entry
      pure (.yield acc)) (⟨⟩ : PUnit)

def analyzeWith [OfNat R 0] [Max R] [Sub R] [Add P] [Mul P]
    (classify : R → R → R → GateState → GateState)
    (lane : Fin 4) (widen : R → P) (hop : P) (thresholds : R → R × R) :
    StateM S PUnit := do
  let peak ← Fin.foldlM (n / 2 - 1) (fun peak bin => do
    let current ← Traversal.magnitude lane bin
    let previous ← Traversal.previousMagnitude lane bin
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
