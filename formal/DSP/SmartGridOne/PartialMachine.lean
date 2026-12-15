import DSP.SmartGridOne.FixedCurve
import DSP.Nonlinear
import DSP.SpectralModel.Streaming
import DSP.Filters.ButterworthDownsampler

namespace SmartGridOne.PartialMachine

open DSP

structure Knobs (R : Type) where
  parameterLinearFrequency : R
  attack : R
  decay : R
  portamento : R
  density : R
  bwBaseFrequency : R
  bwWidth : R
  bassCutoff : R
  azimuthFactor : R
  reductionFeedback : R
  unison : R
  pitchShiftDepth : R
  pitchShift : R

structure Targets (R : Type) where
  linearFrequency : R
  attackAlpha : R
  decayAlpha : R
  portamentoAlpha : R
  density : R
  bwBaseFrequency : R
  bwWidth : R
  bassCutoff : R
  azimuthFactor : R
  reductionFeedback : R
  unison : R
  pitchShiftDepth : R
  pitchShift : R

variable {R : Type} [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfNat R 5] [OfNat R 10] [OfNat R 11]
  [OfScientific R] [LaneOps R] [IfLess R] [Add R] [Sub R] [Neg R] [Mul R] [Div R] [DelayMath R]

variable [UnitPhaseBounds R] [ParameterOrder R] [OfNat R 1200] [ParameterCurve.IntervalLaws R]

variable (R) in
structure Mapping where
  frequency : ParameterCurve.ExpCache (R := R) 0.1 9.965784284662087
  attack : ParameterCurve.ExpCache (R := R) 0.01 7.643856189774725
  decay : ParameterCurve.ExpCache (R := R) 0.01 9.965784284662087
  portamento : ParameterCurve.ExpCache (R := R) 0.01 7.643856189774725
  density : ParameterCurve.ExpCache (R := R) (1 / 1200) 10.228818690495881
  bwBase : ParameterCurve.ExpCache (R := R) 0.00048828125 10
  bwWidth : ParameterCurve.ExpCache (R := R) 1 11
  bassCutoff : ParameterCurve.ExpCache (R := R) 0.00048828125 10
  azimuth : ParameterCurve.ExpCache (R := R) 0.03125 5
  pitchDepth : ParameterCurve.ExpCache (R := R) 1 1

variable (R) in
structure Mapped where
  linearFrequency : ParameterCurve.ExpRange (R := R) 0.1 9.965784284662087
  attackSeconds : ParameterCurve.ExpRange (R := R) 0.01 7.643856189774725
  decaySeconds : ParameterCurve.ExpRange (R := R) 0.01 9.965784284662087
  portamentoSeconds : ParameterCurve.ExpRange (R := R) 0.01 7.643856189774725
  density : ParameterCurve.ExpRange (R := R) (1 / 1200) 10.228818690495881
  bwBaseFrequency : ParameterCurve.ExpRange (R := R) 0.00048828125 10
  bwWidth : ParameterCurve.ExpRange (R := R) 1 11
  bassCutoff : ParameterCurve.ExpRange (R := R) 0.00048828125 10
  azimuthFactor : ParameterCurve.ExpRange (R := R) 0.03125 5
  pitchShiftDepth : ParameterCurve.ExpRange (R := R) 1 1
  reductionFeedback : KnobValue R
  unison : KnobValue R
  pitchShift : KnobValue R

private def mapKnobs (k : Knobs (KnobValue R)) : StateM (Mapping R) PUnit := do
  let _ ← focus Mapping.frequency (fun s frequency => {s with frequency})
    (ParameterCurve.updateExp 0.1 9.965784284662087 k.parameterLinearFrequency)
  let _ ← focus Mapping.attack (fun s attack => {s with attack})
    (ParameterCurve.updateExp 0.01 7.643856189774725 k.attack)
  let _ ← focus Mapping.decay (fun s decay => {s with decay})
    (ParameterCurve.updateExp 0.01 9.965784284662087 k.decay)
  let _ ← focus Mapping.portamento (fun s portamento => {s with portamento})
    (ParameterCurve.updateExp 0.01 7.643856189774725 k.portamento)
  let _ ← focus Mapping.density (fun s density => {s with density})
    (ParameterCurve.updateExp (1 / 1200) 10.228818690495881 (ParameterCurve.reverse k.density))
  let _ ← focus Mapping.bwBase (fun s bwBase => {s with bwBase})
    (ParameterCurve.updateExp 0.00048828125 10 k.bwBaseFrequency)
  let _ ← focus Mapping.bwWidth (fun s bwWidth => {s with bwWidth})
    (ParameterCurve.updateExp 1 11 k.bwWidth)
  let _ ← focus Mapping.bassCutoff (fun s bassCutoff => {s with bassCutoff})
    (ParameterCurve.updateExp 0.00048828125 10 k.bassCutoff)
  let _ ← focus Mapping.azimuth (fun s azimuth => {s with azimuth})
    (ParameterCurve.updateExp 0.03125 5 k.azimuthFactor)
  let _ ← focus Mapping.pitchDepth (fun s pitchDepth => {s with pitchDepth})
    (ParameterCurve.updateExp 1 1 k.pitchShiftDepth)
  pure ⟨⟩

