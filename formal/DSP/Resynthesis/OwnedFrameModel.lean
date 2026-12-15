import DSP.Resynthesis.OwnedFrameCaptureProjection

namespace DSP.Resynthesis.FrameRuntime

open SpectrumStorage (Lane Bin)

set_option maxHeartbeats 20000

noncomputable section

local instance : FourierStorage.Transform (Lanes ℝ) 4096 16384 := exactTransform

attribute [local irreducible] FrameStorage.analyzeFrame FrameStorage.trackLane
  SpectrumStorage.synthesize exactTransform exactInverse DSP.Resynthesis.ifft

abbrev ExactScene := FrameStorage.Scene ℝ ℝ

def sceneFor (draw : StateM Nat ℝ) (graphs : Lane → PVDRGraph ℝ 4096) (frame : ExactFrame) : ExactScene :=
  packedScene draw graphs exactInverse false frame

def sceneAnalysis (controls : Lanes (Controls ℝ)) : StateM ExactScene PUnit :=
  let request : FrameStorage.RuntimeInput ℝ ℝ := ⟨⟨.process, 4, 16384, 0, 0⟩, controls.map Controls.slewUp, 0, true, 0⟩
  FrameStorage.analyzeFrame id Nat.cast Nat.cast exactMath.phaseFloor 4 request.prepareLane

/-- Each lane starts with the empty scratch heap left by the previous lane. -/
def sceneTracking : StateM ExactScene PUnit :=
  SpectrumStorage.forLanes 4 fun lane => do
    FrameStorage.trackLane id id 1024 true 0 lane
    modify fun state => {state with traversal := none}

def sceneSynthesis : StateM ExactScene PUnit := fun state =>
  let action : StateM (SpectrumStorage.Scene ℝ ℝ) PUnit :=
    SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt 4
  let (done, spectrum) := action.run state.spectrum
  (done, {state with spectrum})

private structure TrackingMatches (draw : StateM Nat ℝ) (frame : ExactFrame) (model : ExactScene) : Prop where
  scene : sceneFor draw model.spectrum.graph frame = model
  graphs : ∀ lane, GraphMatches frame.graph lane (model.spectrum.graph lane)
  empty : frame.queue.size.val = 0

private theorem trackingLane_related (draw : StateM Nat ℝ) (lane : Lane) :
    letI := exactFrameAccess
    letI := exactTraversal draw.run
    let trackView := (FrameStorage.trackLane id id (1024 : ℝ) true 0 lane : StateM ExactFrame PUnit)
    let trackModel := (FrameStorage.trackLane id id (1024 : ℝ) true 0 lane : StateM ExactScene PUnit)
    RelatedRun (TrackingMatches draw) trackView (do
      trackModel
      modify fun state => {state with traversal := none}) := by
  letI := exactFrameAccess
  letI := exactTraversal draw.run
  dsimp only
  intro frame model relation
  let graphs := model.spectrum.graph
  let given := sceneFor draw graphs frame
  have entry : given = model := relation.scene
  let trackView := (FrameStorage.trackLane id id (1024 : ℝ) true 0 lane : StateM ExactFrame PUnit)
  let trackModel := (FrameStorage.trackLane id id (1024 : ℝ) true 0 lane : StateM ExactScene PUnit)
  let packed := (trackView.run frame).2
  let computed := (trackModel.run given).2
  have one : {sceneFor draw computed.spectrum.graph packed with traversal := computed.traversal} = computed ∧
      (∀ other, GraphMatches packed.graph other (computed.spectrum.graph other)) ∧ packed.queue.size.val = 0 :=
    packedTrack_projects draw graphs exactInverse frame lane true 0 relation.empty
    (fun other _ => relation.graphs other)
  have cleaned : TrackingMatches draw packed {computed with traversal := none} :=
    ⟨congrArg (fun after : ExactScene => {after with traversal := none}) one.1, one.2.1, one.2.2⟩
  refine ⟨Subsingleton.elim _ _, ?_⟩
  have final := congrArg (fun before => {(trackModel.run before).2 with traversal := none}) entry
  change TrackingMatches draw packed {(trackModel.run model).2 with traversal := none}
  exact final ▸ cleaned

private theorem trackingViews_related (draw : StateM Nat ℝ) :
    RelatedRun (TrackingMatches draw) (trackingView draw) sceneTracking := by
  unfold trackingView sceneTracking SpectrumStorage.forLanes
  exact RelatedRun.finFold (fun _ index => trackingLane_related draw ⟨index.val, index.isLt⟩) _

