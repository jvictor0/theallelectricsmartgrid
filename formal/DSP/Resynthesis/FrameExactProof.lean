import DSP.Resynthesis.FrameAnalysisProof
import DSP.Resynthesis.FrameGraphProof
import DSP.Resynthesis.FrameWindowProof
import DSP.Resynthesis.FrameModelMonoProof
import DSP.Resynthesis.SpectrumStageProof
import DSP.Resynthesis.SpectrumStorageSimulation
import DSP.Resynthesis.Real

namespace DSP.Resynthesis.FrameStorage

open SpectrumStorage (Lane forLanes)

noncomputable section

/-- The reference max heap over the 4096-point frame's active bins. -/
abbrev exactQueue := graphQueue (R := ℝ)

/-- The gate, magnitude, and phase memories retained by the one-channel model. -/
def exactChannel (state : Scene ℝ ℝ) : ChannelState ℝ ℝ 4096 :=
  ⟨state.spectrum.gates 0, state.spectrum.magnitudes 0, state.spectrum.phases 0⟩

private def frameOutput {S : Type} (render inverse window : StateM S PUnit) (state : S) : S :=
  (window.run (inverse.run (render.run state).2).2).2

private abbrev renderOne := frameOutput (synthesize (R := ℝ) (P := ℝ) 1) ifft (applyWindow 1 16384)

private def output (spectrum : SpectrumStorage.Scene ℝ ℝ) (lane : Lane) : DFT ℝ 4096 :=
  ⟨fun k => if h : 0 < k.val then
      (spectrum.output lane).get ⟨k.val - 1, by have := k.isLt; omega⟩
    else ⟨0, 0⟩⟩

private theorem finishOne_run (state : Scene ℝ ℝ)
    (bound : (state.spectrum.graph 0).order.length ≤ 2047)
    (flattened : ∀ bin ∈ (state.spectrum.graph 0).order,
      let root := ((state.spectrum.graph 0).link.get bin).root
      ((state.spectrum.graph 0).link.get root).root = root)
    (inverse : ∀ spectra, state.inverse spectra 0 =
      fun sample => (DSP.Resynthesis.ifft (m := 16384) (spectra 0)).sample sample.val) :
    let math := state.spectrum.math
    let input := state.spectrum.input 0
    let control := state.spectrum.controls 0
    let mag := state.spectrum.magnitudes 0
    let gates := state.spectrum.gates 0
    let graph := state.spectrum.graph 0
    let phases := fun osc => fixupPhases math (oscillatorDetune control osc)
      input gates graph (state.spectrum.phases 0 osc)
    let dft := synthesizeSpectrum math control input.omega mag phases graph
    let actual := renderOne state
    exactChannel actual = ⟨gates, mag, phases⟩ ∧ actual.rng.get 0 = state.rng.get 0 ∧
      ∀ sample : FrameIndex, actual.frame 0 sample =
        (DSP.Resynthesis.ifft (m := 16384) dft).sample sample.val * state.window sample := by
  have hs := SpectrumStorage.synthesize_one_lane_eq state.spectrum bound flattened
  dsimp only at hs ⊢
  unfold renderOne frameOutput
  rw [applyWindow_run]
  simp only [ifft, synthesize, StateT.run]
  simp only [StateT.run] at hs
  generalize hRun : (SpectrumStorage.synthesize state.spectrum.math.widen
    state.spectrum.math.natSample state.spectrum.math.natPhase state.spectrum.math.sqrt 1
    SpectrumStorage.storageSynthesisMath state.spectrum).2 = spectrum at hs ⊢
  obtain ⟨gates, magnitudes, phases, coefficients⟩ := hs
  change output spectrum 0 = _ at coefficients
  refine ⟨?_, trivial, ?_⟩
  · simp only [exactChannel]
    rw [gates, magnitudes, phases]
  · intro sample
    have inside : (0 : Lane).val < (1 : Fin 5).val ∧ sample.val < (16384 : Fin 16385).val :=
      ⟨by decide, sample.isLt⟩
    rw [if_pos inside]
    change state.inverse (output spectrum) 0 sample * state.window sample = _
    rw [inverse, coefficients]

