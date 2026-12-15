import DSP.BitRateReducer
import DSP.GangedRandomLFO
import DSP.VectorPhaseShaper.Processor

namespace DSP.DualWaveShapingVCO

structure Oscillator (R : Type) (lanes : Nat) [Widening R] [OfNat R 0]
    (Banks : Type := AdaptiveWaveTable.MorphBanks R lanes) where
  core : VectorPhaseShaper.State R lanes Banks
  sample : R
  frequency : R
  phaseMod : R

structure State (R : Type) (lanes : Nat) [Widening R] [OfNat R 0]
    (Banks : Type := AdaptiveWaveTable.MorphBanks R lanes) where
  first : Oscillator R lanes Banks
  second : Oscillator R lanes Banks
  reducer : BitRateReducer.State R

structure OscillatorInput (R : Type) where
  knobs : VectorPhaseShaper.Knobs R
  harmonics : R
  crossModIndex : R
  blend : R

structure Input (R : Type) where
  first : OscillatorInput R
  second : OscillatorInput R
  baseFreq : R
  offsetFreqFactor : R
  detune : R
  fade : R
  bitCrushAmount : R
  maxFreq : R
  scalePerFrequency : R
  bands : AdaptiveWaveTable.Bands

structure Output (R : Type) where
  sample : R
  firstModulation : R
  secondModulation : R

def Input.firstFrequency {R : Type} [Mul R] (input : Input R) : R :=
  input.baseFreq * input.detune

def Input.secondFrequency {R : Type} [Mul R] [Div R] (input : Input R) : R :=
  input.baseFreq * input.offsetFreqFactor / input.detune

/-- A stopped oscillator uses a unit ratio so log2 and division stay defined. -/
def harmonicRatio {R : Type} [OfNat R 0] [IfLess R] [Div R] (frequency maxFreq : R) : R :=
  maxFreq / IfLess.ifLess 0 frequency frequency maxFreq

def harmonicExponent {R : Type} [OfNat R 0] [IfLess R] [BinaryLog R] [Div R] [Mul R]
    (frequency maxFreq harmonics : R) : R :=
  harmonics * BinaryLog.log2 (harmonicRatio frequency maxFreq)

/-- The Harmonics knob geometrically interpolates from the fundamental to
the maximum read frequency. A stopped oscillator yields a zero limit. -/
def harmonicLimit {R : Type} [OfNat R 0] [IfLess R] [BinaryLog R]
    [DelayMath R] [Div R] [Mul R] (frequency maxFreq harmonics : R) : R :=
  DelayMath.exp2 (harmonicExponent frequency maxFreq harmonics) * frequency

variable {R : Type} {lanes : Nat} [LaneOps R] [Widening R] [ReadLane lanes R (ScalarType R)]
  [DelayBuffer.SampleAges lanes R] [IndexValues lanes R]
  [gatherSample : GatherScalars lanes R (ScalarType R)] [OfNat (ScalarType R) 0]
  [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfNat R 4] [OfNat R 17]
  [OfNat R 512] [OfNat R 513] [OfNat R 1024]
  [OfScientific R] [Add R] [Sub R] [Mul R] [Div R] [Neg R] [IfLess R] [FMA R] [Trig R]
  [BinaryLog R] [DelayMath R] [SquareRoot R]
  [OfNat (WideType R) 0] [OfNat (WideType R) 1] [Neg (WideType R)] [Div (WideType R)]
  [IfLess (WideType R)]

private def render {Banks : Type}
    (shaper : VectorPhaseShaper.Input R → StateM (VectorPhaseShaper.State R lanes Banks) (VectorPhaseShaper.Output R))
    (input : VectorPhaseShaper.Input R) : StateM (Oscillator R lanes Banks) R := do
  let output : VectorPhaseShaper.Output R ← focus Oscillator.core (fun osc core => {osc with core})
    (shaper input)
  modify fun osc => {osc with sample := output.sample, frequency := input.frequency, phaseMod := input.phaseMod}
  pure output.sample

/-- Both feedback signals are captured before rendering either oscillator. -/
private def stepWith {Banks : Type}
    (shaper : VectorPhaseShaper.Input R → StateM (VectorPhaseShaper.State R lanes Banks) (VectorPhaseShaper.Output R))
    (input : Input R) (crushRange : TuningRange.unitInterval input.bitCrushAmount) :
    StateM (State R lanes Banks) (Output R) := do
  let previousFirst ← focus State.first (fun s first => {s with first}) (readState Oscillator.sample)
  let previousSecond ← focus State.second (fun s second => {s with second}) (readState Oscillator.sample)
  let firstFreq := input.firstFrequency
  let secondFreq := input.secondFrequency
  let first ← focus State.first (fun s first => {s with first}) (render shaper
    ⟨firstFreq, input.first.crossModIndex * previousSecond, input.first.knobs, input.scalePerFrequency,
      harmonicLimit firstFreq input.maxFreq input.first.harmonics, input.first.blend, input.bands⟩)
  let second ← focus State.second (fun s second => {s with second}) (render shaper
    ⟨secondFreq, previousFirst * input.second.crossModIndex, input.second.knobs, input.scalePerFrequency,
      harmonicLimit secondFreq input.maxFreq input.second.harmonics, input.second.blend, input.bands⟩)
  let quarter := input.fade * 0.25
  let mixed := first * Trig.cos2pi quarter + second * Trig.cos2pi (quarter + 0.75)
  let sample : R ← focus State.reducer (fun s reducer => {s with reducer})
    (Processor.tuned (⟨⟨input.bitCrushAmount⟩, crushRange⟩ :
      CertifiedSpec (BitRateReducer.Amount R) BitRateReducer.Amount.Valid) mixed)
  pure ⟨sample, first * 0.5 + 0.5, second * 0.5 + 0.5⟩

