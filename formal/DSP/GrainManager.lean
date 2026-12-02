import DSP.Channels.Gather
import DSP.Codegen.Index
import DSP.FourierStorage
import DSP.OverlapAdd
import DSP.StateFocus

namespace DSP.GrainManager

open Codegen.Index

structure Clock (hop : Nat) where
  remaining : Fin (2 ^ 53)

/-- A zero countdown starts a grain immediately. Subsequent launches are
exactly one synthesis hop apart. -/
def tick {hop : Nat} (hopFits : hop < 2 ^ 53) : StateM (Clock hop) Bool := do
  let clock ← get
  let remaining := clock.remaining.val
  if h : remaining ≤ 1 then
    set (⟨⟨hop, hopFits⟩⟩ : Clock hop)
    pure true
  else
    set (⟨⟨subNat remaining 1 (by omega), by
      exact Nat.lt_of_le_of_lt (Nat.sub_le remaining 1) clock.remaining.isLt⟩⟩ : Clock hop)
    pure false

structure Playback (R : Type) (frame latency hop : Nat) where
  ola : OverlapAdd.Ring R frame latency
  clock : Clock hop

structure Played (R : Type) where
  sample : R
  launch : Bool

private def play {R : Type} {frame latency hop : Nat} [OfScientific R] [Div R]
    (hopFits : hop < 2 ^ 53) (read : StateM (OverlapAdd.Ring R frame latency) R) :
    StateM (Playback R frame latency hop) (Played R) := do
  let sample ← focus Playback.ola (fun state ola => {state with ola}) read
  let launch ← focus Playback.clock (fun state clock => {state with clock}) (tick hopFits)
  pure ⟨sample / 1.5, launch⟩

def play4 {R : Type} [OfNat R 0] [OfScientific R] [Div R] (_ : PUnit.{1}) :
    StateM (Playback R 16384 0 4096) (Played R) :=
  play (by decide) OverlapAdd.read

def play1 {R : Type} [OfNat R 0] [OfScientific R] [Div R] (_ : PUnit.{1}) :
    StateM (Playback R 4096 0 1024) (Played R) :=
  play (by decide) OverlapAdd.read

def playPhase4 {R : Type} {lanes : Nat} [OfNat R 0] [OfScientific R]
    [Add R] [Sub R] [Mul R] [Neg R] [Div R] [DelayMath R] [DelayBuffer.SampleIndex R]
    [DelayBuffer.SampleAges lanes R] [Gather lanes (R × R × R × R)] (input : OverlapAdd.PhaseInput R) :
    StateM (Playback R 16384 4096 4096) (Played R) :=
  play (by decide) (OverlapAdd.readDelayed (lanes := lanes) input)

def playPhase1 {R : Type} {lanes : Nat} [OfNat R 0] [OfScientific R]
    [Add R] [Sub R] [Mul R] [Neg R] [Div R] [DelayMath R] [DelayBuffer.SampleIndex R]
    [DelayBuffer.SampleAges lanes R] [Gather lanes (R × R × R × R)] (input : OverlapAdd.PhaseInput R) :
    StateM (Playback R 4096 1024 1024) (Played R) :=
  play (by decide) (OverlapAdd.readDelayedHost (lanes := lanes) input)

structure AnchorInput where
  time : Float
  offset : Float
  beforeAnchor : Float
  oldest : Float
  latest : Float

structure Start where
  time : Float
  available : Bool

/-- The history before the current window must cover the previous window
and its left cubic tap. The live delay anchors the window's exclusive end. -/
def resolve (input : AnchorInput) : Start :=
  let requested := input.time + input.offset
  if requested.isFinite then
    let latest := if input.latest < requested then input.latest else requested
    let start := latest - input.beforeAnchor
    if !start.isFinite || start < input.oldest + 1024.0 + 1.0 then ⟨0, false⟩ else ⟨start, true⟩
  else ⟨0, false⟩

structure PlanInput where
  count : Fin 5
  mapped : Vector Float 4
  offsets : Vector Float32 4
  beforeAnchor : Float
  oldest : Float
  latest : Float

structure Plan where
  starts : Vector Start 4
  present : Vector Bool 4
  hasGrain : Bool

def plan (input : PlanInput) : Plan :=
  let starts := Vector.ofFn fun lane : Fin 4 =>
    if lane.val < input.count.val then
      resolve ⟨input.mapped.get lane, (input.offsets.get lane).toFloat,
        input.beforeAnchor, input.oldest, input.latest⟩
    else ⟨0, false⟩
  let present := Vector.ofFn fun lane => (starts.get lane).available
  ⟨starts, present, Fin.foldl 4 (fun any lane => any || present.get lane) false⟩

/-- The absolute beginning of the selected frame becomes a wrapped integer
address and a fractional offset shared by both analysis windows. -/
abbrev RingSize := 16777216

private def wrap (value : Int) : Fin RingSize :=
  let divisor : Int := 16777216
  let rest := floorMod value divisor (by decide)
  have nonnegative := Int.emod_nonneg value (show divisor ≠ 0 by decide)
  have upper := Int.emod_lt_of_pos value (show 0 < divisor by decide)
  ⟨toNat rest (by simpa [rest, floorMod] using nonnegative), by
    unfold rest floorMod toNat
    change (value % divisor).toNat < 16777216
    omega⟩

