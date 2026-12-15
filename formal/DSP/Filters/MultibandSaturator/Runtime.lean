import DSP.Filters.MultibandSaturator.Exports
import DSP.Filters.LinkwitzRileySplitter.Runtime
import DSP.Channels.Gather

namespace DSP.MultibandSaturator.Runtime

set_option allowUnsafeReducibility true in
attribute [local reducible] LaneOps.Scalar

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
def sharedSnapshot {R : Type} {lanes : Nat} [LaneOps R] [ReadLane lanes R (ScalarType R)]
    (lane : Fin lanes) (s : State 4 R) : Snapshot (ScalarType R) :=
  let captured := snapshot s
  let read := fun v => ReadLane.read v lane
  ⟨⟨LinkwitzRileySplitter.Runtime.mapSnapshotTree read _ captured.splitter.tree⟩,
    fun i => read (captured.bandGain i), read captured.masterGain⟩

def captureShared {R : Type} {lanes : Nat} [NeZero lanes] [LaneOps R] [ReadLane lanes R (ScalarType R)] (_ : PUnit.{1}) :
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

instance : StatefulProcessor (State 4 R) (Input R) (Output 4 R) := ⟨Processor.action process4Band⟩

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

section PreparedTuning
variable {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Mul R] [Div R] [FMA R]

def preparedValid (spec : PreparedSpec 4 R) : Prop := spec.splitter.Valid

instance : SetsCoefficients (State 4 R) (CertifiedSpec (PreparedSpec 4 R) preparedValid) :=
  ⟨fun spec => modify fun s => save (MultibandSaturator.installPrepared spec.val (restore s))⟩

def install4Band (spec : CertifiedSpec (PreparedSpec 4 R) preparedValid) (s : State 4 R) : State 4 R :=
  Processor.install spec s
end PreparedTuning

section Coefficients
variable {R : Type} [OfNat R 0] [OfNat R 1] [OfNat R 8] [OfScientific R] [IfLess R] [LaneOps R]
  [Add R] [Mul R] [Div R] [FMA R] [Trig R]

def validSpec (spec : LogicalSpec 4 R) : Prop := LinkwitzRileySplitter.Runtime.validSpec spec.splitter

instance : SetsCoefficients (State 4 R) (CertifiedSpec (LogicalSpec 4 R) validSpec) :=
  ⟨fun spec => SetsCoefficients.setCoefficients
    (⟨MultibandSaturator.prepare spec.val, LinkwitzRileySplitter.prepare_valid spec.val.splitter⟩ :
      CertifiedSpec (PreparedSpec 4 R) preparedValid)⟩

def tuneCertified4Band (spec : CertifiedSpec (LogicalSpec 4 R) validSpec) (state : State 4 R) : State 4 R :=
  Processor.install spec state
end Coefficients

def reset4Band {R : Type} [OfNat R 0] (s : State 4 R) : State 4 R :=
  save (MultibandSaturator.reset (restore s))

structure CutoffControls (S : Type := Float32) where
  base : S
  middleFactor : S
  highFactor : S

private def packedCutoffs {R S : Type} {lanes : Nat} [Mul S] [GatherScalars lanes R S]
    [IfLess R] [OfScientific R] (input : CutoffControls S) : R :=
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
  LinkwitzRileySplitter.PreparedSection.fromSnapshot ⟨warpedCutoff cutoff, 1 / spec.q⟩

structure PreparedCutoffBank (S : Type) where
  low : LinkwitzRileySplitter.PreparedSection S
  middle : LinkwitzRileySplitter.PreparedSection S
  high : LinkwitzRileySplitter.PreparedSection S

def PreparedCutoffBank.Valid {S : Type} [OfNat S 0] [OfNat S 1] [Add S] [Mul S] [Div S] [FMA S]
    (bank : PreparedCutoffBank S) : Prop := bank.low.Valid ∧ bank.middle.Valid ∧ bank.high.Valid

private def PreparedCutoffBank.splitterSpec {R : Type} (bank : PreparedCutoffBank R) :
    LinkwitzRileySplitter.PreparedSpec 4 R :=
  ⟨⟨bank.middle, ⟨bank.low, ⟨⟩, ⟨⟩⟩, ⟨bank.high, ⟨⟩, ⟨⟩⟩⟩⟩

private theorem PreparedCutoffBank.splitterSpec_valid {R : Type}
    [OfNat R 0] [OfNat R 1] [Add R] [Mul R] [Div R] [FMA R]
    (bank : PreparedCutoffBank R) (valid : bank.Valid) : bank.splitterSpec.Valid :=
  ⟨valid.2.1, ⟨valid.1, trivial, trivial⟩, ⟨valid.2.2, trivial, trivial⟩⟩