def step (input : Input R) (crushRange : TuningRange.unitInterval input.bitCrushAmount) :
    StateM (State R lanes) (Output R) :=
  stepWith (VectorPhaseShaper.step (lanes := lanes) (gatherSample := gatherSample)) input crushRange

/-- The recorded phase modulation depends only on the incoming samples. -/
theorem step_feedback (input : Input R) (state : State R lanes)
    (crushRange : TuningRange.unitInterval input.bitCrushAmount) :
    let next := ((step input crushRange).run state).2
    next.first.phaseMod = input.first.crossModIndex * state.second.sample ∧
      next.second.phaseMod = state.first.sample * input.second.crossModIndex :=
  ⟨rfl, rfl⟩

structure ProcessorState (R : Type) (lanes : Nat) [Widening R] [OfNat R 0]
    (Banks : Type := AdaptiveWaveTable.MorphBanks R lanes) where
  core : State R lanes Banks
  firstMorph : GangedRandomLFO.ProcessorState R
  secondMorph : GangedRandomLFO.ProcessorState R

structure OscillatorControls (R : Type) where
  knobs : VectorPhaseShaper.Knobs R
  harmonics : R
  crossModIndex : R

structure ProcessorInput (R : Type) where
  first : OscillatorControls R
  second : OscillatorControls R
  baseFreq : R
  offsetFreqFactor : R
  detune : R
  fade : R
  bitCrushAmount : R
  maxFreq : R
  scalePerFrequency : R
  bands : AdaptiveWaveTable.Bands
  period : Float
  count : Fin 5

private def morphTiming : GangedRandomLFO.Parameters :=
  ⟨⟨6, 0.3 * 6, 0.2 / 6⟩, ⟨6 / 2, 0.15 * 6, 0.4 / 6⟩, 0.1⟩

variable [LaneOps (WideType R)] [Sub (WideType R)] [Mul (WideType R)]
  [GatherScalars lanes R Float32] [GatherScalars lanes (WideType R) Float]

def advanceMorph {Banks : Type} (period : Float) (count : Fin 5) :
    StateM (ProcessorState R lanes Banks) (R × R) := do
  let timing := ⟨morphTiming, period, count⟩
  let first ← focus ProcessorState.firstMorph (fun s firstMorph => {s with firstMorph})
    ((GangedRandomLFO.valueProcessor (lanes := lanes)).process timing)
  let second ← focus ProcessorState.secondMorph (fun s secondMorph => {s with secondMorph})
    ((GangedRandomLFO.valueProcessor (lanes := lanes)).process timing)
  pure (first, second)

private def renderWithMorph {Banks : Type}
    (run : (input : Input R) → TuningRange.unitInterval input.bitCrushAmount →
      StateM (State R lanes Banks) (Output R))
    (input : ProcessorInput R) (crushRange : TuningRange.unitInterval input.bitCrushAmount) (morph : R × R) :
    StateM (ProcessorState R lanes Banks) (Output R) :=
  focus ProcessorState.core (fun s core => { s with core }) (run
    ⟨⟨input.first.knobs, input.first.harmonics, input.first.crossModIndex, morph.1⟩,
      ⟨input.second.knobs, input.second.harmonics, input.second.crossModIndex, morph.2⟩,
      input.baseFreq, input.offsetFreqFactor, input.detune, input.fade, input.bitCrushAmount,
      input.maxFreq, input.scalePerFrequency, input.bands⟩ crushRange)

def process (input : ProcessorInput R) (crushRange : TuningRange.unitInterval input.bitCrushAmount) :
    StateM (ProcessorState R lanes) (Output R) := do
  let morph ← advanceMorph input.period input.count
  renderWithMorph (step (gatherSample := gatherSample)) input crushRange morph

def renderOwned (input : ProcessorInput R) (crushRange : TuningRange.unitInterval input.bitCrushAmount) (morph : R × R) :
    StateM (ProcessorState R lanes (AdaptiveWaveTable.OwnedBanks R)) (Output R) :=
  renderWithMorph (stepWith (VectorPhaseShaper.stepOwned (lanes := lanes) (gatherSample := gatherSample)))
    input crushRange morph

end DSP.DualWaveShapingVCO
