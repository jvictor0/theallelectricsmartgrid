import DSP.Resynthesis.FramePackedOutputProof
import DSP.Resynthesis.FramePackedRenderFields
import DSP.Resynthesis.FramePackedSynthesisProof
import DSP.Resynthesis.FramePackedTrackProjection

namespace DSP.Resynthesis.FrameRuntime

open SpectrumStorage (Lane RenderStorage)
open FrameStorage (FrameIndex FrameAccess RuntimeInput)

noncomputable section

set_option maxHeartbeats 25000
set_option maxRecDepth 512

attribute [local irreducible] FrameStorage.analyzeFrame FrameStorage.trackLane
  SpectrumStorage.synthesize FrameStorage.applyWindow FrameStorage.ifft
  FrameStorage.processOne FrameStorage.processOneSpectrum DSP.Resynthesis.ifft
  exactTransform exactInverse runExact

private def abstractOutput (count : Fin 5) (size : Fin 16385) (state : FrameStorage.Scene ℝ ℝ) :=
  ((do FrameStorage.ifft; FrameStorage.applyWindow count size :
    StateM (FrameStorage.Scene ℝ ℝ) PUnit).run state).2

def observeFrame (state : FrameStorage.Scene ℝ ℝ) :
    ChannelState ℝ ℝ 4096 × Nat × (FrameIndex → ℝ) :=
  (FrameStorage.exactChannel state, state.rng.get 0, state.frame 0)

private theorem observePacked_graph [FourierStorage.Transform (Lanes ℝ) 4096 16384]
    (draw : StateM Nat ℝ) (before after : Lane → PVDRGraph ℝ 4096) (state : ExactFrame) :
    observeFrame (packedScene draw before exactInverse false state) =
      observeFrame (packedScene draw after exactInverse false state) := rfl

private theorem abstractWindow_observe (state : FrameStorage.Scene ℝ ℝ)
    (count : Fin 5) (size : Fin 16385) :
    observeFrame ((FrameStorage.applyWindow count size).run state).2 =
      (FrameStorage.exactChannel state, state.rng.get 0,
        fun sample => if (0 : Lane).val < count.val ∧ sample.val < size.val then
          state.frame 0 sample * state.window sample else state.frame 0 sample) :=
  congrArg observeFrame (FrameStorage.applyWindow_run state count size)

private theorem abstractWindow_observe_scratch (state : FrameStorage.Scene ℝ ℝ)
    (count : Fin 5) (size : Fin 16385) (scratch : Option (FrameStorage.GraphTraversal ℝ ℝ)) :
    observeFrame ((FrameStorage.applyWindow count size).run { state with traversal := scratch }).2 =
      observeFrame ((FrameStorage.applyWindow count size).run state).2 :=
  (abstractWindow_observe { state with traversal := scratch } count size).trans
    (abstractWindow_observe state count size).symm

private theorem abstractOutput_scratch (count : Fin 5) (size : Fin 16385) (state : FrameStorage.Scene ℝ ℝ)
    (scratch : Option (FrameStorage.GraphTraversal ℝ ℝ)) :
    observeFrame (abstractOutput count size { state with traversal := scratch }) =
      observeFrame (abstractOutput count size state) := by
  let inverse := (FrameStorage.ifft.run state).2
  have replaced : (FrameStorage.ifft.run { state with traversal := scratch }).2 =
      { inverse with traversal := scratch } := by
    simp [FrameStorage.ifft, StateT.run, inverse]
  have staged := congrArg (fun input : FrameStorage.Scene ℝ ℝ =>
    observeFrame ((FrameStorage.applyWindow count size).run input).2) replaced
  simp only [abstractOutput, StorageRun.runBind]
  exact staged.trans (abstractWindow_observe_scratch inverse count size scratch)

