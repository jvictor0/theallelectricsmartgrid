import DSP.SmartGridOne.FixedCurve
import DSP.Filters.MultibandSaturator.Runtime

namespace SmartGridOne.Mastering

set_option allowUnsafeReducibility true in
attribute [local reducible] DSP.LaneOps.Scalar

open DSP ParameterCurve

variable {S : Type} [UnitPhaseBounds S] [LaneOps S] [DelayMath S] [OfNat S 0] [OfNat S 1]
  [OfNat S 2] [OfNat S 3] [OfNat S 4] [OfNat S 5] [OfNat S 8] [OfScientific S]
  [Add S] [Sub S] [Neg S] [Mul S] [Div S] [FMA S] [Trig S] [IfLess S] [Tanh S]

structure Controls (R : Type) where
  low : R
  lowMid : R
  highMid : R
  high : R
  bass : R
  midFactor : R
  highFactor : R
  gain : R

private def readKnobs (encoders : Encoders S) : Controls (KnobValue S) :=
  ⟨encoders.getNormalized .lowEq, encoders.getNormalized .lowMidEq,
    encoders.getNormalized .highMidEq, encoders.getNormalized .highEq,
    encoders.getNormalized .lowBandCutoff, encoders.getNormalized .midBandCutoff,
    encoders.getNormalized .highBandCutoff, encoders.getNormalized .masterGain⟩

structure Configuration (S : Type) where
  minBass : S
  bassLogRatio : S

variable [ParameterOrder S] [IntervalLaws S] [AffineLaws S]

def Configuration.Valid (c : Configuration S) : Prop :=
  InBounds c.minBass 0 (0.5 / upper 1 (DelayMath.exp2 c.bassLogRatio))

variable (S) in
structure Curves where
  low : SeededExpCache (0.0625 : S) 5 1
  lowMid : SeededExpCache (0.0625 : S) 5 1
  highMid : SeededExpCache (0.0625 : S) 5 1
  high : SeededExpCache (0.0625 : S) 5 1
  bass : ExpParam.Fixed S 0 0.5
  midFactor : ExpCache (1 : S) 5
  highFactor : ExpCache (1 : S) 5
  gain : SeededExpCache (0.25 : S) 3 1

variable (S) in
structure Mapped where
  low : SeededExpRange (0.0625 : S) 5 1
  lowMid : SeededExpRange (0.0625 : S) 5 1
  highMid : SeededExpRange (0.0625 : S) 5 1
  high : SeededExpRange (0.0625 : S) 5 1
  bass : InRange (0 : S) 0.5
  midFactor : ExpRange (1 : S) 5
  highFactor : ExpRange (1 : S) 5
  gain : SeededExpRange (0.25 : S) 3 1

private def Mapped.controls (v : Mapped S) : Controls S :=
  ⟨v.low.val, v.lowMid.val, v.highMid.val, v.high.val, v.bass.val, v.midFactor.val, v.highFactor.val, v.gain.val⟩

private def prepare (knob : Controls (KnobValue S)) (config : CertifiedSpec (Configuration S) Configuration.Valid) :
    StateM (Curves S) (Mapped S) :=
  letI : ExpParam.Profile S 0 0.5 := ⟨config.val.minBass, config.val.bassLogRatio,
    (IntervalLaws.cappedExp config.property).2⟩
  do
    let eq := updateSeeded (0.0625 : S) 5 1
    let low ← focus Curves.low (fun s low => {s with low}) (eq knob.low)
    let lowMid ← focus Curves.lowMid (fun s lowMid => {s with lowMid}) (eq knob.lowMid)
    let highMid ← focus Curves.highMid (fun s highMid => {s with highMid}) (eq knob.highMid)
    let high ← focus Curves.high (fun s high => {s with high}) (eq knob.high)
    let bass ← focus Curves.bass (fun s bass => {s with bass}) (ExpParam.Fixed.update knob.bass)
    let midFactor ← focus Curves.midFactor (fun s midFactor => {s with midFactor}) (updateExp 1 5 knob.midFactor)
    let highFactor ← focus Curves.highFactor (fun s highFactor => {s with highFactor}) (updateExp 1 5 knob.highFactor)
    let gain ← focus Curves.gain (fun s gain => {s with gain}) (updateSeeded 0.25 3 1 knob.gain)
    pure ⟨low, lowMid, highMid, high, bass, midFactor, highFactor, gain⟩

