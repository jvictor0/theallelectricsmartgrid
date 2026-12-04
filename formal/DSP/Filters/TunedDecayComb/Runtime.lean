import DSP.Filters.DelayKernels.Runtime
import DSP.DelayBuffer.Quad
import DSP.StateFocus
import DSP.Widening
import DSP.HasSnapshot
import DSP.TuningSpec

namespace DSP.TunedDecayComb.Runtime

abbrev capacity : Nat := 16384

structure Controls (W S : Type) where
  frequency : W
  decay : W
  damp : W
  sampleRate : S

structure Tuning (W S : Type) where
  frequency : W
  feedbackSign : W
  log2DecaySeconds : W
  dampOctaves : W
  sampleRate : S

structure BranchState (W : Type) (lanes : Nat) where
  core : DelayKernels.Runtime.Comb.State W
  ages : DelayBuffer.PackedAges lanes

structure ControllerState (W S : Type) (lanes : Nat) where
  requested : Tuning W S
  accepted : Tuning W S
  first : BranchState W lanes
  second : BranchState W lanes
  mix : S
  increment : S
  initialized : Bool
  pending : Bool
  active : Bool

structure State (R W S : Type) (lanes : Nat) where
  ring : DelayBuffer capacity R
  controller : ControllerState W S lanes

def ControllerState.snapshot {W : Type} {lanes : Nat} [LaneOps W]
    (c : ControllerState W (ScalarType W) lanes) : DelayKernels.Snapshot W :=
  ⟨c.first.core.coefficients, c.second.core.coefficients, LaneOps.splat c.mix⟩

instance {R W : Type} {lanes : Nat} [LaneOps W] :
    HasSnapshot (State R W (ScalarType W) lanes) (DelayKernels.Snapshot W) :=
  ⟨fun s => s.controller.snapshot⟩

def readSnapshot {R W : Type} {lanes : Nat} [LaneOps W] :
    StateM (State R W (ScalarType W) lanes) (DelayKernels.Snapshot W) :=
  focus State.controller (fun s controller => {s with controller}) do
    let controller ← get
    pure controller.snapshot

variable {R : Type} {lanes : Nat} [Widening R]
  [OfNat (WideType R) 0] [OfNat (WideType R) 1] [OfNat (WideType R) 2]
  [OfScientific (WideType R)] [Neg (WideType R)] [Add (WideType R)]
  [Sub (WideType R)] [Mul (WideType R)] [Div (WideType R)] [IfLess (WideType R)]
  [LaneOps (WideType R)] [Trig (WideType R)] [SquareRoot (WideType R)] [DelayMath (WideType R)]
  [DelayBuffer.SampleAges lanes R] [Gather lanes R]
  [OfNat (ScalarType (WideType R)) 0] [OfNat (ScalarType (WideType R)) 1]
  [OfScientific (ScalarType (WideType R))] [Neg (ScalarType (WideType R))]
  [Add (ScalarType (WideType R))] [Mul (ScalarType (WideType R))] [Div (ScalarType (WideType R))]

local notation "S" => ScalarType (WideType R)
local notation "CombState" => State R (WideType R) S lanes
local notation "Schedule" => ControllerState (WideType R) S lanes

private def minimum {W : Type} [IfLess W] (a b : W) : W := IfLess.ifLess b a b a
private def maximum {W : Type} [IfLess W] (a b : W) : W := IfLess.ifLess a b b a

/-- Compare broadcast values through the existing channel operations. The
controller stores one sample rate and one fade position for every branch. -/
private def scalarLess (a b : S) : Bool :=
  let selected : WideType R := IfLess.ifLess (LaneOps.splat a) (LaneOps.splat b) 1 0
  LaneOps.anyDifferent selected 0

private def differentRate (a b : S) : Bool :=
  LaneOps.anyDifferent (LaneOps.splat a : WideType R) (LaneOps.splat b)

/-- DECAY maps dial distance from center to a 1 ms to 5 s T60, with negative
feedback below center and dry at center. DAMP sets the cutoff in octaves above
the fundamental. The lower pitch limit reserves space for the longest delay. -/
private def mapControls (input : Controls (WideType R) S) : Tuning (WideType R) S :=
  let decay := minimum (maximum input.decay 0) 1
  let sign := IfLess.ifLess decay 0.5 (-1) (IfLess.ifLess 0.5 decay 1 0)
  let maxPeriod : WideType R := LaneOps.splatNat (capacity - 1)
  let minFrequency := IfLess.ifLess sign 0 (0.5 / maxPeriod) (1 / maxPeriod)
  let damp := minimum (maximum input.damp 0) 1
  ⟨minimum (maximum input.frequency minFrequency) 0.25, sign,
    LaneOps.abs (decay * 2 - 1) * 12.287712379549449 - 9.965784284662087,
    damp * 6.0 + 1, if scalarLess (R := R) 1 input.sampleRate then input.sampleRate else 1⟩

