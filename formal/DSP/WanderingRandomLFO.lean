import DSP.SmoothRandomLFO
import DSP.Nonlinear
import DSP.Random
import DSP.Codegen.Control
import DSP.Codegen.Index
import DSP.Processor

namespace DSP.WanderingRandomLFO

open SmoothRandomLFO DSP.Codegen

/-- Audio precision is independent of the double-precision knot clock. -/
class SampleValue (R : Type) where
  fromDouble : Float → R

instance : SampleValue Float := ⟨id⟩
instance : SampleValue Float32 := ⟨Float.toFloat32⟩

def speedSeedMask : UInt64 := 0xdecafe8ad14b783c

def frameSamples : Nat := 32

/-- 250 milliseconds at 192 kHz. -/
def speedSmoothingSamples : Nat := 48000

def speedAlpha : Float :=
  Float.exp (-(Float.ofNat frameSamples / Float.ofNat speedSmoothingSamples))

def unitFromHighBits {R : Type} [Add R] [Div R] [OfScientific R]
    [OfNat R 4503599627370496] (bits : R) : R :=
  (bits + 0.5) / 4503599627370496

/-- SplitMix64 with an open-interval uniform draw from the high 52 bits. -/
def drawUnit (seed : UInt64) : Float × UInt64 :=
  let (bits, next) := Random.splitMix64 seed
  (unitFromHighBits (bits >>> 12).toFloat, next)

def drawPoint (seed : UInt64) : Float × UInt64 :=
  let (u, next) := drawUnit seed
  (2 * u - 1, next)

def unitSegment {R : Type} [OfNat R 1] (p0 p1 p2 p3 : R) : Segment R :=
  ⟨p0, p1, p2, p3, 1, 1, 1, 1, 1⟩

def phaseAfter {R : Type} [Add R] [Mul R] (phase speed count : R) : R :=
  phase + speed * count

structure Stream (R : Type) where
  private mk ::
  private segment : Segment Float
  private cubic : Cubic R
  private phase : Float
  private phaseIncrement : Float
  private lambdaSamples : Float
  private frameRemaining : Fin (frameSamples + 1)
  private seed : UInt64
  private speedSeed : UInt64

namespace Stream

def castCubic {R : Type} [SampleValue R] (p : Cubic Float) : Cubic R :=
  ⟨SampleValue.fromDouble p.a, SampleValue.fromDouble p.b,
    SampleValue.fromDouble p.c, SampleValue.fromDouble p.d⟩

/-- Start at a uniform phase between the middle two of four uniform spline
knots, with a smoothed exponential clock in sample time. -/
def init {R : Type} [SampleValue R] (lambdaSamples : Float) (seed : UInt64) : Stream R :=
  let rate := maxValue 1 lambdaSamples
  let speedSeed := seed ^^^ speedSeedMask
  let (p0, seed) := drawPoint seed
  let (p1, seed) := drawPoint seed
  let (p2, seed) := drawPoint seed
  let (p3, seed) := drawPoint seed
  let (phase, seed) := drawUnit seed
  let segment := unitSegment p0 p1 p2 p3
  ⟨segment, castCubic (prepare segment), phase, 1 / rate, rate, 0, seed, speedSeed⟩

def value {R : Type} [SampleValue R] [FMA R] (state : Stream R) : R :=
  evaluate state.cubic (SampleValue.fromDouble state.phase)

private def advanceWrapped {R : Type} [SampleValue R] (state : Stream R) : Stream R :=
  let (point, seed) := drawPoint state.seed
  let segment := state.segment.advance point 1
  { state with segment, cubic := castCubic (prepare segment), phase := state.phase - 1, seed }

private def prepareSpeed {R : Type} (state : Stream R) : Stream R :=
  let (u, speedSeed) := drawUnit state.speedSeed
  let rawDraw := -u.log / state.lambdaSamples
  let draw := minValue 1 rawDraw
  let alpha := speedAlpha
  { state with
    phaseIncrement := smoothVelocity alpha state.phaseIncrement draw
    frameRemaining := ⟨frameSamples, Nat.lt_succ_self _⟩
    speedSeed := speedSeed }

