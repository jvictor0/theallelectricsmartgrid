import DSP.SmartGridOne.TuningArithmetic
import DSP.SpectralModel.DeepVocoder
import DSP.Filters.ButterworthDownsampler

namespace SmartGridOne.DeepVocoder

open DSP

open ParameterCurve

variable {R : Type} [UnitPhaseBounds R] [ParameterOrder R] [LaneOps R] [DelayMath R] [Mul R]
  [Sub R] [Div R] [IfLess R] [OfScientific R] [OfNat R 0] [OfNat R 1] [OfNat R 7] [OfNat R 8]

variable (R) in
structure TrackingRange where
  minimum : CertifiedSpec R Positive
  logRatio : R

variable (R) in
structure TrackingBand where
  range : CertifiedSpec (TrackingRange R) (fun c => ExpBounds c.minimum.val c.logRatio)
  cache : ExpCache range.val.minimum.val range.val.logRatio

structure TrackingParams (B : Type) where
  up : B
  down : B

variable (R) in
abbrev TrackingModule := TrackingParams (TrackingBand R)

variable (R) in
structure TrackingTarget where
  range : CertifiedSpec (TrackingRange R) (fun c => ExpBounds c.minimum.val c.logRatio)
  hops : ExpRange range.val.minimum.val range.val.logRatio

variable (R) in
abbrev TrackingSpec := TrackingParams (TrackingTarget R)

omit [OfNat R 7] [OfNat R 8] in
theorem TrackingTarget.positive [BinaryLog R] [TuningArithmetic R] (target : TrackingTarget R) :
    Positive target.hops.val :=
  expRange_positive target.range.val.minimum.property target.hops

private def TrackingBand.target (band : TrackingBand R) : TrackingTarget R :=
  ⟨band.range, band.cache.mapped⟩

private def startBand [IntervalLaws R] (minimum : CertifiedSpec R Positive) (rate : R) : TrackingBand R :=
  ⟨⟨⟨minimum, rate⟩, IntervalLaws.exponential minimum.val rate⟩, initialExp minimum.val rate⟩

private def tuneBand (knob : KnobValue R) : StateM (TrackingBand R) PUnit :=
  focusIndexed TrackingBand.range TrackingBand.cache (fun s cache => {s with cache}) fun range => do
    let _ ← updateExpWith range.val.minimum.val range.val.logRatio range.property knob
    pure ⟨⟩

def prepareTracking (encoders : Encoders R) : StateM (TrackingModule R) (TrackingSpec R) := do
  focus TrackingParams.up (fun s up => {s with up}) (tuneBand (encoders.getNormalized .deepVocoderSlewUp))
  focus TrackingParams.down (fun s down => {s with down}) (tuneBand (encoders.getNormalized .deepVocoderSlewDown))
  readState fun s => ⟨s.up.target, s.down.target⟩

structure VoiceFrame (R : Type := Float32) [UnitPhaseBounds R] where
  encoders : Encoders R
  trio : Trio

variable (R) in
structure VoiceCurves where
  threshold : ExpCache (0.001 : R) 7.643856189774725
  pitchPre : ExpCache (0.0625 : R) 7
  slopeDown : ExpCache (0.0625 : R) 8
  slopeUp : ExpCache (0.0625 : R) 8

variable (R) in
structure VoiceProof : Prop where
  thresholdBound : ExpBounds (0.001 : R) 7.643856189774725
  pitchBound : ExpBounds (0.0625 : R) 7
  slopeBound : ExpBounds (0.0625 : R) 8
  reverse : ∀ k : KnobValue R, UnitPhaseBounds.contains (1 - k.val)

