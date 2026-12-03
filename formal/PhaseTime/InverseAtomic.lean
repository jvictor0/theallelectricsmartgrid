import DSP.Atomic
import PhaseTime.InverseIndex

namespace PhaseTime.InverseRuntime

open DSP

/-- The reader-visible columns and the writer-owned revision clock. A missing
    floating-point field uses the supplied NaN. The cut tags both deltas. -/
structure AtomicPayload (capacity : Nat) where
  base : Atomic.Buffer Float capacity
  fallback : Atomic.Buffer Float capacity
  cut : Atomic.Buffer Float capacity
  startDelta : Atomic.Buffer Float32 capacity
  endDelta : Atomic.Buffer Float32 capacity
  seedPhase : Atomic.Cell Float
  seedIndex : Atomic.Cell Int
  frontierPhase : Atomic.Cell Float
  frontierTime : Atomic.Cell Float
  revision : Atomic.Cell UInt64
  writerRevision : UInt64

structure AtomicState (capacity : Nat) where
  payload : AtomicPayload capacity
  writer : WriterState Float

namespace AtomicState

variable {capacity : Nat}

def payloadAction {A : Type} (action : StateM (AtomicPayload capacity) A) :
    StateM (AtomicState capacity) A :=
  DSP.focus AtomicState.payload (fun s payload => { s with payload }) action

def writerAction {A : Type} (action : StateM (WriterState Float) A) :
    StateM (AtomicState capacity) A :=
  DSP.focus AtomicState.writer (fun s writer => { s with writer }) action

def finite (value : Float) : Option Float :=
  if value.isFinite then some value else none

def finiteDelta (value : Float32) : Option Float32 :=
  if value.toFloat.isFinite then some value else none

/-- The native capacity is positive and small enough to convert to a signed
    integer. The residue is a valid index of every column. -/
def slot (capacityPositive : 0 < capacity) (capacityFits : capacity ≤ 2 ^ 52)
    (index : Int) : Fin capacity :=
  let length := DSP.Codegen.Index.ofNat capacity (by
    change -(2 ^ 63 : Int) ≤ (capacity : Int) ∧ (capacity : Int) < 2 ^ 63
    omega)
  have positive : 0 < length := by
    change 0 < (capacity : Int)
    omega
  let residue := DSP.Codegen.Index.floorMod index length positive
  have nonnegative : 0 ≤ residue := Int.emod_nonneg _ (by omega)
  have bounded : residue < length := Int.emod_lt_of_pos _ positive
  ⟨DSP.Codegen.Index.toNat residue nonnegative, by
    unfold DSP.Codegen.Index.toNat
    change residue < (capacity : Int) at bounded
    omega⟩

def advanceRevision : StateM (AtomicPayload capacity) PUnit := do
  let next ← modifyGet fun s =>
    let next := s.writerRevision + 1
    (next, { s with writerRevision := next })
  DSP.focus AtomicPayload.revision (fun s revision => { s with revision }) (Atomic.store next)

def loadRevision : StateM (AtomicState capacity) UInt64 :=
  payloadAction (DSP.focus AtomicPayload.revision (fun s revision => { s with revision }) Atomic.load)

def readBase (i : Fin capacity) : StateM (AtomicPayload capacity) (Option Float) := do
  let value ← DSP.focus AtomicPayload.base (fun s base => { s with base }) (Atomic.loadAt i)
  return finite value

def readFallback (i : Fin capacity) : StateM (AtomicPayload capacity) (Option Float) := do
  let value ← DSP.focus AtomicPayload.fallback (fun s fallback => { s with fallback }) (Atomic.loadAt i)
  return finite value

def readCut (i : Fin capacity) : StateM (AtomicPayload capacity) (Option Float) := do
  let value ← DSP.focus AtomicPayload.cut (fun s cut => { s with cut }) (Atomic.loadAt i)
  return finite value

def readStartDelta (i : Fin capacity) : StateM (AtomicPayload capacity) (Option Float32) := do
  let value ← DSP.focus AtomicPayload.startDelta (fun s startDelta => { s with startDelta }) (Atomic.loadAt i)
  return some value

def readEndDelta (i : Fin capacity) : StateM (AtomicPayload capacity) (Option Float32) := do
  let value ← DSP.focus AtomicPayload.endDelta (fun s endDelta => { s with endDelta }) (Atomic.loadAt i)
  return finiteDelta value

def readSeed : StateM (AtomicPayload capacity) (Option (SeedEntry Float)) := do
  let phase ← DSP.focus AtomicPayload.seedPhase (fun s seedPhase => { s with seedPhase }) Atomic.load
  if phase.isFinite then
    let index ← DSP.focus AtomicPayload.seedIndex (fun s seedIndex => { s with seedIndex }) Atomic.load
    return some ⟨phase, index⟩
  else
    return none

def readFrontier : StateM (AtomicPayload capacity) (Option (Point Float)) := do
  let phase ← DSP.focus AtomicPayload.frontierPhase (fun s frontierPhase => { s with frontierPhase }) Atomic.load
  let time ← DSP.focus AtomicPayload.frontierTime (fun s frontierTime => { s with frontierTime }) Atomic.load
  return (finite time).map (⟨phase, ·⟩)

def clearSeed (missing : Float) : StateM (AtomicPayload capacity) PUnit :=
  DSP.focus AtomicPayload.seedPhase (fun s seedPhase => { s with seedPhase }) (Atomic.store missing)