private theorem renderScene_projection [FourierStorage.Transform (Lanes ℝ) 4096 16384]
    (draw : StateM Nat ℝ) (base after : ExactFrame) (model : FrameStorage.Scene ℝ ℝ)
    (spectrumAfter : SpectrumStorage.Scene ℝ ℝ)
    (projection : { packedScene draw model.spectrum.graph exactInverse false base with
      traversal := model.traversal } = model)
    (spectrum : packedSpectrum after spectrumAfter.graph = spectrumAfter)
    (kept : { after with
      omega := base.omega
      oscillatorPhase := base.oscillatorPhase
      transform.synthesis := base.transform.synthesis } = base) :
    { packedScene draw spectrumAfter.graph exactInverse false after with traversal := model.traversal } =
      { model with spectrum := spectrumAfter } := by
  calc
    _ = { packedScene draw model.spectrum.graph exactInverse false
        { after with
          omega := base.omega
          oscillatorPhase := base.oscillatorPhase
          transform.synthesis := base.transform.synthesis } with
        spectrum := packedSpectrum after spectrumAfter.graph,
        traversal := model.traversal } := rfl
    _ = { model with spectrum := spectrumAfter } := by
      rw [kept, spectrum]
      exact congrArg (fun s : FrameStorage.Scene ℝ ℝ => { s with spectrum := spectrumAfter }) projection

private theorem packedRender_projects [FourierStorage.Transform (Lanes ℝ) 4096 16384]
    (count : Fin 5) (draw : StateM Nat ℝ) (packed : ExactFrame) (model : FrameStorage.Scene ℝ ℝ)
    (projection : { packedScene draw model.spectrum.graph exactInverse false packed with
      traversal := model.traversal } = model)
    (graphs : ∀ lane, GraphMatches packed.graph lane (model.spectrum.graph lane)) :
    letI : RenderStorage ExactFrame ℝ ℝ := renderStorage exactSynthesisMath
    let after := ((SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt count exactSynthesisMath).run packed).2
    let expected := ((SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt count :
      StateM (FrameStorage.Scene ℝ ℝ) PUnit).run model).2
    { packedScene draw expected.spectrum.graph exactInverse false after with traversal := expected.traversal } =
      expected ∧ OutputDCZero after := by
  letI : RenderStorage ExactFrame ℝ ℝ := renderStorage exactSynthesisMath
  let after := ((SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt count exactSynthesisMath).run packed).2
  let expected := ((SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt count :
    StateM (FrameStorage.Scene ℝ ℝ) PUnit).run model).2
  let modeledSpectrum := ((SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt count :
    StateM (SpectrumStorage.Scene ℝ ℝ) PUnit).run model.spectrum).2
  have related := packedSynthesis_related count packed model.spectrum
    ⟨congrArg FrameStorage.Scene.spectrum projection, graphs⟩
  have expectedEq : expected = { model with spectrum := modeledSpectrum } := by
    have run := SpectrumStorage.synthesize_storageRun
      (embed := fun spectrum => {model with spectrum}) (fun _ => rfl) (fun _ _ => rfl)
      (id : ℝ → ℝ) Nat.cast Nat.cast Real.sqrt count model.spectrum
    exact congrArg Prod.snd run
  have kept : { after with
      omega := packed.omega
      oscillatorPhase := packed.oscillatorPhase
      transform.synthesis := packed.transform.synthesis } = packed :=
    packedSynthesis_preserves packed count
  change _ ∧ OutputDCZero after
  refine ⟨?_, related.2⟩
  have moved := congrArg (fun s : FrameStorage.Scene ℝ ℝ =>
    { packedScene draw s.spectrum.graph exactInverse false after with traversal := s.traversal }) expectedEq
  exact moved.trans <|
    (renderScene_projection draw packed after model modeledSpectrum projection related.1.1 kept).trans expectedEq.symm

private theorem packedFinal_observe [transform : FourierStorage.Transform (Lanes ℝ) 4096 16384]
    (draw : StateM Nat ℝ) (count : Fin 5) (size : Fin 16385)
    (packed : ExactFrame) (model : FrameStorage.Scene ℝ ℝ)
    (samples : ∀ lane sample, ((transform.inverse packed.transform.synthesis).table.get sample).get lane =
      exactInverse (viewDFT packed.transform.synthesis) lane sample)
    (dc : ∀ lane, ((packed.transform.synthesis.real.get 0).get lane,
      (packed.transform.synthesis.imag.get 0).get lane) = (0, 0))
    (projection : { packedScene draw model.spectrum.graph exactInverse false packed with
      traversal := model.traversal } = model) :
    letI := exactFrameAccess
    let output : StateM ExactFrame PUnit := do FrameAccess.ifft; FrameStorage.applyWindow count size
    observeFrame (packedScene draw model.spectrum.graph exactInverse false (output.run packed).2) =
      observeFrame (abstractOutput count size model) := by
  letI := exactFrameAccess
  let beforeOutput := packedScene draw model.spectrum.graph exactInverse false packed
  have outputEq := congrArg observeFrame (packedOutput_projects draw model.spectrum.graph packed count size samples dc)
  have restored := abstractOutput_scratch count size beforeOutput model.traversal
  have finish := congrArg (observeFrame ∘ abstractOutput count size) projection
  exact outputEq.trans (restored.symm.trans finish)