private def mappedControls (cache : Mapping R) (k : Knobs (KnobValue R)) : Mapped R :=
  ⟨cache.frequency.mapped, cache.attack.mapped, cache.decay.mapped, cache.portamento.mapped,
    cache.density.mapped, cache.bwBase.mapped, cache.bwWidth.mapped, cache.bassCutoff.mapped,
    cache.azimuth.mapped, cache.pitchDepth.mapped, k.reductionFeedback, k.unison, k.pitchShift⟩

private def targets (m : Mapped R) (alphaScale : R) : Targets R :=
  let alpha := fun seconds : R => ParameterCurve.poleAlpha (alphaScale / seconds)
  ⟨m.linearFrequency.val, alpha m.attackSeconds.val, alpha m.decaySeconds.val, alpha m.portamentoSeconds.val,
    m.density.val, m.bwBaseFrequency.val, m.bwWidth.val, m.bassCutoff.val, m.azimuthFactor.val,
    m.reductionFeedback.val, m.unison.val, m.pitchShiftDepth.val, m.pitchShift.val * 2 - 1⟩

private def readKnobs (encoders : Encoders R) : Knobs (KnobValue R) :=
  ⟨encoders.getNormalized .partialMachineLinearFrequency, encoders.getNormalized .partialMachineAttack, encoders.getNormalized .partialMachineDecay,
    encoders.getNormalized .partialMachinePortamento, encoders.getNormalized .partialMachineDensity, encoders.getNormalized .partialMachineBWBase,
    encoders.getNormalized .partialMachineBWWidth, encoders.getNormalized .partialMachineBassCutoff, encoders.getNormalized .partialMachineAzimuthFactor,
    encoders.getNormalized .partialMachineReductionFeedback, encoders.getNormalized .partialMachineUnison, encoders.getNormalized .partialMachinePitchShiftDepth,
    encoders.getNormalized .partialMachinePitchShift⟩

open DSP.SpectralModel

structure Signal (R : Type) where
  sample : R
  window : BorrowedInput (Vector Float32 4096)
  kernel : BorrowedInput HannTable
  binLogs : BorrowedInput ResidualBinLogTable

structure HopSettings (R : Type) where
  alphaScale : R
  gainThreshold : Float32
  azimuthOffset : Float

structure Live (R : Type) where
  signal : Signal R
  settings : HopSettings R

structure Frame (R : Type) [UnitPhaseBounds R] where
  encoders : Encoders R
  live : Live R

structure Core (R : Type) (ratio : Nat) (D : Type) where
  stream : OwnedStream R ratio
  decimator : D

variable (R) in
structure ProcessorState (ratio : Nat) (D : Type) where
  core : Core R ratio D
  spec : HopInput
  mapping : Mapping R

variable (R) in
structure ModuleState (ratio : Nat) (D : Type) where
  processor : ProcessorState R ratio D
  knobs : Knobs (KnobValue R)

structure Output (R : Type) where
  sample : R
  mono : Float32

abbrev Decimator := ButterworthDownsampler.FourSections (ButterworthDownsampler.Section Float32)

variable [GatherScalars 4 R Float32] [FourierStorage.Transform Float32 4096 4096]
  {ratio : Nat} {D : Type} [FourierStorage.Transform R 4096 (4096 * ratio)]