private def differs (a b : Tuning (WideType R) S) : Bool :=
  differentRate (R := R) a.sampleRate b.sampleRate || LaneOps.anyDifferent a.frequency b.frequency ||
    LaneOps.anyDifferent a.feedbackSign b.feedbackSign ||
    LaneOps.anyDifferent a.log2DecaySeconds b.log2DecaySeconds || LaneOps.anyDifferent a.dampOctaves b.dampOctaves

/-- The tuner supplies a whole delay in `[1, capacity]`. Subtract one to address
history newest-first. This range converts to the ring's sample precision exactly.
The native ring wraps the packed unsigned ages before indexing. -/
private def agesFor (c : DelayKernels.Coefficients (WideType R)) : DelayBuffer.PackedAges lanes :=
  DelayBuffer.SampleAges.toAges (Widening.narrow (c.delay - 1))

private def zeroMemory : DelayKernels.Runtime.Comb.Memory (WideType R) := ⟨0, 0, 0⟩

private def initialCoefficients : DelayKernels.Coefficients (WideType R) :=
  ⟨100.0, 0, 1, 0.9, 0, 0.01, 1.41421356237309504880, 1, 1, 0, 1⟩

private def initialController : Schedule :=
  let c := initialCoefficients (R := R)
  let branch : BranchState (WideType R) lanes := ⟨⟨c, zeroMemory⟩, agesFor (R := R) c⟩
  let params : Tuning (WideType R) S := ⟨-1, 0, 0, 0, -1⟩
  ⟨params, params, branch, branch, 0, 1, false, false, false⟩

def init (_ : PUnit.{1}) : StateM CombState PUnit :=
  focus State.controller (fun s controller => {s with controller})
    (set (initialController (R := R) (lanes := lanes)))

private def incrementFor (p : Tuning (WideType R) S) : S :=
  let frames := 0.005 * p.sampleRate
  1 / (if scalarLess (R := R) 1 frames then frames else 1)

private def install (branch : BranchState (WideType R) lanes)
    (p : Tuning (WideType R) S) : BranchState (WideType R) lanes :=
  let coefficients := DelayKernels.Runtime.prepareCoefficients
    ⟨p.frequency, p.feedbackSign, p.log2DecaySeconds, p.dampOctaves, LaneOps.splat p.sampleRate⟩
  ⟨⟨coefficients, branch.core.memory⟩, agesFor (R := R) coefficients⟩

/-- Record each control update and tell the caller when initial tuning is due.
Later changes coalesce to the latest request until the next fade. -/
def requestParams (input : Controls (WideType R) S) : StateM CombState Bool :=
  focus State.controller (fun s controller => {s with controller}) (modifyGet fun c =>
    let requested := mapControls (R := R) input
    (!c.initialized, {c with requested, pending := c.initialized && differs (R := R) requested c.accepted}))

def acceptFirst (_ : PUnit.{1}) : StateM CombState PUnit :=
  focus State.controller (fun s controller => {s with controller}) (modify fun c =>
    let branch := install (R := R) c.first c.requested
    { c with
      accepted := c.requested, first := branch, second := branch
      increment := incrementFor (R := R) c.requested, initialized := true})

def setParams (input : Controls (WideType R) S) : StateM CombState PUnit := do
  if ← requestParams input then acceptFirst ⟨⟩

structure CoefficientSpec (W : Type) [OfNat W 0] [OfNat W 1] [IfLess W] [LaneOps W] where
  frequency : TuningQuantity .cyclesPerSample W
  decay : W
  damp : W
  sampleRate : TuningQuantity .samplesPerSecond (ScalarType W)
  ratePositive : TuningRange.allLT 0 (LaneOps.splat sampleRate.value : W)

def Controls.Valid {W : Type} [OfNat W 0] [OfNat W 1] [IfLess W] [LaneOps W]
    (input : Controls W (ScalarType W)) : Prop :=
  TuningRange.allLT 0 (LaneOps.splat input.sampleRate : W)

instance : SetsCoefficients CombState (CoefficientSpec (WideType R)) :=
  ⟨fun spec => setParams ⟨spec.frequency.value, spec.decay, spec.damp, spec.sampleRate.value⟩⟩

def setParamsCertified (input : Controls (WideType R) S) (valid : input.Valid) : StateM CombState PUnit :=
  SetsCoefficients.setCoefficients
    (⟨⟨input.frequency⟩, input.decay, input.damp, ⟨input.sampleRate⟩, valid⟩ : CoefficientSpec (WideType R))