private def advancePhase {R : Type} (state : Stream R) (count : Nat)
    (frameRemaining : Fin (frameSamples + 1)) : Stream R :=
  { state with
    phase := phaseAfter state.phase state.phaseIncrement (Float.ofNat count)
    frameRemaining }

/-- Advance the phase clock in chunks ending at the 32-sample update boundaries. -/
private def advanceM {R S : Type} (stream : S → Stream R) (replace : S → Stream R → S)
    (refresh wrap : StateM S PUnit) (samples : Nat) : StateM S PUnit := do
  let initial : Fin (samples + 1) := ⟨samples, Nat.lt_succ_self _⟩
  let _ ← foldUntilM samples (fun remaining => do
    if remaining.val = 0 then return .done remaining
    if (stream (← get)).frameRemaining.val = 0 then refresh
    let state ← get
    let current := stream state
    let count := min remaining.val current.frameRemaining.val
    let frameRemaining : Fin (frameSamples + 1) :=
      ⟨Index.subNat current.frameRemaining.val count (Nat.min_le_right ..),
        Nat.lt_of_le_of_lt (Nat.sub_le ..) current.frameRemaining.isLt⟩
    set (replace state (current.advancePhase count frameRemaining))
    let _ ← foldUntilM count (fun (_ : PUnit) => do
      if (stream (← get)).phase < 1 then return .done ⟨⟩
      wrap
      return .yield ⟨⟩) ⟨⟩
    return .yield ⟨Index.subNat remaining.val count (Nat.min_le_left ..),
      Nat.lt_of_le_of_lt (Nat.sub_le ..) remaining.isLt⟩) initial
  return ⟨⟩

def advance {R : Type} [SampleValue R] (state : Stream R) (samples : Nat) : Stream R :=
  ((advanceM id (fun _ next => next) (modify prepareSpeed) (modify advanceWrapped) samples).run state).2

/-- A one-sample advance consumes one tick of the bounded knot clock. -/
private def tick {R : Type} [SampleValue R] [FMA R]
    (refresh wrap : StateM (Stream R) PUnit)
    (_refreshStartsFrame : ∀ state, (refresh.run state).2.frameRemaining.val = frameSamples) :
    StateM (Stream R) R := do
  let state : Stream R ← get
  let output := state.value
  let remaining := state.frameRemaining
  let next : Fin (frameSamples + 1) ← if empty : remaining.val = 0 then do
    refresh
    pure ⟨frameSamples - 1, by decide⟩
  else pure ⟨Index.subNat remaining.val 1 (by omega),
    Nat.lt_of_le_of_lt (Nat.sub_le ..) remaining.isLt⟩
  modify fun state => state.advancePhase 1 next
  let phase := (← get : Stream R).phase
  (if phase < 1 then pure ⟨⟩ else wrap)
  return output

def step {R : Type} [SampleValue R] [FMA R] (state : Stream R) : Stream R × R :=
  let (value, next) := (tick (modify prepareSpeed) (modify advanceWrapped) (by intro; rfl)).run state
  (next, value)

end Stream

def reconstructionSlope {R : Type} [Sub R] [Div R] (left right count : R) : R :=
  (right - left) / count

def reconstruct {R : Type} [FMA R] (left slope index : R) : R :=
  FMA.fma slope index left

/-- Linear reconstruction between spline values evaluated on a sample grid. -/
structure FramedStream (R : Type) where
  private mk ::
  private endpoint : Stream R
  private left : R
  private right : R
  private slope : R
  private position : Fin (frameSamples + 1)

namespace FramedStream

private def initial {R : Type} [SampleValue R] [FMA R]
    (lambdaSamples : Float) (seed : UInt64) : FramedStream R :=
  let endpoint := Stream.init lambdaSamples seed
  let first := endpoint.value
  ⟨endpoint, first, first, SampleValue.fromDouble 0, 0⟩

private def wrapEndpoint {R : Type} [SampleValue R] : StateM (FramedStream R) PUnit :=
  modify fun state => { state with endpoint := state.endpoint.advanceWrapped }