private theorem oneLane {S : Type} (step : Lane → StateM S PUnit) :
    forLanes 1 step = step 0 := by
  unfold forLanes
  change Fin.foldlM (0 + 1) _ _ = _
  simp [Fin.foldlM_succ]

private def exactInput (state : Scene ℝ ℝ) : RuntimeInput ℝ ℝ :=
  ⟨⟨.process, 1, 16384, 0, 0⟩,
    Vector.ofFn fun lane => (state.spectrum.controls lane).slewUp, 0, true, 0⟩

/-- The same runtime entry as the native exports, instantiated over the reals. -/
def processOne (state : Scene ℝ ℝ) : StateM (Scene ℝ ℝ) PUnit :=
  runRuntime exactMath.widen id exactMath.natSample exactMath.natPhase
    exactMath.phaseFloor exactMath.sqrt (exactInput state)

private def analyzeOne : StateM (Scene ℝ ℝ) PUnit :=
  analyzeFrame exactMath.widen exactMath.natSample exactMath.natPhase exactMath.phaseFloor 1 prepareSlew

private def exactTrack : Lane → StateM (Scene ℝ ℝ) PUnit :=
  trackLane (R := ℝ) (P := ℝ) exactMath.widen id (exactMath.natPhase 1024) true 0

private def runtimeAnalysis (state : Scene ℝ ℝ) : StateM (Scene ℝ ℝ) PUnit :=
  analyzeFrame exactMath.widen exactMath.natSample exactMath.natPhase
    exactMath.phaseFloor 1 (exactInput state).prepareLane

private theorem analyzeOne_production (state : Scene ℝ ℝ) :
    (runtimeAnalysis state).run state = analyzeOne.run state := by
  have value : (exactInput state).slewUp.get 0 = (state.spectrum.controls 0).slewUp := by
    let requested := fun lane : Lane => (state.spectrum.controls lane).slewUp
    change (Vector.ofFn requested)[0] = requested 0
    exact Vector.getElem_ofFn (by decide)
  let prepare : Lane → StateM (Scene ℝ ℝ) PUnit := (exactInput state).prepareLane
  have cutoff : (prepare 0).run state = (prepareSlew 0).run state :=
    congrArg (fun sample => (setSlewCutoff 0 sample).run state) value
  have preparation : (forLanes 1 prepare).run state = (forLanes 1 prepareSlew).run state :=
    (congrArg (fun step => step.run state) (oneLane prepare)).trans
      (cutoff.trans (congrArg (fun step => step.run state) (oneLane prepareSlew).symm))
  exact analyzeFrame_prepare_congr exactMath.widen exactMath.natSample exactMath.natPhase
    exactMath.phaseFloor 1 prepare prepareSlew state preparation

private def runtimeSpectrum : StateM (Scene ℝ ℝ) PUnit :=
  SpectrumStorage.synthesize exactMath.widen exactMath.natSample exactMath.natPhase exactMath.sqrt 1

private theorem runtimeSpectrum_run (state : Scene ℝ ℝ) (math : state.spectrum.math = exactMath) :
    runtimeSpectrum.run state = (synthesize 1).run state := by
  have simulation := SpectrumStorage.synthesize_storageRun
    (embed := fun spectrum => {state with spectrum})
    (fun _ => rfl) (fun _ _ => rfl)
    exactMath.widen exactMath.natSample exactMath.natPhase exactMath.sqrt 1 state.spectrum
  change runtimeSpectrum.run state = _ at simulation
  refine simulation.trans ?_
  simp only [synthesize, StateT.run, math]

