import DSP.VectorPhaseShaper
import DSP.StateFocus
import DSP.Wavefolder.Table

namespace DSP.SubOscillator

structure OscillatorOutput (R : Type) [Widening R] where
  sample : R
  crossed : R
  offset : WideType R

def oscillate {R : Type} [Widening R] [LaneOps R] [Trig R]
    [OfNat R 0] [OfNat R 1] [Add R] [Sub R] [IfLess R]
    [OfNat (WideType R) 0] [OfNat (WideType R) 1] [Neg (WideType R)]
    [Div (WideType R)] [IfLess (WideType R)]
    (input : VectorPhaseShaper.ClockInput R) : StateM (VectorPhaseShaper.Clock R) (OscillatorOutput R) := do
  let top ← VectorPhaseShaper.advance input
  let state ← get
  pure ⟨Trig.sin2pi state.phase, top.crossed, top.offset⟩

structure State (R : Type) [Widening R] where
  wavefolder : Wavefolder.State R
  envelope : WideType R

structure Input (R : Type) where
  sine : R
  gain : R
  drive : R
  shape : R
  running : R
  ampEnvelope : R
  samplePeriod : R
  riseSeconds : R
  fallSeconds : R
  frequencyGain : R
  volume : R
  voiceGain : R

structure Output (R : Type) where
  modulation : R
  audio : R

/-- Fourth-order approximation of `1 - exp(-omega)` for 0 ≤ omega ≤ 0.05.
The sub's minimum 1 ms time keeps the production rate within this range. -/
def slewAlpha {R : Type} [OfNat R 1] [OfScientific R] [Mul R] [Add R] [Sub R] [Neg R] (omega : R) : R :=
  omega * (((-0.041666666666666667 * omega + 0.16666666666666667) * omega - 0.5) * omega + 1)

def slewEnvelope {R : Type} [IfLess R] [Add R] [Sub R] [Mul R] (previous target rise fall : R) : R :=
  let alpha := IfLess.ifLess previous target rise fall
  previous + alpha * (target - previous)

def applyEnvelope {R : Type} [Mul R] (shaped envelope frequencyGain volume voiceGain : R) : Output R :=
  let modulation := shaped * envelope
  ⟨modulation, frequencyGain * modulation * volume * voiceGain⟩

variable {R : Type} [Tanh R] [IfLess R]
    [OfNat R 1] [OfNat R 2] [OfNat R 3] [OfNat R 4] [OfNat R 5] [OfNat R 6]
    [OfScientific R] [Mul R] [Add R] [Sub R] [Div R]

def processWith [Widening R]
    [OfNat R 0] [Neg R]
    [IfLess (WideType R)] [Add (WideType R)] [Sub (WideType R)] [Mul (WideType R)]
    (sine : R → R) (mix : Wavefolder.SegmentPosition R) (fundamental : R) (input : Input R) :
    StateM (State R) (Output R) := do
  let shaped ← focus State.wavefolder (fun s wavefolder => {s with wavefolder})
    (Wavefolder.processWith sine mix input.sine input.gain fundamental)
  let target := Widening.widen (IfLess.ifLess 0 input.running input.ampEnvelope 0)
  let state ← get
  let riseOmega := input.samplePeriod / input.riseSeconds
  let fallOmega := input.samplePeriod / input.fallSeconds
  let envelope := slewEnvelope state.envelope target
    (Widening.widen (slewAlpha riseOmega)) (Widening.widen (slewAlpha fallOmega))
  modify fun s => {s with envelope}
  pure (applyEnvelope shaped (Widening.narrow envelope) input.frequencyGain input.volume input.voiceGain)

structure TableState (R : Type) [Widening R] [LaneOps R] where
  core : State R
  table : Wavefolder.FundamentalTable (ScalarType R)

section Table

variable {R : Type} {lanes : Nat} [Widening R] [LaneOps R] [Trig R] [Tanh R] [IfLess R]
    [DelayBuffer.SampleAges lanes R] [GatherScalars lanes R (ScalarType R)]
    [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfNat R 3] [OfNat R 4] [OfNat R 5] [OfNat R 6]
    [OfNat R 255] [OfNat R 256] [OfScientific R] [Mul R] [Add R] [Sub R] [Div R] [Neg R] [FMA R]
    [IfLess (WideType R)] [Add (WideType R)] [Sub (WideType R)] [Mul (WideType R)]
def processFromTable (table : Wavefolder.FundamentalTable (ScalarType R)) (input : Input R)
    (bounded : Wavefolder.LookupBounds (lanes := lanes) input.drive input.shape) :
    StateM (State R) (Output R) :=
  let (mix, fundamental) := Wavefolder.lookup table input.drive input.shape bounded
  processWith Wavefolder.tableSine mix fundamental input

def process (input : Input R) (bounded : Wavefolder.LookupBounds (lanes := lanes) input.drive input.shape) :
    StateM (TableState R) (Output R) := do
  let table := (← get).table
  focus TableState.core (fun s core => {s with core})
    (processFromTable table input bounded)

end Table

end DSP.SubOscillator
