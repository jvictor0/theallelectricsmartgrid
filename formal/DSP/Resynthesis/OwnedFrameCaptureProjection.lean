import DSP.Resynthesis.OwnedFrameProjection

namespace DSP.Resynthesis.FrameRuntime

noncomputable section

private theorem outputIgnored {samples : Nat} [NeZero samples] (controls : Lanes (Controls ℝ))
    (state : ExactOwnedFrame samples) (output : FourierStorage.OwnedSamples (Lanes ℝ) samples)
    (queue : PriorityQueueStorage.View ℝ (Fin 4094) 4096) :
    spectralView controls {state with transform.output := output, queue := queue} =
      {spectralView controls state with queue := queue} := rfl

attribute [local irreducible] spectralView analyzeOwned trackOwned synthesizeOwnedSpectrum synthesizeOwned
  resetUnavailable analysisView trackingView synthesisView

set_option maxHeartbeats 12000 in
private theorem renderExactOwned_spectral {samples : Nat} [NeZero samples]
    (draw : StateM Nat ℝ) (input : CaptureInput ℝ) (state : ExactOwnedFrame samples)
    (captured : (captureView input state).1 = true) :
    letI := exactOwnedTransform samples
    let math := exactOwnedMath (samples := samples) draw
    let initial := (captureView input state).2
    let spectral := ((synthesizeOwned math input.controls).run initial).2
    let output := (exactOwnedTransform samples).inverse spectral.transform.synthesis.spectrum
    (renderExactOwned draw input).run state =
      (true, {spectral with transform.output := ⟨output⟩, queue := state.queue}) := by
  letI := exactOwnedTransform samples
  exact renderOwnedWith_capture (exactOwnedMath (samples := samples) draw) input state captured

private theorem projectStages {S T : Type} (project : S → T)
    (analyze track synthesize : StateM S PUnit) (analysis tracking synthesis : StateM T PUnit)
    (analyzed : ∀ s, project (analyze.run s).2 = (analysis.run (project s)).2)
    (tracked : ∀ s, project (track.run s).2 = (tracking.run (project s)).2)
    (synthesized : ∀ s, project (synthesize.run s).2 = (synthesis.run (project s)).2)
    (finish : S → S) (restore : T → T) (finalized : ∀ s, project (finish s) = restore (project s))
    (initial : S) (result : Bool × S)
    (rendered : result = (true, finish (((do analyze; track; synthesize : StateM S PUnit).run initial).2))) :
    result.1 = true ∧
      project result.2 = restore (synthesis.run ((tracking.run ((analysis.run (project initial)).2)).2)).2 := by
  rw [rendered]
  simp only [StorageRun.runBind, finalized, synthesized, tracked, analyzed, eq_self, and_self]

set_option maxHeartbeats 12000 in
/-- The launched grain uses the three spectral stages in order. This theorem
carries their representation relation through the production capture branch. -/
theorem renderExactOwned_projects_of {samples : Nat} [NeZero samples]
    (draw : StateM Nat ℝ) (input : CaptureInput ℝ) (state : ExactOwnedFrame samples)
    (analysis : letI := exactOwnedTransform samples
      ProjectsView input.controls (analyzeOwned (exactOwnedMath (samples := samples) draw) input.controls)
        (analysisView input.controls))
    (tracking : letI := exactOwnedTransform samples
      ProjectsView input.controls (trackOwned (exactOwnedMath (samples := samples) draw)) (trackingView draw))
    (synthesis : letI := exactOwnedTransform samples
      ProjectsView input.controls (synthesizeOwnedSpectrum (exactOwnedMath (samples := samples) draw) input.controls)
        synthesisView)
    (captured : (captureView input state).1 = true) :
    let initial := spectralView input.controls (captureView input state).2
    let expected := runViews draw input.controls initial
    let result := (renderExactOwned draw input).run state
    result.1 = true ∧ spectralView input.controls result.2 = {expected with queue := state.queue} := by
  letI := exactOwnedTransform samples
  let math := exactOwnedMath (samples := samples) draw
  let finish (spectral : ExactOwnedFrame samples) : ExactOwnedFrame samples :=
    {spectral with
      transform.output := ⟨(exactOwnedTransform samples).inverse spectral.transform.synthesis.spectrum⟩
      queue := state.queue}
  apply projectStages (spectralView input.controls)
    (analyzeOwned math input.controls) (trackOwned math) (synthesizeOwnedSpectrum math input.controls)
    (analysisView input.controls) (trackingView draw) synthesisView analysis tracking synthesis
    finish (fun view => {view with queue := state.queue})
    (fun view => outputIgnored input.controls view _ state.queue)
    (captureView input state).2
  have rendered := renderExactOwned_spectral draw input state captured
  unfold synthesizeOwned at rendered
  exact rendered

end
end DSP.Resynthesis.FrameRuntime
