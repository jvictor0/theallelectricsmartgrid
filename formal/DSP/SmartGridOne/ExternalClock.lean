import DSP.SmartGridOne.Module
import DSP.Codegen.Index
import PhaseTime.TheoryOfTimeRuntime

namespace SmartGridOne.ExternalClock

open DSP
open PhaseTime.TheoryOfTimeRuntime (Sample)

inductive Mode where
  | stopped | armed | running
  deriving DecidableEq

abbrev TickOffset := Fin 24

structure State where
  samplesSinceLastClock : Int
  ticksOffset : TickOffset
  freqOut : Float
  mode : Mode

structure ModuleState where
  processor : State

structure Signal where
  clockTick : Bool
  switchPosition : Fin 6

structure Output where
  running : Bool
  restart : Bool
  frequency : Float

def setup (frequency : Float) : StateM State PUnit :=
  set (⟨0, 0, frequency, .stopped⟩ : State)

structure CommandInput where
  playing : Bool
  restart : Bool

def command (input : CommandInput) : StateM State PUnit := do
  let mode ← readState State.mode
  if input.playing then
    if input.restart || mode = .stopped then
      modify fun state => {state with mode := .armed}
  else if mode != .stopped then
    modify fun state => {state with mode := .stopped}

instance : StatefulProcessor State CommandInput PUnit := ⟨command⟩

instance : SetsCoefficients State PUnit := ⟨fun _ => pure ⟨⟩⟩

instance : Module PUnit ModuleState CommandInput State PUnit CommandInput PUnit where
  Valid _ _ := True
  getProc := ModuleState.processor
  putProc s processor := {s with processor}
  procInput := id
  makeSpec _ _ _ := pure ⟨⟩

def applyCommand (input : CommandInput) : StateM ModuleState PUnit :=
  fun state => runModule PUnit.unit input trivial state

def effectiveFrequency (frequency : Float) : Float :=
  if frequency ≤ 0 then 4.9406564584124654e-324 else frequency

def loopIndex (position : Fin 6) : Fin 6 :=
  ⟨Codegen.Index.subNat 5 position.val (by omega), by
    unfold Codegen.Index.subNat
    omega⟩

def cycleRatio (sample : Sample) (loop : Fin 6) : Float :=
  (Int64.ofInt (sample.loops.get loop).cycleRatio.toInt).toFloat

private def advanceOffset (offset : TickOffset) : TickOffset :=
  ⟨Codegen.Index.modNat (Codegen.Index.addNat offset.val 1 (by omega)) 24 (by decide), by
    unfold Codegen.Index.modNat
    exact Nat.mod_lt _ (by decide)⟩

inductive Event where
  | waiting | firstTick | runningTick | stoppedTick
  deriving DecidableEq

structure RunningTick where
  phase : Float
  ratio : Float

def Event.Input : Event → Type
  | .waiting | .firstTick => PUnit
  | .runningTick => RunningTick
  | .stoppedTick => Float

/-- The native sample counter must fit a signed word, including the next sample.
A tick after arming uses the held frequency. Other ticks require an elapsed sample. -/
structure ValidFrame (clockTick : Bool) (state : State) : Prop where
  increment : Codegen.Index.Fits (state.samplesSinceLastClock + 1)
  elapsed : clockTick = true → state.mode ≠ .armed → 0 < state.samplesSinceLastClock

private def step (event : Event) (input : event.Input) (state : State)
    (fits : Codegen.Index.Fits (state.samplesSinceLastClock + 1)) : Output × State :=
  match event with
  | .waiting =>
    let samples := Codegen.Index.add state.samplesSinceLastClock 1 fits
    (⟨decide (state.mode = .running), false, effectiveFrequency state.freqOut⟩,
      {state with samplesSinceLastClock := samples})
  | .firstTick =>
    (⟨true, true, effectiveFrequency state.freqOut⟩,
      {state with mode := .running, ticksOffset := 1, samplesSinceLastClock := 0})
  | .runningTick =>
    let offset := state.ticksOffset.val
    let nextOffset := Codegen.Index.addNat offset 1 (by have := state.ticksOffset.isLt; omega)
    let currentTicksOffset := Float.ofNat offset / 24
    let nextTicksOffset := Float.ofNat nextOffset / 24
    let branch := (input.phase * input.ratio - currentTicksOffset).round
    let nextPhase := (branch + nextTicksOffset) / input.ratio
    let samples := Codegen.Index.add state.samplesSinceLastClock 1 fits
    let frequency := (nextPhase - input.phase) / (Int64.ofInt samples).toFloat
    let next := {state with
      freqOut := frequency
      ticksOffset := advanceOffset state.ticksOffset
      samplesSinceLastClock := 0}
    (⟨true, false, effectiveFrequency frequency⟩, next)
  | .stoppedTick =>
    let ratio : Float := input
    let increment := 1 / (24 * ratio)
    let frequency := increment / (Int64.ofInt state.samplesSinceLastClock).toFloat
    (⟨false, false, effectiveFrequency frequency⟩,
      {state with freqOut := frequency, samplesSinceLastClock := 0})

instance eventProcessor (event : Event) : ModuleProcessor State event.Input Output where
  Valid _ state := Codegen.Index.Fits (state.samplesSinceLastClock + 1)
  process := step event

instance eventModule (event : Event) : Module PUnit ModuleState event.Input State PUnit event.Input Output where
  Valid _ _ := True
  getProc := ModuleState.processor
  putProc s processor := {s with processor}
  procInput := id
  makeSpec _ _ _ := pure ⟨⟩

def process (event : Event) (input : event.Input) (state : ModuleState)
    (fits : Codegen.Index.Fits (state.processor.samplesSinceLastClock + 1)) : Output × ModuleState :=
  runModule (m := eventModule event) (p := eventProcessor event) PUnit.unit input trivial state fits

end SmartGridOne.ExternalClock
