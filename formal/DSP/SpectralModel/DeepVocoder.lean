import DSP.SpectralModel.Streaming

namespace DSP.SpectralModel.DeepVocoder

abbrev Voice := Fin 9

structure Controls (R : Type := Float32) where
  gainThreshold : R
  slopeUp : R
  slopeDown : R
  pitchPre : R
  pitchCenter : R
  pitchPost : R

structure VoiceState (R : Type := Float32) where
  controls : Controls R
  atomIndex : Endpoint

structure State (layout : ModelLayout := modelView) (R : Type := Float32) where
  tracker : VocoderModel layout
  voices : Vector (VoiceState R) 9

structure ThresholdInput (R : Type := Float32) where
  center : R
  frequency : R
  slopeUp : R
  slopeDown : R
  gain : R

def threshold {R : Type} [Div R] [Mul R] [LT R] [DecidableLT R] [Max R]
    (power : R → R → R) (input : ThresholdInput R) : R :=
  let up := input.frequency / input.center
  let down := input.center / input.frequency
  let ratio := max up down
  let slope := if down < up then input.slopeUp else input.slopeDown
  input.gain * power ratio slope

def threshold32 (input : ThresholdInput Float32) : Float32 := threshold pow32 input

structure NoteInput (R : Type := Float32) where
  voice : Voice
  controls : Controls R
  enabled : Bool
  oversample : R

variable {layout : ModelLayout}

section Selection
variable {R : Type} [OfNat R 0] [Mul R] [Div R] [LT R] [DecidableLT R]

private def selectAtom (toR : Float32 → R) (cutoff : ThresholdInput R → R)
    (controls : Controls R) (oversample : R) : StateM (State layout R) Endpoint := do
  let center := controls.pitchCenter * controls.pitchPre
  let count ← DSP.readState fun state => state.tracker.model.count
  let best ← Fin.foldlM count.val (fun (best : Endpoint × R) i => do
    have bound := i.isLt
    let atom ← DSP.readState fun state => state.tracker.model.atoms.entries.get ⟨i.val, by omega⟩
    let omega := toR atom.frequency / oversample
    let minimum := cutoff ⟨center, omega, controls.slopeUp, controls.slopeDown, controls.gainThreshold⟩
    let magnitude := toR atom.magnitude
    let score := magnitude / minimum
    pure (if !(magnitude < minimum) && best.2 < score then (⟨i.val, by omega⟩, score) else best))
    (256, 0)
  pure best.1

/-- FFT atom observations enter the note selector through a scalar interpretation.
The live binary32 interpretation is the identity. -/
def selectNoteWith (toR : Float32 → R) (cutoff : ThresholdInput R → R) (input : NoteInput R) :
    StateM (State layout R) (Option R) := do
  let chosen ← if input.enabled && 0 < input.controls.pitchCenter then
    selectAtom toR cutoff input.controls input.oversample else pure (256 : Endpoint)
  modify fun state => { state with voices := state.voices.set input.voice ⟨input.controls, chosen⟩ }
  if !input.enabled then
    pure (some (input.controls.pitchCenter * input.controls.pitchPost))
  else if present : chosen.val < 256 then
    let atom ← DSP.readState fun state => state.tracker.model.atoms.entries.get ⟨chosen.val, by omega⟩
    pure (some (toR atom.frequency / input.oversample * input.controls.pitchPost))
  else pure none

end Selection

def selectNote (input : NoteInput) : StateM (State layout) (Option Float32) :=
  selectNoteWith id threshold32 input

def note (input : NoteInput) : StateM State (Option Float32) := selectNote input

private def updateVoices {R : Type} (controls : Vector (Controls R) 9) : StateM (State layout R) PUnit :=
  Fin.foldlM 9 (fun _ voice => do
    let old ← DSP.readState fun state => (state.voices.get voice).atomIndex
    let next ← if live : old.val < 256 then
      DSP.focus State.tracker (fun s tracker => {s with tracker}) <|
        DSP.focus VocoderModel.previousToCurrent (fun s previousToCurrent => {s with previousToCurrent}) <|
          DSP.readState fun table => table.get ⟨old.val, live⟩
      else pure 256
    modify fun state => { state with voices := state.voices.set voice ⟨controls.get voice, next⟩ }) PUnit.unit

structure Timing (R : Type := Float32) where
  budget : Endpoint
  attackHops : R
  decayHops : R

def slewAlpha {R : Type} [Widening R] [Min (WideType R)] [OfNat (WideType R) 1]
    [OfNat (WideType R) 2] [OfScientific (WideType R)] [Mul (WideType R)] [Div (WideType R)]
    [Neg (WideType R)] [Sub (WideType R)] (exp : WideType R → WideType R) (hops : R) : R :=
  let omega := min (2 * 3.141592653589793 * 0.499) (1 / Widening.widen hops)
  Widening.narrow (1 - exp (-omega))

set_option allowUnsafeReducibility true in
attribute [local reducible] Widening.Wide

def slewAlpha32 := slewAlpha (R := Float32) Float.exp

private def trackingControlsWith {R : Type} (alpha : R → Float32) (input : Timing R) : VocoderTrackingInput :=
  ⟨input.budget, alpha input.attackHops, alpha input.decayHops⟩