open DSP.MultibandSaturator

variable (S) in
structure ProcessorState (R : Type) where
  core : Runtime.CoreState R
  curves : Curves S

variable (S) in
structure State (R : Type) (_lanes : Nat) where
  processor : ProcessorState S R
  config : CertifiedSpec (Configuration S) Configuration.Valid

def init {R : Type} {lanes : Nat} (config : CertifiedSpec (Configuration S) Configuration.Valid) :
    StateM (State S R lanes) PUnit := do
  let half : KnobValue S := ⟨0.5, AffineLaws.half⟩
  let bass := ParameterCurve.exponential config.val.minBass config.val.bassLogRatio half.val
  let factor := ParameterCurve.exponential (1 : S) 5 half.val
  let eq := initialSeeded (0.0625 : S) 5 1
  let fc : ExpCache (1 : S) 5 := ⟨half, factor, IntervalLaws.exponential _ _ half⟩
  modify fun state => {state with config}
  focus State.processor (fun s processor => {s with processor}) <|
    modify fun state => {state with curves :=
      ⟨eq, eq, eq, eq, ⟨half, bass, (IntervalLaws.cappedExp config.property).2 half⟩, fc, fc, initialSeeded 0.25 3 1⟩}

variable {R : Type} {lanes : Nat} [GatherScalars lanes R S] [BroadcastLane lanes R]
  [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfNat R 8] [OfScientific R] [Add R] [Sub R] [Neg R]
  [Mul R] [Div R] [FMA R] [Trig R] [IfLess R] [Tanh R] [ChannelMean R]

private def sharedPack (value : S) : R :=
  if stereo : lanes = 2 then
    let first : Fin lanes := ⟨0, by omega⟩
    let single : R := GatherScalars.gather (lanes := lanes) fun i => if i.val == 0 then value else 0
    BroadcastLane.lane single first
  else
    GatherScalars.gather (lanes := lanes) fun _ => value

def BroadcastValid : Prop :=
  if lanes = 4 then
    ∀ lane : Fin lanes, LinkwitzRileySplitter.PreparedSection.PreservesPreparation
      (fun value : R => BroadcastLane.lane value lane)
  else
    LinkwitzRileySplitter.PreparedSection.PreservesPreparation (sharedPack (S := S) (R := R) (lanes := lanes))

private def install (c : Controls S) (valid : BroadcastValid (S := S) (R := R) (lanes := lanes)) :
    StateM (Runtime.CoreState R) PUnit := do
  if quad : lanes = 4 then
    Runtime.tunePackedUsing ⟨c.bass, c.midFactor, c.highFactor, c.low, c.lowMid, c.highMid, c.high, c.gain⟩
      (by simpa only [BroadcastValid, if_pos quad] using valid)
  else
    let bank := Runtime.prepareStereoCutoffs ⟨c.bass, c.midFactor, c.highFactor⟩
    let gains := fun (band : Fin 4) =>
      if band.val == 0 then c.low
      else if band.val == 1 then c.lowMid
      else if band.val == 2 then c.highMid
      else c.high
    Runtime.tuneSharedUsing ⟨bank.val, gains, c.gain⟩ bank.property (sharedPack (S := S) (R := R) (lanes := lanes))
      (by simpa only [BroadcastValid, if_neg quad] using valid)

instance : StatefulProcessor (ProcessorState S R) (DSP.MultibandSaturator.Input R)
    (DSP.MultibandSaturator.Output 4 R) :=
  ⟨fun input => focus ProcessorState.core (fun s core => {s with core}) <|
    focus Runtime.CoreState.state (fun s state => {s with state}) (StatefulProcessor.process input)⟩

structure DirectFrame (R S : Type) where
  controls : Controls S
  sample : DSP.MultibandSaturator.Input R

