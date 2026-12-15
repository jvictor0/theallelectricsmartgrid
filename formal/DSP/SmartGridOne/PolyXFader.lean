import DSP.SmartGridOne.FixedCurve
import DSP.PolyXFader
import DSP.Channels.Gather

namespace SmartGridOne.PolyXFader

open DSP ParameterCurve

structure ClockRequest where
  phase : Float
  period : Float
  maxWaveCycles : Float
  ratios : Vector Int DSP.PolyXFader.MaxLoops

structure ClockState where
  processor : PUnit

instance : StatefulProcessor PUnit ClockRequest DSP.PolyXFader.Clock32 where
  process input :=
    let ratios : Vector Float DSP.PolyXFader.MaxLoops := Vector.ofFn fun i =>
      (Int64.ofInt (input.ratios.get i)).toFloat
    pure (DSP.PolyXFader.clock32 input.phase input.period input.maxWaveCycles ratios)

instance : Module PUnit ClockState ClockRequest PUnit PUnit ClockRequest DSP.PolyXFader.Clock32 where
  Valid _ _ := True
  getProc := ClockState.processor
  putProc s processor := {s with processor}
  procInput := id
  makeSpec _ _ _ := pure PUnit.unit

def sharedClock (input : ClockRequest) : StateM ClockState DSP.PolyXFader.Clock32 :=
  fun state => runModule PUnit.unit input trivial state

/-- Even lanes share the same phase layout as the voice pan. -/
def laneOffsets (R : Type) [PackedLayout R] [LaneOps R] [GatherScalars (laneCount R) R (ScalarType R)]
    [LaneOps (ScalarType R)] [Div (ScalarType R)] : R :=
  GatherScalars.gather fun (lane : Fin (laneCount R)) =>
    LaneOps.splatNat (R := ScalarType R) lane.val / LaneOps.splatNat (laneCount R)

structure Input (R : Type) [UnitPhaseBounds R] where
  encoders : Encoders R
  trio : Trio
  second : Bool
  phaseSpread : R

structure Controls (R : Type) (K : Type := R) (M : Type := R) where
  attackFrac : K
  mult : M
  shape : K
  amplitude : K
  center : K
  slope : K
  phaseShift : R
  shFade : K

structure Clock (R : Type) [Widening R] [LaneOps R] [LaneOps (WideType R)] where
  masterPhase : ScalarType (WideType R)
  cycleRatios : Vector (ScalarType (WideType R)) DSP.PolyXFader.MaxLoops
  minWaveMultLimit : ScalarType R
  waveMultLimits : Vector (ScalarType R) DSP.PolyXFader.MaxLoops

structure Signal (R : Type) where
  externalWeights : BorrowedInput (Vector R DSP.PolyXFader.MaxLoops)
  trig : R

structure ProcessorInput (R : Type) [Widening R] [LaneOps R] [LaneOps (WideType R)] where
  size : Fin (DSP.PolyXFader.MaxLoops + 1)
  clock : BorrowedInput (Clock R)
  signal : Signal R

structure Live (R : Type) [Widening R] [LaneOps R] [LaneOps (WideType R)] where
  trio : Trio
  second : Bool
  processor : ProcessorInput R

structure Frame (R : Type) [Widening R] [LaneOps R] [LaneOps (WideType R)] [UnitPhaseBounds R] where
  encoders : Encoders R
  live : Live R

variable {R : Type} [PackedLayout R] [Widening R] [LaneOps R] [LaneOps (WideType R)]
  [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfNat R 4] [OfNat R 16] [OfScientific R]
  [IfLess R] [Add R] [Sub R] [Mul R] [Div R] [FMA R] [DelayMath R]
  [OfScientific (WideType R)] [Add (WideType R)] [Sub (WideType R)] [Mul (ScalarType (WideType R))]
  [UnitPhaseBounds R] [UnitTrig R]