private def monoInput (requested : Lanes ℝ) (size : Fin 16385) : RuntimeInput ℝ ℝ :=
  ⟨⟨.process, 1, size, 0, 0⟩, requested, 0, true, 0⟩

private def monoChain {S : Type} (analysis traversal synthesis output : StateM S PUnit) : StateM S PUnit := do
  analysis
  traversal
  synthesis
  output

private theorem monoChain_run {S : Type} (analysis traversal synthesis output : StateM S PUnit)
    (state : S) :
    ((monoChain analysis traversal synthesis output).run state).2 =
      (output.run (synthesis.run (traversal.run (analysis.run state).2).2).2).2 := by
  simp only [monoChain, StorageRun.runBind]

private def packedMono [FourierStorage.Transform (Lanes ℝ) 4096 16384]
    (draw : StateM Nat ℝ) (requested : Lanes ℝ) (size : Fin 16385) : StateM ExactFrame PUnit :=
  letI := exactFrameAccess
  letI := traversal draw.run (R := ℝ) (P := ℝ) (W := ℝ)
  letI : RenderStorage ExactFrame ℝ ℝ := renderStorage exactSynthesisMath
  let input := monoInput requested size
  monoChain (FrameStorage.analyzeFrame id Nat.cast Nat.cast exactMath.phaseFloor input.frame.count input.prepareLane)
    (FrameStorage.trackLane id id 1024 true 0 0)
    (SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt 1 exactSynthesisMath)
    (do FrameAccess.ifft; FrameStorage.applyWindow 1 size)

private def modeledMono (requested : Lanes ℝ) (size : Fin 16385) :
    StateM (FrameStorage.Scene ℝ ℝ) PUnit :=
  let input := monoInput requested size
  monoChain (FrameStorage.analyzeFrame id Nat.cast Nat.cast exactMath.phaseFloor input.frame.count input.prepareLane)
    (FrameStorage.trackLane id id 1024 true 0 0)
    (SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt 1)
    (do FrameStorage.ifft; FrameStorage.applyWindow 1 size)

private def packedTail [FourierStorage.Transform (Lanes ℝ) 4096 16384]
    (size : Fin 16385) (state : ExactFrame) : ExactFrame :=
  letI := exactFrameAccess
  letI : RenderStorage ExactFrame ℝ ℝ := renderStorage exactSynthesisMath
  let rendered := ((SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt 1 exactSynthesisMath).run state).2
  let output : StateM ExactFrame PUnit := do FrameAccess.ifft; FrameStorage.applyWindow 1 size
  (output.run rendered).2

private def modeledTail (size : Fin 16385) (state : FrameStorage.Scene ℝ ℝ) :=
  abstractOutput 1 size ((SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt 1).run state).2

private theorem packedTail_observes [transform : FourierStorage.Transform (Lanes ℝ) 4096 16384]
    (inverseSamples : ∀ spectrum lane sample, ((transform.inverse spectrum).table.get sample).get lane =
      exactInverse (viewDFT spectrum) lane sample)
    (draw : StateM Nat ℝ) (size : Fin 16385) (packed : ExactFrame) (model : FrameStorage.Scene ℝ ℝ)
    (observedGraphs : Lane → PVDRGraph ℝ 4096)
    (projection : { packedScene draw model.spectrum.graph exactInverse false packed with
      traversal := model.traversal } = model)
    (graphs : ∀ lane, GraphMatches packed.graph lane (model.spectrum.graph lane)) :
    observeFrame (packedScene draw observedGraphs exactInverse false (packedTail size packed)) =
      observeFrame (modeledTail size model) := by
  letI : RenderStorage ExactFrame ℝ ℝ := renderStorage exactSynthesisMath
  let rendered := ((SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt 1 exactSynthesisMath).run packed).2
  let expected := ((SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt 1).run model).2
  have render := packedRender_projects 1 draw packed model projection graphs
  have dc (lane : Lane) :
      ((rendered.transform.synthesis.real.get 0).get lane,
        (rendered.transform.synthesis.imag.get 0).get lane) = (0, 0) := by
    obtain ⟨real, imag⟩ := render.2
    rw [real, imag]
    simp [Vector.get]
  have output := packedFinal_observe draw 1 size rendered expected (inverseSamples _) dc render.1
  exact (observePacked_graph draw observedGraphs expected.spectrum.graph (packedTail size packed)).trans output