abbrev DirectSpec (R : Type) (lanes : Nat) (S : Type) [OfNat S 0] [OfNat S 1] [Add S] [Mul S] [Div S] [FMA S] [GatherScalars lanes R S] [BroadcastLane lanes R]
    [OfNat R 0] [OfNat R 1] [Add R] [Mul R] [Div R] [FMA R] :=
  CertifiedSpec (Controls S) (fun _ => BroadcastValid (S := S) (R := R) (lanes := lanes))

instance : SetsCoefficients (ProcessorState S R) (DirectSpec R lanes S) :=
  ⟨fun spec => focus ProcessorState.core (fun s core => {s with core}) (install spec.val spec.property)⟩

instance : Module PUnit (State S R lanes) (DirectFrame R S) (ProcessorState S R) (DirectSpec R lanes S)
    (DSP.MultibandSaturator.Input R) (DSP.MultibandSaturator.Output 4 R) where
  Valid _ _ := BroadcastValid (S := S) (R := R) (lanes := lanes)
  getProc := State.processor
  putProc s processor := {s with processor}
  procInput := DirectFrame.sample
  makeSpec _ input valid := pure ⟨input.controls, valid⟩

def processDirect (input : DirectFrame R S) (valid : BroadcastValid (S := S) (R := R) (lanes := lanes)) :
    StateM (State S R lanes) (DSP.MultibandSaturator.Output 4 R) :=
  fun state => runModule PUnit.unit input valid state

structure BusInputs (S : Type) where
  quad : Packed 4 S
  stereo : Packed 2 S

structure BusOutputs (S : Type) where
  quad : DSP.MultibandSaturator.Output 4 (Packed 4 S)
  stereo : DSP.MultibandSaturator.Output 4 (Packed 2 S)

variable (S) in
structure Chains where
  quad : State S (Packed 4 S) 4
  stereo : State S (Packed 2 S) 2

variable (S) in
structure DualState where
  processor : Chains S

structure DualFrame (S : Type) [UnitPhaseBounds S] where
  encoders : Encoders S
  live : BusInputs S

omit [ParameterOrder S] [IntervalLaws S] [AffineLaws S] [UnitPhaseBounds S] [LaneOps S] [DelayMath S] [OfNat S 2] [OfNat S 3] [OfNat S 4]
    [OfNat S 5] [OfNat S 8] [OfScientific S] [Sub S] [Neg S] [Trig S] [IfLess S] [Tanh S] in
private theorem quadBroadcast : BroadcastValid (S := S) (R := Packed 4 S) (lanes := 4) := by
  exact fun lane => LinkwitzRileySplitter.PreparedSection.broadcast_preservesPreparation lane

omit [ParameterOrder S] [IntervalLaws S] [AffineLaws S] [UnitPhaseBounds S] [LaneOps S] [DelayMath S] [OfNat S 2] [OfNat S 3] [OfNat S 4]
    [OfNat S 5] [OfNat S 8] [OfScientific S] [Sub S] [Neg S] [Trig S] [IfLess S] [Tanh S] in
private theorem stereoBroadcast : BroadcastValid (S := S) (R := Packed 2 S) (lanes := 2) := by
  exact LinkwitzRileySplitter.PreparedSection.splat_preservesPreparation

section PackedBus
variable {P : Type} {n : Nat} {T : Type} [BroadcastLane n P]
  [OfNat P 0] [OfNat P 1] [OfNat P 2] [OfNat P 8] [OfScientific P] [Add P] [Sub P]
  [Neg P] [Mul P] [Div P] [FMA P] [Trig P] [IfLess P] [Tanh P] [ChannelMean P]
  [UnitPhaseBounds T] [LaneOps T] [DelayMath T] [OfNat T 0] [OfNat T 1]
  [OfNat T 3] [OfNat T 5] [OfNat T 8] [OfScientific T]
  [Add T] [Sub T] [Neg T] [Mul T] [Div T] [FMA T] [Trig T] [IfLess T]

variable [ParameterOrder T] [IntervalLaws T] [AffineLaws T]

def installBus [GatherScalars n P T] (targets : Mapped T) (valid : BroadcastValid (S := T) (R := P) (lanes := n)) :
    StateM (State T P n) PUnit :=
  focus State.processor (fun s processor => {s with processor}) <|
    focus ProcessorState.core (fun s core => {s with core}) (install targets.controls valid)

