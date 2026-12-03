import PhaseTime.InverseRuntime
import DSP.Codegen.Control
import DSP.Codegen.Index
import DSP.Codegen.Scratch
import DSP.StateFocus

namespace PhaseTime.InverseRuntime

variable {R : Type} [arithmetic : Arithmetic R] {n : Nat}

abbrev Action (R : Type) [a : Arithmetic R] (n : Nat) :=
  StateM (State R a.Delta n)

structure SeedEntry (R : Type) where
  phase : R
  index : Int

/-- The state interface used by the ring algorithm. The proof model and the
    atomic layout interpret the same branch, scatter, and lookup actions. -/
class Access (R : outParam Type) [arithmetic : Arithmetic R] (n : outParam Nat) (S : Type) where
  beginRevision : StateM S PUnit
  endRevision : StateM S PUnit
  capacityMinusOne : StateM S Int
  base : Int → StateM S (Option R)
  fallback : Int → StateM S (Option R)
  cut : Int → StateM S (Option R)
  startDelta : Int → StateM S (Option arithmetic.Delta)
  endDelta : Int → StateM S (Option arithmetic.Delta)
  seed : StateM S (Option (SeedEntry R))
  frontier : StateM S (Option (Point R))
  previous : StateM S (Option (Point R))
  highest : StateM S (Option Int)
  hasForward : StateM S Bool
  descending : StateM S Bool
  clearSeed : StateM S PUnit
  storeSeed : (phase : R) → {i : Int // i = arithmetic.floor phase} → StateM S PUnit
  storeFrontier : R → R → StateM S PUnit
  storeObservation : Point R → Point R → StateM S PUnit
  storeWindow : Int → R → StateM S PUnit
  storeDirection : Bool → Bool → StateM S PUnit
  markDescending : StateM S PUnit
  incrementIslands : StateM S PUnit
  clearCell : Int → StateM S PUnit
  putCell : Int → R → Bool → R → StateM S PUnit
  putFallback : Int → R → StateM S PUnit
  putReplacement : Int → R → arithmetic.Delta → StateM S PUnit
  putEndDelta : Int → Bool → arithmetic.Delta → StateM S PUnit

namespace Storage

def beginRevision : Action R n PUnit := pure ()
def endRevision : Action R n PUnit := pure ()

def capacityMinusOne : Action R n Int := pure (Int.ofNat n)

def base (index : Int) : Action R n (Option R) :=
  fun s => ((s.payload.cells.get (wrap n index)).base, s)

def fallback (index : Int) : Action R n (Option R) :=
  fun s => ((s.payload.cells.get (wrap n index)).fallbackEnd, s)

def cut (index : Int) : Action R n (Option R) :=
  fun s => ((s.payload.cells.get (wrap n index)).replacement.map (·.cut), s)

def startDelta (index : Int) : Action R n (Option arithmetic.Delta) :=
  fun s => ((s.payload.cells.get (wrap n index)).replacement.map (·.start), s)

def endDelta (index : Int) : Action R n (Option arithmetic.Delta) :=
  fun s => ((s.payload.cells.get (wrap n index)).replacement.bind (·.stop), s)

def seed : Action R n (Option (SeedEntry R)) :=
  fun s => (s.payload.seed.map (fun phase => ⟨phase, arithmetic.floor phase⟩), s)
def frontier : Action R n (Option (Point R)) := fun s => (s.payload.frontier, s)

def writerAction {A : Type} (action : StateM (WriterState R) A) : Action R n A :=
  DSP.focus State.writer (fun s writer => { s with writer }) action

@[simp] theorem writerAction_run {A : Type} (action : StateM (WriterState R) A)
    (s : State R arithmetic.Delta n) :
    (writerAction action).run s =
      let result := action.run s.writer
      (result.1, { s with writer := result.2 }) := rfl

def previous : Action R n (Option (Point R)) := writerAction (do return (← get).previous)
def highest : Action R n (Option Int) := writerAction (do return (← get).highest)
def hasForward : Action R n Bool := writerAction (do return (← get).hasForward)
def descending : Action R n Bool := writerAction (do return (← get).descending)

def clearSeed : Action R n PUnit :=
  fun s => (⟨⟩, { s with payload.seed := none })

def storeSeed (phase : R) (_index : {i : Int // i = arithmetic.floor phase}) : Action R n PUnit :=
  fun s => (⟨⟩, { s with payload.seed := some phase })

def storeFrontier (phase time : R) : Action R n PUnit :=
  fun s => (⟨⟩, { s with payload.frontier := some ⟨phase, time⟩ })

def storeObservation (observation preceding : Point R) : Action R n PUnit :=
  writerAction (modify fun s => { s with observations := some ⟨observation, preceding⟩ })

def storeWindow (highest : Int) (oldest : R) : Action R n PUnit :=
  writerAction (modify fun s => { s with window := some ⟨highest, oldest⟩ })

def storeDirection (forward descending : Bool) : Action R n PUnit :=
  writerAction (modify fun s => { s with hasForward := forward, descending })

def markDescending : Action R n PUnit :=
  writerAction (modify fun s => { s with descending := true })

def incrementIslands : Action R n PUnit :=
  writerAction (modify fun s => { s with islandReassignments := s.islandReassignments + 1 })

def clearCell (index : Int) : Action R n PUnit :=
  fun s => (⟨⟩, { s with payload.cells := s.payload.cells.set (wrap n index) {} })

/-- Store the new traversal's endpoints with no replacement. -/
def putCell (index : Int) (time : R) (closed : Bool) (stop : R) : Action R n PUnit :=
  fun s =>
    let cell : Cell R arithmetic.Delta := ⟨some time, if closed then some stop else none, none⟩
    (⟨⟩, { s with payload.cells := s.payload.cells.set (wrap n index) cell })

def putFallback (index : Int) (time : R) : Action R n PUnit :=
  fun s =>
    let slot := wrap n index
    let cell := s.payload.cells.get slot
    (⟨⟩, { s with payload.cells := s.payload.cells.set slot { cell with fallbackEnd := some time } })

def putReplacement (index : Int) (cut : R) (start : arithmetic.Delta) : Action R n PUnit :=
  fun s =>
    let slot := wrap n index
    let cell := s.payload.cells.get slot
    (⟨⟩, { s with payload.cells := s.payload.cells.set slot { cell with replacement := some ⟨cut, start, none⟩ } })

def putEndDelta (index : Int) (closed : Bool) (stop : arithmetic.Delta) : Action R n PUnit :=
  fun s =>
    let slot := wrap n index
    let cell := s.payload.cells.get slot
    let replacement := cell.replacement.map fun branch =>
      { branch with stop := if closed then some stop else none }
    (⟨⟩, { s with payload.cells := s.payload.cells.set slot { cell with replacement } })

end Storage

@[reducible] instance modelAccess : Access R n (State R arithmetic.Delta n) where
  beginRevision := Storage.beginRevision
  endRevision := Storage.endRevision
  capacityMinusOne := Storage.capacityMinusOne
  base := Storage.base
  fallback := Storage.fallback
  cut := Storage.cut
  startDelta := Storage.startDelta
  endDelta := Storage.endDelta
  seed := Storage.seed
  frontier := Storage.frontier
  previous := Storage.previous
  highest := Storage.highest
  hasForward := Storage.hasForward
  descending := Storage.descending
  clearSeed := Storage.clearSeed
  storeSeed := Storage.storeSeed
  storeFrontier := Storage.storeFrontier
  storeObservation := Storage.storeObservation
  storeWindow := Storage.storeWindow
  storeDirection := Storage.storeDirection
  markDescending := Storage.markDescending
  incrementIslands := Storage.incrementIslands
  clearCell := Storage.clearCell
  putCell := Storage.putCell
  putFallback := Storage.putFallback
  putReplacement := Storage.putReplacement
  putEndDelta := Storage.putEndDelta

variable {S : Type} [Access R n S]

open Access in
def revisionSectionM (body : StateM S PUnit) : StateM S PUnit := do
  beginRevision
  body
  endRevision

open Access in
def loadIntervalM (index : Int) (origin query : R) (decode : R → arithmetic.Delta → Option R) :
    StateM S (R × Option R × Option R) := do
  let branch ← cut index
  if branch.any (fun phase => arithmetic.le phase query) then
    let start ← startDelta index
    let stop ← endDelta index
    return (branch.getD query, start.bind (decode origin), stop.bind (decode origin))
  else
    let entry ← seed
    let stop ← fallback index
    let low := entry.elim (arithmetic.ofIndex index) fun stored =>
      if stored.index = index then stored.phase else arithmetic.ofIndex index
    return (low, some origin, stop)

def closeInterval (leftPhase high : R) (stop : Option R) (last : Option (Point R)) : R × Option R :=
  if stop.isSome then (high, stop)
  else if last.any (fun edge => frontierCloses leftPhase high edge.phase) then
    (last.elim high (·.phase), last.map (·.time))
  else (high, none)

def readLoadedTo (high : R) (loaded : R × Option R × Option R)
    (last : Option (Point R)) (query cutoff : R) : Option R :=
  loaded.2.1.bind fun time =>
    let (rightPhase, rightTime) := closeInterval loaded.1 high loaded.2.2 last
    readInterval ⟨loaded.1, time⟩ rightPhase rightTime query cutoff

def readLoaded (index : Int) (loaded : R × Option R × Option R)
    (last : Option (Point R)) (query cutoff : R) : Option R :=
  readLoadedTo (arithmetic.ofIndex (index + 1)) loaded last query cutoff

open Access in
def readPayloadUsingM (query cutoff : R) (indexAt : Unit → Int)
    (rightOf : Int → R) (decode : R → arithmetic.Delta → Option R) : StateM S (Option R) := do
  let last ← frontier
  if last.any (fun edge => query == edge.phase) then
    return last.bind fun edge => timeWithinCutoff edge.time cutoff
  else
    let index := indexAt ()
    let some origin ← base index | return none
    let loaded ← loadIntervalM index origin query decode
    return readLoadedTo (rightOf index) loaded last query cutoff

def readPayloadM (query cutoff : R) : StateM S (Option R) :=
  readPayloadUsingM query cutoff (fun _ => arithmetic.floor query)
    (fun index => arithmetic.ofIndex (index + 1)) arithmetic.decode

open Access in
def retireSeedM (index : Int) (slot : Int → Nat := fun index => (wrap n index).val) : StateM S PUnit := do
  if let some entry ← seed then
    if slot entry.index == slot index then clearSeed

open Access in
def assignCellM (index : Int) (time : R) (closed : Bool) (stop : R)
    (slot : Int → Nat := fun index => (wrap n index).val) : StateM S PUnit := do
  retireSeedM index slot
  putCell index time closed stop

open Access in
def clearSeedCellM : StateM S PUnit := do
  if let some entry ← seed then clearCell entry.index

open Access in
def seedCellAtM (edge : Point R) (index : Int)
    (hindex : index = arithmetic.floor edge.phase)
    (slot : Int → Nat := fun index => (wrap n index).val) : StateM S PUnit := do
  clearSeedCellM
  assignCellM index edge.time false edge.time slot
  storeSeed edge.phase ⟨index, hindex⟩

def seedCellM (edge : Point R) : StateM S PUnit :=
  seedCellAtM edge (arithmetic.floor edge.phase) rfl

open Access in
def finishCellM (index : Int) (time : R) : StateM S PUnit := do
  let initialEnd ← fallback index
  if initialEnd.isNone then
    putFallback index time
  else if (← cut index).isSome then
    if let some origin ← base index then
      putEndDelta index true (arithmetic.encode origin time)
    else
      putEndDelta index false (arithmetic.encode time time)

open Access in
def prepareBranchUsingM (edge : Point R) (index : Int) (hindex : index = arithmetic.floor edge.phase)
    (checkRetention : StateM S Bool) (rightPhase : Unit → R)
    (slot : Int → Nat := fun index => (wrap n index).val) : StateM S PUnit := do
  let retained ← checkRetention
  let origin ← base index
  let entry ← seed
  let belowSeed := entry.any fun stored =>
    if stored.index = index then arithmetic.lt edge.phase stored.phase else false
  if !retained || origin.isNone || belowSeed then
    seedCellAtM edge index hindex slot
  else if (← fallback index).isSome then
    if let some time := origin then
      let oldCut ← cut index
      let lastEdge ← frontier
      let keep := oldCut.any fun old =>
        lastEdge.any fun last => keepCut last.phase (rightPhase ()) edge.phase old
      if keep then
        putEndDelta index false (arithmetic.encode time time)
      else
        if oldCut.any (fun old => arithmetic.lt old edge.phase) then incrementIslands
        putReplacement index edge.phase (arithmetic.encode time edge.time)

open Access in
def prepareBranchM (edge : Point R) : StateM S PUnit :=
  let index := arithmetic.floor edge.phase
  let checkRetention : StateM S Bool := do
    let last ← highest
    let extra ← capacityMinusOne
    return last.any fun hi =>
      if hi - extra ≤ index then
        if index ≤ hi then true else false
      else false
  prepareBranchUsingM edge index rfl checkRetention (fun _ => arithmetic.ofIndex (index + 1))

open Access in
def beginBranchUsingM (edge : Point R) (index : Int) (prepare : StateM S PUnit) : StateM S PUnit := do
  if edge.phase == arithmetic.ofIndex index then return ()
  revisionSectionM do
    prepare
    storeFrontier edge.phase edge.time

def beginBranchM (edge : Point R) : StateM S PUnit :=
  let index := arithmetic.floor edge.phase
  beginBranchUsingM edge index (prepareBranchM edge)


def batchTimesUsing (left right : Point R) (extra : Nat) (bounded : extra < batchCapacity)
    (indexAt : (offset : Nat) → offset ≤ extra → Int) :
    DSP.Codegen.Scratch R batchCapacity (fun i => i < extra + 1) :=
  let count := DSP.Codegen.Index.addNat extra 1 (by unfold batchCapacity at bounded; omega)
  DSP.Codegen.Scratch.ofFn batchCapacity count (by unfold count DSP.Codegen.Index.addNat; omega) fun i =>
    have hi : i.val ≤ extra := by
      have := i.isLt
      unfold count DSP.Codegen.Index.addNat at this
      omega
    (edgeAt left right (indexAt i.val hi)).time

def batchTimes (left right : Point R) (first : Int) (extra : Nat)
    (bounded : extra < batchCapacity) : DSP.Codegen.Scratch R batchCapacity (fun i => i < extra + 1) :=
  batchTimesUsing left right extra bounded (fun offset _ => first + Int.ofNat offset)

def finishPredecessorAtM (left : Point R) (first : Int) (time : R)
    (predecessor : Unit → Int) : StateM S PUnit :=
  if arithmetic.lt left.phase (arithmetic.ofIndex first) then finishCellM (predecessor ()) time
  else pure ()

def finishPredecessorM (left : Point R) (first : Int) (time : R) : StateM S PUnit :=
  finishPredecessorAtM left first time (fun _ => first - 1)

open Access in
def commitBatchUsingM (left right : Point R) (first : Int) (extra : Nat)
    (bounded : extra < batchCapacity) (predecessor : Unit → Int)
    (indexAt : (offset : Nat) → offset ≤ extra → Int)
    (slot : Int → Nat := fun index => (wrap n index).val) : StateM S PUnit := do
  let times := batchTimesUsing left right extra bounded indexAt
  revisionSectionM do
    finishPredecessorAtM left first (times.get ⟨0, by decide⟩ (Nat.zero_lt_succ _)) predecessor
    Fin.foldlM extra (fun () i =>
      have hi := i.isLt
      let next := DSP.Codegen.Index.addNat i.val 1 (by unfold batchCapacity at bounded; omega)
      have hnext : next < extra + 1 := by unfold next DSP.Codegen.Index.addNat; omega
      assignCellM (indexAt i.val (by omega))
        (times.get ⟨i.val, by omega⟩ (by change i.val < extra + 1; omega)) true
        (times.get ⟨next, by omega⟩ hnext) slot) ()
    let finalIndex := indexAt extra (Nat.le_refl extra)
    let finalTime := times.get ⟨extra, bounded⟩ (Nat.lt_succ_self _)
    assignCellM finalIndex finalTime false finalTime slot
    storeFrontier (arithmetic.ofIndex finalIndex) finalTime

def commitBatchM (left right : Point R) (first : Int) (extra : Nat)
    (bounded : extra < batchCapacity) : StateM S PUnit :=
  commitBatchUsingM left right first extra bounded (fun _ => first - 1)
    (fun offset _ => first + Int.ofNat offset)

structure BatchCursor where
  index : Int
  remaining : Int

def scatterStepM (left right : Point R) (cursor : BatchCursor) :
    StateM S (ForInStep BatchCursor) :=
  if cursor.remaining ≤ 0 then pure (.done cursor)
  else do
    let capacity := Int.ofNat batchCapacity
    let count := if cursor.remaining ≤ capacity then cursor.remaining else capacity
    have bounded : (count - 1).toNat < batchCapacity := by
      dsimp [count, capacity, batchCapacity]
      split <;> omega
    commitBatchM left right cursor.index (count - 1).toNat bounded
    pure (.yield ⟨cursor.index + count, cursor.remaining - count⟩)

def scatterM (left right : Point R) (index remaining : Int) : StateM S PUnit := do
  let _ ← DSP.foldUntilM remaining.toNat (scatterStepM left right) ⟨index, remaining⟩
  pure ()

open Access in
def openVisitUsingM (openBranchAtStart : StateM S PUnit) : StateM S PUnit := do
  let openBranch ← do
    if ← hasForward then descending else pure true
  if openBranch then openBranchAtStart

def openVisitM (left : Point R) : StateM S PUnit :=
  openVisitUsingM (beginBranchM left)

open Access in
def publishForwardM (right : Point R) (highest : Int) (oldest : R) : StateM S PUnit := do
  storeWindow highest oldest
  revisionSectionM (storeFrontier right.phase right.time)
  storeDirection true false

open Access in
def writeForwardM (resolution : R) (left right : Point R) : StateM S PUnit := do
  let high ← highest
  let extra ← capacityMinusOne
  openVisitM left
  let first := arithmetic.ceil left.phase
  let last := arithmetic.floor right.phase
  scatterM left right first (last - first + 1)
  let hi := high.getD last
  let newest := if hi ≤ last then last else hi
  publishForwardM right newest (arithmetic.ofIndex (newest - extra) / resolution)

open Access in
def writeObservedM (observation old : Point R) (hasPrior : Bool)
    (forward : arithmetic.lt old.phase observation.phase = true → StateM S PUnit) : StateM S PUnit := do
  let preceding := if hasPrior then old else observation
  storeObservation observation preceding
  if hasPrior then
    if advances : arithmetic.lt old.phase observation.phase then
      forward advances
    else if arithmetic.lt observation.phase old.phase then
      markDescending

open Access in
def writeM (resolution : R) (observation : Point R) : StateM S PUnit := do
  let prior ← previous
  let old := prior.getD observation
  let left := { old with phase := old.phase * resolution }
  let right := { observation with phase := observation.phase * resolution }
  writeObservedM observation old prior.isSome (fun _ => writeForwardM resolution left right)

end PhaseTime.InverseRuntime