private def readSection {R : Type} {lanes : Nat} {S : Type} [ReadLane lanes R S]
    (bank : LinkwitzRileySplitter.PreparedSection R) (lane : Fin lanes) :
    LinkwitzRileySplitter.PreparedSection S :=
  bank.map fun value => ReadLane.read value lane

/-- The lanes of the tuner represent cutoff frequencies and are independent of
the number of audio channels that will use the prepared coefficients. -/
def prepareSharedCutoffs {R : Type} {lanes : Nat} {S : Type} [Mul S]
    [GatherScalars lanes R S] [ReadLane lanes R S] [IfLess R]
    [OfNat R 0] [OfNat R 1] [OfNat R 8] [OfScientific R] [Add R] [Sub R] [Neg R] [Mul R] [Div R] [FMA R] [Trig R]
    (input : CutoffControls S) : StateM (PreparedCutoffBank S) PUnit := do
  if h : 3 ≤ lanes then
    let cutoff : R := packedCutoffs (lanes := lanes) input
    let bank := prepareCutoffSection cutoff
    set (PreparedCutoffBank.mk (readSection (lanes := lanes) (S := S) bank ⟨0, by omega⟩)
      (readSection (lanes := lanes) (S := S) bank ⟨1, by omega⟩)
      (readSection (lanes := lanes) (S := S) bank ⟨2, by omega⟩))

theorem prepareSharedCutoffs_valid {R : Type} {lanes : Nat} {S : Type} [Mul S]
    [GatherScalars lanes R S] [ReadLane lanes R S] [IfLess R]
    [OfNat R 0] [OfNat R 1] [OfNat R 8] [OfScientific R] [Add R] [Sub R] [Neg R] [Mul R] [Div R]
    [FMA R] [Trig R] [OfNat S 0] [OfNat S 1] [Add S]
    [Div S] [FMA S]
    (input : CutoffControls S) (state : PreparedCutoffBank S) (h : 3 ≤ lanes)
    (readValid : ∀ lane : Fin lanes, LinkwitzRileySplitter.PreparedSection.PreservesPreparation
      (fun value : R => ReadLane.read (S := S) value lane)) :
    ((prepareSharedCutoffs (R := R) (lanes := lanes) input).run state).2.Valid := by
  simp only [prepareSharedCutoffs, dif_pos h]
  refine ⟨?_, ?_, ?_⟩
  all_goals exact readValid _ _ (LinkwitzRileySplitter.PreparedSection.fromSnapshot_valid _)

/-- The coefficients for both audio widths are prepared four at a time. -/
def prepareStereoCutoffs {S : Type} [LaneOps S] [OfNat S 0] [OfNat S 1] [OfNat S 8] [OfScientific S]
    [Add S] [Sub S] [Neg S] [Mul S] [Div S] [FMA S] [IfLess S] [Trig S]
    (input : CutoffControls S) :
    CertifiedSpec (PreparedCutoffBank S) PreparedCutoffBank.Valid :=
  let empty : LinkwitzRileySplitter.PreparedSection S := ⟨⟨0, 0⟩, 0, 0, 0⟩
  let initial : PreparedCutoffBank S := ⟨empty, empty, empty⟩
  let packed := prepareSharedCutoffs (R := Fin 4 → S) (lanes := 4) input
  ⟨(packed.run initial).2, prepareSharedCutoffs_valid (R := Fin 4 → S) (lanes := 4) input initial
    (by decide) (fun lane => LinkwitzRileySplitter.PreparedSection.read_preservesPreparation lane)⟩

/-- The packed tuner borrows the mastering processor's audio state. -/
structure CoreState (R : Type) where
  state : State 4 R

structure SharedControls (S : Type := Float32) where
  bank : PreparedCutoffBank S
  bandGain : Fin 4 → S
  masterGain : S

/-- Native callers supply a bank from `prepareSharedCutoffs` and use a
broadcast that preserves the snapshot and its prepared coefficients. -/
def tuneSharedUsing {R S : Type} [OfNat S 0] [OfNat S 1] [Add S] [Mul S] [Div S] [FMA S]
    [OfNat R 0] [OfNat R 1] [Add R] [Mul R] [Div R] [FMA R]
    (input : SharedControls S) (bankValid : input.bank.Valid) (pack : S → R)
    (packValid : LinkwitzRileySplitter.PreparedSection.PreservesPreparation pack) :
    StateM (CoreState R) PUnit := do
  let bandGain : Fin 4 → R := fun band => pack (input.bandGain band)
  let bank : PreparedCutoffBank R := ⟨input.bank.low.map pack, input.bank.middle.map pack, input.bank.high.map pack⟩
  have valid : bank.Valid := ⟨packValid _ bankValid.1, packValid _ bankValid.2.1, packValid _ bankValid.2.2⟩
  focus CoreState.state (fun s state => {s with state})
    (SetsCoefficients.setCoefficients
      (⟨PreparedSpec.mk bank.splitterSpec bandGain (pack input.masterGain), bank.splitterSpec_valid valid⟩ :
        CertifiedSpec (PreparedSpec 4 R) preparedValid))