private theorem analyzedView_related (draw : StateM Nat ℝ) (initial : ExactFrame)
    (graphs : Lane → PVDRGraph ℝ 4096) (controls : Lanes (Controls ℝ))
    (agreement : ∀ lane, GraphMatches initial.graph lane (graphs lane)) (empty : initial.queue.size.val = 0) :
    TrackingMatches draw ((analysisView controls).run initial).2
      ((sceneAnalysis controls).run (sceneFor draw graphs initial)).2 := by
  let request : FrameStorage.RuntimeInput ℝ ℝ :=
    ⟨⟨.process, 4, 16384, 0, 0⟩, controls.map Controls.slewUp, 0, true, 0⟩
  let analyzed := ((analysisView controls).run initial).2
  let model := ((sceneAnalysis controls).run (sceneFor draw graphs initial)).2
  have step : (((analysisView controls).run initial).1, sceneFor draw graphs analyzed) =
      (sceneAnalysis controls).run (sceneFor draw graphs initial) :=
    packedAnalysis_projects draw graphs exactInverse request initial
  have view : sceneFor draw graphs analyzed = model := congrArg Prod.snd step
  have kept : analyzed.graph = initial.graph ∧ analyzed.queue = initial.queue :=
    packedAnalysis_graph_queue request initial
  have unchanged : model.spectrum.graph = graphs :=
    (congrArg (fun s : ExactScene => s.spectrum.graph) view).symm
  change TrackingMatches draw analyzed model
  refine ⟨?_, ?_, (congrArg (fun q => q.size.val) kept.2).trans empty⟩
  · exact (congrArg (fun g => sceneFor draw g analyzed) unchanged).trans view
  · intro lane
    have keptGraph : GraphMatches analyzed.graph lane (graphs lane) := kept.1.symm ▸ agreement lane
    exact unchanged.symm ▸ keptGraph

def spectralModel (draw : StateM Nat ℝ) (graphs : Lane → PVDRGraph ℝ 4096)
    (controls : Lanes (Controls ℝ)) (initial : ExactFrame) : ExactScene :=
  let analyzed := ((sceneAnalysis controls).run (sceneFor draw graphs initial)).2
  let tracked := (sceneTracking.run analyzed).2
  (sceneSynthesis.run tracked).2

private theorem synthesisView_preservesRng (state : ExactFrame) :
    (synthesisView.run state).2.rng = state.rng := by
  have preserved := packedSynthesis_preserves state 4
  have rng := congrArg (fun frame : ExactFrame => frame.rng) preserved
  exact rng

private theorem synthesisView_related (draw : StateM Nat ℝ) (tracked : ExactFrame) (modelTracked : ExactScene)
    (track : TrackingMatches draw tracked modelTracked) :
    let output := (synthesisView.run tracked).2
    let model := (sceneSynthesis.run modelTracked).2
    SpectrumMatches output model.spectrum ∧ OutputDCZero output ∧ output.rng = model.rng := by
  have spectrum : SpectrumMatches tracked modelTracked.spectrum :=
    ⟨congrArg FrameStorage.Scene.spectrum track.scene, track.graphs⟩
  have output := packedSynthesis_related 4 tracked modelTracked.spectrum spectrum
  have modelRng : (sceneSynthesis.run modelTracked).2.rng = modelTracked.rng := rfl
  have result := (synthesisView_preservesRng tracked).trans
    ((congrArg (fun scene : ExactScene => scene.rng) track.scene).trans modelRng.symm)
  exact ⟨output.1, output.2, result⟩

/-- The exact legacy views implement the mathematical analysis, four lane
traversals and synthesis, including the retained graphs, phases and RNG. -/
theorem spectralViews_refine (draw : StateM Nat ℝ) (initial : ExactFrame)
    (graphs : Lane → PVDRGraph ℝ 4096) (controls : Lanes (Controls ℝ))
    (agreement : ∀ lane, GraphMatches initial.graph lane (graphs lane)) (empty : initial.queue.size.val = 0) :
    let analyzed := ((analysisView controls).run initial).2
    let tracked := ((trackingView draw).run analyzed).2
    let output := (synthesisView.run tracked).2
    let model := spectralModel draw graphs controls initial
    SpectrumMatches output model.spectrum ∧ OutputDCZero output ∧ output.rng = model.rng := by
  let analyzed := ((analysisView controls).run initial).2
  let modelAnalyzed := ((sceneAnalysis controls).run (sceneFor draw graphs initial)).2
  let tracked := ((trackingView draw).run analyzed).2
  let modelTracked := (sceneTracking.run modelAnalyzed).2
  have track : TrackingMatches draw tracked modelTracked :=
    (trackingViews_related draw analyzed modelAnalyzed
      (analyzedView_related draw initial graphs controls agreement empty)).2
  exact synthesisView_related draw tracked modelTracked track