private theorem packedTrackTail_observes [transform : FourierStorage.Transform (Lanes ℝ) 4096 16384]
    (inverseSamples : ∀ spectrum lane sample, ((transform.inverse spectrum).table.get sample).get lane =
      exactInverse (viewDFT spectrum) lane sample)
    (draw : StateM Nat ℝ) (size : Fin 16385) (packed : ExactFrame) (model : FrameStorage.Scene ℝ ℝ)
    (graphs : Lane → PVDRGraph ℝ 4096)
    (projection : packedScene draw graphs exactInverse false packed = model)
    (empty : packed.queue.size.val = 0)
    (otherGraphs : ∀ lane, lane ≠ 0 → GraphMatches packed.graph lane (graphs lane)) :
    letI := exactFrameAccess
    letI := traversal draw.run (R := ℝ) (P := ℝ) (W := ℝ)
    let nativeTrack : StateM ExactFrame PUnit := FrameStorage.trackLane id id 1024 true 0 0
    let refTrack : StateM (FrameStorage.Scene ℝ ℝ) PUnit := FrameStorage.trackLane id id 1024 true 0 0
    observeFrame (packedScene draw graphs exactInverse false (packedTail size (nativeTrack.run packed).2)) =
      observeFrame (modeledTail size (refTrack.run model).2) := by
  letI := exactFrameAccess
  letI := traversal draw.run (R := ℝ) (P := ℝ) (W := ℝ)
  have tracked := packedTrack_projects draw graphs exactInverse packed 0 true 0 empty otherGraphs
  rw [projection] at tracked
  exact packedTail_observes inverseSamples draw size _ _ graphs tracked.1 tracked.2.1

private theorem packedMono_observes [transform : FourierStorage.Transform (Lanes ℝ) 4096 16384]
    (inverseSamples : ∀ spectrum lane sample, ((transform.inverse spectrum).table.get sample).get lane =
      exactInverse (viewDFT spectrum) lane sample)
    (state : ExactFrame) (draw : StateM Nat ℝ) (requested : Lanes ℝ) (size : Fin 16385)
    (graphs : Lane → PVDRGraph ℝ 4096) (empty : state.queue.size.val = 0)
    (otherGraphs : ∀ lane, lane ≠ 0 → GraphMatches state.graph lane (graphs lane)) :
    let before := packedScene draw graphs exactInverse false state
    observeFrame (packedScene draw graphs exactInverse false ((packedMono draw requested size).run state).2) =
      observeFrame ((modeledMono requested size).run before).2 := by
  letI := exactFrameAccess
  letI := traversal draw.run (R := ℝ) (P := ℝ) (W := ℝ)
  let input := monoInput requested size
  let before := packedScene draw graphs exactInverse false state
  let analyzed := ((FrameStorage.analyzeFrame id Nat.cast Nat.cast exactMath.phaseFloor
    input.frame.count input.prepareLane : StateM ExactFrame PUnit).run state).2
  let modeled := ((FrameStorage.analyzeFrame id Nat.cast Nat.cast exactMath.phaseFloor
    input.frame.count input.prepareLane : StateM (FrameStorage.Scene ℝ ℝ) PUnit).run before).2
  have relation := congrArg Prod.snd (packedAnalysis_projects draw graphs exactInverse input state)
  have kept := packedAnalysis_graph_queue input state
  have queue : analyzed.queue.size.val = 0 := (congrArg (fun q => q.size.val) kept.2).trans empty
  have graphsReady (lane : Lane) (outside : lane ≠ 0) :
      GraphMatches analyzed.graph lane (graphs lane) :=
    (congrArg (fun graph => GraphMatches graph lane (graphs lane)) kept.1).mpr (otherGraphs lane outside)
  have tail := packedTrackTail_observes inverseSamples draw size analyzed modeled graphs relation queue graphsReady
  have packedRun : ((packedMono draw requested size).run state).2 =
      packedTail size
        ((FrameStorage.trackLane id id 1024 true 0 0 : StateM ExactFrame PUnit).run analyzed).2 :=
    monoChain_run _ _ _ _ state
  have modelRun : ((modeledMono requested size).run before).2 =
      modeledTail size
        ((FrameStorage.trackLane id id 1024 true 0 0 : StateM (FrameStorage.Scene ℝ ℝ) PUnit).run modeled).2 :=
    monoChain_run _ _ _ _ before
  exact (congrArg (fun frame => observeFrame (packedScene draw graphs exactInverse false frame)) packedRun).trans
    (tail.trans (congrArg observeFrame modelRun).symm)