private theorem runRuntime_process {R P : Type}
    [OfScientific R] [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfNat R 3]
    [LE R] [DecidableLE R] [LT R] [DecidableLT R] [Max R]
    [Div R] [Sub R] [Add R] [Mul R] [IfLess R]
    [OfNat P 0] [OfNat P 1] [Add P] [Sub P] [Mul P] [Div P] [Neg P]
    [OfScientific P] [LT P] [DecidableLT P] [IfLess P]
    (widen : R → P) (narrow : P → R) (natSample : Nat → R) (natPhase : Nat → P)
    (floor : P → P) (sqrt : R → R) (input : RuntimeInput R P) (stage : input.frame.stage = .process) :
    runRuntime widen narrow natSample natPhase floor sqrt input = (do
      analyzeFrame widen natSample natPhase floor input.frame.count input.prepareLane
      forLanes input.frame.count
        (trackLane widen narrow (natPhase 1024) input.schmitt input.fixedFloor)
      SpectrumStorage.synthesize widen natSample natPhase sqrt input.frame.count
      ifft
      applyWindow input.frame.count input.frame.frameSize) := by
  simp only [runRuntime, run, stage, processFrame, FrameAccess.ifft, bind_assoc]

section

attribute [local irreducible] analyzeFrame trackLane SpectrumStorage.synthesize ifft applyWindow

private theorem processOne_schedule (state : Scene ℝ ℝ) :
    processOne state = (do
      runtimeAnalysis state
      exactTrack 0
      runtimeSpectrum
      ifft
      applyWindow 1 16384) := by
  let input := exactInput state
  have stage : input.frame.stage = .process := rfl
  unfold processOne
  rw [runRuntime_process exactMath.widen id exactMath.natSample exactMath.natPhase
    exactMath.phaseFloor exactMath.sqrt input stage]
  simp only [input, exactInput, oneLane, runtimeAnalysis, exactTrack, runtimeSpectrum]

theorem processOne_steps (state : Scene ℝ ℝ) :
    let input : RuntimeInput ℝ ℝ := ⟨⟨.process, 1, 16384, 0, 0⟩,
      Vector.ofFn fun lane => (state.spectrum.controls lane).slewUp, 0, true, 0⟩
    processOne state = (do
      analyzeFrame id Nat.cast Nat.cast exactMath.phaseFloor 1 input.prepareLane
      trackLane id id (1024 : ℝ) true 0 0
      SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt 1
      ifft
      applyWindow 1 16384) := by
  have hop : exactMath.natPhase 1024 = (1024 : ℝ) := by norm_num [exactMath]
  have widen : exactMath.widen = @id ℝ := rfl
  have sample : exactMath.natSample = (Nat.cast : Nat → ℝ) := rfl
  have phase : exactMath.natPhase = (Nat.cast : Nat → ℝ) := rfl
  have root : exactMath.sqrt = Real.sqrt := rfl
  have schedule := processOne_schedule state
  simp only [runtimeAnalysis, exactInput, exactTrack, runtimeSpectrum, hop] at schedule
  simpa only [widen, sample, phase, root] using schedule

private def FrameStagesResult {S : Type}
    (process referenceRender inverse window : StateM S PUnit) (state tracked : S) : Prop :=
  (process.run state).2 = frameOutput referenceRender inverse window tracked

private theorem frameStages_eq {S : Type}
    (process analyze reference track render referenceRender inverse window : StateM S PUnit)
    (state tracked : S)
    (schedule : process = (do analyze; track; render; inverse; window))
    (analysis : analyze.run state = reference.run state)
    (tracking : (track.run (reference.run state).2).2 = tracked)
    (spectrum : render.run tracked = referenceRender.run tracked) :
    FrameStagesResult process referenceRender inverse window state tracked := by
  simp only [FrameStagesResult, frameOutput, schedule, StorageRun.runBind, analysis, tracking, spectrum]

private theorem observeFrameStages {S O : Type}
    {process referenceRender inverse window : StateM S PUnit} {state tracked : S}
    (observe : S → O) (expected : O)
    (stages : FrameStagesResult process referenceRender inverse window state tracked)
    (model : observe (frameOutput referenceRender inverse window tracked) = expected) :
    observe (process.run state).2 = expected :=
  (congrArg observe stages).trans model

attribute [local irreducible] runtimeAnalysis analyzeOne exactTrack runtimeSpectrum
  processOne runRuntime

