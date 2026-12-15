import DSP.Codegen.Cpp
import PhaseTime.InverseAtomic

namespace PhaseTime.InverseRuntime

open DSP.Codegen

structure ReadInput where
  phase : Float
  cutoff : Float
  missing : Float

structure WriteInput where
  phase : Float
  time : Float

def WriteInput.observation (input : WriteInput) : Point Float := ⟨input.phase, input.time⟩

structure WriteInput.ObservationBounds (input : WriteInput) (prior : Option (Point Float))
    (resolution : Float) : Prop where
  phase : PhaseInGrid (input.phase * resolution)
  previous : PhaseInGrid ((prior.getD input.observation).phase * resolution)
  /-- The native scale is a power of two at least one. A forward observation
      therefore has a positive native interpolation denominator. -/
  forwardWidth : Arithmetic.lt (prior.getD input.observation).phase input.phase = true →
    0 < input.phase * resolution - (prior.getD input.observation).phase * resolution

structure WriteInput.InRange {n : Nat} (input : WriteInput) (s : State Float Float32 n) : Prop
    extends input.ObservationBounds s.previous s.gridResolution where
  highest : GridBound (s.highest.getD 0)
  capacity : GridBound (Int.ofNat n)

variable {n : Nat}

section

variable {S : Type} [Access Float n S]

def readFloorM (input : ReadInput) (range : Index.FloatFits input.phase.floor)
    (decode : Float → Float32 → Option Float) : StateM S (Option Float) :=
  let index := fun (_ : Unit) => Index.fromFloat input.phase.floor range
  have successorFits : Index.Fits (index () + 1) := by
    have bounds := range.2
    change Index.Fits (input.phase.floor.toInt64.toInt + 1)
    unfold Index.Fits
    omega
  readPayloadUsingM input.phase input.cutoff index
    (fun _ => (Int64.ofInt (Index.add (index ()) 1 successorFits)).toFloat) decode

def readBoundedM (input : ReadInput) (range : PhaseInGrid input.phase)
    (decode : Float → Float32 → Option Float) : StateM S (Option Float) :=
  readFloorM input range.floorFits decode

end

/-- Every replacement in an accepted storage snapshot has bounded base and
    relative timestamps. The native adapter supplies the resulting finite
    decoding contract at the reader boundary. -/
def DecodablePayload (payload : Published Float Float32 n) : Prop :=
  ∀ slot : Fin (n + 1), ∀ base ∈ (payload.cells.get slot).base,
    ∀ branch ∈ (payload.cells.get slot).replacement,
      (decodeTimestamp base branch.start).isFinite = true ∧
      ∀ delta ∈ branch.stop, (decodeTimestamp base delta).isFinite = true

section

variable {S : Type} [Access Float n S]

def beginGridBranchM (edge : Point Float) (index : GridIndex)
    (hindex : index.val = Arithmetic.floor edge.phase) (highest extra : GridIndex)
    (capacity : 0 ≤ extra.val) (hasHighest : Bool) :
    StateM S PUnit :=
  let retained := if hasHighest then
      if gridLowerEdge highest extra ≤ index.val then
        if index.val ≤ highest.val then true else false
      else false
    else false
  beginBranchUsingM edge index.val
    (prepareBranchUsingM edge index.val hindex (pure retained)
      (fun _ => (Int64.ofInt (gridNext index)).toFloat) (gridSlot extra capacity))

def writeGridForwardM (left right : Point Float) (resolution : Float)
    (leftBound : PhaseInGrid left.phase) (rightBound : PhaseInGrid right.phase)
    (_width : 0 < right.phase - left.phase)
    (highest extra : GridIndex) (capacity : 0 ≤ extra.val)
    (hasHighest : Bool) : StateM S PUnit := do
  openVisitUsingM (beginGridBranchM left (gridFloor left.phase leftBound) rfl highest extra capacity hasHighest)
  let first := gridCeil left.phase leftBound
  let last := gridFloor right.phase rightBound
  boundedScatterM left right first last (gridSlot extra capacity)
  let newest := if hasHighest then (if highest.val ≤ last.val then last else highest) else last
  publishForwardM right newest.val ((Int64.ofInt (gridLowerEdge newest extra)).toFloat / resolution)

open Access in
def writeBoundedOnM (input : WriteInput) (resolution : Float) (extra : GridIndex)
    (s : S) (range : input.ObservationBounds ((previous (R := Float)).run s).1 resolution)
    (highestBound : GridBound (((highest (R := Float)).run ((previous (R := Float)).run s).2).1.getD 0))
    (capacity : 0 ≤ extra.val) : PUnit × S :=
  let prior := (previous (R := Float)).run s
  let high := (highest (R := Float)).run prior.2
  let observation := input.observation
  let old := prior.1.getD observation
  let left : Point Float := ⟨old.phase * resolution, old.time⟩
  let right : Point Float := ⟨observation.phase * resolution, observation.time⟩
  (writeObservedM observation old prior.1.isSome fun advances =>
    writeGridForwardM left right resolution
      range.previous range.phase (range.forwardWidth advances)
      ⟨high.1.getD 0, highestBound⟩ extra capacity high.1.isSome).run high.2

end

def writeBoundedUsingM (input : WriteInput) (resolution : Float) (extra : GridIndex)
    (s : State Float Float32 n) (range : input.ObservationBounds s.previous resolution)
    (highestBound : GridBound (s.highest.getD 0)) (capacity : 0 ≤ extra.val) :
    PUnit × State Float Float32 n :=
  letI := modelAccess (R := Float) (n := n)
  writeBoundedOnM input resolution extra s range highestBound capacity