structure Cursor where
  index : Fin RingSize
  fraction : Float32
  available : Bool

private def cursor (start : Start) (fits : start.available = true → FloatFits start.time.floor) : Cursor :=
  if present : start.available then
    let whole := Float.floor start.time
    ⟨wrap (fromFloat whole (fits present)), (start.time - whole).toFloat32, true⟩
  else ⟨0, 0, false⟩

private def advance (start : Fin RingSize) (offset : Nat) (bound : offset < RingSize) : Fin RingSize :=
  let index := addNat start.val offset (by have := start.isLt; unfold RingSize at *; omega)
  ⟨modNat index RingSize (by decide), Nat.mod_lt _ (by decide)⟩

private def tapIndices (center : Fin RingSize) : Fin RingSize × Fin RingSize × Fin RingSize :=
  (advance center (RingSize - 1) (by decide),
   advance center 1 (by decide),
   advance center 2 (by decide))

/-- Match the live tape reader's operation order. At integer positions
only the center sample participates, including when neighboring taps are NaN. -/
def interpolate {R : Type} [OfNat R 2] [OfNat R 3] [OfNat R 4] [OfNat R 5]
    [Neg R] [Add R] [Sub R] [Mul R] [Div R] (yLeft y0 yRight yNext fraction : R) : R :=
  let c := yRight - yLeft
  let d := yLeft * 2 - y0 * 5 + yRight * 4 - yNext
  let e := -yLeft + (y0 - yRight) * 3 + yNext
  y0 + (c + (d + e * fraction) * fraction) * fraction / 2

structure Capture (R : Type) where
  audio : Vector R RingSize
  hann : Vector Float32 4096
  previous : FourierStorage.Samples R 4096
  current : FourierStorage.Samples R 4096

structure CaptureInput where
  starts : Vector Start 4

/-- The live plan limits present starts to retained host time. The native
entry admits times within ±2^53, leaving headroom for the floored address. -/
def CaptureInput.InRange (input : CaptureInput) : Prop :=
  ∀ lane, let start := input.starts.get lane
    start.available = true → FloatFits start.time.floor

private def taps {R : Type} [OfNat R 0] (audio : Vector R RingSize)
    (anchor : Cursor) (sample : Fin 4096) (earlier : Bool) : R × R × R × R :=
  if anchor.available then
    let start := if earlier then advance anchor.index (RingSize - 1024) (by decide) else anchor.index
    let center := advance start sample.val (by unfold RingSize; omega)
    let value := audio.get center
    if anchor.fraction == 0 then (value, value, value, value)
    else
      let (left, right, next) := tapIndices center
      (audio.get left, value, audio.get right, audio.get next)
  else (0, 0, 0, 0)

/-- Borrow tape and Hann storage. Each lane reads its own addresses and fills
both analysis frames in one traversal. -/
def captureLive {R : Type} {lanes : Nat} [GatherScalars lanes R Float32]
    [Gather lanes (R × R × R × R)] [OfNat R 0] [OfNat R 2] [OfNat R 3] [OfNat R 4] [OfNat R 5]
    [Neg R] [Add R] [Sub R] [Mul R] [Div R] [IfLess R]
    (input : CaptureInput) (fits : input.InRange) : StateM (Capture R) PUnit := do
  if h : lanes = 4 then
    let cursors := Vector.ofFn fun lane : Fin 4 => cursor (input.starts.get lane) (fits lane)
    let fraction : R := GatherScalars.gather (lanes := lanes) fun lane =>
      (cursors.get ⟨lane.val, by omega⟩).fraction
    Fin.foldlM 4096 (fun _ sample => do
      let state ← get
      let weight : R := GatherScalars.gather (lanes := lanes) fun _ => state.hann.get sample
      let window := fun earlier =>
        let (left, center, right, next) : R × R × R × R :=
          Gather.gather (lanes := lanes) fun lane => taps state.audio (cursors.get ⟨lane.val, by omega⟩) sample earlier
        weight * IfLess.ifLess 0 fraction (interpolate left center right next fraction) center
      let previous := window true
      let current := window false
      modify fun state =>
        { state with previous := ⟨state.previous.table.set sample previous⟩,
                     current := ⟨state.current.table.set sample current⟩ }) ()

structure AudioRing (R : Type) where
  delayLine : Vector R RingSize
  firstSampleTime : Float
  latestSampleTime : Float

structure RetainedInput where
  first : Float
  latest : Float
  capacityMinusOne : Float

def oldest (input : RetainedInput) : Float :=
  let window := input.latest - input.capacityMinusOne
  if input.first < window then window else input.first

structure WriteInput (R : Type) where
  sample : R
  hostSample : Fin (2 ^ 53)

def write {R : Type} (input : WriteInput R) : StateM (AudioRing R) PUnit := do
  let index := modNat input.hostSample.val RingSize (by decide)
  let valid : index < RingSize := Nat.mod_lt _ (by decide)
  let time := Float.ofNat input.hostSample.val
  modify fun ring =>
    { delayLine := ring.delayLine.set index input.sample valid
      firstSampleTime := if time < ring.firstSampleTime then time else ring.firstSampleTime
      latestSampleTime := time }

end DSP.GrainManager