private def prepareHop [reader : ReadLane 4 R Float32] (mapped : Targets R) (input : HopSettings R) :
    HopInput :=
  let v := fun x => Vector.ofFn (@ReadLane.read 4 R Float32 reader x)
  let linear := v mapped.linearFrequency
  ⟨⟨⟨input.gainThreshold⟩, ⟨256, linear, v mapped.attackAlpha, v mapped.decayAlpha,
    v mapped.portamentoAlpha, v mapped.density⟩⟩,
    ⟨⟨v mapped.bwBaseFrequency, v mapped.bwWidth, v (1 : R), v mapped.bassCutoff,
        v mapped.azimuthFactor, v mapped.reductionFeedback, v mapped.unison, v mapped.pitchShiftDepth,
        v mapped.pitchShift, input.azimuthOffset⟩, linear⟩⟩

private def capture (decimate : Float32 → StateM D Float32) (sample : Float32) :
    StateM (ProcessorState R ratio D) Bool :=
  focus ProcessorState.core (fun s core => {s with core}) do
    let filtered ← focus Core.decimator (fun s decimator => {s with decimator}) (decimate sample)
    focus Core.stream (fun s stream => {s with stream}) <|
      focus OwnedStream.capture (fun s capture => {s with capture}) (captureHost ⟨filtered⟩)

set_option linter.unusedSectionVars false in
theorem capture_ready (decimate : Float32 → StateM D Float32) (sample : Float32)
    (state : ProcessorState R ratio D) :
    ((capture decimate sample).run state).1 = willAnalyze state.core.stream.capture.clock := by
  change ((captureHost ⟨((decimate sample).run state.core.decimator).1⟩).run
    state.core.stream.capture).1 = _
  exact captureHost_ready _ _

private def renderHop (signal : Signal R) : StateM (ProcessorState R ratio D) PUnit :=
  focusWithRead ProcessorState.core (fun s core => {s with core}) ProcessorState.spec fun spec =>
    focus Core.stream (fun s stream => {s with stream})
      (synthesizeOwned signal.window.value signal.kernel.value signal.binLogs.value spec)

def hop4 [FourierStorage.Transform R 4096 16384] (signal : Signal R) :
    StateM (ProcessorState R 4 Decimator) PUnit := renderHop signal

def hop1 [FourierStorage.Transform R 4096 4096] (signal : Signal R) :
    StateM (ProcessorState R 1 PUnit) PUnit := renderHop signal

section
attribute [local irreducible] synthesizeOwned

set_option linter.unusedSectionVars false in
/-- At either engine rate the exported hop updates only the owned spectral stream.
Its input is the processor's installed spec and the three tables from the live signal. -/
theorem hop1_updates_stream [FourierStorage.Transform R 4096 4096] (signal : Signal R)
    (s : ProcessorState R 1 PUnit) :
    ((hop1 signal).run s).2 = { s with core.stream :=
      ((synthesizeOwned signal.window.value signal.kernel.value signal.binLogs.value s.spec).run s.core.stream).2 } := by
  rfl

set_option linter.unusedSectionVars false in
theorem hop4_updates_stream [FourierStorage.Transform R 4096 16384] (signal : Signal R)
    (s : ProcessorState R 4 Decimator) :
    ((hop4 signal).run s).2 = { s with core.stream :=
      ((synthesizeOwned signal.window.value signal.kernel.value signal.binLogs.value s.spec).run s.core.stream).2 } := by
  rfl

end

private def processSample [reader : ReadLane 4 R Float32]
    (decimate : Float32 → StateM D Float32) (hop : Signal R → StateM (ProcessorState R ratio D) PUnit)
    (signal : Signal R) : StateM (ProcessorState R ratio D) (Output R) := do
  let read (lane : Fin 4) : Float32 := @ReadLane.read 4 R Float32 reader signal.sample lane
  let mono := (read 0 + read 1) + read 2 + read 3
  if (← capture decimate mono) then hop signal
  let sample ← focus ProcessorState.core (fun s core => {s with core}) <|
    focus Core.stream (fun s stream => {s with stream}) <|
      focus OwnedStream.ola (fun s ola => {s with ola}) OverlapAdd.read
  pure ⟨sample, mono⟩

private def filteredSample (sample : Float32) : StateM Decimator Float32 := do
  let output : ButterworthDownsampler.Sample Float32 ←
    StatefulProcessor.process (ButterworthDownsampler.Sample.mk sample)
  pure output.x

instance [ReadLane 4 R Float32] [FourierStorage.Transform R 4096 16384] :
    StatefulProcessor (ProcessorState R 4 Decimator) (Signal R) (Output R) :=
  ⟨processSample filteredSample hop4⟩