def writeBoundedM (input : WriteInput) (s : State Float Float32 n) (range : input.InRange s) :
    PUnit × State Float Float32 n :=
  writeBoundedUsingM input s.gridResolution ⟨Int.ofNat n, range.capacity⟩ s
    range.toObservationBounds range.highest (Int.natCast_nonneg n)

def readPayloadFloat (input : ReadInput) (range : PhaseInGrid input.phase)
    (s : State Float Float32 0) (_decodable : DecodablePayload s.payload) :
    Float × State Float Float32 0 :=
  letI := modelAccess (R := Float) (n := 0)
  ((·.getD input.missing) <$> readBoundedM input range
    (fun base delta => some (decodeTimestamp base delta))).run s

structure NativeWriteInput where
  phase : Float
  time : Float
  resolution : Float
  capacityMinusOne : Int
  missing : Float

def NativeWriteInput.observation (input : NativeWriteInput) : WriteInput := ⟨input.phase, input.time⟩

def writeFloat {capacity : Nat} (input : NativeWriteInput) (s : AtomicState capacity)
    (range : input.observation.ObservationBounds s.writer.previous input.resolution)
    (highestBound : GridBound (s.writer.highest.getD 0)) (capacityBound : GridBound input.capacityMinusOne)
    (extraNonnegative : 0 ≤ input.capacityMinusOne) (positive : 0 < capacity)
    (fits : capacity ≤ 2 ^ 52) (_capacityMatches : input.capacityMinusOne = (capacity : Int) - 1) :
    PUnit × AtomicState capacity :=
  letI := AtomicState.access positive fits input.missing
  writeBoundedOnM input.observation input.resolution ⟨input.capacityMinusOne, capacityBound⟩
    s range highestBound extraNonnegative

/-- A single reader attempt. The outer caller only retries absence of an
    accepted snapshot. Missing inverse data is returned inside it. -/
def checkedReadM {m : Type → Type} [Monad m] {A : Type} (revision : m UInt64) (payload : m A) :
    m (Option A) := do
  let before ← revision
  if before &&& 1 == 0 then
    let result ← payload
    let after ← revision
    if before == after then return some result else return none
  else
    return none

def readAtomicFloorPayloadM {capacity : Nat} (input : ReadInput)
    (range : Index.FloatFits input.phase.floor) (positive : 0 < capacity) (fits : capacity ≤ 2 ^ 52) :
    StateM (AtomicState capacity) Float :=
  letI := AtomicState.access positive fits input.missing
  (·.getD input.missing) <$> readFloorM input range
    (fun base delta => some (decodeTimestamp base delta))

def readAtomicPayloadM {capacity : Nat} (input : ReadInput)
    (range : PhaseInGrid input.phase) (positive : 0 < capacity) (fits : capacity ≤ 2 ^ 52) :
    StateM (AtomicState capacity) Float :=
  readAtomicFloorPayloadM input range.floorFits positive fits

def readAtomicFloor {capacity : Nat} (input : ReadInput) (s : AtomicState capacity)
    (range : Index.FloatFits input.phase.floor) (positive : 0 < capacity) (fits : capacity ≤ 2 ^ 52) :
    Option Float × AtomicState capacity :=
  (checkedReadM AtomicState.loadRevision (readAtomicFloorPayloadM input range positive fits)).run s

def readAtomicFloat {capacity : Nat} (input : ReadInput) (s : AtomicState capacity)
    (range : PhaseInGrid input.phase) (positive : 0 < capacity) (fits : capacity ≤ 2 ^ 52) :
    Option Float × AtomicState capacity :=
  readAtomicFloor input s range.floorFits positive fits

structure ClearInput (capacity : Nat) where
  slot : Fin capacity
  missing : Float

def clearAtomicCell {capacity : Nat} (input : ClearInput capacity) : StateM (AtomicState capacity) PUnit :=
  AtomicState.payloadAction (AtomicState.clearCell input.slot input.missing)

-- @cpp atomic_init: construction value-initializes the atomic elements, then marks the cells empty.
def initializeAtomic {capacity : Nat} (missing : Float) : StateM (AtomicState capacity) PUnit :=
  Fin.foldlM capacity (fun () slot => clearAtomicCell ⟨slot, missing⟩) ()

/-- Model of a `TimeWarpInverter<capacity, resolution>` constructed with its
    default constructor. Both static parameters are retained for layout. -/
structure OwnedInverter (capacity resolution : Nat) where
  state : State Float Float32 (capacity - 1)

def OwnedInverter.model {capacity resolution : Nat} (s : OwnedInverter capacity resolution) :
    State Float Float32 (capacity - 1) :=
  { s.state with resolution := some (Float.ofNat (max 1 resolution)) }

/-- The member adapter checks the native write boundary and delegates to the
    generated writer, whose native capacity and resolution come from storage. -/
def OwnedInverter.write {capacity resolution : Nat} (phase time : Float) (s : OwnedInverter capacity resolution)
    (range : (WriteInput.mk phase time).InRange s.model) :
    PUnit × OwnedInverter capacity resolution :=
  let result := writeBoundedM ⟨phase, time⟩ s.model range
  (result.1, ⟨result.2⟩)

end PhaseTime.InverseRuntime
