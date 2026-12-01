import PhaseTime.Clock
import PhaseTime.InverseCodegen

namespace PhaseTime.ClockRuntime

structure Continuous (R : Type) where
  phase : R
  musicalPhase : R
  offset : R
  increment : R
  running : Bool

structure ContinuousInput (R : Type) where
  musicalPhase : R
  nominalIncrement : R
  running : Bool
  restart : Bool

def Continuous.clock {R : Type} (s : Continuous R) : ClockState R :=
  ⟨s.phase, s.musicalPhase, s.offset, s.running⟩

def Continuous.step {R : Type} [Add R] [Sub R] [OfNat R 0]
    (input : ContinuousInput R) (s : Continuous R) : Continuous R :=
  let restart := input.running && input.restart
  let next := if !input.running then s.clock.freeRun input.nominalIncrement
    else if restart || !s.running then s.clock.resume input.musicalPhase
    else s.clock.advance input.musicalPhase
  let travel := if restart then 0 else next.phase - s.phase
  ⟨next.phase, next.musical, next.offset, travel, next.running⟩

def advance (input : ContinuousInput Float) : StateM (Continuous Float) PUnit :=
  modify (Continuous.step input)

structure PrepareInput where
  phase : Float
  frequency : Float
  running : Bool
  restart : Bool

structure Prepared where
  phase : Float
  periodSamples : Float

def prepare (input : PrepareInput) : Prepared :=
  let base := if input.restart then 0 else input.phase
  ⟨if input.running then base + input.frequency else 0, 1 / input.frequency⟩

structure RatioView where
  cycleRatio : Int

structure ModulatorInput where
  loops : Fin 6 → RatioView
  attack : Float32

structure ModulatorControls where
  attack : Float32
  weights : Vector Float32 6

def modulatorControls (input : ModulatorInput) : ModulatorControls :=
  let weights := Vector.ofFn fun loop =>
    (1 / (Int64.ofInt (input.loops loop).cycleRatio).toFloat).toFloat32
  ⟨0.1 + 0.8 * input.attack, weights⟩

structure Modulation where
  depth : Float32
  value : Float32

def modulationOffset (input : Modulation) : Float :=
  (-2 * input.depth * input.value).toFloat

structure SampleInput where
  phase : Float
  offset : Float
  nominalIncrement : Float
  previousPhase : Float
  previousIncrement : Float
  wasRunning : Bool
  running : Bool
  restart : Bool

structure SamplePhases where
  unmodulated : Float
  modulated : Float
  increment : Float
  turnaround : Option Float
  started : Bool

def samplePhases (input : SampleInput) : SamplePhases :=
  if input.running then
    let started := input.restart || !input.wasRunning
    let modulated := input.phase + input.offset
    let increment := if started then input.nominalIncrement else modulated - input.previousPhase
    let turnaround := if !started && input.previousIncrement < 0 && increment >= 0 then
      some input.previousPhase else none
    ⟨input.phase, modulated, increment, turnaround, started⟩
  else ⟨0, 0, 0, none, false⟩

structure TickInput where
  phase : Float
  period : Int

def TickInput.scaled (input : TickInput) : Float :=
  (input.phase * (Int64.ofInt input.period).toFloat).floor

structure TickPosition where
  position : Int

def setTick (input : TickInput) (_state : TickPosition)
    (range : (input.scaled == -9223372036854775808.0) = true ∨ DSP.Codegen.Index.FloatFits input.scaled) :
    PUnit.{1} × TickPosition :=
  let position := if minimum : (input.scaled == -9223372036854775808.0) = true then -9223372036854775808
    else DSP.Codegen.Index.fromFloat input.scaled (range.resolve_left minimum)
  (⟨⟩, ⟨position⟩)

open InverseRuntime in
structure Histories where
  modulated : OwnedInverter (2 ^ 20) (2 ^ 18)
  unmodulated : OwnedInverter (2 ^ 19) (2 ^ 18)

structure HistoryInput where
  modulatedPhase : Float
  unmodulatedPhase : Float
  engineSample : Float

open InverseRuntime in
def record (input : HistoryInput) (s : Histories)
    (modulatedRange : (WriteInput.mk input.modulatedPhase input.engineSample).InRange s.modulated.model)
    (unmodulatedRange : (WriteInput.mk input.unmodulatedPhase input.engineSample).InRange s.unmodulated.model) :
    PUnit × Histories :=
  let next := (DSP.focusWith Histories.modulated (fun s modulated => { s with modulated })
    (OwnedInverter.write input.modulatedPhase input.engineSample) s modulatedRange).2
  DSP.focusWith Histories.unmodulated (fun s unmodulated => { s with unmodulated })
    (OwnedInverter.write input.unmodulatedPhase input.engineSample) next unmodulatedRange

end PhaseTime.ClockRuntime