def processBus [GatherScalars n P T] (input : DSP.MultibandSaturator.Input P) :
    StateM (State T P n) (DSP.MultibandSaturator.Output 4 P) :=
  focus State.processor (fun s processor => {s with processor}) (StatefulProcessor.process input)

def initBus [GatherScalars n P T] (config : Configuration T) (valid : config.Valid) : StateM (State T P n) PUnit := init ⟨config, valid⟩

def directBus [GatherScalars n P T] (input : DirectFrame P T) (valid : BroadcastValid (S := T) (R := P) (lanes := n)) :
    StateM (State T P n) (DSP.MultibandSaturator.Output 4 P) := processDirect input valid

end PackedBus

variable (S) in
structure BusSpecs where
  quad : Mapped S
  stereo : Mapped S

instance : SetsCoefficients (Chains S) (BusSpecs S) :=
  ⟨fun spec => do
      focus Chains.quad (fun s quad => {s with quad})
        (installBus (P := Packed 4 S) (n := 4) spec.quad (quadBroadcast (S := S)))
      focus Chains.stereo (fun s stereo => {s with stereo})
        (installBus (P := Packed 2 S) (n := 2) spec.stereo (stereoBroadcast (S := S)))⟩

instance : StatefulProcessor (Chains S) (BusInputs S) (BusOutputs S) :=
  ⟨fun input => do
      let quad ← focus Chains.quad (fun s quad => {s with quad})
        (processBus (P := Packed 4 S) (n := 4) ⟨input.quad, true⟩)
      let stereo ← focus Chains.stereo (fun s stereo => {s with stereo})
        (processBus (P := Packed 2 S) (n := 2) ⟨input.stereo, true⟩)
      pure ⟨quad, stereo⟩⟩

instance : Module (Encoders S) (DualState S) (BusInputs S) (Chains S) (BusSpecs S) (BusInputs S) (BusOutputs S) where
  Valid _ _ := True
  getProc := DualState.processor
  putProc state processor := {state with processor}
  procInput := id
  makeSpec encoders _ _ := do
    let knobs := readKnobs encoders
    let prepareBus {A : Type} {n : Nat} : StateM (State S A n) (Mapped S) := do
      let config ← readState State.config
      focus State.processor (fun s processor => {s with processor}) <|
        focus ProcessorState.curves (fun s curves => {s with curves}) (prepare knobs config)
    focus DualState.processor (fun s processor => {s with processor}) do
      let quad ← focus Chains.quad (fun s quad => {s with quad}) prepareBus
      let stereo ← focus Chains.stereo (fun s stereo => {s with stereo}) prepareBus
      pure ⟨quad, stereo⟩

def processDual (frame : DualFrame S) : StateM (DualState S) (BusOutputs S) :=
  fun state => runModule frame.encoders frame.live trivial state

/-- Use the scalar of the host sample for the shared controls and each audio lane. -/
def processPacked {P : Type} [ops : LaneOps P]
    [UnitPhaseBounds (ScalarType P)] [LaneOps (ScalarType P)] [DelayMath (ScalarType P)]
    [OfNat (ScalarType P) 0] [OfNat (ScalarType P) 1] [OfNat (ScalarType P) 2]
    [OfNat (ScalarType P) 3] [OfNat (ScalarType P) 4] [OfNat (ScalarType P) 5] [OfNat (ScalarType P) 8]
    [OfScientific (ScalarType P)] [Add (ScalarType P)] [Sub (ScalarType P)] [Neg (ScalarType P)]
    [Mul (ScalarType P)] [Div (ScalarType P)] [FMA (ScalarType P)] [Trig (ScalarType P)]
    [IfLess (ScalarType P)] [Tanh (ScalarType P)] [ParameterOrder (ScalarType P)]
    [IntervalLaws (ScalarType P)] [AffineLaws (ScalarType P)]
    (frame : DualFrame (ScalarType P)) : StateM (DualState (ScalarType P)) (BusOutputs (ScalarType P)) :=
  processDual frame

end SmartGridOne.Mastering