def storeSeed (phase : Float) (index : Int) : StateM (AtomicPayload capacity) PUnit := do
  DSP.focus AtomicPayload.seedIndex (fun s seedIndex => { s with seedIndex }) (Atomic.store index)
  DSP.focus AtomicPayload.seedPhase (fun s seedPhase => { s with seedPhase }) (Atomic.store phase)

def storeFrontier (phase time : Float) : StateM (AtomicPayload capacity) PUnit := do
  DSP.focus AtomicPayload.frontierPhase (fun s frontierPhase => { s with frontierPhase }) (Atomic.store phase)
  DSP.focus AtomicPayload.frontierTime (fun s frontierTime => { s with frontierTime }) (Atomic.store time)

def clearCell (i : Fin capacity) (missing : Float) : StateM (AtomicPayload capacity) PUnit := do
  DSP.focus AtomicPayload.base (fun s base => { s with base }) (Atomic.storeAt i missing)
  DSP.focus AtomicPayload.fallback (fun s fallback => { s with fallback }) (Atomic.storeAt i missing)
  DSP.focus AtomicPayload.cut (fun s cut => { s with cut }) (Atomic.storeAt i missing)
  DSP.focus AtomicPayload.startDelta (fun s startDelta => { s with startDelta }) (Atomic.storeAt i 0)
  DSP.focus AtomicPayload.endDelta (fun s endDelta => { s with endDelta }) (Atomic.storeAt i missing.toFloat32)

def putCell (i : Fin capacity) (time : Float) (closed : Bool) (stop missing : Float) :
    StateM (AtomicPayload capacity) PUnit := do
  DSP.focus AtomicPayload.base (fun s base => { s with base }) (Atomic.storeAt i time)
  DSP.focus AtomicPayload.fallback (fun s fallback => { s with fallback })
    (Atomic.storeAt i (if closed then stop else missing))
  DSP.focus AtomicPayload.cut (fun s cut => { s with cut }) (Atomic.storeAt i missing)

def putFallback (i : Fin capacity) (time : Float) : StateM (AtomicPayload capacity) PUnit :=
  DSP.focus AtomicPayload.fallback (fun s fallback => { s with fallback }) (Atomic.storeAt i time)

def putReplacement (i : Fin capacity) (phase : Float) (start missing : Float32) :
    StateM (AtomicPayload capacity) PUnit := do
  DSP.focus AtomicPayload.cut (fun s cut => { s with cut }) (Atomic.storeAt i phase)
  DSP.focus AtomicPayload.startDelta (fun s startDelta => { s with startDelta }) (Atomic.storeAt i start)
  DSP.focus AtomicPayload.endDelta (fun s endDelta => { s with endDelta }) (Atomic.storeAt i missing)

def putEndDelta (i : Fin capacity) (closed : Bool) (stop missing : Float32) :
    StateM (AtomicPayload capacity) PUnit :=
  DSP.focus AtomicPayload.endDelta (fun s endDelta => { s with endDelta })
    (Atomic.storeAt i (if closed then stop else missing))

@[implicit_reducible] def access (positive : 0 < capacity) (fits : capacity ≤ 2 ^ 52) (missing : Float) :
    Access Float (capacity - 1) (AtomicState capacity) where
  beginRevision := payloadAction advanceRevision
  endRevision := payloadAction advanceRevision
  capacityMinusOne := pure (Int.ofNat (capacity - 1))
  base i := payloadAction (readBase (slot positive fits i))
  fallback i := payloadAction (readFallback (slot positive fits i))
  cut i := payloadAction (readCut (slot positive fits i))
  startDelta i := payloadAction (readStartDelta (slot positive fits i))
  endDelta i := payloadAction (readEndDelta (slot positive fits i))
  seed := payloadAction readSeed
  frontier := payloadAction readFrontier
  previous := writerAction (do return (← get).previous)
  highest := writerAction (do return (← get).highest)
  hasForward := writerAction (do return (← get).hasForward)
  descending := writerAction (do return (← get).descending)
  clearSeed := payloadAction (clearSeed missing)
  storeSeed phase index := payloadAction (storeSeed phase index.val)
  storeFrontier phase time := payloadAction (storeFrontier phase time)
  storeObservation observation preceding :=
    writerAction (modify fun s => { s with observations := some ⟨observation, preceding⟩ })
  storeWindow highest oldest := writerAction (modify fun s => { s with window := some ⟨highest, oldest⟩ })
  storeDirection forward descending :=
    writerAction (modify fun s => { s with hasForward := forward, descending })
  markDescending := writerAction (modify fun s => { s with descending := true })
  incrementIslands := writerAction (modify fun s => { s with islandReassignments := s.islandReassignments + 1 })
  clearCell i := payloadAction (clearCell (slot positive fits i) missing)
  putCell i time closed stop := payloadAction (putCell (slot positive fits i) time closed stop missing)
  putFallback i time := payloadAction (putFallback (slot positive fits i) time)
  putReplacement i phase start := payloadAction (putReplacement (slot positive fits i) phase start missing.toFloat32)
  putEndDelta i closed stop := payloadAction (putEndDelta (slot positive fits i) closed stop missing.toFloat32)

end AtomicState

end PhaseTime.InverseRuntime
