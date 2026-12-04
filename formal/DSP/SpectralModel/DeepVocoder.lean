import DSP.SpectralModel.Streaming

namespace DSP.SpectralModel.DeepVocoder

abbrev Voice := Fin 9

structure Controls where
  gainThreshold : Float32
  slopeUp : Float32
  slopeDown : Float32
  pitchPre : Float32
  pitchCenter : Float32
  pitchPost : Float32

structure VoiceState where
  controls : Controls
  atomIndex : Endpoint

structure State where
  tracker : VocoderModel
  voices : Vector VoiceState 9

structure ThresholdInput where
  center : Float32
  frequency : Float32
  slopeUp : Float32
  slopeDown : Float32
  gain : Float32

def threshold (input : ThresholdInput) : Float32 :=
  let up := input.frequency / input.center
  let down := input.center / input.frequency
  let ratio := max up down
  let slope := if down < up then input.slopeUp else input.slopeDown
  input.gain * pow32 ratio slope

def threshold32 := threshold

structure NoteInput where
  voice : Voice
  controls : Controls
  enabled : Bool
  oversample : Float32

private def selectAtom (controls : Controls) (oversample : Float32) : StateM State Endpoint := do
  let center := controls.pitchCenter * controls.pitchPre
  let count := (← get).tracker.model.count
  let best ← Fin.foldlM count.val (fun (best : Endpoint × Float32) i => do
    have bound := i.isLt
    let atom := (← get).tracker.model.atoms.entries.get ⟨i.val, by omega⟩
    let omega := atom.frequency / oversample
    let minimum := threshold ⟨center, omega, controls.slopeUp, controls.slopeDown, controls.gainThreshold⟩
    let score := atom.magnitude / minimum
    pure (if !(atom.magnitude < minimum) && best.2 < score then (⟨i.val, by omega⟩, score) else best))
    (256, 0)
  pure best.1

def note (input : NoteInput) : StateM State (Option Float32) := do
  let chosen ← if input.enabled && 0 < input.controls.pitchCenter then
    selectAtom input.controls input.oversample else pure (256 : Endpoint)
  modify fun state => { state with voices := state.voices.set input.voice ⟨input.controls, chosen⟩ }
  if !input.enabled then
    pure (some (input.controls.pitchCenter * input.controls.pitchPost))
  else if present : chosen.val < 256 then
    let atom := (← get).tracker.model.atoms.entries.get ⟨chosen.val, by omega⟩
    pure (some (atom.frequency / input.oversample * input.controls.pitchPost))
  else pure none

private def updateVoices (controls : Vector Controls 9) : StateM State PUnit :=
  Fin.foldlM 9 (fun _ voice => do
    let state ← get
    let old := (state.voices.get voice).atomIndex
    let next := if live : old.val < 256 then state.tracker.previousToCurrent.get ⟨old.val, live⟩ else 256
    modify fun state => { state with voices := state.voices.set voice ⟨controls.get voice, next⟩ }) PUnit.unit

structure Timing where
  budget : Endpoint
  attackHops : Float32
  decayHops : Float32

private def slewAlpha (hops : Float32) : Float32 :=
  let omega := min (2 * 3.141592653589793 * 0.499) (1 / hops.toFloat)
  (1 - Float.exp (-omega)).toFloat32

private def trackingControls (input : Timing) : VocoderTrackingInput :=
  ⟨input.budget, slewAlpha input.attackHops, slewAlpha input.decayHops⟩

structure HopInput where
  controls : Vector Controls 9
  tracking : Timing

def track (input : HopInput) : StateM State PUnit := do
  let tracking := trackingControls input.tracking
  DSP.focus State.tracker (fun state tracker => { state with tracker }) (trackVocoder tracking)
  updateVoices input.controls

structure Stream (ratio : Nat) where
  capture : Capture ratio
  hann : Vector Float32 4096
  vocoder : State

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

instance {ratio : Nat} [FourierStorage.Transform Float32 4096 4096] :
    StatefulProcessor (Stream ratio) HopInput PUnit := ⟨analyze⟩

def analyze4 {_ : Type} [FourierStorage.Transform Float32 4096 4096]
    (input : HopInput) : StateM (Stream 4) PUnit :=
  StatefulProcessor.process input

def analyze1 {_ : Type} [FourierStorage.Transform Float32 4096 4096]
    (input : HopInput) : StateM (Stream 1) PUnit :=
  StatefulProcessor.process input

end DSP.SpectralModel.DeepVocoder
