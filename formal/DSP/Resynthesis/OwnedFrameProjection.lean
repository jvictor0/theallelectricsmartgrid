import DSP.Resynthesis.OwnedFrameWindowProof
import DSP.Resynthesis.FramePackedRefinement

namespace DSP.Resynthesis.FrameRuntime

open SpectrumStorage (Lane)

noncomputable section

/-- The column view of the same gates, initialized visit prefixes and
reverse lookups held by the owned renderer. -/
def graphColumns {P : Type} (rows : Lanes (GraphLane P)) : Graph P where
  size := rows.map GraphLane.size
  gates := rows.map fun row => row.gates.map (·.tag)
  lookup := rows.map fun row => row.lookup.map (·.index)
  bins := rows.map fun row => row.visits.map (·.bin.index)
  roots := rows.map fun row => row.visits.map (·.parent.index)
  deltas := rows.map fun row => row.visits.map (·.delta)
  small := rows.map fun row => row.visits.map (·.small)

private def zeroSpectrum : FourierStorage.Spectrum (Lanes ℝ) 4096 :=
  ⟨Vector.ofFn fun _ => Vector.ofFn fun _ => 0, Vector.ofFn fun _ => Vector.ofFn fun _ => 0⟩

private def zeroOutput : FourierStorage.Samples (Lanes ℝ) 16384 :=
  ⟨Vector.ofFn fun _ => Vector.ofFn fun _ => 0⟩

/-- The view used by the spectral proofs. Both analysis spectra are computed
from their captured windows. The owned frame need only retain one spectrum
at a time. Output-grid samples and cosine weights are handled separately. -/
def spectralViewWith {samples : Nat} [transform : FourierStorage.Transform (Lanes ℝ) 4096 samples]
    (controls : Lanes (Controls ℝ))
    (state : ExactOwnedFrame samples) : ExactFrame where
  previousTransform := ⟨state.transform.previous.samples,
    transform.forward state.transform.previous.samples, zeroSpectrum, zeroOutput⟩
  transform := ⟨state.transform.current.samples,
    transform.forward state.transform.current.samples, state.transform.synthesis.spectrum, zeroOutput⟩
  analysisMagnitude := state.analysisMagnitude
  previousMagnitude := state.previousMagnitude
  analysisPhase := state.analysisPhase
  previousPhase := state.previousPhase
  omega := state.omega
  synthesisMagnitude := state.synthesisMagnitude
  oscillatorPhase := state.oscillatorPhase
  graph := graphColumns state.graph
  rng := state.rng
  slew := state.slew
  queue := state.queue
  windowCosine := Vector.ofFn fun _ => 0
  controls := controls
  drive := Vector.ofFn fun _ => 0

def spectralView {samples : Nat} [NeZero samples] (controls : Lanes (Controls ℝ))
    (state : ExactOwnedFrame samples) : ExactFrame :=
  spectralViewWith (transform := exactOwnedTransform samples) controls state

def analysisViewWith [transform : FourierStorage.Transform (Lanes ℝ) 4096 16384]
    (controls : Lanes (Controls ℝ)) : StateM ExactFrame PUnit :=
  letI := exactFrameAccess
  let request : FrameStorage.RuntimeInput ℝ ℝ :=
    ⟨⟨.process, 4, 16384, 0, 0⟩, controls.map Controls.slewUp, 0, true, 0⟩
  FrameStorage.analyzeFrame id Nat.cast Nat.cast exactMath.phaseFloor 4 request.prepareLane

def analysisView (controls : Lanes (Controls ℝ)) : StateM ExactFrame PUnit :=
  letI := exactTransform
  analysisViewWith controls

def trackingView (draw : StateM Nat ℝ) : StateM ExactFrame PUnit :=
  letI := exactTransform
  SpectrumStorage.forLanes 4 (FrameStorage.trackLane (frame := exactFrameAccess)
    (graph := exactTraversal draw.run) id id 1024 true 0)

def synthesisView : StateM ExactFrame PUnit :=
  SpectrumStorage.synthesize (render := renderStorage exactSynthesisMath)
    id Nat.cast Nat.cast Real.sqrt 4 exactSynthesisMath

def runViews (draw : StateM Nat ℝ) (controls : Lanes (Controls ℝ)) (initial : ExactFrame) : ExactFrame :=
  (synthesisView.run ((trackingView draw).run ((analysisView controls).run initial).2).2).2

def ProjectsView {samples : Nat} [NeZero samples] (controls : Lanes (Controls ℝ))
    (owned : StateM (ExactOwnedFrame samples) PUnit) (view : StateM ExactFrame PUnit) : Prop :=
  ∀ state, spectralView controls (owned.run state).2 = (view.run (spectralView controls state)).2

def captureView {samples : Nat} (input : CaptureInput ℝ) (state : ExactOwnedFrame samples) :
    Bool × ExactOwnedFrame samples :=
  (resetUnavailable input.present).run {state with queue := ⟨Vector.ofFn fun _ => ⟨0, 0⟩, 0⟩}

end
end DSP.Resynthesis.FrameRuntime