/-- The packed implementation of the mono Schmitt frame realizes the exact
spectral model. The supplied graph records describe the already-initialized
inactive lanes. The current lane starts a fresh graph on an empty queue. -/
theorem packedProcess_refines [transform : FourierStorage.Transform (Lanes ℝ) 4096 16384]
    (inverseSamples : ∀ spectrum lane sample, ((transform.inverse spectrum).table.get sample).get lane =
      exactInverse (viewDFT spectrum) lane sample)
    (state : ExactFrame) (draw : StateM Nat ℝ)
    (graphs : Lane → PVDRGraph ℝ 4096) (empty : state.queue.size.val = 0)
    (otherGraphs : ∀ lane, lane ≠ 0 → GraphMatches state.graph lane (graphs lane)) :
    let before := packedScene draw graphs exactInverse false state
    let input : RuntimeInput ℝ ℝ := ⟨⟨.process, 1, 16384, 0, 0⟩,
      Vector.ofFn fun lane => (state.controls.get lane).slewUp, 0, true, 0⟩
    let actual := ((runExact draw input).run state).2
    observeFrame (packedScene draw graphs exactInverse false actual) =
      observeFrame ((FrameStorage.processOne before).run before).2 := by
  let before := packedScene draw graphs exactInverse false state
  let requested := Vector.ofFn fun lane => (state.controls.get lane).slewUp
  let input := monoInput requested 16384
  have packedSteps : runExact draw input = packedMono draw requested 16384 := by
    have schedule := runExact_process_mono draw requested
    rw [← exactSynthesis_zeroGain] at schedule
    exact schedule
  have modelSteps : FrameStorage.processOne before = modeledMono requested 16384 :=
    FrameStorage.processOne_steps before
  have packedObservation := congrArg
    (fun action : StateM ExactFrame PUnit =>
      observeFrame (packedScene draw graphs exactInverse false (action.run state).2)) packedSteps
  have modelObservation := congrArg
    (fun action : StateM (FrameStorage.Scene ℝ ℝ) PUnit => observeFrame (action.run before).2) modelSteps
  exact packedObservation.trans
    ((packedMono_observes inverseSamples state draw requested 16384 graphs empty otherGraphs).trans
      modelObservation.symm)

/-- The finite Fourier sums discharge the packed frame's inverse contract. -/
theorem packedProcess_exact_refines (state : ExactFrame) (draw : StateM Nat ℝ)
    (graphs : Lane → PVDRGraph ℝ 4096) (empty : state.queue.size.val = 0)
    (otherGraphs : ∀ lane, lane ≠ 0 → GraphMatches state.graph lane (graphs lane)) :
    letI := exactTransform
    let before := packedScene draw graphs exactInverse false state
    let input : RuntimeInput ℝ ℝ := ⟨⟨.process, 1, 16384, 0, 0⟩,
      Vector.ofFn fun lane => (state.controls.get lane).slewUp, 0, true, 0⟩
    let actual := ((runExact draw input).run state).2
    observeFrame (packedScene draw graphs exactInverse false actual) =
      observeFrame ((FrameStorage.processOne before).run before).2 :=
  @packedProcess_refines exactTransform exactTransform_inverse_get state draw graphs empty otherGraphs

end
end DSP.Resynthesis.FrameRuntime