private def toProcessorInput (input : ProcessorInput R) (c : Controls R) : DSP.PolyXFader.Input R :=
  let clock := input.clock.value
  let signal := input.signal
  ⟨input.size, clock.masterPhase, clock.cycleRatios, c.phaseShift, c.mult, clock.minWaveMultLimit,
    clock.waveMultLimits, c.attackFrac, c.shape, c.slope, c.center, signal.externalWeights.value, signal.trig,
    c.shFade, c.amplitude⟩

variable [ParameterOrder R] [ParameterOrder (ScalarType R)] [OfNat (ScalarType R) 0]

abbrev Nonnegative {T : Type} [OfNat T 0] [ParameterOrder T] (x : T) := ParameterOrder.allLE 0 x

def Clock.Caps (c : Clock R) : Prop := ∀ loop, Nonnegative (c.waveMultLimits.get loop)

variable (R) in
class RampArithmetic : Prop where
  multiplier : ∀ x : ExpRange (1 : R) 4, Nonnegative x.val
  ramps : ∀ input : DSP.PolyXFader.Input R, Nonnegative input.mult →
    (∀ loop, Nonnegative (input.waveMultLimits.get loop)) → input.BoundedRamps

variable (R) in
structure Mapped where
  knobs : Controls (KnobValue R) (KnobValue R) (ExpRange (1 : R) 4)
  phaseSpread : R

variable (R) in
abbrev Stored := CertifiedSpec (Controls R) (fun controls => Nonnegative controls.mult)

structure Tuning (C : Type) where
  size : Fin (DSP.PolyXFader.MaxLoops + 1)
  controls : C

variable (R) in
abbrev ProcessorState := Configured (DSP.PolyXFader.State R) (Stored R)

variable (R) in
structure State where
  processor : ProcessorState R
  mapping : ExpCache (1 : R) 4
  amplitude : R

structure Output (R : Type) where
  raw : R
  sample : R

structure Init (R : Type) [LaneOps R] where
  holdAlpha : ScalarType R

variable [IntervalLaws R] [RampArithmetic R]

def init (input : Init R) : StateM (State R) PUnit := do
  modify fun s => {s with mapping := initialExp _ _, amplitude := 1}
  focus State.processor (fun s processor => {s with processor}) <|
    focus Configured.core (fun s core => {s with core}) <|
      modify fun s => {s with holdAlpha := input.holdAlpha}

private def selectKnob (input : Input R) (voice1 voice2 : Trio → EncoderId) (quad1 quad2 : EncoderId)
    (v1 : ∀ i, ¬(voice1 i).isBipolar := by decide) (v2 : ∀ i, ¬(voice2 i).isBipolar := by decide)
    (q1 : ¬quad1.isBipolar := by decide) (q2 : ¬quad2.isBipolar := by decide) : KnobValue R :=
  let id := if laneCount R == 4 then (if input.second then quad2 else quad1)
    else (if input.second then voice2 input.trio else voice1 input.trio)
  input.encoders.getNormalized id (by dsimp only [id]; split <;> split <;> first | exact q2 | exact q1 | apply v2 | apply v1)

private def controlsWith (input : Input R) (mult : ExpRange (1 : R) 4) : Mapped R :=
  let knobs : Controls (KnobValue R) (KnobValue R) (ExpRange (1 : R) 4) := {
    attackFrac := selectKnob input .lfo1Skew .lfo2Skew .quadLFO1Skew .quadLFO2Skew
    mult
    shape := selectKnob input .lfo1Shape .lfo2Shape .quadLFO1Shape .quadLFO2Shape
    amplitude := selectKnob input .lfo1Amplitude .lfo2Amplitude .quadLFO1Amplitude .quadLFO2Amplitude
    center := reverse (selectKnob input .lfo1Center .lfo2Center .quadLFO1Center .quadLFO2Center)
    slope := selectKnob input .lfo1Slope .lfo2Slope .quadLFO1Slope .quadLFO2Slope
    phaseShift := selectKnob input .lfo1PhaseShift .lfo2PhaseShift .quadLFO1PhaseShift .quadLFO2PhaseShift
    shFade := selectKnob input .lfo1SampleAndHold .lfo2SampleAndHold .quadLFO1SampleAndHold .quadLFO2SampleAndHold }
  ⟨knobs, input.phaseSpread⟩

