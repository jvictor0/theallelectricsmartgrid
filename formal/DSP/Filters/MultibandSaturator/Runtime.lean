import DSP.Filters.MultibandSaturator.Exports
import DSP.Filters.LinkwitzRileySplitter.Runtime
import DSP.Channels.Gather

namespace DSP.MultibandSaturator.Runtime

structure State (numBands : Nat) (R : Type) where
  splitter : LinkwitzRileySplitter.Runtime.State numBands R
  bandGain : Fin numBands → R
  masterGain : R

structure Snapshot (R : Type) where
  splitter : LinkwitzRileySplitter.Runtime.Snapshot 4 R
  bandGain : Fin 4 → R
  masterGain : R

instance {R : Type} : HasSnapshot (State 4 R) (Snapshot R) :=
  ⟨fun s => ⟨HasSnapshot.snapshot s.splitter, s.bandGain, s.masterGain⟩⟩

def snapshot {R : Type} (s : State 4 R) : Snapshot R := HasSnapshot.snapshot s

/-- The app installs shared coefficients in all audio lanes. Read their first
lane for the single common-channel curve. -/
def sharedSnapshot {R : Type} {lanes : Nat} [LaneOps R] [ReadLane lanes R]
    (lane : Fin lanes) (s : State 4 R) : Snapshot (ScalarType R) :=
  let captured := snapshot s
  let read := fun v => ReadLane.read v lane
  ⟨⟨LinkwitzRileySplitter.Runtime.mapSnapshotTree read _ captured.splitter.tree⟩,
    fun i => read (captured.bandGain i), read captured.masterGain⟩

def captureShared {R : Type} {lanes : Nat} [NeZero lanes] [LaneOps R] [ReadLane lanes R] (_ : PUnit.{1}) :
    StateM (State 4 R) (Snapshot (ScalarType R)) := do
  let state ← get
  pure (sharedSnapshot (⟨0, Nat.pos_of_ne_zero (NeZero.ne lanes)⟩ : Fin lanes) state)

structure PreparedResponse (R : Type) where
  low : LinkwitzRileySplitter.Runtime.PreparedWeight R
  middle : LinkwitzRileySplitter.Runtime.PreparedWeight R
  high : LinkwitzRileySplitter.Runtime.PreparedWeight R
  bandGain : Fin 4 → R
  masterGain : R

def prepareResponse {R : Type} [Mul R] (s : Snapshot R) : PreparedResponse R :=
  let tree := s.splitter.tree
  let prepare := LinkwitzRileySplitter.Runtime.prepareWeight
  ⟨prepare tree.low.value, prepare tree.value, prepare tree.high.value, s.bandGain, s.masterGain⟩

def PreparedResponse.magnitudeSquared {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Mul R]
    [Div R] [IfLess R] (s : PreparedResponse R) (f : ResponseFrequency R) : R :=
  let sineSquared := f.sinHalf * f.sinHalf
  let cosineSquared := f.cosHalf * f.cosHalf
  let sineFourth := sineSquared * sineSquared
  let cosineFourth := cosineSquared * cosineSquared
  let (low, lowMid) := s.low.evaluate sineFourth cosineFourth
  let (lowSide, highSide) := s.middle.evaluate sineFourth cosineFourth
  let (highMid, high) := s.high.evaluate sineFourth cosineFourth
  let bands := fun (i : Fin 4) =>
    if i.val == 0 then low * lowSide
    else if i.val == 1 then lowMid * lowSide
    else if i.val == 2 then highMid * highSide
    else high * highSide
  let amplitude := s.masterGain * sum (fun i => s.bandGain i * bands i)
  amplitude * amplitude

def magnitudeSquared {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Mul R]
    [Div R] [IfLess R] (s : Snapshot R) (f : ResponseFrequency R) : R :=
  (prepareResponse s).magnitudeSquared f

def save {n : Nat} {R : Type} (s : MultibandSaturator.State n R) : State n R :=
  ⟨LinkwitzRileySplitter.Runtime.save s.splitter, s.bandGain, s.masterGain⟩

def restore {n : Nat} {R : Type} [OfNat R 0] (s : State n R) : MultibandSaturator.State n R :=
  ⟨LinkwitzRileySplitter.Runtime.restore s.splitter, s.bandGain, s.masterGain⟩

section Processing
variable {R : Type} [OfNat R 0] [OfNat R 2] [Add R] [Sub R] [Neg R] [Mul R] [FMA R]
  [Tanh R] [ChannelMean R]

def process4Band : Processor (State 4 R) (Input R) (Output 4 R) :=
  Processor.compact step4Band save restore