instance [ReadLane 4 R Float32] [FourierStorage.Transform R 4096 4096] :
    StatefulProcessor (ProcessorState R 1 PUnit) (Signal R) (Output R) :=
  ⟨processSample pure hop1⟩

variable (R) in
structure Tuning where
  onHop : Bool
  mapped : Mapped R
  settings : HopSettings R

instance [ReadLane 4 R Float32] :
    SetsCoefficients (ProcessorState R ratio D) (Tuning R) where
  setCoefficients tuning := do
    if tuning.onHop then
      let mapped := targets tuning.mapped tuning.settings.alphaScale
      modify fun state => {state with spec := prepareHop mapped tuning.settings}

private def readClock : StateM (ModuleState R ratio D) (Clock ratio) :=
  focus ModuleState.processor (fun s processor => {s with processor}) <|
    focus ProcessorState.core (fun s core => {s with core}) <|
    focus Core.stream (fun s stream => {s with stream}) <|
    focus OwnedStream.capture (fun s capture => {s with capture}) <|
    focus Capture.clock (fun s clock => {s with clock}) get

instance : Module (Encoders R) (ModuleState R ratio D) (Live R) (ProcessorState R ratio D)
    (Tuning R) (Signal R) (Output R) where
  Valid _ _ := True
  getProc := ModuleState.processor
  putProc s processor := {s with processor}
  procInput := Live.signal
  makeSpec encoders input _ := do
    let knobs ← pure (readKnobs encoders)
    modify fun state => {state with knobs}
    let clock ← readClock
    let onHop := willAnalyze clock
    let _ ← (if onHop then
      focus ModuleState.processor (fun s processor => {s with processor}) <|
        focus ProcessorState.mapping (fun s mapping => {s with mapping}) (mapKnobs knobs)
      else pure PUnit.unit)
    let mapped ← readState fun state : ModuleState R ratio D => mappedControls state.processor.mapping knobs
    pure ⟨onHop, mapped, input.settings⟩

section
attribute [local irreducible] readKnobs mapKnobs

set_option linter.unusedSectionVars false in
/-- The module installs its mapped controls exactly when this capture will complete a host hop. -/
theorem makeSpec_on_capture (encoders : Encoders R) (input : Live R) (s : ModuleState R ratio D) :
    ((Module.makeSpec encoders input trivial).run s).1.onHop = willAnalyze s.processor.core.stream.capture.clock := by
  rfl

end

def run4 [ReadLane 4 R Float32] [FourierStorage.Transform R 4096 16384]
    (frame : Frame R) (state : ModuleState R 4 Decimator) : Output R × ModuleState R 4 Decimator :=
  runModule frame.encoders frame.live trivial state

def run1 [ReadLane 4 R Float32] [FourierStorage.Transform R 4096 4096]
    (frame : Frame R) (state : ModuleState R 1 PUnit) : Output R × ModuleState R 1 PUnit :=
  runModule frame.encoders frame.live trivial state

section
attribute [local irreducible] capture hop1 hop4 readClock mapKnobs readKnobs OverlapAdd.read

private def PlayedCapture (mono : Float32) (hop : StateM (ProcessorState R ratio D) PUnit)
    (captured : Bool × ProcessorState R ratio D) (output : Output R) (ola : OverlapAdd.Ring R (4096 * ratio) 0) : Prop :=
  let ready := if captured.1 then (hop.run captured.2).2 else captured.2
  let played := OverlapAdd.read.run ready.core.stream.ola
  output.mono = mono ∧ output.sample = played.1 ∧ ola = played.2

set_option linter.unusedSectionVars false in
private theorem processSample_plays [reader : ReadLane 4 R Float32]
    (decimate : Float32 → StateM D Float32) (hop : Signal R → StateM (ProcessorState R ratio D) PUnit)
    (signal : Signal R) (s : ProcessorState R ratio D) :
    let lane := fun i => @ReadLane.read 4 R Float32 reader signal.sample i
    let mono := (lane 0 + lane 1) + lane 2 + lane 3
    let result := (processSample decimate hop signal).run s
    PlayedCapture mono (hop signal) ((capture decimate mono).run s) result.1 result.2.core.stream.ola := by
  dsimp only [PlayedCapture, processSample, StateT.run, bind, StateT.bind]
  generalize capture decimate _ s = captured
  obtain ⟨ready, current⟩ := captured
  cases ready <;> exact ⟨rfl, rfl, rfl⟩