/-- Called at a frame boundary with a pending request and no active fade. -/
def startRetune (_ : PUnit.{1}) : StateM CombState PUnit :=
  focus State.controller (fun s controller => {s with controller}) (modify fun c =>
    { c with
      accepted := c.requested, second := install (R := R) c.first c.requested
      increment := incrementFor (R := R) c.requested, mix := 0, active := true, pending := false})

private def prepareFrame : StateM CombState Bool := do
  let (active, pending) ← focus State.controller (fun s controller => {s with controller}) do
    let c ← get
    pure (c.active, c.pending)
  if active then pure true
  else if pending then
    startRetune ⟨⟩
    pure true
  else pure false

private def ringTap (ages : DelayBuffer.PackedAges lanes) : StateM CombState R :=
  focus State.ring (fun s ring => {s with ring}) do
    let taps ← DelayBuffer.readAgeOffsets ages (fun (_ : Fin 1) => 0)
    pure (taps 0)

private def runBranch (x delayed : WideType R)
    (branch : BranchState (WideType R) lanes) : WideType R × BranchState (WideType R) lanes :=
  let (core, y) := DelayKernels.Runtime.Comb.process branch.core ⟨x, delayed⟩
  (y.y, {branch with core})

/-- Both branches read the old ring. Only the selected output is narrowed and
written, so a retune preserves one shared feedback history. -/
private def processWithActive (active : Bool) (x : R) : StateM CombState R := do
  let ages ← focus State.controller (fun s controller => {s with controller}) do
    let c ← get
    pure c.first.ages
  let now ← ringTap (R := R) ages
  let first ← focus State.controller (fun s controller => {s with controller})
    (focus ControllerState.first (fun c first => {c with first})
      (modifyGet (runBranch (R := R) (Widening.widen x) (Widening.widen now))))
  let y ← if active then do
    let nextAges ← focus State.controller (fun s controller => {s with controller}) do
      let c ← get
      pure c.second.ages
    let later ← ringTap (R := R) nextAges
    focus State.controller (fun s controller => {s with controller}) do
      let second ← focus ControllerState.second (fun c branch => {c with second := branch})
        (modifyGet (runBranch (R := R) (Widening.widen x) (Widening.widen later)))
      let c ← get
      let output := first + (second - first) * LaneOps.splat c.mix
      let mix := c.mix + c.increment
      if !(scalarLess (R := R) mix 1) then
        modify fun s => {s with first := s.second, mix := 0, active := false}
      else
        modify fun s => {s with mix}
      pure output
  else pure first
  let rounded := Widening.narrow y
  focus State.ring (fun s ring => {s with ring}) (DelayBuffer.pushFrame rounded)
  pure rounded

structure FrameInput (R : Type) where
  sample : R
  active : Bool

/-- Run the tuned audio step without any call to the cold coefficient tuner. -/
def processFrame (input : FrameInput R) : StateM CombState R :=
  processWithActive input.active input.sample

def process (x : R) : StateM CombState R := do
  let active ← prepareFrame
  processFrame ⟨x, active⟩

/-- Keep the active flag in the generated audio path when the comb is embedded
in a processor that already has its own sample step. -/
def processIntegrated (x : R) : StateM CombState R := do
  let active ← prepareFrame
  processWithActive active x

instance : StatefulProcessor CombState R R := ⟨processIntegrated⟩

omit [Neg S] in
theorem process_eq_integrated (x : R) :
    process (lanes := lanes) x = processIntegrated (lanes := lanes) x := rfl

def reset [OfNat R 0] (_ : PUnit.{1}) : StateM CombState PUnit := do
  focus State.ring (fun s ring => {s with ring}) DelayBuffer.clear
  focus State.controller (fun s controller => {s with controller}) (modify fun c =>
    let branch := if c.pending then install (R := R) c.first c.requested else c.second
    let branch := {branch with core := {branch.core with memory := zeroMemory (R := R)}}
    { c with
      accepted := c.requested, first := branch, second := branch
      increment := incrementFor (R := R) c.requested, mix := 0, pending := false, active := false })

def snapshot (_ : PUnit.{1}) : StateM CombState (DelayKernels.Snapshot (WideType R)) :=
  readSnapshot

def resonance (_ : PUnit.{1}) : StateM CombState (WideType R) :=
  focus State.controller (fun s controller => {s with controller}) do
    let c ← get
    let p := c.accepted
    pure (IfLess.ifLess p.feedbackSign 0 p.frequency (IfLess.ifLess 0 p.feedbackSign p.frequency 0))

end DSP.TunedDecayComb.Runtime
