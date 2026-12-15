import DSP.AdaptiveWaveTable
import DSP.StateFocus
import DSP.VectorPhaseShaper

namespace DSP.VectorPhaseShaper

structure State (R : Type) (lanes : Nat) [Widening R] [OfNat R 0]
    (Banks : Type := AdaptiveWaveTable.MorphBanks R lanes) where
  clock : Clock R
  controls : Controls R
  top : CycleTop R
  dutyScale : R
  banks : Banks

structure Input (R : Type) where
  frequency : R
  phaseMod : R
  knobs : Knobs R
  scalePerFrequency : R
  harmonicLimit : R
  blend : R
  bands : AdaptiveWaveTable.Bands

structure Output (R : Type) where
  sample : R

section Processing
variable {R : Type} {lanes : Nat} [LaneOps R] [Widening R] [ReadLane lanes R (ScalarType R)]
    [DelayBuffer.SampleAges lanes R] [IndexValues lanes R]
    [gatherSample : GatherScalars lanes R (ScalarType R)] [OfNat (ScalarType R) 0]
    [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfNat R 4]
    [OfNat R 512] [OfNat R 513] [OfNat R 1024]
    [OfScientific R] [Add R] [Sub R] [Mul R] [Div R] [Neg R] [IfLess R] [FMA R] [Trig R]
    [OfNat (WideType R) 0] [OfNat (WideType R) 1] [Neg (WideType R)] [Div (WideType R)]
    [IfLess (WideType R)]

/-- One sample of the oscillator. Store the unwarped clock observation and
duty scale before reading the wavetable at the updated warped phase. -/
def stepWith {Banks : Type} (read : AdaptiveWaveTable.ReadInput R → StateM Banks R)
    (input : Input R) : StateM (State R lanes Banks) (Output R) := do
  let scale := (prepareDutyScale ⟨input.frequency, input.scalePerFrequency⟩).scale
  focus State.controls (fun s controls => {s with controls}) (SetsCoefficients.setCoefficients input.knobs)
  let (duty, height) ← focus State.controls (fun s controls => {s with controls}) do
    let controls ← get
    pure (controls.d, controls.v)
  let top ← focus State.clock (fun s clock => { s with clock }) (advance ⟨input.frequency⟩)
  modify fun state => { state with top, dutyScale := scale }
  let phase ← focus State.clock (fun s clock => { s with clock }) (do pure (← get).phase)
  let warped := (readPhase ⟨phase, input.phaseMod, height, duty, scale⟩).phase
  let sample ← focus State.banks (fun s banks => { s with banks })
    (read ⟨input.bands,
      ⟨warped, input.frequency, input.harmonicLimit, input.blend⟩⟩)
  pure ⟨-sample⟩

def step (input : Input R) : StateM (State R lanes) (Output R) :=
  stepWith (AdaptiveWaveTable.readNormalized (lanes := lanes)) input

def stepOwned (input : Input R) : StateM (State R lanes (AdaptiveWaveTable.OwnedBanks R)) (Output R) :=
  stepWith (AdaptiveWaveTable.readOwned (lanes := lanes)) input

instance : StatefulProcessor (State R lanes) (Input R) (Output R) := ⟨step⟩

end Processing

end DSP.VectorPhaseShaper