private def spectrumDFT (spectrum : SpectrumStorage.Scene ℝ ℝ) (lane : Lane) : DFT ℝ 4096 :=
  ⟨fun k => if h : 0 < k.val then
    (spectrum.output lane).get ⟨k.val - 1, by have := k.isLt; omega⟩
  else ⟨0, 0⟩⟩

def modelSpectrum (scene : ExactScene) : Lane → DFT ℝ 4096 :=
  spectrumDFT scene.spectrum

private theorem viewDFT_eq_model (frame : ExactFrame) (model : ExactScene)
    (spectrum : SpectrumMatches frame model.spectrum) (dc : OutputDCZero frame) :
    viewDFT frame.transform.synthesis = modelSpectrum model := by
  have dcZero (lane : Lane) : ((frame.transform.synthesis.real.get 0).get lane,
      (frame.transform.synthesis.imag.get 0).get lane) = (0, 0) := by
    obtain ⟨real, imag⟩ := dc
    rw [real, imag]
    simp [Vector.get]
  have projected : packedSpectrum frame model.spectrum.graph = model.spectrum := spectrum.1
  have packed : viewDFT frame.transform.synthesis = spectrumDFT (packedSpectrum frame model.spectrum.graph) :=
    output_dft frame dcZero
  exact packed.trans (congrArg spectrumDFT projected)

private theorem capturedQueue_empty {samples : Nat} [NeZero samples] (input : CaptureInput ℝ)
    (state : ExactOwnedFrame samples) : (spectralView input.controls (captureView input state).2).queue.size.val = 0 := by
  let empty : PriorityQueueStorage.View ℝ (Fin 4094) 4096 := ⟨Vector.ofFn fun _ => ⟨0, 0⟩, 0⟩
  have keep := resetUnavailable_preserves_storage input.present {state with queue := empty}
  exact congrArg (fun fields => fields.2.size.val) keep

private theorem capturedViews_refine {samples : Nat} [NeZero samples]
    (draw : StateM Nat ℝ) (input : CaptureInput ℝ) (state : ExactOwnedFrame samples)
    (graphs : Lane → PVDRGraph ℝ 4096)
    (agreement : ∀ lane, GraphMatches (spectralView input.controls (captureView input state).2).graph lane (graphs lane)) :
    let initial := spectralView input.controls (captureView input state).2
    let output := runViews draw input.controls initial
    let model := spectralModel draw graphs input.controls initial
    SpectrumMatches output model.spectrum ∧ OutputDCZero output ∧ output.rng = model.rng := by
  dsimp only [runViews]
  exact spectralViews_refine draw _ graphs input.controls agreement (capturedQueue_empty input state)

def WindowSamplesMatch {samples : Nat} [NeZero samples] (cosine : Vector ℝ samples)
    (state : ExactOwnedFrame samples) (spectrum : Lane → DFT ℝ 4096) : Prop :=
  let after := ((exactOwnedWindow ⟨samples, Nat.lt_succ_self _⟩ cosine).run state).2
  ∀ (lane : Lane) (sample : Fin samples),
    (after.transform.output.samples.table.get sample).get lane =
      (DSP.Resynthesis.ifft (m := samples) (spectrum lane)).sample (sample.val : ZMod samples) *
        (0.5 * (1 - cosine.get sample))

private theorem windowSamplesMatch_of {samples : Nat} [NeZero samples] (cosine : Vector ℝ samples)
    (state : ExactOwnedFrame samples)
    (measured : ∀ (lane : Lane) (sample : Fin samples),
      let after := ((exactOwnedWindow ⟨samples, Nat.lt_succ_self _⟩ cosine).run state).2
      let spectrum : DFT ℝ 4096 := ⟨fun k =>
        ⟨(state.transform.synthesis.spectrum.real.get k).get lane,
          (state.transform.synthesis.spectrum.imag.get k).get lane⟩⟩
      (after.transform.output.samples.table.get sample).get lane =
        (DSP.Resynthesis.ifft (m := samples) spectrum).sample (sample.val : ZMod samples) *
          (0.5 * (1 - cosine.get sample))) :
    WindowSamplesMatch cosine state (viewDFT state.transform.synthesis.spectrum) :=
  measured