private def install (size : Fin (DSP.PolyXFader.MaxLoops + 1)) (c : Stored R) : StateM (ProcessorState R) PUnit := do
  modify fun state => {state with spec := c}
  focus Configured.core (fun s core => {s with core}) (DSP.PolyXFader.updateWeights ⟨size, c.val.slope, c.val.center⟩)

instance : SetsCoefficients (ProcessorState R) (Tuning (Mapped R)) :=
  ⟨fun spec =>
    let c := spec.controls.knobs
    install spec.size ⟨⟨c.attackFrac.val, c.mult.val, c.shape.val, c.amplitude.val, c.center.val, c.slope.val,
      c.phaseShift.val * spec.controls.phaseSpread, c.shFade.val⟩, RampArithmetic.multiplier c.mult⟩⟩

variable [GatherScalars (laneCount R) R (ScalarType R)] [LaneOps (ScalarType R)] [Div (ScalarType R)]

instance : ModuleProcessor (ProcessorState R) (ProcessorInput R) (Output R) where
  Valid input _ := input.clock.value.Caps
  process input state bounds :=
    let prepared := (focus Configured.spec (fun s spec => {s with spec}) get).run state
    let process : StateM (ProcessorState R) (Output R) :=
      focus Configured.core (fun s core => {s with core}) do
        DSP.PolyXFader.processConfigured (toProcessorInput input prepared.1.val)
          (RampArithmetic.ramps _ prepared.1.property bounds)
        let state ← get
        pure (Output.mk state.rawOutput state.output)
    process.run prepared.2

instance : Module (Encoders R) (State R) (Live R) (ProcessorState R)
    (Tuning (Mapped R)) (ProcessorInput R) (Output R) where
  Valid _ _ := True
  getProc := State.processor
  putProc s processor := {s with processor}
  procInput := Live.processor
  makeSpec encoders input _ := do
    let keys : Input R := ⟨encoders, input.trio, input.second, laneOffsets R⟩
    let mult ← focus State.mapping (fun s mapping => {s with mapping})
      (updateExp 1 4 (selectKnob keys .lfo1Mult .lfo2Mult .quadLFO1Mult .quadLFO2Mult))
    let controls := controlsWith keys mult
    if input.processor.size.val != 0 then modify fun s => {s with amplitude := controls.knobs.amplitude.val}
    pure ⟨input.processor.size, controls⟩

def process (frame : Frame R) (caps : frame.live.processor.clock.value.Caps) (state : State R) : Output R × State R :=
  runModule frame.encoders frame.live trivial state caps

structure Prepared (R : Type) [Widening R] [LaneOps R] [LaneOps (WideType R)] where
  processor : ProcessorInput R
  controls : Controls R

instance : SetsCoefficients (ProcessorState R) (Tuning (Stored R)) := ⟨fun spec => install spec.size spec.controls⟩

instance : Module PUnit (State R) (Prepared R) (ProcessorState R)
    (Tuning (Stored R)) (ProcessorInput R) (Output R) where
  Valid _ input := Nonnegative input.controls.mult
  getProc := State.processor
  putProc s processor := {s with processor}
  procInput := Prepared.processor
  makeSpec _ input h := do
    if input.processor.size.val != 0 then modify fun s => {s with amplitude := input.controls.amplitude}
    pure ⟨input.processor.size, input.controls, h⟩

def prepared (input : Prepared R) (valid : Nonnegative input.controls.mult ∧ input.processor.clock.value.Caps)
    (state : State R) : Output R × State R :=
  runModule PUnit.unit input valid.1 state valid.2

end SmartGridOne.PolyXFader