private theorem processOne_run (state tracked : Scene ℝ ℝ)
    (tracking : ((exactTrack 0).run ((analyzeOne.run state).2)).2 = tracked)
    (math : tracked.spectrum.math = exactMath) :
    FrameStagesResult (processOne state) (synthesize 1) ifft (applyWindow 1 16384) state tracked :=
  frameStages_eq (processOne state) (runtimeAnalysis state) analyzeOne (exactTrack 0)
    runtimeSpectrum (synthesize 1) ifft (applyWindow 1 16384) state tracked
    (processOne_schedule state) (analyzeOne_production state) tracking (runtimeSpectrum_run tracked math)

end

private abbrev SpectralResult := (ChannelState ℝ ℝ 4096 × DFT ℝ 4096) × Nat
private abbrev GraphResult := (BinTable GateState 4096 × PVDRGraph ℝ 4096) × Nat
private abbrev MonoObservation := ChannelState ℝ ℝ 4096 × Nat × (FrameIndex → ℝ)

private def synthesisFromGraph (state : Scene ℝ ℝ) (input : PVDRInput ℝ ℝ 4096)
    (magnitude : BinTable ℝ 4096) (result : GraphResult) : SpectralResult :=
  let phases := fun osc => fixupPhases exactMath (oscillatorDetune (state.spectrum.controls 0) osc)
    input result.1.1 result.1.2 ((exactChannel state).phase osc)
  ((⟨result.1.1, magnitude, phases⟩, synthesizeSpectrum exactMath (state.spectrum.controls 0)
    input.omega magnitude phases result.1.2), result.2)

private theorem finishOne_with_graph (state analyzed : Scene ℝ ℝ)
    (scratch : Option (GraphTraversal ℝ ℝ))
    (input : PVDRInput ℝ ℝ 4096) (magnitude : BinTable ℝ 4096)
    (result : (BinTable GateState 4096 × PVDRGraph ℝ 4096) × Nat)
    (math : state.spectrum.math = exactMath)
    (fields : downstreamFields analyzed = downstreamFields state)
    (hInput : analyzed.spectrum.input 0 = input)
    (hMagnitude : analyzed.spectrum.magnitudes 0 = magnitude)
    (bound : result.1.2.order.length ≤ 2047)
    (flattened : ∀ bin ∈ result.1.2.order,
      let root := (result.1.2.link.get bin).root
      (result.1.2.link.get root).root = root)
    (inverse : ∀ spectra, state.inverse spectra 0 =
      fun sample => (DSP.Resynthesis.ifft (m := 16384) (spectra 0)).sample sample.val) :
    let tracked := {installGraphResult analyzed 0 result with traversal := scratch}
    let actual := renderOne tracked
    let expected := synthesisFromGraph state input magnitude result
    exactChannel actual = expected.1.1 ∧ actual.rng.get 0 = expected.2 ∧
      ∀ sample : FrameIndex, actual.frame 0 sample =
        (DSP.Resynthesis.ifft (m := 16384) expected.1.2).sample sample.val * state.window sample := by
  simp only [downstreamFields, Prod.mk.injEq] at fields
  obtain ⟨hMath, hControls, _, _, hPhases, _, _, _, hInverse, hWindow, _, _, _, _⟩ := fields
  let tracked := {installGraphResult analyzed 0 result with traversal := scratch}
  have inverseTracked : ∀ spectra, tracked.inverse spectra 0 =
      fun sample => (DSP.Resynthesis.ifft (m := 16384) (spectra 0)).sample sample.val := by
    change ∀ spectra, analyzed.inverse spectra 0 = _
    rw [hInverse]
    exact inverse
  have hBound : ((installGraphResult analyzed 0 result).spectrum.graph 0).order.length ≤ 2047 := by
    simpa only [installGraphResult, Function.update_self] using bound
  have hFlattened : ∀ bin ∈ ((installGraphResult analyzed 0 result).spectrum.graph 0).order,
      let root := (((installGraphResult analyzed 0 result).spectrum.graph 0).link.get bin).root
      (((installGraphResult analyzed 0 result).spectrum.graph 0).link.get root).root = root := by
    simpa only [installGraphResult, Function.update_self] using flattened
  have finished := finishOne_run tracked hBound hFlattened inverseTracked
  have seedInstalled : ((analyzed.rng.set 0 result.2).get 0) = result.2 := by
    change (analyzed.rng.set 0 result.2)[0] = result.2
    exact Vector.getElem_set_self (by decide)
  refine ⟨?_, finished.2.1.trans seedInstalled, ?_⟩
  · simpa only [tracked, installGraphResult, Function.update_self, hMath, math, hControls, hInput, hMagnitude,
      hPhases, synthesisFromGraph, exactChannel] using finished.1
  · simpa only [tracked, installGraphResult, Function.update_self, hMath, math, hControls, hInput, hMagnitude,
      hPhases, hWindow, synthesisFromGraph, exactChannel] using finished.2.2