def tuneShared {R : Type} {lanes : Nat} [GatherScalars lanes R Float32]
    [OfNat R 0] [OfNat R 1] [Add R] [Mul R] [Div R] [FMA R]
    (input : SharedControls) (bankValid : input.bank.Valid)
    (packValid : LinkwitzRileySplitter.PreparedSection.PreservesPreparation
      (fun value : Float32 => GatherScalars.gather (lanes := lanes) (fun _ => value) : Float32 → R)) :
    StateM (CoreState R) PUnit :=
  tuneSharedUsing input bankValid (fun value => GatherScalars.gather (lanes := lanes) (fun _ => value)) packValid

structure PackedControls (S : Type := Float32) where
  base : S
  middleFactor : S
  highFactor : S
  lowGain : S
  lowMidGain : S
  highMidGain : S
  highGain : S
  masterGain : S

private def broadcastSection {R : Type} {lanes : Nat} [BroadcastLane lanes R]
    (coefficients : LinkwitzRileySplitter.PreparedSection R) (lane : Fin lanes) :
    LinkwitzRileySplitter.PreparedSection R :=
  coefficients.map fun value => BroadcastLane.lane value lane

/-- When there are enough audio lanes to prepare all three cutoffs together,
keep the prepared coefficients in packed locals until they reach the splitter. -/
def tunePackedUsing {R : Type} {lanes : Nat} {S : Type} [Mul S] [GatherScalars lanes R S] [BroadcastLane lanes R]
    [IfLess R]
    [OfNat R 0] [OfNat R 1] [OfNat R 8] [OfScientific R] [Add R] [Sub R] [Neg R] [Mul R] [Div R] [FMA R] [Trig R]
    (input : PackedControls S)
    (broadcastValid : ∀ lane : Fin lanes, LinkwitzRileySplitter.PreparedSection.PreservesPreparation
      (fun value : R => BroadcastLane.lane value lane)) : StateM (CoreState R) PUnit := do
  if h : lanes = 4 then
    let gains : R := GatherScalars.gather (lanes := lanes) fun band =>
      if band.val == 0 then input.lowGain
      else if band.val == 1 then input.lowMidGain
      else if band.val == 2 then input.highMidGain
      else input.highGain
    let bandGain : Fin 4 → R := fun band => BroadcastLane.lane (lanes := lanes) gains ⟨band.val, by omega⟩
    let masterGain : R := GatherScalars.gather (lanes := lanes) (fun _ => input.masterGain)
    let controls : CutoffControls S := ⟨input.base, input.middleFactor, input.highFactor⟩
    let cutoff : R := packedCutoffs (lanes := lanes) controls
    let bank := prepareCutoffSection cutoff
    have bankValid : bank.Valid := LinkwitzRileySplitter.PreparedSection.fromSnapshot_valid _
    let sections : PreparedCutoffBank R :=
      ⟨broadcastSection (lanes := lanes) bank ⟨0, by omega⟩,
        broadcastSection (lanes := lanes) bank ⟨1, by omega⟩,
        broadcastSection (lanes := lanes) bank ⟨2, by omega⟩⟩
    have valid : sections.Valid := ⟨broadcastValid _ _ bankValid, broadcastValid _ _ bankValid,
      broadcastValid _ _ bankValid⟩
    focus CoreState.state (fun s state => {s with state})
      (SetsCoefficients.setCoefficients
        (⟨PreparedSpec.mk sections.splitterSpec bandGain masterGain, sections.splitterSpec_valid valid⟩ :
          CertifiedSpec (PreparedSpec 4 R) preparedValid))

def tunePacked {R : Type} {lanes : Nat} [LaneOps R] [Mul (ScalarType R)]
    [GatherScalars lanes R (ScalarType R)] [BroadcastLane lanes R] [IfLess R]
    [OfNat R 0] [OfNat R 1] [OfNat R 8] [OfScientific R] [Add R] [Sub R] [Neg R] [Mul R] [Div R] [FMA R] [Trig R]
    (input : PackedControls (ScalarType R))
    (valid : ∀ lane : Fin lanes, LinkwitzRileySplitter.PreparedSection.PreservesPreparation
      (fun value : R => BroadcastLane.lane value lane)) : StateM (CoreState R) PUnit :=
  tunePackedUsing input valid

end DSP.MultibandSaturator.Runtime