/-- The exported module reads its sample from the owned OLA ring after capture and,
on a completed host hop, after synthesis. The same ring advances in module state. -/
def PlaysCaptured (frame : Frame R) (state : ModuleState R ratio D)
    (decimate : Float32 → StateM D Float32) (hop : Signal R → StateM (ProcessorState R ratio D) PUnit)
    (result : Output R × ModuleState R ratio D) [reader : ReadLane 4 R Float32] : Prop :=
  let config := (Module.makeSpec frame.encoders frame.live trivial).run state
  let installed := Processor.install config.1 config.2.processor
  let signal := frame.live.signal
  let lane := fun i => @ReadLane.read 4 R Float32 reader signal.sample i
  let mono := (lane 0 + lane 1) + lane 2 + lane 3
  PlayedCapture mono (hop signal) ((capture decimate mono).run installed) result.1 result.2.processor.core.stream.ola

theorem run1_plays_capture [ReadLane 4 R Float32] [FourierStorage.Transform R 4096 4096]
    (frame : Frame R) (state : ModuleState R 1 PUnit) :
    PlaysCaptured frame state pure hop1 (run1 frame state) :=
  processSample_plays pure hop1 frame.live.signal _

theorem run4_plays_capture [ReadLane 4 R Float32] [FourierStorage.Transform R 4096 16384]
    (frame : Frame R) (state : ModuleState R 4 Decimator) :
    PlaysCaptured frame state filteredSample hop4 (run4 frame state) :=
  processSample_plays filteredSample hop4 frame.live.signal _

end

structure Startup where
  seed : UInt64

private def initState (input : Startup) (positive : 0 < ratio) (framePositive : 0 < 4096 * ratio) :
    StateM (ModuleState R ratio D) PUnit := do
  let zero : KnobValue R := ⟨0, ParameterCurve.IntervalLaws.zero⟩
  modify fun s => {s with knobs := ⟨zero, zero, zero, zero, zero, zero, zero, zero, zero, zero, zero, zero, zero⟩}
  focus ModuleState.processor (fun s processor => {s with processor}) do
    let zeros : Parameters := Vector.ofFn fun _ => 0
    let ones : Parameters := Vector.ofFn fun _ => 1
    modify fun s => {s with
      spec := ⟨⟨⟨0.001⟩, ⟨64, zeros, ones, ones, ones, Vector.ofFn fun _ => 1 / 1200⟩⟩,
        ⟨⟨zeros, zeros, zeros, zeros, zeros, zeros, zeros, ones, zeros, 0⟩, zeros⟩⟩
      mapping := ⟨
        ParameterCurve.initialExp 0.1 9.965784284662087,
        ParameterCurve.initialExp 0.01 7.643856189774725,
        ParameterCurve.initialExp 0.01 9.965784284662087,
        ParameterCurve.initialExp 0.01 7.643856189774725,
        ParameterCurve.initialExp (1 / 1200) 10.228818690495881,
        ParameterCurve.initialExp 0.00048828125 10,
        ParameterCurve.initialExp 1 11,
        ParameterCurve.initialExp 0.00048828125 10,
        ParameterCurve.initialExp 0.03125 5,
        ParameterCurve.initialExp 1 1⟩}
    focus ProcessorState.core (fun s core => {s with core}) <|
      focus Core.stream (fun s stream => {s with stream}) do
        focus OwnedStream.capture (fun s capture => {s with capture}) <|
          set (⟨⟨0, ⟨0, positive⟩⟩, Vector.ofFn fun _ => 0⟩ : Capture ratio)
        focus OwnedStream.ola (fun s ola => {s with ola}) <|
          modify fun s => {s with index := ⟨0, by simpa using framePositive⟩}
        focus OwnedStream.machine (fun s machine => {s with machine}) do
          modify fun s => {s with residualSeed := input.seed}
          focus PartialMachine.model (fun s model => {s with model}) <|
            modify fun s => {s with count := 0, residual := Vector.ofFn fun _ => 0}

def init4 (input : Startup) : StateM (ModuleState R 4 Decimator) PUnit := do
  initState input (by decide) (by decide)
  focus ModuleState.processor (fun s processor => {s with processor}) <|
    focus ProcessorState.core (fun s core => {s with core}) <|
      focus Core.decimator (fun s decimator => {s with decimator}) <|
        set (ButterworthDownsampler.start8Float32 0.1)

def init1 (input : Startup) : StateM (ModuleState R 1 PUnit) PUnit :=
  initState input (by decide) (by decide)

end SmartGridOne.PartialMachine