private def trackingControls := trackingControlsWith slewAlpha32

structure HopInput (R : Type := Float32) where
  controls : Vector (Controls R) 9
  tracking : Timing R

def track (input : HopInput) : StateM State PUnit := do
  let tracking := trackingControls input.tracking
  DSP.focus State.tracker (fun state tracker => { state with tracker }) (trackVocoder tracking)
  updateVoices input.controls

structure Stream (ratio : Nat) where
  capture : Capture ratio
  hann : Vector Float32 4096
  vocoder : State

structure OwnedStream (ratio : Nat) (R : Type := Float32) where
  capture : Capture ratio
  vocoder : State vocoderStorage R

private def trackOwnedFrame {R : Type} (controls : Vector (Controls R) 9) (tracking : VocoderTrackingInput) :
    StateM (State vocoderStorage R) PUnit := do
  DSP.focus State.tracker (fun s tracker => {s with tracker}) <|
    DSP.focus VocoderModel.model (fun s model => {s with model}) (trackVocoderAtoms tracking)
  Codegen.Scratch.withVector (fun s => s.tracker.previousToCurrent)
    (fun s positions => {s with tracker.previousToCurrent := positions}) (fun _ => 256) do
    DSP.focus State.tracker (fun s tracker => {s with tracker}) remapVocoderAtoms
    updateVoices controls

def trackOwned (input : HopInput) : StateM (State vocoderStorage) PUnit :=
  trackOwnedFrame input.controls (trackingControls input.tracking)

def analyze {ratio : Nat} [FourierStorage.Transform Float32 4096 4096]
    (input : HopInput) : StateM (Stream ratio) PUnit := do
  let tracking := trackingControls input.tracking
  writeWindow (← get).capture.clock.hostIndex
    (fun state index sample => state.capture.history.get index * state.hann.get sample)
    fun sample value => modify fun state =>
      let model := state.vocoder.tracker.model
      let transform := model.extraction.transform
      let input := { transform.input with table := transform.input.table.set sample value }
      let extraction := { model.extraction with transform := { transform with input } }
      let tracker := { state.vocoder.tracker with model := { model with extraction } }
      { state with vocoder := { state.vocoder with tracker } }
  DSP.focus Stream.vocoder (fun state vocoder => { state with vocoder }) do
    DSP.focus State.tracker (fun state tracker => { state with tracker }) do
      DSP.focus VocoderModel.model (fun state model => { state with model }) <|
        DSP.focus Model.extraction (fun state extraction => { state with extraction }) <|
          DSP.focus Extraction.transform (fun state transform => { state with transform }) FourierStorage.fft
      analyzeVocoder ⟨⟨1e-4⟩, tracking⟩
    updateVoices input.controls

def analyzeOwnedWith {R : Type} {ratio : Nat} [FourierStorage.Transform Float32 4096 4096]
    (alpha : R → Float32) (window : Vector Float32 4096) (kernel : HannTable) (input : HopInput R) :
    StateM (OwnedStream ratio R) PUnit := do
  let tracking := trackingControlsWith alpha input.tracking
  let start ← DSP.readState fun state => state.capture.clock.hostIndex
  writeWindow start (fun state index sample => state.capture.history.get index * window.get sample)
    fun sample value => DSP.focus OwnedStream.vocoder (fun s vocoder => {s with vocoder}) <|
      DSP.focus State.tracker (fun s tracker => {s with tracker}) <|
        DSP.focus VocoderModel.model (fun s model => {s with model}) <|
          DSP.focus Model.extraction (fun s extraction => {s with extraction}) <|
            DSP.focus Extraction.transform (fun s transform => {s with transform}) <|
              DSP.focus FourierStorage.Forward.input (fun s input => {s with input})
                (FourierStorage.OwnedSamples.put sample value)
  DSP.focus OwnedStream.vocoder (fun s vocoder => {s with vocoder}) do
    DSP.focus State.tracker (fun s tracker => {s with tracker}) <|
      DSP.focus VocoderModel.model (fun s model => {s with model}) <|
        DSP.focus Model.extraction (fun s extraction => {s with extraction}) do
          DSP.focus Extraction.transform (fun s transform => {s with transform}) FourierStorage.forward
          extractWith ownedBins (fun _ => kernel) ⟨1e-4⟩
    trackOwnedFrame input.controls tracking

def analyzeOwned {ratio : Nat} [FourierStorage.Transform Float32 4096 4096]
    (window : Vector Float32 4096) (kernel : HannTable) (input : HopInput) : StateM (OwnedStream ratio) PUnit :=
  analyzeOwnedWith slewAlpha32 window kernel input

instance {ratio : Nat} [FourierStorage.Transform Float32 4096 4096] :
    StatefulProcessor (Stream ratio) HopInput PUnit := ⟨analyze⟩

def analyze4 {_ : Type} [FourierStorage.Transform Float32 4096 4096]
    (input : HopInput) : StateM (Stream 4) PUnit :=
  StatefulProcessor.process input

def analyze1 {_ : Type} [FourierStorage.Transform Float32 4096 4096]
    (input : HopInput) : StateM (Stream 1) PUnit :=
  StatefulProcessor.process input

end DSP.SpectralModel.DeepVocoder