variable (R) in
abbrev VoiceModule := {_curves : VoiceCurves R // VoiceProof R}

def startVoice [IntervalLaws R] : VoiceModule R :=
  ⟨⟨initialExp _ _, initialExp _ _, initialExp _ _, initialExp _ _⟩, IntervalLaws.exponential _ _,
    IntervalLaws.exponential _ _, IntervalLaws.exponential _ _, IntervalLaws.reverse⟩

variable (R) in
structure VoiceSpec where
  threshold : ExpRange (0.001 : R) 7.643856189774725
  pitchPre : ExpRange (0.0625 : R) 7
  slopeDown : ExpRange (0.0625 : R) 8
  slopeUp : ExpRange (0.0625 : R) 8

def prepareVoice (input : VoiceFrame R) : StateM (VoiceModule R) (VoiceSpec R) := fun slot =>
  let tune : StateM (VoiceCurves R) (VoiceSpec R) := do
    let knob (family : Trio → EncoderId) (normalized : ∀ i, ¬ (family i).isBipolar := by decide) :=
      input.encoders.getIndexed family input.trio normalized
    let up := knob .dvSlopeUp
    let _ ← focus VoiceCurves.threshold (fun s threshold => {s with threshold})
      (updateExpWith _ _ slot.property.thresholdBound (knob .dvGainThresh))
    let _ ← focus VoiceCurves.pitchPre (fun s pitchPre => {s with pitchPre})
      (updateExpWith _ _ slot.property.pitchBound (knob .dvRatio))
    let _ ← focus VoiceCurves.slopeDown (fun s slopeDown => {s with slopeDown})
      (updateExpWith _ _ slot.property.slopeBound (knob .dvSlopeDown))
    let _ ← focus VoiceCurves.slopeUp (fun s slopeUp => {s with slopeUp})
      (updateExpWith _ _ slot.property.slopeBound ⟨1 - up.val, slot.property.reverse up⟩)
    readState fun c => ⟨c.threshold.mapped, c.pitchPre.mapped, c.slopeDown.mapped, c.slopeUp.mapped⟩
  let (spec, next) := tune.run slot.val
  (spec, ⟨next, slot.property⟩)

open DSP.SpectralModel

structure NoteSignal where
  voice : DSP.SpectralModel.DeepVocoder.Voice
  enabled : Bool
  oversample : Float32

structure NoteInput where
  signal : NoteSignal
  controls : DSP.SpectralModel.DeepVocoder.Controls

structure AnalysisControls (R : Type := Float32) where
  budget : Nat
  attackHops : R
  decayHops : R

def analysisTiming (input : AnalysisControls R) : DSP.SpectralModel.DeepVocoder.Timing R :=
  let budget : Endpoint := if fits : input.budget < 257 then ⟨input.budget, fits⟩ else 256
  ⟨budget, input.attackHops, input.decayHops⟩

abbrev Decimator := ButterworthDownsampler.FourSections (ButterworthDownsampler.Section Float32)

private def bypass (sample : Float32) : StateM PUnit Float32 := pure sample

private def filter (sample : Float32) : StateM Decimator Float32 := do
  let result : ButterworthDownsampler.Sample Float32 ← StatefulProcessor.process (ButterworthDownsampler.Sample.mk sample)
  pure result.x

variable (R) in
structure VoiceSlot where
  curves : VoiceModule R
  pitchCenter : R
  pitchPost : CertifiedSpec R Positive

structure OwnedCapture (ratio : Nat) (D : Type) (R : Type := Float32) [UnitPhaseBounds R]
    [ParameterOrder R] [LaneOps R] [IfLess R] [DelayMath R] [Mul R] [Sub R] [OfScientific R] [OfNat R 0] [OfNat R 1] [OfNat R 7] [OfNat R 8] where
  baseFrequencies : Vector R 9
  stream : DSP.SpectralModel.DeepVocoder.OwnedStream ratio R
  decimator : D
  tracking : TrackingModule R
  voices : Vector (VoiceSlot R) 9
  enabled : Bool
  budget : Nat

structure Owner (ratio : Nat) (D : Type) (R : Type := Float32) [UnitPhaseBounds R]
    [ParameterOrder R] [LaneOps R] [IfLess R] [DelayMath R] [Mul R] [Sub R] [OfScientific R] [OfNat R 0] [OfNat R 1] [OfNat R 7] [OfNat R 8] where
  processor : OwnedCapture ratio D R

structure SampleInput where
  sample : Float32
  enabled : Bool
  window : BorrowedInput (Vector Float32 4096)
  kernel : BorrowedInput HannTable

def slotControls (slot : VoiceSlot R) : DSP.SpectralModel.DeepVocoder.Controls R :=
  let c := slot.curves.val
  ⟨c.threshold.mapped.val, c.slopeUp.mapped.val, c.slopeDown.mapped.val, c.pitchPre.mapped.val,
    slot.pitchCenter, slot.pitchPost.val⟩

private def captureOwnedWith {ratio : Nat} {D : Type}
    (decimate : Float32 → StateM D Float32) (input : SampleInput)
    (hop : StateM (OwnedCapture ratio D R) PUnit) : StateM (OwnedCapture ratio D R) PUnit := do
  modify fun s => {s with enabled := input.enabled}
  let filtered ← focus OwnedCapture.decimator (fun s decimator => {s with decimator}) (decimate input.sample)
  let ready ← focus OwnedCapture.stream (fun s stream => {s with stream}) <|
    focus DSP.SpectralModel.DeepVocoder.OwnedStream.capture (fun s capture => {s with capture})
      (captureHost ⟨filtered⟩)
  if ready then hop

def renderHop {ratio : Nat} {D : Type} [FourierStorage.Transform Float32 4096 4096]
    (alpha : R → Float32) (input : SampleInput) : StateM (OwnedCapture ratio D R) PUnit := do
  let hop ← DSP.readState fun s =>
    ⟨Vector.ofFn fun i => slotControls (s.voices.get i),
      analysisTiming ⟨s.budget, s.tracking.up.cache.mapped.val, s.tracking.down.cache.mapped.val⟩⟩
  focus OwnedCapture.stream (fun s stream => {s with stream})
    (DSP.SpectralModel.DeepVocoder.analyzeOwnedWith alpha input.window.value input.kernel.value hop)

def hop4 [FourierStorage.Transform Float32 4096 4096] (input : SampleInput) :
    StateM (OwnedCapture 4 Decimator) PUnit := renderHop DSP.SpectralModel.DeepVocoder.slewAlpha32 input

def hop1 [FourierStorage.Transform Float32 4096 4096] (input : SampleInput) :
    StateM (OwnedCapture 1 PUnit) PUnit := renderHop DSP.SpectralModel.DeepVocoder.slewAlpha32 input

instance [FourierStorage.Transform Float32 4096 4096] :
    StatefulProcessor (OwnedCapture 4 Decimator) SampleInput PUnit :=
  ⟨fun input => captureOwnedWith filter input (hop4 input)⟩

instance [FourierStorage.Transform Float32 4096 4096] :
    StatefulProcessor (OwnedCapture 1 PUnit) SampleInput PUnit :=
  ⟨fun input => captureOwnedWith bypass input (hop1 input)⟩

instance {ratio : Nat} {D : Type} : SetsCoefficients (OwnedCapture ratio D R) PUnit := ⟨fun _ => pure ()⟩

instance {ratio : Nat} {D : Type} : Module PUnit (Owner ratio D) SampleInput (OwnedCapture ratio D)
    PUnit SampleInput PUnit where
  Valid _ _ := True
  getProc := Owner.processor
  putProc s processor := {s with processor}
  procInput := id
  makeSpec _ _ _ := pure ⟨⟩

def owned4 [FourierStorage.Transform Float32 4096 4096] (input : SampleInput) :
    StateM (Owner 4 Decimator) PUnit := fun state => runModule PUnit.unit input trivial state

def owned1 [FourierStorage.Transform Float32 4096 4096] (input : SampleInput) :
    StateM (Owner 1 PUnit) PUnit := fun state => runModule PUnit.unit input trivial state

structure CaptureFrame (R : Type := Float32) [UnitPhaseBounds R] where
  encoders : Encoders R
  live : SampleInput

private def installBand (target : TrackingTarget R) : StateM (TrackingBand R) PUnit :=
  modify fun b => ⟨target.range, ⟨b.cache.previous, target.hops⟩⟩

instance {ratio : Nat} {D : Type} : SetsCoefficients (OwnedCapture ratio D R) (TrackingSpec R) where
  setCoefficients spec := focus OwnedCapture.tracking (fun s tracking => {s with tracking}) do
    focus TrackingParams.up (fun s up => {s with up}) (installBand spec.up)
    focus TrackingParams.down (fun s down => {s with down}) (installBand spec.down)

instance {ratio : Nat} {D : Type} : Module (Encoders R) (Owner ratio D R) SampleInput
    (OwnedCapture ratio D R) (TrackingSpec R) SampleInput PUnit where
  Valid _ _ := True
  getProc := Owner.processor
  putProc s processor := {s with processor}
  procInput := id
  makeSpec encoders _ _ :=
    focus Owner.processor (fun s processor => {s with processor}) <|
      focus OwnedCapture.tracking (fun s tracking => {s with tracking}) (prepareTracking encoders)

/-- The spectral tracker consumes binary32 smoothing coefficients. The module
retains its knob and pitch controls in R throughout capture and tracking. -/
def runCapture {ratio : Nat} {D : Type} [FourierStorage.Transform Float32 4096 4096]
    (decimate : Float32 → StateM D Float32) (hop : SampleInput → StateM (OwnedCapture ratio D R) PUnit)
    (input : CaptureFrame R) : StateM (Owner ratio D R) PUnit :=
  letI : StatefulProcessor (OwnedCapture ratio D R) SampleInput PUnit :=
    ⟨fun live => captureOwnedWith decimate live (hop live)⟩
  fun state => runModule input.encoders input.live trivial state

def capture4 [FourierStorage.Transform Float32 4096 4096] (input : CaptureFrame) :
    StateM (Owner 4 Decimator) PUnit := runCapture filter hop4 input

def capture1 [FourierStorage.Transform Float32 4096 4096] (input : CaptureFrame) :
    StateM (Owner 1 PUnit) PUnit := runCapture bypass hop1 input

structure PitchFrame (R : Type := Float32) [LaneOps R] [IfLess R] [OfNat R 0] [OfNat R 1] where
  voice : DSP.SpectralModel.DeepVocoder.Voice
  triggered : Bool
  noteRatio : R
  masterTune : R
  pitchPost : CertifiedSpec R Positive
  oversample : CertifiedSpec R Positive

structure PitchOutput (R : Type := Float32) where
  frequency : Option R
  accepted : Bool

abbrev SelectNote (R : Type) := DSP.SpectralModel.DeepVocoder.NoteInput R →
  StateM (DSP.SpectralModel.DeepVocoder.State vocoderStorage R) (Option R)

private def selectPitch {ratio : Nat} {D : Type} (select : SelectNote R) (input : PitchFrame R) :
    StateM (OwnedCapture ratio D R) (PitchOutput R) := do
  let (center, post) ← focus OwnedCapture.voices (fun s voices => {s with voices}) <| focusElement input.voice do
    if input.triggered then modify fun s => {s with pitchPost := input.pitchPost}
    let post ← DSP.readState (fun slot : VoiceSlot R => slot.pitchPost.val)
    let center := input.noteRatio * input.masterTune / post
    modify fun s => {s with pitchCenter := center}
    pure (center, post)
  let enabled ← DSP.readState OwnedCapture.enabled
  if input.triggered then
    let controls ← DSP.readState fun s => slotControls (s.voices.get input.voice)
    let result ← focus OwnedCapture.stream (fun s stream => {s with stream}) <|
      focus DSP.SpectralModel.DeepVocoder.OwnedStream.vocoder (fun s vocoder => {s with vocoder})
        (select ⟨input.voice, controls, enabled, input.oversample.val⟩)
    pure ⟨result, result.isSome⟩
  else
    pure ⟨if enabled then none else some (center * post), true⟩

def processPitch {ratio : Nat} {D : Type} (select : SelectNote R) (input : PitchFrame R) :
    StateM (OwnedCapture ratio D R) Bool := do
  let result ← selectPitch select input
  if let some frequency := result.frequency then
    focus OwnedCapture.baseFrequencies (fun s baseFrequencies => {s with baseFrequencies}) <|
      focusElement input.voice (set frequency)
  pure result.accepted

variable (R) in
structure PitchSpec where
  voice : DSP.SpectralModel.DeepVocoder.Voice
  controls : VoiceSpec R

private def installVoice (spec : VoiceSpec R) : StateM (VoiceModule R) PUnit := fun s =>
  let apply : StateM (VoiceCurves R) PUnit := do
    focus VoiceCurves.threshold (fun c threshold => {c with threshold}) (modify fun c => {c with mapped := spec.threshold})
    focus VoiceCurves.pitchPre (fun c pitchPre => {c with pitchPre}) (modify fun c => {c with mapped := spec.pitchPre})
    focus VoiceCurves.slopeDown (fun c slopeDown => {c with slopeDown}) (modify fun c => {c with mapped := spec.slopeDown})
    focus VoiceCurves.slopeUp (fun c slopeUp => {c with slopeUp}) (modify fun c => {c with mapped := spec.slopeUp})
  let installed := apply.run s.val
  (installed.1, ⟨installed.2, s.property⟩)

instance {ratio : Nat} {D : Type} : SetsCoefficients (OwnedCapture ratio D R) (PitchSpec R) where
  setCoefficients spec :=
    focus OwnedCapture.voices (fun s voices => {s with voices}) <|
      focusElement spec.voice <| focus VoiceSlot.curves (fun s curves => {s with curves}) (installVoice spec.controls)

instance {ratio : Nat} {D : Type} : Module (Encoders R) (Owner ratio D R) (PitchFrame R) (OwnedCapture ratio D R)
    (PitchSpec R) (PitchFrame R) Bool where
  Valid _ _ := True
  getProc := Owner.processor
  putProc s processor := {s with processor}
  procInput := id
  makeSpec encoders input _ := do
    let trio : Trio := ⟨Codegen.Index.divNat input.voice.val 3 (by decide), by
      unfold Codegen.Index.divNat; have := input.voice.isLt; omega⟩
    let controls ← focus Owner.processor (fun s processor => {s with processor}) <|
      focus OwnedCapture.voices (fun s voices => {s with voices}) <|
        focusElement input.voice <| focus VoiceSlot.curves (fun s curves => {s with curves})
          (prepareVoice ⟨encoders, trio⟩)
    pure ⟨input.voice, controls⟩

structure NoteFrame (R : Type := Float32) [LaneOps R] [IfLess R] [OfNat R 0] [OfNat R 1] [UnitPhaseBounds R] where
  encoders : Encoders R
  live : PitchFrame R

/-- The host and the exact interpretation run the same note module. Only the
interpretation of FFT atom observations and scalar power varies. -/
def runPitch {ratio : Nat} {D : Type} [LT R] [DecidableLT R]
    (toR : Float32 → R) (cutoff : DSP.SpectralModel.DeepVocoder.ThresholdInput R → R) (input : NoteFrame R) : StateM (Owner ratio D R) Bool :=
  letI : StatefulProcessor (OwnedCapture ratio D R) (PitchFrame R) Bool :=
    ⟨processPitch (DSP.SpectralModel.DeepVocoder.selectNoteWith toR cutoff)⟩
  fun state => runModule input.encoders input.live trivial state

def pitch4 (input : NoteFrame) : StateM (Owner 4 Decimator) Bool :=
  runPitch id DSP.SpectralModel.DeepVocoder.threshold32 input

def pitch1 (input : NoteFrame) : StateM (Owner 1 PUnit) Bool :=
  runPitch id DSP.SpectralModel.DeepVocoder.threshold32 input

variable (R) in
structure Startup where
  attackMinimumHops : CertifiedSpec R Positive
  decayMinimumHops : CertifiedSpec R Positive
  initialFrequency : R

private def initState {ratio : Nat} {D : Type} [IntervalLaws R] [BinaryLog R] [TuningArithmetic R] (input : Startup R) (positive : 0 < ratio) :
    StateM (Owner ratio D R) PUnit :=
  focus Owner.processor (fun s processor => {s with processor}) do
    modify fun s => {s with
      enabled := false
      budget := 64
      tracking := ⟨startBand input.attackMinimumHops 6.643856189774725, startBand input.decayMinimumHops 6.906890595608519⟩,
      baseFrequencies := Vector.ofFn fun _ => input.initialFrequency,
      voices := Vector.ofFn fun _ =>
        ⟨startVoice, 0, ⟨1, TuningArithmetic.onePos⟩⟩}
    focus OwnedCapture.stream (fun s stream => {s with stream}) do
      focus DSP.SpectralModel.DeepVocoder.OwnedStream.capture (fun s capture => {s with capture}) <|
        set (⟨⟨0, ⟨0, positive⟩⟩, Vector.ofFn fun _ => 0⟩ : Capture ratio)
      focus DSP.SpectralModel.DeepVocoder.OwnedStream.vocoder (fun s vocoder => {s with vocoder}) do
        modify fun s => {s with voices := Vector.ofFn fun _ => ⟨⟨0, 1, 1, 1, 0, 1⟩, 256⟩}
        focus DSP.SpectralModel.DeepVocoder.State.tracker (fun s tracker => {s with tracker}) <|
          focus VocoderModel.model (fun s model => {s with model}) <|
            modify fun s => {s with count := 0}

def init4 {P R : Type} [GatherScalars 1 P R] [UnitPhaseBounds R] [ParameterOrder R] [LaneOps R] [IfLess R] [DelayMath R]
    [Mul R] [Sub R] [Div R] [OfScientific R] [OfNat R 0] [OfNat R 1] [OfNat R 7] [OfNat R 8] [IntervalLaws R] [BinaryLog R] [TuningArithmetic R] (input : Startup R) : StateM (Owner 4 Decimator R) PUnit := do
  initState input (by decide)
  focus Owner.processor (fun s processor => {s with processor}) <|
    focus OwnedCapture.decimator (fun s decimator => {s with decimator}) <|
      set (ButterworthDownsampler.start8Float32 0.1)

def init1 {P R : Type} [GatherScalars 1 P R] [UnitPhaseBounds R] [ParameterOrder R] [LaneOps R] [IfLess R] [DelayMath R]
    [Mul R] [Sub R] [Div R] [OfScientific R] [OfNat R 0] [OfNat R 1] [OfNat R 7] [OfNat R 8] [IntervalLaws R] [BinaryLog R] [TuningArithmetic R] (input : Startup R) : StateM (Owner 1 PUnit R) PUnit := initState input (by decide)

structure PreparedSample where
  signal : SampleInput
  controls : BorrowedInput (Vector DSP.SpectralModel.DeepVocoder.Controls 9)
  tracking : AnalysisControls

private def preparedHop {ratio : Nat} {D : Type} [FourierStorage.Transform Float32 4096 4096]
    (input : PreparedSample) : StateM (OwnedCapture ratio D) PUnit :=
  focus OwnedCapture.stream (fun s stream => {s with stream}) <|
    DSP.SpectralModel.DeepVocoder.analyzeOwned input.signal.window.value input.signal.kernel.value
      ⟨Vector.ofFn input.controls.value.get, analysisTiming input.tracking⟩

def preparedHop4 [FourierStorage.Transform Float32 4096 4096] (input : PreparedSample) :
    StateM (OwnedCapture 4 Decimator) PUnit := preparedHop input

def preparedHop1 [FourierStorage.Transform Float32 4096 4096] (input : PreparedSample) :
    StateM (OwnedCapture 1 PUnit) PUnit := preparedHop input

instance [FourierStorage.Transform Float32 4096 4096] :
    StatefulProcessor (OwnedCapture 4 Decimator) PreparedSample PUnit :=
  ⟨fun input => captureOwnedWith filter input.signal (preparedHop4 input)⟩

instance [FourierStorage.Transform Float32 4096 4096] :
    StatefulProcessor (OwnedCapture 1 PUnit) PreparedSample PUnit :=
  ⟨fun input => captureOwnedWith bypass input.signal (preparedHop1 input)⟩

instance {ratio : Nat} {D : Type} : Module PUnit (Owner ratio D) PreparedSample (OwnedCapture ratio D)
    PUnit PreparedSample PUnit where
  Valid _ _ := True
  getProc := Owner.processor
  putProc s processor := {s with processor}
  procInput := id
  makeSpec _ _ _ := pure ⟨⟩

def prepared4 [FourierStorage.Transform Float32 4096 4096] (input : PreparedSample) :
    StateM (Owner 4 Decimator) PUnit := fun state => runModule PUnit.unit input trivial state

def prepared1 [FourierStorage.Transform Float32 4096 4096] (input : PreparedSample) :
    StateM (Owner 1 PUnit) PUnit := fun state => runModule PUnit.unit input trivial state

private def preparedNote {ratio : Nat} {D : Type} (input : NoteInput) :
    StateM (OwnedCapture ratio D) (Option Float32) :=
  focus OwnedCapture.stream (fun s stream => {s with stream}) <|
    focus DSP.SpectralModel.DeepVocoder.OwnedStream.vocoder (fun s vocoder => {s with vocoder})
      (DSP.SpectralModel.DeepVocoder.selectNote ⟨input.signal.voice, input.controls,
        input.signal.enabled, input.signal.oversample⟩)

instance {ratio : Nat} {D : Type} : StatefulProcessor (OwnedCapture ratio D) NoteInput (Option Float32) :=
  ⟨preparedNote⟩

instance {ratio : Nat} {D : Type} : Module PUnit (Owner ratio D) NoteInput (OwnedCapture ratio D)
    PUnit NoteInput (Option Float32) where
  Valid _ _ := True
  getProc := Owner.processor
  putProc s processor := {s with processor}
  procInput := id
  makeSpec _ _ _ := pure ⟨⟩

def note4 (input : NoteInput) : StateM (Owner 4 Decimator) (Option Float32) :=
  fun state => runModule PUnit.unit input trivial state

def note1 (input : NoteInput) : StateM (Owner 1 PUnit) (Option Float32) :=
  fun state => runModule PUnit.unit input trivial state

end SmartGridOne.DeepVocoder