theorem simulation : Processor.Simulation (step4Band (R := R)) process4Band (fun s m => m = save s) := by
  apply Processor.compact_simulation
  intro s x
  simp only [step4Band, stepWith, restore, save, LinkwitzRileySplitter.Runtime.step_restore]

/-- Every audio and meter observation matches the proved model for any input stream. -/
theorem output_stream (u : Nat → Input R) (s : MultibandSaturator.State 4 R) :
    Processor.run step4Band u s = Processor.run process4Band u (save s) :=
  Processor.run_simulation _ _ _ simulation u s (save s) rfl

end Processing

def tune4Band {R : Type} [OfNat R 0] [OfNat R 1] [OfNat R 8]
    [Add R] [Mul R] [Div R] [FMA R] [Trig R]
    (spec : LogicalSpec 4 R) (s : State 4 R) : State 4 R :=
  save (MultibandSaturator.computeCoefficients spec (restore s))

def install4Band {R : Type} [OfNat R 0] (spec : PreparedSpec 4 R) (s : State 4 R) : State 4 R :=
  save (MultibandSaturator.installPrepared spec (restore s))

def reset4Band {R : Type} [OfNat R 0] (s : State 4 R) : State 4 R :=
  save (MultibandSaturator.reset (restore s))

structure CutoffControls where
  base : Float32
  middleFactor : Float32
  highFactor : Float32

private def packedCutoffs {R : Type} {lanes : Nat} [GatherScalars lanes R Float32]
    [IfLess R] [OfScientific R] (input : CutoffControls) : R :=
  let middle := input.base * input.middleFactor
  let high := middle * input.highFactor
  let requested : R := GatherScalars.gather (lanes := lanes) fun lane =>
    if lane.val == 0 then input.base else if lane.val == 1 then middle else high
  let cutoff := IfLess.ifLess requested 0.499 requested 0.499
  IfLess.ifLess cutoff 0.0001 0.0001 cutoff

/-- The handwritten crossover's rational approximation on [0, π/4].
Reflect the upper half of the cutoff range to keep the polynomial in that
interval. The caller supplies cutoffs already clamped away from the pole. -/
private def warpedCutoff {R : Type} [OfNat R 1] [OfScientific R] [Add R] [Sub R]
    [Neg R] [Mul R] [Div R] [FMA R] [IfLess R] (cutoff : R) : R :=
  let angle := minValue cutoff (0.5 - cutoff) * 3.1415926535897932384626433832795
  let squared := angle * angle
  let numerator := FMA.fma squared (FMA.fma squared (378.0 - squared) (-17325.0)) 135135.0
  let denominator := FMA.fma squared
    (FMA.fma squared (FMA.fma squared (-28.0) 3150.0) (-62370.0)) 135135.0
  let scaled := angle * numerator
  let useDirect := fun direct reflected => IfLess.ifLess cutoff 0.25 direct reflected
  useDirect scaled denominator / useDirect denominator scaled

private def prepareCutoffSection {R : Type} [OfNat R 0] [OfNat R 1] [OfNat R 8] [OfScientific R]
    [Add R] [Sub R] [Neg R] [Mul R] [Div R] [FMA R] [IfLess R] [Trig R]
    (cutoff : R) : LinkwitzRileySplitter.PreparedSection R :=
  let spec := LinkwitzRileySplitter.sectionSpec cutoff
  let prepared := TPTSVF.prepareFromSnapshot ⟨warpedCutoff cutoff, 1 / spec.q⟩
    LinkwitzRileySplitter.zeroSection
  ⟨prepared.2, prepared.1.a1, prepared.1.a2, prepared.1.a3⟩

structure PreparedCutoffBank (S : Type) where
  low : LinkwitzRileySplitter.PreparedSection S
  middle : LinkwitzRileySplitter.PreparedSection S
  high : LinkwitzRileySplitter.PreparedSection S

private def readSection {R : Type} {lanes : Nat} [LaneOps R] [ReadLane lanes R]
    (bank : LinkwitzRileySplitter.PreparedSection R) (lane : Fin lanes) :
    LinkwitzRileySplitter.PreparedSection (ScalarType R) :=
  let read := fun value => ReadLane.read value lane
  ⟨⟨read bank.snapshot.g, read bank.snapshot.k⟩, read bank.a1, read bank.a2, read bank.a3⟩

