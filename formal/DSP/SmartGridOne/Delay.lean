import DSP.SmartGridOne.TuningArithmetic
import DSP.QuadDelay.RotationProofs
import DSP.QuadDelay.SpeedProofs
import DSP.GrainManager.TapeBounds
import DSP.Resynthesis.FrameRuntime
import DSP.Resynthesis.Runtime
import PhaseTime.InverseReadOnly

namespace SmartGridOne.Delay

structure Controls (R : Type) [DSP.UnitPhaseBounds R] where
  timeFactor : KnobValue R
  feedback : KnobValue R
  dampingBase : KnobValue R
  dampingWidth : KnobValue R
  slew : KnobValue R
  unison : KnobValue R
  shiftFade : KnobValue R
  phaseModulation : {x : R // DSP.UnitPhaseBounds.containsSigned x}

def controls {R : Type} [DSP.UnitPhaseBounds R] (encoders : Encoders R) : Controls R :=
  let signed := encoders.getValue .delayPhaseModulation
  ⟨encoders.getNormalized .delayTimeFactor, encoders.getNormalized .delayFeedback,
    encoders.getNormalized .delayDampBase, encoders.getNormalized .delayDampWidth,
    encoders.getNormalized .resynthSlewUp, encoders.getNormalized .resynthUnison,
    encoders.getNormalized .resynthShiftFade, ⟨signed.val, signed.property.2 (by decide)⟩⟩

open DSP PhaseTime.InverseRuntime
open DSP.Codegen.Index
open DSP.Resynthesis.FrameRuntime (Lanes OwnedFrame onShared onSharedOutput OwnedCaptureInput)

structure Time where
  phase : Float
  cycleRatio : Vector Float 6
  crossed : Vector Bool 6

def Time.Valid (t : Time) : Prop :=
  ∃ a : TapeHead.Binary64Arithmetic, a.Within t.phase (-(2^34)) (2^34) ∧
    ∀ i, a.Within (t.cycleRatio.get i) 1 3125

structure SwitchValues where
  rotate : Vector (Fin 5) 4
  loop : Vector TapeHead.Loop 4
  speed : Vector (Fin 16) 4
  shift : Vector (Fin 10) 4

/-- Borrowed after the audio thread has finished publishing the current clock sample. -/
abbrev PublishedInverse := {view : BorrowedInput (AtomicState 1048576) // view.value.payload.revision.value &&& 1 = 0}

structure Signal (R : Type) (frame : Nat) where
  sample : BorrowedInput R
  tail : BorrowedInput R
  hostSample : Fin (2 ^ 53)
  time : {t : Time // t.Valid}
  missing : Float
  cutoff : Float
  inverse : PublishedInverse
  hannCosine : BorrowedInput (Vector Float32 4096)
  synthesisCosine : BorrowedInput (Vector Float32 frame)

structure Live (R : Type) (frame : Nat) where
  signal : Signal R frame
  switches : SwitchValues

structure Frame (R : Type) (frame : Nat) [UnitPhaseBounds R] where
  encoders : Encoders R
  live : Live R frame

structure AudioTargets (R : Type) where
  relativeWrite : Float32
  rotation : {p : Vector Float32 4 // QuadDelay.RotationFits p}
  base : R
  width : R
  feedback : R
  phaseModulation : R

structure GrainTargets (R : Type) where
  shift : Vector QuadDelay.PitchShift 4
  shiftFade : R
  unisonDetune : R
  unisonGain : R
  slew : R

structure Tuning (R : Type) where
  mapped : AudioTargets R

structure SendSpec (R : Type) [UnitPhaseBounds R] where
  scales : QuadDelay.MappingScales R
  unisonLog2Base : R
  tuning : Tuning R
  grain : GrainTargets R
  heads : TapeHead.Input (KnobValue R)

variable {R : Type} {ratio frame hop : Nat} [UnitPhaseBounds R] [LaneOps R]
    [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfNat R 3] [OfNat R 4] [OfNat R 5]
    [OfNat R 8] [OfNat R 10] [OfNat R 11] [OfNat R 19] [OfScientific R]
    [Add R] [Sub R] [Neg R] [Mul R] [Div R] [Tanh R] [FMA R] [Trig R] [IfLess R] [DelayMath R]
    [GatherScalars 4 R Float32] [BroadcastLane 4 R] [Gather 4 R]
    [DelayBuffer.SampleIndex R] [DelayBuffer.SampleAges 4 R]

/-- The tape and overlap-add ring use the packed engine carrier. This view
reads their lanes in the binary32 precision used by the spectral processor. -/
private def lanes [reader : ReadLane 4 R Float32] (x : R) : Lanes Float32 :=
  Vector.ofFn (@ReadLane.read 4 R Float32 reader x)

open ParameterCurve

variable (R) in
structure TargetBounds [ParameterOrder R] (t : SendSpec R) : Prop where
  heads : ∃ a : TapeHead.Binary64Arithmetic, a.Within t.heads.writePhase (-(2^34)) (2^34) ∧
    (∀ i, a.Within (t.heads.cycleRatio.get i) 1 3125) ∧ ∀ i, a.Within (t.heads.speed.get i) (-4) 4
  damping : TPTBaseWidth.Runtime.validSpec (QuadDelay.dampingSpec t.tuning.mapped.base t.tuning.mapped.width)
  base : InBounds t.tuning.mapped.base (lower t.scales.dampingMinimum (exponential t.scales.dampingMinimum 10 1))
    (upper t.scales.dampingMinimum (exponential t.scales.dampingMinimum 10 1))
  width : InBounds t.tuning.mapped.width (lower 1 (DelayMath.exp2 11)) (upper 1 (DelayMath.exp2 11))
  feedback : InBounds t.tuning.mapped.feedback (lower 0 (zeroedPrepared 3.169925001442312 8 1 * 1.25))
    (upper 0 (zeroedPrepared 3.169925001442312 8 1 * 1.25))
  modulation : InBounds t.tuning.mapped.phaseModulation (lower (-t.scales.phaseModulation) t.scales.phaseModulation)
    (upper (-t.scales.phaseModulation) t.scales.phaseModulation)
  fade : UnitPhaseBounds.contains t.grain.shiftFade
  detune : InBounds t.grain.unisonDetune (lower 1 (DelayMath.exp2 t.unisonLog2Base)) (upper 1 (DelayMath.exp2 t.unisonLog2Base))
  gain : InBounds t.grain.unisonGain (lower 0 (zeroedPrepared 4.321928094887363 19 1))
    (upper 0 (zeroedPrepared 4.321928094887363 19 1))
  slew : let endpoint := exponential (0.000244140625 : R) 11 1
    InBounds t.grain.slew (lower (lower 0.000244140625 endpoint) 0.5) (upper (upper 0.000244140625 endpoint) 0.5)

variable (R) in
abbrev Spec [ParameterOrder R] := CertifiedSpec (SendSpec R) (TargetBounds R)

structure Core (R : Type) (ratio frame hop : Nat) where
  audio : QuadDelay.State R ratio frame hop
  heads : TapeHead.State
  headOutput : {o : TapeHead.Output // TapeHead.Addressable o}
  grain : GrainTargets R
  resynth : OwnedFrame Float32 frame

abbrev ProcessorState (R : Type) (ratio frame hop : Nat)
    [OfNat R 0] [OfNat R 1] [OfScientific R] [Mul R] [IfLess R] [LaneOps R] :=
  Configured (Core R ratio frame hop) (Tuning R)

structure State (R : Type) (ratio frame hop : Nat)
    [OfNat R 0] [OfNat R 1] [OfScientific R] [Mul R] [IfLess R] [LaneOps R] where
  processor : ProcessorState R ratio frame hop
  rotation : {s : QuadDelay.RotationFilter // QuadDelay.FilterCertified s}
  unisonLog2Base : R

structure Output (R : Type) where
  sample : R
  writeHead : Float
  loopTicks : R

private def mapInput (knobs : Controls R) (input : Live R frame) (unisonLog2Base : R) :
    QuadDelay.Knobs R :=
  let sw := input.switches
  ⟨input.signal.time.val.phase, sw.rotate, sw.loop, sw.speed, sw.shift, knobs.dampingBase.val, knobs.dampingWidth.val,
    knobs.feedback.val, knobs.unison.val, knobs.slew.val, knobs.phaseModulation.val, unisonLog2Base⟩

variable [ParameterOrder R] [BinaryLog R] [TuningArithmetic R] [MappingLaws R] [IntervalLaws R]

def prepare
    (encoders : Encoders R) (input : Live R frame)
    (scales : QuadDelay.MappingScales R) (unisonLog2Base : R) (minimum : Positive scales.dampingMinimum) :
    StateM {s : QuadDelay.RotationFilter // QuadDelay.FilterCertified s} (Spec R) := fun before =>
  let knobs := controls encoders
  let params := mapInput knobs input unisonLog2Base
  let result := (QuadDelay.mapKnobsWithScales params scales).run before.val
  have rotated : QuadDelay.FilterCertified result.2 ∧ QuadDelay.RotationFits result.1.rotation := by
    obtain ⟨a, old⟩ := before.property
    obtain ⟨next, ready⟩ := QuadDelay.mapKnobsWithScales_rotation a params scales before.val old
    exact ⟨⟨a, next⟩, ready⟩
  let mapped := result.1
  let audio := AudioTargets.mk mapped.relativeWrite ⟨mapped.rotation, rotated.2⟩ mapped.base mapped.width
    mapped.feedback mapped.phaseModulation
  let grain := GrainTargets.mk mapped.shift knobs.shiftFade.val
    mapped.unisonDetune mapped.unisonGain mapped.slew
  let time := input.signal.time.val
  let heads := TapeHead.Input.mk time.phase time.cycleRatio time.crossed
    mapped.requestedLoop mapped.speed knobs.timeFactor
  have base : Positive mapped.base := TuningArithmetic.mulPos (TuningArithmetic.expPos _) minimum
  have width : Positive mapped.width := TuningArithmetic.expPos _
  let capped : KnobValue R := ⟨minValue 1 (knobs.unison.val * LaneOps.splatNat 3), MappingLaws.capped 3 knobs.unison⟩
  (⟨⟨scales, unisonLog2Base, ⟨audio⟩, grain, heads⟩,
    { heads := by
        obtain ⟨a, write, ratios⟩ := input.signal.time.property
        exact ⟨a, write, ratios, QuadDelay.mapKnobsWithScales_speed a params scales before.val⟩
      damping := ⟨TuningArithmetic.minCutoff base, TuningArithmetic.minCutoff (TuningArithmetic.mulPos base width)⟩
      base := IntervalLaws.exponential _ _ knobs.dampingBase
      width := MappingLaws.powLeft 11 knobs.dampingWidth
      feedback := IntervalLaws.zeroed _ _ _ knobs.feedback
      modulation := MappingLaws.signedScale _ knobs.phaseModulation
      fade := knobs.shiftFade.property
      detune := MappingLaws.pow _ knobs.unison
      gain := MappingLaws.zeroedRaw _ _ capped
      slew := MappingLaws.select _ _ _ _ _ _ (IntervalLaws.includePoint _ _ _)
        (IntervalLaws.includeRange 0.5 (IntervalLaws.exponential _ _ (reverse knobs.slew))) }⟩, ⟨result.2, rotated.1⟩)

/-- Extracting a binary32 lane preserves the encoder's closed unit interval. -/
class UnitReader (R : Type) [UnitPhaseBounds R] [ReadLane 4 R Float32] : Prop where
  unit : ∀ k : KnobValue R, ∀ lane : Fin 4, UnitPhaseBounds.contains (ReadLane.read k.val lane : Float32)

instance : UnitReader (Fin 4 → Float32) := ⟨fun k lane => k.property lane⟩

private def selectHeads (input : TapeHead.Input) (valid : ∃ a, TapeHead.AddressInputs a input) :
    StateM (Core R ratio frame hop) PUnit := do
  let selected ← focus Core.heads (fun s heads => {s with heads}) fun state =>
    let next := (TapeHead.process input).run state
    have safe : TapeHead.Addressable next.1 := by
      obtain ⟨a, checked⟩ := valid
      exact TapeHead.process_addressable a input state checked
    ((⟨next.1, safe⟩ : {o : TapeHead.Output // TapeHead.Addressable o}), next.2)
  focus Core.headOutput (fun s headOutput => {s with headOutput}) (set selected)

instance [ReadLane 4 R Float32] [UnitReader R] : SetsCoefficients (ProcessorState R ratio frame hop) (Spec R) :=
  ⟨fun spec => do
    modify fun s => {s with spec := spec.val.tuning}
    let targets := spec.val.tuning.mapped
    focus Configured.core (fun s core => {s with core}) do
      focus Core.grain (fun s grain => {s with grain}) (set spec.val.grain)
      focus Core.audio (fun s audio => {s with audio}) <|
        focus QuadDelay.State.damping (fun s damping => {s with damping}) <|
          focus QuadDelay.OutputFilter.state (fun s state => {s with state})
            (SetsCoefficients.setCoefficients
              (TPTBaseWidth.Runtime.CoefficientSpec.ofLogical (QuadDelay.dampingSpec targets.base targets.width)
                spec.property.damping))
      let heads := spec.val.heads
      selectHeads {heads with fraction := lanes heads.fraction.val} (by
        obtain ⟨a, hw, hr, hs⟩ := spec.property.heads
        refine ⟨a, hw, hr, hs, fun lane => ?_⟩
        have atLane : (lanes heads.fraction.val).get lane = ReadLane.read heads.fraction.val lane :=
          Vector.getElem_ofFn lane.isLt
        rw [atLane]
        exact UnitReader.unit heads.fraction lane)⟩

private def capturedSamples [reader : ReadLane 4 R Float32]
    (index : Fin 4096) (previous current : R) : StateM (Core R ratio frame hop) PUnit :=
  focus Core.resynth (fun s resynth => {s with resynth}) <| onShared do
    focus FourierStorage.Shared.previous (fun s samples => {s with previous := samples})
      (FourierStorage.OwnedSamples.writeRow index (lanes previous))
    focus FourierStorage.Shared.current (fun s samples => {s with current := samples})
      (FourierStorage.OwnedSamples.writeRow index (lanes current))

private def grainControls [reader : ReadLane 4 R Float32] (targets : GrainTargets R) :
    Lanes (DSP.Resynthesis.Controls Float32) :=
  let fade := lanes targets.shiftFade
  let gain := lanes targets.unisonGain
  let detune := lanes targets.unisonDetune
  let slew := lanes targets.slew
  Vector.ofFn fun lane : Fin 4 =>
    let shift := targets.shift.get lane
    let toInt := fun {n : Nat} (x : Fin n) (small : n ≤ 7) =>
      Codegen.Index.ofNat x.val (by
        have lo : (0 : Int) ≤ (x.val : Int) := Int.natCast_nonneg _
        have hi : (x.val : Int) < 7 := by exact_mod_cast (Nat.lt_of_lt_of_le x.isLt small)
        change -(2 ^ 63 : Int) ≤ (x.val : Int) ∧ (x.val : Int) < 2 ^ 63
        omega)
    ⟨⟨toInt shift.numerator (by decide), toInt shift.denominator (by decide)⟩,
      fade.get lane, gain.get lane, detune.get lane, slew.get lane⟩

private abbrev Retained := {limits : Float × Float // ∃ (first : GrainManager.FirstTime) (last : GrainManager.LatestTime),
  limits = (GrainManager.oldest ⟨first.val, last.val, 16777215⟩, last.val)}

private def tapeLimits : StateM (Core R ratio frame hop) Retained :=
  focus Core.audio (fun s audio => {s with audio}) <|
    focus QuadDelay.State.writer (fun s writer => {s with writer}) <|
    focus QuadDelay.Writer.tape (fun s tape => {s with tape}) do
      let first ← focus GrainManager.AudioRing.firstSampleTime (fun s t => {s with firstSampleTime := t}) get
      let latest ← focus GrainManager.AudioRing.latestSampleTime (fun s t => {s with latestSampleTime := t}) get
      pure ⟨(GrainManager.oldest ⟨first.val, latest.val, 16777215⟩, latest.val), first, latest, rfl⟩

private def anchor (time : Float) (limits : Float × Float) : GrainManager.Start :=
  GrainManager.resolve ⟨time, 0, 4096, limits.1, limits.2⟩

private def headRead (input : Signal R frame) (head : TapeHead.Output) (lane : Fin 4) : ReadInput :=
  ⟨head.readPhase.get lane * 262144, input.cutoff, input.missing⟩

def readAttempt (input : ReadInput) (phase : FloatFits input.phase.floor) :
    StateM (AtomicState 1048576) (Option Float) :=
  fun state => readAtomicFloor input state phase (by decide) (by decide)

private def readHead (input : Signal R frame) (head : {o : TapeHead.Output // TapeHead.Addressable o}) (lane : Fin 4) : Float :=
  let read := readAttempt (headRead input head.val lane) (head.property lane)
  have committed := readAtomicFloor_committed (headRead input head.val lane) input.inverse.val.value
    (head.property lane) (by decide) (by decide) input.inverse.property
  input.inverse.val.observe (fun source same => DSP.retryRead read source (by rw [same]; exact committed.1)) committed.2

variable [GrainManager.TapeFloatLaws]

private def launch [reader : ReadLane 4 R Float32]
    [FourierStorage.Transform (Lanes Float32) 4096 frame]
    (renderGrain : OwnedCaptureInput → StateM (OwnedFrame Float32 frame) Bool)
    (ratioFloat : Float) (size : Fin (frame + 1))
    (head : {o : TapeHead.Output // TapeHead.Addressable o}) (input : Signal R frame)
    (state : Core R ratio frame hop) :
    PUnit × Core R ratio frame hop :=
  let retained := tapeLimits.run state
  let limits := retained.1.val
  let first := readHead input head 0
  let second := readHead input head 1
  let third := readHead input head 2
  let fourth := readHead input head 3
  let times : Vector Float 4 :=
    (((Vector.ofFn fun _ => 0).set 0 (first / ratioFloat)).set 1 (second / ratioFloat)).set
      2 (third / ratioFloat) |>.set 3 (fourth / ratioFloat)
  let starts := Vector.ofFn fun lane : Fin 4 => anchor (times.get lane) limits
  let present := Vector.ofFn fun lane => (starts.get lane).available
  let capture : GrainManager.CaptureInput := ⟨starts⟩
  let valid : capture.InRange := fun lane => by
    have selected : capture.starts.get lane = anchor (times.get lane) limits :=
      Vector.getElem_ofFn lane.isLt
    simp only [selected]
    obtain ⟨firstHost, lastHost, same⟩ := retained.1.property
    dsimp only [limits]
    rw [same]
    exact GrainManager.resolve_retained _ firstHost lastHost
  let render : StateM (Core R ratio frame hop) PUnit := do
    let captureWindows := GrainManager.captureWith (lanes := 4)
        (fun read => focus Core.audio (fun s audio => {s with audio}) <|
          focus QuadDelay.State.writer (fun s writer => {s with writer}) <|
          focus QuadDelay.Writer.tape (fun s tape => {s with tape}) <|
          focus GrainManager.AudioRing.delayLine (fun s line => {s with delayLine := line}) do
            pure (read (← get)))
        (fun index => pure (0.5 * (1 - input.hannCosine.value.get index)))
        capturedSamples capture valid
    let _ ← if Fin.foldl 4 (fun any lane => any || present.get lane) false then captureWindows else pure ⟨⟩
    let targets ← focus Core.grain (fun s grain => {s with grain}) get
    let rendered ← focus Core.resynth (fun s resynth => {s with resynth})
      (renderGrain ⟨grainControls targets, present⟩)
    if rendered then
      focus Core.resynth (fun s resynth => {s with resynth})
        (DSP.Resynthesis.FrameRuntime.windowOwned size input.synthesisCosine.value)
      OverlapAdd.writeWithM (frame := frame) (latency := hop)
        (focus Core.audio (fun s audio => {s with audio}) <|
          focus QuadDelay.State.playback (fun s playback => {s with playback}) <|
          focus GrainManager.Playback.ola (fun s ola => {s with ola})
            (focus OverlapAdd.Ring.index (fun s index => {s with index}) get))
        (fun index =>
          focus Core.resynth (fun s resynth => {s with resynth}) <|
            onSharedOutput (FourierStorage.OwnedSamples.readPackedRow index))
        (fun i value => focus Core.audio (fun s audio => {s with audio}) <|
          focus QuadDelay.State.playback (fun s playback => {s with playback}) <|
          focus GrainManager.Playback.ola (fun s ola => {s with ola}) (OverlapAdd.addSample i value))

  render.run retained.2

private def processReturn
    (play : OverlapAdd.PhaseInput R → StateM (GrainManager.Playback R frame hop hop) (GrainManager.Played R))
    (mapped : AudioTargets R) (input : Signal R frame) :
    StateM (Core R ratio frame hop) (GrainManager.Played R) := do
  let played ← focus Core.audio (fun s audio => {s with audio}) do
    focus QuadDelay.State.writer (fun s writer => {s with writer})
      (QuadDelay.record ⟨input.sample.value, mapped.feedback, input.tail.value, input.hostSample⟩)
    focus QuadDelay.State.playback (fun s playback => {s with playback}) (play ⟨mapped.phaseModulation⟩)
  let rotated := QuadDelay.rotate (lanes := 4) played.sample mapped.rotation.val mapped.rotation.property
  let (filtered : Sample R) ← focus Core.audio (fun s audio => {s with audio}) <|
    focus QuadDelay.State.damping (fun s damping => {s with damping}) <|
    focus QuadDelay.OutputFilter.state (fun s state => {s with state})
      (StatefulProcessor.process (Sample.mk rotated))
  pure ⟨filtered.x, played.launch⟩

variable [GatherScalars 4 R (ScalarType R)] [OfNat (ScalarType R) 0] [OfNat (ScalarType R) 1]

private def clockTicks (time : Time) (selected : Vector TapeHead.Loop 4) : R :=
  GatherScalars.gather (S := ScalarType R) fun lane : Fin 4 =>
    if time.crossed.get (selected.get lane) then 1 else 0

private def processSample [reader : ReadLane 4 R Float32]
    [FourierStorage.Transform (Lanes Float32) 4096 frame]
    (renderGrain : OwnedCaptureInput → StateM (OwnedFrame Float32 frame) Bool)
    (play : OverlapAdd.PhaseInput R → StateM (GrainManager.Playback R frame hop hop) (GrainManager.Played R))
    (rate : Float) (size : Fin (frame + 1))
    (input : Signal R frame) (state : ProcessorState R ratio frame hop) : Output R × ProcessorState R ratio frame hop :=
  let loaded := (focus Configured.spec (fun s spec => {s with spec}) get).run state
  let spec := loaded.1
  focus Configured.core (fun s core => {s with core}) (fun core =>
    let played := (processReturn play spec.mapped input).run core
    let selected := (readState fun core : Core R ratio frame hop => core.heads.loopSelector).run played.2
    let loopTicks : R := clockTicks input.time.val selected.1
    let output := Output.mk played.1.sample input.time.val.phase loopTicks
    if played.1.launch then
      let heads := (readState Core.headOutput).run selected.2
      (output, (launch renderGrain rate size heads.1 input heads.2).2)
    else (output, selected.2))
    loaded.2

omit [ParameterOrder R] [BinaryLog R] [UnitPhaseBounds R] [OfNat R 8] [OfNat R 10] [OfNat R 11] [OfNat R 19] [Trig R] [DelayMath R]
  [DelayBuffer.SampleIndex R] [DelayBuffer.SampleAges 4 R] in
/-- A launch can change queued future samples and spectral state. The damped
return and selected loop ticks for this sample are already determined. -/
theorem processSample_current [reader : ReadLane 4 R Float32]
    [FourierStorage.Transform (Lanes Float32) 4096 frame]
    (renderGrain : OwnedCaptureInput → StateM (OwnedFrame Float32 frame) Bool)
    (play : OverlapAdd.PhaseInput R → StateM (GrainManager.Playback R frame hop hop) (GrainManager.Played R))
    (rate : Float) (size : Fin (frame + 1))
    (input : Signal R frame) (state : ProcessorState R ratio frame hop) :
    let played := (processReturn play state.spec.mapped input).run state.core
    let result := processSample renderGrain play rate size input state
    result.1.sample = played.1.sample ∧ result.1.writeHead = input.time.val.phase ∧
      result.1.loopTicks = clockTicks input.time.val played.2.heads.loopSelector ∧
      (played.1.launch = false → result.2.core = played.2) := by
  let played := (processReturn play state.spec.mapped input).run state.core
  let ticks : R := clockTicks input.time.val played.2.heads.loopSelector
  let sample := Output.mk played.1.sample input.time.val.phase ticks
  let next := if played.1.launch then
    (sample, (launch renderGrain rate size played.2.headOutput input played.2).2)
    else (sample, played.2)
  change next.1.sample = played.1.sample ∧ next.1.writeHead = input.time.val.phase ∧ next.1.loopTicks = ticks ∧
    (played.1.launch = false → next.2 = played.2)
  unfold next
  split
  · rename_i needed
    exact ⟨rfl, rfl, rfl, fun stopped => Bool.noConfusion (needed.symm.trans stopped)⟩
  · exact ⟨rfl, rfl, rfl, fun _ => rfl⟩

-- These are the two engine layouts supported by the host.
instance [reader : ReadLane 4 R Float32] [FourierStorage.Transform (Lanes Float32) 4096 16384] :
    ModuleProcessor (ProcessorState R 4 16384 4096) (Signal R 16384) (Output R) where
  Valid _ _ := True
  process i s _ := processSample DSP.Resynthesis.FrameRuntime.renderOwned4 (GrainManager.playPhase4 (lanes := 4)) 4 16384 i s

instance [reader : ReadLane 4 R Float32] [FourierStorage.Transform (Lanes Float32) 4096 4096] :
    ModuleProcessor (ProcessorState R 1 4096 1024) (Signal R 4096) (Output R) where
  Valid _ _ := True
  process i s _ := processSample DSP.Resynthesis.FrameRuntime.renderOwned1 (GrainManager.playPhase1 (lanes := 4)) 1 4096 i s

-- The two engine layouts fix 1 / (2048 * rate) and 1024 * rate - 2.
-- Both results are exact in Float32 and can be used as packed constants.
private def scales4 : QuadDelay.MappingScales R := ⟨0.0001220703125, 4094.0⟩

private def scales1 : QuadDelay.MappingScales R := ⟨0.00048828125, 1022.0⟩

@[reducible] private def module
    (ratio : Nat) (scales : QuadDelay.MappingScales R) (minimum : Positive scales.dampingMinimum) (frame hop : Nat) :
    Module (Encoders R) (State R ratio frame hop) (Live R frame)
      (ProcessorState R ratio frame hop) (Spec R) (Signal R frame) (Output R) where
  Valid _ _ := True
  getProc := State.processor
  putProc s processor := {s with processor}
  procInput := Live.signal
  makeSpec enc input _ := do
    let unison ← focus State.unisonLog2Base (fun s unisonLog2Base => {s with unisonLog2Base}) get
    focus State.rotation (fun s rotation => {s with rotation}) (prepare enc input scales unison minimum)

instance : Module (Encoders R) (State R 4 16384 4096) (Live R 16384)
    (ProcessorState R 4 16384 4096) (Spec R) (Signal R 16384) (Output R) := module 4 scales4 (TuningArithmetic.decimalPos _ _ _ (by decide)) 16384 4096

instance : Module (Encoders R) (State R 1 4096 1024) (Live R 4096)
    (ProcessorState R 1 4096 1024) (Spec R) (Signal R 4096) (Output R) := module 1 scales1 (TuningArithmetic.decimalPos _ _ _ (by decide)) 4096 1024

def run4 [reader : ReadLane 4 R Float32] [UnitReader R] [FourierStorage.Transform (Lanes Float32) 4096 16384]
    (input : Frame R 16384) (state : State R 4 16384 4096) : Output R × State R 4 16384 4096 :=
  runModule input.encoders input.live trivial state

def run1 [reader : ReadLane 4 R Float32] [UnitReader R] [FourierStorage.Transform (Lanes Float32) 4096 4096]
    (input : Frame R 4096) (state : State R 1 4096 1024) : Output R × State R 1 4096 1024 :=
  runModule input.encoders input.live trivial state

theorem run4_current_sample [reader : ReadLane 4 R Float32] [UnitReader R] [FourierStorage.Transform (Lanes Float32) 4096 16384]
    (input : Frame R 16384) (state : State R 4 16384 4096) :
    let configuration := ((module 4 scales4 (TuningArithmetic.decimalPos _ _ _ (by decide)) 16384 4096).makeSpec input.encoders input.live trivial).run state
    let installed := Processor.install configuration.1 configuration.2.processor
    let played := (processReturn (GrainManager.playPhase4 (lanes := 4)) installed.spec.mapped
      input.live.signal).run installed.core
    (run4 input state).1.sample = played.1.sample ∧
      (played.1.launch = false → (run4 input state).2.processor.core = played.2) := by
  intro configuration installed played
  have same := processSample_current DSP.Resynthesis.FrameRuntime.renderOwned4
    (GrainManager.playPhase4 (lanes := 4)) 4 16384 input.live.signal installed
  exact ⟨same.1, same.2.2.2⟩

theorem run1_current_sample [reader : ReadLane 4 R Float32] [UnitReader R] [FourierStorage.Transform (Lanes Float32) 4096 4096]
    (input : Frame R 4096) (state : State R 1 4096 1024) :
    let configuration := ((module 1 scales1 (TuningArithmetic.decimalPos _ _ _ (by decide)) 4096 1024).makeSpec input.encoders input.live trivial).run state
    let installed := Processor.install configuration.1 configuration.2.processor
    let played := (processReturn (GrainManager.playPhase1 (lanes := 4)) installed.spec.mapped
      input.live.signal).run installed.core
    (run1 input state).1.sample = played.1.sample ∧
      (played.1.launch = false → (run1 input state).2.processor.core = played.2) := by
  intro configuration installed played
  have same := processSample_current DSP.Resynthesis.FrameRuntime.renderOwned1
    (GrainManager.playPhase1 (lanes := 4)) 1 4096 input.live.signal installed
  exact ⟨same.1, same.2.2.2⟩

structure Startup where
  emptyFirstSample : {x : Float // x = 1 / 0}
  emptyLatestSample : {x : Float // x = -(1 / 0)}
  seed : UInt64

private def init {ratio frame hop : Nat} (input : Startup) (rate : Float)
    (numeric : (∃ a, QuadDelay.RotationSmoothingInputValid a rate) ∧ Nonempty TapeHead.Binary64Arithmetic)
    (ratioPositive : 0 < ratio)
    (olaPositive : 0 < frame + 2 * hop) : StateM (State R ratio frame hop) PUnit := do
  let pack := fun x : Float => GatherScalars.gather (lanes := 4) fun _ => x.toFloat32
  let makeSection := fun c : ButterworthDownsampler.Coefficients Float =>
    (⟨⟨pack c.gain, pack c.feedback1, pack c.feedback2⟩, 0, 0⟩ : ButterworthDownsampler.Section R)
  let packed : R := GatherScalars.gather (lanes := 4) DSP.Resynthesis.Runtime.quadUnisonBase
  focus State.unisonLog2Base (fun s unisonLog2Base => {s with unisonLog2Base}) (set (BinaryLog.log2 packed))
  focus State.rotation (fun s rotation => {s with rotation})
    (set (⟨⟨(QuadDelay.rotationSmoothing ⟨rate⟩).alpha, Vector.ofFn fun _ => 0⟩, by
      obtain ⟨a, hr⟩ := numeric.1
      exact ⟨a, QuadDelay.rotationFilter_zero a _ (QuadDelay.rotationSmoothing_alphaValid a rate hr)⟩⟩ : {s : QuadDelay.RotationFilter // QuadDelay.FilterCertified s}))
  focus State.processor (fun s processor => {s with processor}) do
    focus Configured.spec (fun s spec => {s with spec}) <|
      set (⟨⟨-1, ⟨Vector.ofFn (fun _ => 0), by
        obtain ⟨a, _⟩ := numeric.1
        exact QuadDelay.rotationFits_zero a⟩, 0, 0, 0.5, 0⟩⟩ : Tuning R)
    focus Configured.core (fun s core => {s with core}) do
      focus Core.grain (fun s grain => {s with grain}) <|
        set (⟨Vector.ofFn (fun _ => ⟨1, 1⟩), 0, 1, 0, 0.5⟩ : GrainTargets R)
      focus Core.heads (fun s heads => {s with heads})
        (set (⟨Vector.ofFn fun _ => 5⟩ : TapeHead.State))
      focus Core.headOutput (fun s headOutput => {s with headOutput}) <|
        set (⟨⟨Vector.ofFn (fun _ => 0), Vector.ofFn (fun _ => -1), Vector.ofFn (fun _ => 1)⟩, by
          obtain ⟨a⟩ := numeric.2
          intro i
          change FloatFits (((Vector.ofFn (fun _ : Fin 4 => (0 : Float))).get i * 262144).floor)
          rw [show (Vector.ofFn (fun _ : Fin 4 => (0 : Float))).get i = 0 from Vector.getElem_ofFn i.isLt]
          exact a.zeroAddress⟩ : {o : TapeHead.Output // TapeHead.Addressable o})
      focus Core.audio (fun s audio => {s with audio}) do
        focus QuadDelay.State.writer (fun s writer => {s with writer}) do
          modify fun w => {w with
            subSample := ⟨0, ratioPositive⟩, envelope := 0
            decimator := (ButterworthDownsampler.prepare8Float ((0.4 : Float32).toFloat / rate)).map
              (ButterworthDownsampler.Cascade.map makeSection)}
          focus QuadDelay.Writer.tape (fun w tape => {w with tape}) <|
            modify fun tape => {tape with
              firstSampleTime := ⟨input.emptyFirstSample.val, Or.inl input.emptyFirstSample.property⟩,
              latestSampleTime := ⟨input.emptyLatestSample.val, Or.inl input.emptyLatestSample.property⟩}
        focus QuadDelay.State.playback (fun s playback => {s with playback}) do
          focus GrainManager.Playback.ola (fun s ola => {s with ola}) <|
            focus OverlapAdd.Ring.index (fun s index => {s with index})
              (set (⟨0, olaPositive⟩ : Fin (frame + 2 * hop)))
          focus GrainManager.Playback.clock (fun s clock => {s with clock})
            (set (⟨0⟩ : GrainManager.Clock hop))
      focus Core.resynth (fun s resynth => {s with resynth})
        (DSP.Resynthesis.FrameRuntime.initOwnedFrame input.seed)

/-- The packed sample constructor zeroes the tape and OLA storage when the
native owner is constructed. Initialize only the writer and playback metadata. -/
def InitiallySilent (state : State R ratio frame hop) : Prop :=
  state.processor.core.audio.writer.tape.delayLine = Vector.ofFn (fun _ => 0) ∧
  state.processor.core.audio.playback.ola.buffer = Vector.ofFn (fun _ => 0)

def init4 (input : Startup) (state : State R 4 16384 4096) (startup : InitiallySilent state ∧
      (∃ a, QuadDelay.RotationSmoothingInputValid a 4) ∧ Nonempty TapeHead.Binary64Arithmetic) :
    PUnit × State R 4 16384 4096 :=
  (init input 4 startup.2 (by decide) (by decide)).run state

def init1 (input : Startup) (state : State R 1 4096 1024) (startup : InitiallySilent state ∧
      (∃ a, QuadDelay.RotationSmoothingInputValid a 1) ∧ Nonempty TapeHead.Binary64Arithmetic) :
    PUnit × State R 1 4096 1024 :=
  (init input 1 startup.2 (by decide) (by decide)).run state

end SmartGridOne.Delay