private theorem renderExactOwned_wave {samples : Nat} [NeZero samples] (draw : StateM Nat ℝ)
    (input : CaptureInput ℝ) (state : ExactOwnedFrame samples) (cosine : Vector ℝ samples)
    (rendered : ((renderExactOwned draw input).run state).1 = true) :
    let after := ((renderExactOwned draw input).run state).2
    WindowSamplesMatch cosine after (viewDFT after.transform.synthesis.spectrum) :=
  windowSamplesMatch_of cosine _ (fun lane sample =>
    renderExactOwned_windowed draw input state cosine sample lane rendered)

def OwnedSpectrumMatches {samples : Nat} [NeZero samples] (controls : Lanes (Controls ℝ))
    (cosine : Vector ℝ samples) (state : ExactOwnedFrame samples) (model : ExactScene) : Prop :=
  SpectrumMatches (spectralView controls state) model.spectrum ∧
    state.rng = model.rng ∧ WindowSamplesMatch cosine state (modelSpectrum model)

def RenderExactMatches {samples : Nat} [NeZero samples] (draw : StateM Nat ℝ) (input : CaptureInput ℝ)
    (state : ExactOwnedFrame samples) (graphs : Lane → PVDRGraph ℝ 4096) (cosine : Vector ℝ samples) : Prop :=
  let initial := spectralView input.controls (captureView input state).2
  let model := spectralModel draw graphs input.controls initial
  let result := (renderExactOwned draw input).run state
  result.1 = true ∧ OwnedSpectrumMatches input.controls cosine result.2 model

private theorem finishOwned_refinement {samples : Nat} [NeZero samples]
    (controls : Lanes (Controls ℝ)) (cosine : Vector ℝ samples)
    (owned : ExactOwnedFrame samples) (queue : PriorityQueueStorage.View ℝ (Fin 4094) 4096)
    (expected : ExactFrame) (model : ExactScene)
    (projected : spectralView controls owned = {expected with queue})
    (modeled : SpectrumMatches expected model.spectrum ∧ OutputDCZero expected ∧ expected.rng = model.rng)
    (windowed : WindowSamplesMatch cosine owned (viewDFT owned.transform.synthesis.spectrum)) :
    OwnedSpectrumMatches controls cosine owned model := by
  obtain ⟨spectrum, dc, rng⟩ := modeled
  have bins : owned.transform.synthesis.spectrum = expected.transform.synthesis :=
    congrArg (fun frame : ExactFrame => frame.transform.synthesis) projected
  have allDFT : viewDFT owned.transform.synthesis.spectrum = modelSpectrum model :=
    (congrArg viewDFT bins).trans (viewDFT_eq_model expected model spectrum dc)
  have restored : SpectrumMatches {expected with queue} model.spectrum := spectrum
  refine ⟨(congrArg (fun frame : ExactFrame => SpectrumMatches frame model.spectrum) projected).mpr restored, ?_, ?_⟩
  · exact (congrArg (fun frame : ExactFrame => frame.rng) projected).trans rng
  · exact (congrArg (WindowSamplesMatch cosine owned) allDFT).mp windowed

/-- The spectral model is driven by the actual captured windows. It computes
the reference graph, phase and RNG transitions, synthesis bins, and every
windowed output sample, at either engine render size. -/
theorem renderExactOwned_refines_of {samples : Nat} [NeZero samples]
    (draw : StateM Nat ℝ) (input : CaptureInput ℝ) (state : ExactOwnedFrame samples)
    (graphs : Lane → PVDRGraph ℝ 4096) (cosine : Vector ℝ samples)
    (analysis : letI := exactOwnedTransform samples
      ProjectsView input.controls (analyzeOwned (exactOwnedMath (samples := samples) draw) input.controls)
        (analysisView input.controls))
    (tracking : letI := exactOwnedTransform samples
      ProjectsView input.controls (trackOwned (exactOwnedMath (samples := samples) draw)) (trackingView draw))
    (synthesis : letI := exactOwnedTransform samples
      ProjectsView input.controls (synthesizeOwnedSpectrum (exactOwnedMath (samples := samples) draw) input.controls)
        synthesisView)
    (agreement : ∀ lane, GraphMatches (spectralView input.controls (captureView input state).2).graph lane (graphs lane))
    (captured : (captureView input state).1 = true) :
    RenderExactMatches draw input state graphs cosine :=
  (renderExactOwned_projects_of draw input state analysis tracking synthesis captured).elim fun rendered projected =>
    ⟨rendered, finishOwned_refinement input.controls cosine _ state.queue _ _ projected
      (capturedViews_refine draw input state graphs agreement) (renderExactOwned_wave draw input state cosine rendered)⟩

end
end DSP.Resynthesis.FrameRuntime