private def modelAnalysis (s : Scene ℝ ℝ) : PVDRInput ℝ ℝ 4096 :=
  analysisInput exactMath (s.forward true 0) (s.forward false 0)

private def modelMagnitude (s : Scene ℝ ℝ) : BinTable ℝ 4096 :=
  slewMagnitudes exactMath (s.spectrum.controls 0).slewUp (exactChannel s).magnitude
    (modelAnalysis s).magnitude

private def modelGraph (s : Scene ℝ ℝ) : GraphResult :=
  exactGraphResult exactQueue s.draw (exactChannel s).gates (modelAnalysis s) (s.rng.get 0)

private abbrev modelSynthesis (s : Scene ℝ ℝ) (g : GraphResult) : SpectralResult :=
  synthesisFromGraph s (modelAnalysis s) (modelMagnitude s) g

/-- The mathematical spectral step for the active lane. -/
def processOneSpectrum (s : Scene ℝ ℝ) : SpectralResult :=
  (processSpectrum exactMath exactQueue s.draw (exactChannel s) (s.spectrum.controls 0)
    (s.forward true 0) (s.forward false 0)).run (s.rng.get 0)

private def observeFrame (s : Scene ℝ ℝ) : MonoObservation :=
  (exactChannel s, s.rng.get 0, s.frame 0)

private def observeSpectrum (s : Scene ℝ ℝ) (r : SpectralResult) : MonoObservation :=
  (r.1.1, r.2, fun sample =>
    (DSP.Resynthesis.ifft (m := 16384) r.1.2).sample sample.val * s.window sample)

private theorem observe_eq (before after : Scene ℝ ℝ) (r : SpectralResult)
    (h : exactChannel after = r.1.1 ∧ after.rng.get 0 = r.2 ∧
      ∀ sample : FrameIndex, after.frame 0 sample =
        (DSP.Resynthesis.ifft (m := 16384) r.1.2).sample sample.val * before.window sample) :
    observeFrame after = observeSpectrum before r :=
  Prod.ext h.1 (Prod.ext h.2.1 (funext h.2.2))

private theorem synthesize_model (s : Scene ℝ ℝ) :
    processOneSpectrum s = modelSynthesis s (modelGraph s) := by
  unfold processOneSpectrum
  rw [processSpectrum_run]
  have widen : exactMath.widen = @id ℝ := rfl
  have hop : (4096 : Nat) / 4 = 1024 := by decide
  unfold modelSynthesis synthesisFromGraph modelGraph modelMagnitude modelAnalysis exactGraphResult
  simp only [widen, hop]

private theorem frameAnalysis (state : Scene ℝ ℝ) (math : state.spectrum.math = exactMath) :
    let analyzed := (analyzeOne.run state).2
    downstreamFields analyzed = downstreamFields state ∧
      analyzed.spectrum.input 0 = modelAnalysis state ∧
      analyzed.spectrum.magnitudes 0 = modelMagnitude state := by
  have analysis := analyzeFrame_run state 1 0 (by decide)
  rw [math] at analysis
  simpa only [analyzeOne, modelAnalysis, modelMagnitude, exactChannel] using analysis