/-- The lanes of the tuner represent cutoff frequencies and are independent of
the number of audio channels that will use the prepared coefficients. -/
def prepareSharedCutoffs {R : Type} {lanes : Nat} [GatherScalars lanes R Float32]
    [LaneOps R] [ReadLane lanes R] [IfLess R]
    [OfNat R 0] [OfNat R 1] [OfNat R 8] [OfScientific R] [Add R] [Sub R] [Neg R] [Mul R] [Div R] [FMA R] [Trig R]
    (input : CutoffControls) : StateM (PreparedCutoffBank (ScalarType R)) PUnit := do
  if h : 3 ≤ lanes then
    let cutoff : R := packedCutoffs (lanes := lanes) input
    let bank := prepareCutoffSection cutoff
    set (PreparedCutoffBank.mk (readSection (lanes := lanes) bank ⟨0, by omega⟩)
      (readSection (lanes := lanes) bank ⟨1, by omega⟩)
      (readSection (lanes := lanes) bank ⟨2, by omega⟩))

/-- The packed tuner borrows the mastering processor's audio state. -/
structure CoreState (R : Type) where
  state : State 4 R

structure SharedControls where
  bank : PreparedCutoffBank Float32
  bandGain : Vector Float32 4
  masterGain : Float32

def tuneShared {R : Type} {lanes : Nat} [GatherScalars lanes R Float32] [OfNat R 0]
    (input : SharedControls) : StateM (CoreState R) PUnit := do
  let state ← get
  let pack := fun x : Float32 => GatherScalars.gather (lanes := lanes) (fun _ => x)
  let bandGain : Fin 4 → R := fun band => pack (input.bandGain.get band)
  let liftSection := fun bank : LinkwitzRileySplitter.PreparedSection Float32 =>
    ⟨⟨pack bank.snapshot.g, pack bank.snapshot.k⟩, pack bank.a1, pack bank.a2, pack bank.a3⟩
  let sections : LinkwitzRileySplitter.PreparedSpec 4 R :=
    ⟨⟨liftSection input.bank.middle, ⟨liftSection input.bank.low, ⟨⟩, ⟨⟩⟩,
      ⟨liftSection input.bank.high, ⟨⟩, ⟨⟩⟩⟩⟩
  set (CoreState.mk (install4Band ⟨sections, bandGain, pack input.masterGain⟩ state.state))

structure PackedControls where
  base : Float32
  middleFactor : Float32
  highFactor : Float32
  lowGain : Float32
  lowMidGain : Float32
  highMidGain : Float32
  highGain : Float32
  masterGain : Float32

private def broadcastSection {R : Type} {lanes : Nat} [BroadcastLane lanes R]
    (coefficients : LinkwitzRileySplitter.PreparedSection R) (lane : Fin lanes) :
    LinkwitzRileySplitter.PreparedSection R :=
  let broadcast := fun value => BroadcastLane.lane value lane
  ⟨⟨broadcast coefficients.snapshot.g, broadcast coefficients.snapshot.k⟩,
    broadcast coefficients.a1, broadcast coefficients.a2, broadcast coefficients.a3⟩

/-- When there are enough audio lanes to prepare all three cutoffs together,
keep the prepared coefficients in packed locals until they reach the splitter. -/
def tunePacked {R : Type} {lanes : Nat} [GatherScalars lanes R Float32] [BroadcastLane lanes R]
    [IfLess R]
    [OfNat R 0] [OfNat R 1] [OfNat R 8] [OfScientific R] [Add R] [Sub R] [Neg R] [Mul R] [Div R] [FMA R] [Trig R]
    (input : PackedControls) : StateM (CoreState R) PUnit := do
  if h : lanes = 4 then
    let gains : R := GatherScalars.gather (lanes := lanes) fun band =>
      if band.val == 0 then input.lowGain
      else if band.val == 1 then input.lowMidGain
      else if band.val == 2 then input.highMidGain
      else input.highGain
    let bandGain : Fin 4 → R := fun band => BroadcastLane.lane (lanes := lanes) gains ⟨band.val, by omega⟩
    let masterGain : R := GatherScalars.gather (lanes := lanes) (fun _ => input.masterGain)
    let controls : CutoffControls := ⟨input.base, input.middleFactor, input.highFactor⟩
    let cutoff : R := packedCutoffs (lanes := lanes) controls
    let bank := prepareCutoffSection cutoff
    let low := broadcastSection (lanes := lanes) bank ⟨0, by omega⟩
    let middle := broadcastSection (lanes := lanes) bank ⟨1, by omega⟩
    let high := broadcastSection (lanes := lanes) bank ⟨2, by omega⟩
    let sections : LinkwitzRileySplitter.PreparedSpec 4 R :=
      ⟨⟨middle, ⟨low, ⟨⟩, ⟨⟩⟩, ⟨high, ⟨⟩, ⟨⟩⟩⟩⟩
    let state ← get
    set (CoreState.mk (install4Band ⟨sections, bandGain, masterGain⟩ state.state))

end DSP.MultibandSaturator.Runtime