private def renew {R : Type} [SampleValue R] [Sub R] [Div R] [FMA R]
    (wrap : StateM (FramedStream R) PUnit) : StateM (FramedStream R) PUnit := do
  Stream.advanceM FramedStream.endpoint (fun state endpoint => { state with endpoint })
    (modify fun state => { state with endpoint := state.endpoint.prepareSpeed }) wrap frameSamples
  modify fun state =>
    let left := state.right
    let right := state.endpoint.value
    { state with
      left
      right
      slope := reconstructionSlope left right (SampleValue.fromDouble (Float.ofNat frameSamples))
      position := 0 }

def init {R : Type} [SampleValue R] [Sub R] [Div R] [FMA R]
    (lambdaSamples : Float) (seed : UInt64) : FramedStream R :=
  ((renew wrapEndpoint).run (initial lambdaSamples seed)).2

private def tick {R : Type} [SampleValue R] [FMA R]
    (renew : StateM (FramedStream R) PUnit) : StateM (FramedStream R) R := do
  let position := (← get : FramedStream R).position
  let index : Fin frameSamples ← if h : position.val < frameSamples then pure ⟨position.val, h⟩
    else do
      renew
      pure ⟨0, by decide⟩
  modifyGet fun state =>
    (reconstruct state.left state.slope (SampleValue.fromDouble (Float.ofNat index.val)),
      { state with position := Index.addFin index.val 1 (frameSamples + 1) (Nat.succ_lt_succ index.isLt) })

/-- The executable model and generated framed processor share the same state action. -/
def step {R : Type} [SampleValue R] [Sub R] [Div R] [FMA R]
    (state : FramedStream R) : FramedStream R × R :=
  let (value, next) := (tick (renew wrapEndpoint)).run state
  (next, value)

end FramedStream

structure Initial where
  lambdaSamples : Float
  seed : UInt64

def initialize32 (input : Initial) : StateM (Stream Float32) PUnit :=
  set (Stream.init (R := Float32) input.lambdaSamples input.seed)
def initialize64 (input : Initial) : StateM (Stream Float) PUnit :=
  set (Stream.init (R := Float) input.lambdaSamples input.seed)

def refresh32 (_ : PUnit.{1}) : StateM (Stream Float32) PUnit := modify Stream.prepareSpeed
def refresh64 (_ : PUnit.{1}) : StateM (Stream Float) PUnit := modify Stream.prepareSpeed
def wrap32 (_ : PUnit.{1}) : StateM (Stream Float32) PUnit := modify Stream.advanceWrapped
def wrap64 (_ : PUnit.{1}) : StateM (Stream Float) PUnit := modify Stream.advanceWrapped

def process32 (_ : PUnit.{1}) := Stream.tick (refresh32 ⟨⟩) (wrap32 ⟨⟩) (by intro; rfl)
def process64 (_ : PUnit.{1}) := Stream.tick (refresh64 ⟨⟩) (wrap64 ⟨⟩) (by intro; rfl)

def wrapFramed32 (_ : PUnit.{1}) := FramedStream.wrapEndpoint (R := Float32)
def wrapFramed64 (_ : PUnit.{1}) := FramedStream.wrapEndpoint (R := Float)
def renewFrame32 (_ : PUnit.{1}) := FramedStream.renew (wrapFramed32 ⟨⟩)
def renewFrame64 (_ : PUnit.{1}) := FramedStream.renew (wrapFramed64 ⟨⟩)

def initializeFramed32 (input : Initial) : StateM (FramedStream Float32) PUnit := do
  set (FramedStream.initial (R := Float32) input.lambdaSamples input.seed)
  renewFrame32 ⟨⟩

def initializeFramed64 (input : Initial) : StateM (FramedStream Float) PUnit := do
  set (FramedStream.initial (R := Float) input.lambdaSamples input.seed)
  renewFrame64 ⟨⟩

def processFramed32 (_ : PUnit.{1}) := FramedStream.tick (renewFrame32 ⟨⟩)
def processFramed64 (_ : PUnit.{1}) := FramedStream.tick (renewFrame64 ⟨⟩)

instance : StatefulProcessor (Stream Float32) PUnit Float32 := ⟨process32⟩
instance : StatefulProcessor (Stream Float) PUnit Float := ⟨process64⟩
instance : StatefulProcessor (FramedStream Float32) PUnit Float32 := ⟨processFramed32⟩
instance : StatefulProcessor (FramedStream Float) PUnit Float := ⟨processFramed64⟩

end DSP.WanderingRandomLFO