private theorem frameGraph (state analyzed : Scene ℝ ℝ)
    (empty : traversalHeap state = #[])
    (fields : downstreamFields analyzed = downstreamFields state)
    (input : analyzed.spectrum.input 0 = modelAnalysis state) :
    let final := ((exactTrack 0).run analyzed).2
    final = {installGraphResult analyzed 0 (modelGraph state) with traversal := final.traversal} := by
  simp only [downstreamFields, Prod.mk.injEq] at fields
  obtain ⟨_, _, hGates, _, _, _, _, _, _, _, hDraw, hRng, _, hHeap⟩ := fields
  have step := trackLane_run_exact analyzed 0 (hHeap.trans empty)
  have hop : exactMath.natPhase 1024 = (1024 : ℝ) := by norm_num [exactMath]
  have widen : exactMath.widen = @id ℝ := rfl
  have transfer : exactGraphResult exactQueue analyzed.draw (analyzed.spectrum.gates 0)
      (analyzed.spectrum.input 0) (analyzed.rng.get 0) = modelGraph state := by
    unfold modelGraph exactChannel
    rw [hDraw, hRng, hGates, input]
  dsimp only at step ⊢
  rw [transfer] at step
  simpa only [exactTrack, hop, widen] using step

private theorem frameRender (state analyzed : Scene ℝ ℝ)
    (scratch : Option (GraphTraversal ℝ ℝ))
    (graph : GraphResult)
    (math : state.spectrum.math = exactMath)
    (fields : downstreamFields analyzed = downstreamFields state)
    (hInput : analyzed.spectrum.input 0 = modelAnalysis state)
    (hMagnitude : analyzed.spectrum.magnitudes 0 = modelMagnitude state)
    (bound : graph.1.2.order.length ≤ 2047)
    (flat : ∀ bin ∈ graph.1.2.order,
      let root := (graph.1.2.link.get bin).root
      root ∈ graph.1.2.order ∧ (graph.1.2.link.get root).root = root)
    (inverse : ∀ spectra, state.inverse spectra 0 =
      fun sample => (DSP.Resynthesis.ifft (m := 16384) (spectra 0)).sample sample.val) :
    let tracked := {installGraphResult analyzed 0 graph with traversal := scratch}
    observeFrame (renderOne tracked) = observeSpectrum state (modelSynthesis state graph) := by
  have flatOnly (bin : ActiveBin 4096) (inOrder : bin ∈ graph.1.2.order) :
      let root := (graph.1.2.link.get bin).root
      (graph.1.2.link.get root).root = root := (flat bin inOrder).2
  exact observe_eq state _ (modelSynthesis state graph)
    (finishOne_with_graph state analyzed scratch _ _ graph math fields hInput hMagnitude bound flatOnly inverse)

private theorem frameGraphFacts (state : Scene ℝ ℝ) :
    graphBoundsAndRoots (modelGraph state).1.2 := by
  rw [modelGraph]
  generalize state.rng.get 0 = rng
  have facts := @exactGraph_bounds_and_roots Nat (GraphHeap ℝ)
    exactQueue graphQueueMembership state.draw (exactChannel state).gates (modelAnalysis state) rng
  exact facts

private theorem frame_observations (state : Scene ℝ ℝ) (math : state.spectrum.math = exactMath)
    (empty : traversalHeap state = #[])
    (inverse : ∀ spectra, state.inverse spectra 0 =
      fun sample => (DSP.Resynthesis.ifft (m := 16384) (spectra 0)).sample sample.val) :
    observeFrame ((processOne state).run state).2 = observeSpectrum state (processOneSpectrum state) := by
  let analyzed := (analyzeOne.run state).2
  let tracked := ((exactTrack 0).run analyzed).2
  have analyzedEq := frameAnalysis state math
  have facts := frameGraphFacts state
  have graph := frameGraph state analyzed empty analyzedEq.1 analyzedEq.2.1
  have trackedMath : tracked.spectrum.math = exactMath := by
    change tracked = {installGraphResult analyzed 0 (modelGraph state) with
      traversal := tracked.traversal} at graph
    have analyzedMath := congrArg Prod.fst analyzedEq.1
    change analyzed.spectrum.math = state.spectrum.math at analyzedMath
    exact (congrArg (fun s => s.spectrum.math) graph).trans (analyzedMath.trans math)
  have tracking : ((exactTrack 0).run (analyzeOne.run state).2).2 = tracked := Eq.refl tracked
  have rendered : observeFrame (renderOne tracked) = observeSpectrum state (processOneSpectrum state) :=
    (congrArg (observeFrame ∘ renderOne) graph).trans
      ((frameRender state analyzed tracked.traversal (modelGraph state) math analyzedEq.1
        analyzedEq.2.1 analyzedEq.2.2 facts.1 facts.2 inverse).trans
        (congrArg (observeSpectrum state) (synthesize_model state).symm))
  exact observeFrameStages observeFrame (observeSpectrum state (processOneSpectrum state))
    (processOne_run state tracked tracking trackedMath) rendered

private theorem observeComponents (before after : Scene ℝ ℝ) (result : SpectralResult)
    (related : observeFrame after = observeSpectrum before result) :
    exactChannel after = result.1.1 ∧ after.rng.get 0 = result.2 ∧
    ∀ sample : FrameIndex, after.frame 0 sample =
      (DSP.Resynthesis.ifft (m := 16384) result.1.2).sample sample.val * before.window sample :=
  ⟨congrArg Prod.fst related, congrArg (fun o : MonoObservation => o.2.1) related,
    fun sample => congrArg (fun o : MonoObservation => o.2.2 sample) related⟩

/-- In the exact one-channel interpretation, the generated frame agrees with
the mathematical spectral step followed by the finite inverse DFT and the
supplied window. The result includes every frame sample and all retained
channel and random-source state. -/
theorem processOne_refines (state : Scene ℝ ℝ) (math : state.spectrum.math = exactMath)
    (empty : traversalHeap state = #[])
    (inverse : ∀ spectra, state.inverse spectra 0 =
      fun sample => (DSP.Resynthesis.ifft (m := 16384) (spectra 0)).sample sample.val) :
    let result := processOneSpectrum state
    let actual := ((processOne state).run state).2
    exactChannel actual = result.1.1 ∧ actual.rng.get 0 = result.2 ∧
    ∀ sample : FrameIndex, actual.frame 0 sample =
      (DSP.Resynthesis.ifft (m := 16384) result.1.2).sample sample.val * state.window sample :=
  observeComponents state ((processOne state).run state).2 (processOneSpectrum state)
    (frame_observations state math empty inverse)

private theorem processOneSpectrum_fresh (state : Scene ℝ ℝ) :
    processOneSpectrum { state with traversal := none } = processOneSpectrum state := rfl

/-- Exact refinement at the fresh, one-lane Schmitt frame entry used by the
native wrapper. Clearing traversal scratch models the queue constructed for
this invocation of `RunFrame`. The forward spectra are the supplied previous
and current captures. The inverse contract fixes their render to the finite
16384-point inverse DFT, and each output sample uses the supplied window. -/
theorem processOne_fresh_refines (state : Scene ℝ ℝ) (math : state.spectrum.math = exactMath)
    (inverse : ∀ spectra, state.inverse spectra 0 =
      fun sample => (DSP.Resynthesis.ifft (m := 16384) (spectra 0)).sample sample.val) :
    let fresh : Scene ℝ ℝ := { state with traversal := none }
    let result := processOneSpectrum state
    let actual := ((processOne fresh).run fresh).2
    exactChannel actual = result.1.1 ∧ actual.rng.get 0 = result.2 ∧
    ∀ sample : FrameIndex, actual.frame 0 sample =
      (DSP.Resynthesis.ifft (m := 16384) result.1.2).sample sample.val * state.window sample := by
  dsimp only
  rw [← processOneSpectrum_fresh state]
  exact processOne_refines { state with traversal := none } math rfl inverse

end

end DSP.Resynthesis.FrameStorage
