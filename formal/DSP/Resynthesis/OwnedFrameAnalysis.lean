import DSP.Resynthesis.OwnedFrameProjection

namespace DSP.Resynthesis.FrameRuntime

open FrameStorage (FrameAccess Measurement)
open SpectrumStorage (Lane Bin forLanes)

set_option maxHeartbeats 15000

noncomputable section

private theorem branch_bind {M : Type → Type} [Monad M] {A B : Type} (p : Prop) [Decidable p]
    (left right : M A) (next : A → M B) :
    (if p then left >>= next else right >>= next) = ((if p then left else right) >>= next) := by
  split <;> rfl

private theorem analysisStages {S T : Type} {initial previous current : S → T → Prop}
    {lSetup lPrevious lPrime lCurrent lAnalyze : StateM S PUnit}
    {rSetup rPrevious rPrime rCurrent rAnalyze : StateM T PUnit}
    (setup : RelatedRun initial lSetup rSetup)
    (fftPrevious : ∀ s t, initial s t → previous (lPrevious.run s).2 (rPrevious.run t).2)
    (prime : RelatedRun previous lPrime rPrime)
    (fftCurrent : ∀ s t, previous s t → current (lCurrent.run s).2 (rCurrent.run t).2)
    (analyze : RelatedRun current lAnalyze rAnalyze)
    (s : S) (t : T) (start : initial s t) :
    current ((do lSetup; lPrevious; lPrime; lCurrent; lAnalyze : StateM S PUnit).run s).2
      ((do rSetup; rPrevious; rPrime; rCurrent; rAnalyze : StateM T PUnit).run t).2 := by
  simp only [StorageRun.runBind]
  exact (analyze _ _ (fftCurrent _ _ (prime _ _ (fftPrevious _ _ (setup s t start).2)).2)).2

private abbrev Access (samples : Nat) := FrameAccess (ExactOwnedFrame samples) ℝ ℝ (samples := samples)

@[implicit_reducible] private def analysisAccess (samples : Nat) [transform : FourierStorage.Transform (Lanes ℝ) 4096 samples] : Access samples :=
  ownedFrameAccess Real.sqrt (fun imag real => exactMath.phase ⟨real, imag⟩) exactMath.slewCoefficient (fun _ => 0)

@[implicit_reducible] private def legacyAccess [transform : FourierStorage.Transform (Lanes ℝ) 4096 16384] : FrameAccess ExactFrame ℝ ℝ (samples := 16384) :=
  @exactFrameAccess transform

section Storage

variable {samples : Nat} [own : FourierStorage.Transform (Lanes ℝ) 4096 samples]
  [legacy : FourierStorage.Transform (Lanes ℝ) 4096 16384]

private def windows (previous : Bool) (view : ExactFrame) : FourierStorage.Spectrum (Lanes ℝ) 4096 :=
  if previous then view.previousTransform.analysis else view.transform.analysis

private def Related (controls : Lanes (Controls ℝ)) (previous : Option Bool)
    (s : ExactOwnedFrame samples) (t : ExactFrame) : Prop :=
  spectralViewWith (transform := own) controls s = t ∧ ∀ flag, previous = some flag → s.transform.analysis.spectrum = windows flag t

private theorem prepare_projects (controls : Lanes (Controls ℝ)) (lane : Lane) :
    RelatedRun (Related (samples := samples) controls none)
      ((analysisAccess samples (transform := own)).setSlewCutoff lane (controls.get lane).slewUp)
      ((legacyAccess (transform := legacy)).setSlewCutoff lane ((controls.map Controls.slewUp).get lane)) := by
  rintro s _ ⟨rfl, _⟩
  rw [show (controls.map Controls.slewUp).get lane = (controls.get lane).slewUp from
    Vector.getElem_map Controls.slewUp lane.isLt]
  exact ⟨rfl, rfl, by simp⟩

private theorem fft_projects (forwardAgrees : own.forward = legacy.forward)
    (controls : Lanes (Controls ℝ)) (previous : Bool) (before : Option Bool)
    (s : ExactOwnedFrame samples) (t : ExactFrame) (h : Related controls before s t) :
    Related controls (some previous) (((analysisAccess samples (transform := own)).fft previous).run s).2
      (((legacyAccess (transform := legacy)).fft previous).run t).2 := by
  obtain ⟨rfl, _⟩ := h
  cases previous
  · let view : ExactFrame := spectralViewWith (transform := own) controls s
    let update (spectrum : FourierStorage.Spectrum (Lanes ℝ) 4096) : ExactFrame :=
      {view with transform.analysis := spectrum}
    have same := congrFun forwardAgrees s.transform.current.samples
    refine ⟨congrArg update same, ?_⟩
    intro flag equal
    cases equal
    exact same
  · let view : ExactFrame := spectralViewWith (transform := own) controls s
    let update (spectrum : FourierStorage.Spectrum (Lanes ℝ) 4096) : ExactFrame :=
      {view with previousTransform.analysis := spectrum}
    have same := congrFun forwardAgrees s.transform.previous.samples
    refine ⟨congrArg update same, ?_⟩
    intro flag equal
    cases equal
    exact same

private theorem measurement_projects (controls : Lanes (Controls ℝ)) (previous : Bool) (lane : Lane) (bin : Bin) :
    RelatedRun (Related (samples := samples) controls (some previous))
      ((analysisAccess samples (transform := own)).measurement lane bin)
      ((if previous then (legacyAccess (transform := legacy)).previousMeasurement else (legacyAccess (transform := legacy)).measurement) lane bin) := by
  rintro s _ ⟨rfl, observed⟩
  have spectrum := observed previous rfl
  let read (sp : FourierStorage.Spectrum (Lanes ℝ) 4096) : Measurement ℝ :=
    let real := readBin sp.real lane bin
    let imag := readBin sp.imag lane bin
    ⟨Real.sqrt (real * real + imag * imag), exactMath.phase ⟨real, imag⟩⟩
  cases previous
  · refine ⟨?_, rfl, observed⟩
    change read s.transform.analysis.spectrum = read (spectralViewWith (transform := own) controls s).transform.analysis
    exact congrArg read spectrum
  · refine ⟨?_, rfl, observed⟩
    change read s.transform.analysis.spectrum = read (spectralViewWith (transform := own) controls s).previousTransform.analysis
    exact congrArg read spectrum

private theorem setPrevious_projects (controls : Lanes (Controls ℝ)) (lane : Lane) (bin : Bin) (value : Measurement ℝ) :
    RelatedRun (Related (samples := samples) controls (some true))
      ((analysisAccess samples (transform := own)).setPrevious lane bin value) ((legacyAccess (transform := legacy)).setPrevious lane bin value) := by
  rintro s _ ⟨rfl, same⟩
  exact ⟨rfl, rfl, same⟩

private theorem setCurrent_projects (controls : Lanes (Controls ℝ)) (lane : Lane) (bin : Bin)
    (value : Measurement ℝ) (omega : ℝ) :
    RelatedRun (Related (samples := samples) controls (some false))
      ((analysisAccess samples (transform := own)).setCurrent lane bin value omega) ((legacyAccess (transform := legacy)).setCurrent lane bin value omega) := by
  rintro s _ ⟨rfl, same⟩
  exact ⟨rfl, rfl, same⟩

private theorem setMagnitude_projects (controls : Lanes (Controls ℝ)) (lane : Lane) (bin : Bin) (value : ℝ) :
    RelatedRun (Related (samples := samples) controls (some false))
      ((analysisAccess samples (transform := own)).setMagnitude lane bin value) ((legacyAccess (transform := legacy)).setMagnitude lane bin value) := by
  rintro s _ ⟨rfl, same⟩
  exact ⟨rfl, rfl, same⟩

private theorem prime_projects (controls : Lanes (Controls ℝ)) :
    let left := analysisAccess samples (transform := own)
    let right := legacyAccess (transform := legacy)
    RelatedRun (Related controls (some true))
      (FrameStorage.primeCoefficients (frame := left) 4 left.previousMeasurement)
      (FrameStorage.primeCoefficients (frame := right) 4 right.previousMeasurement) := by
  dsimp only
  unfold FrameStorage.primeCoefficients forLanes FrameStorage.forBins
  apply RelatedRun.finFold
  intro _ _
  apply RelatedRun.finFold
  intro _ _
  apply RelatedRun.bind (measurement_projects controls true _ _)
  intro value
  exact setPrevious_projects controls _ _ value

private theorem coefficients_projects (controls : Lanes (Controls ℝ)) :
    let left := analysisAccess samples (transform := own)
    let right := legacyAccess (transform := legacy)
    RelatedRun (Related controls (some false))
      (FrameStorage.analyzeCoefficients (frame := left) id Nat.cast Nat.cast exactMath.phaseFloor 4
        (fun cutoff => pure (exactMath.slewCoefficient cutoff)))
      (FrameStorage.analyzeCoefficients (frame := right) id Nat.cast Nat.cast exactMath.phaseFloor 4
        right.slewCoefficient) := by
  let left := analysisAccess samples (transform := own)
  let right := legacyAccess (transform := legacy)
  change RelatedRun (Related controls (some false))
    (FrameStorage.analyzeCoefficients (frame := left) id Nat.cast Nat.cast exactMath.phaseFloor 4 _)
    (FrameStorage.analyzeCoefficients (frame := right) id Nat.cast Nat.cast exactMath.phaseFloor 4 _)
  unfold FrameStorage.analyzeCoefficients forLanes FrameStorage.forBins
  apply RelatedRun.finFold
  intro _ _
  apply RelatedRun.bind (left := left.slewCutoff _) (right := right.slewCutoff _)
  · rintro s _ ⟨rfl, h⟩
    exact ⟨rfl, rfl, h⟩
  intro cutoff
  simp only [branch_bind]
  apply RelatedRun.bind
  · rintro s _ ⟨rfl, h⟩
    split <;> exact ⟨rfl, rfl, h⟩
  intro alpha
  apply RelatedRun.finFold
  intro _ _
  apply RelatedRun.bind (measurement_projects controls false _ _)
  intro value
  apply RelatedRun.bind (left := left.previousPhase _ _) (right := right.previousPhase _ _)
  · rintro s _ ⟨rfl, h⟩
    exact ⟨rfl, rfl, h⟩
  intro previous
  apply RelatedRun.bind (setCurrent_projects controls _ _ value _)
  intro _
  apply RelatedRun.bind (left := left.magnitude _ _) (right := right.magnitude _ _)
  · rintro s _ ⟨rfl, h⟩
    exact ⟨rfl, rfl, h⟩
  intro old
  exact setMagnitude_projects controls _ _ (slewMagnitude old value.magnitude alpha)

private theorem ownedAnalysis_projectsWith (forwardAgrees : own.forward = legacy.forward)
    (draw : StateM Nat ℝ) (controls : Lanes (Controls ℝ)) (state : ExactOwnedFrame samples) :
    spectralViewWith (transform := own) controls ((analyzeOwned (exactOwnedMath (samples := samples) draw) controls).run state).2 =
      ((analysisViewWith (transform := legacy) controls).run (spectralViewWith (transform := own) controls state)).2 := by
  let left := analysisAccess samples (transform := own)
  let right := legacyAccess (transform := legacy)
  let setupLeft := forLanes 4 fun lane => left.setSlewCutoff lane (controls.get lane).slewUp
  let setupRight := forLanes 4 fun lane => right.setSlewCutoff lane ((controls.map Controls.slewUp).get lane)
  have prepared : RelatedRun (Related controls none) setupLeft setupRight := by
    unfold setupLeft setupRight forLanes
    exact RelatedRun.finFold (fun _ _ => prepare_projects controls _) _
  let view := spectralViewWith (transform := own) controls state
  have stage := analysisStages prepared (fft_projects forwardAgrees controls true none)
    (prime_projects controls) (fft_projects forwardAgrees controls false (some true))
    (coefficients_projects controls) state view ⟨rfl, by simp⟩
  exact stage.1

end Storage

theorem ownedAnalysis_projects {samples : Nat} [NeZero samples]
    (draw : StateM Nat ℝ) (controls : Lanes (Controls ℝ)) :
    letI := exactOwnedTransform samples
    ProjectsView controls (analyzeOwned (exactOwnedMath (samples := samples) draw) controls) (analysisView controls) := by
  intro state
  exact ownedAnalysis_projectsWith (own := exactOwnedTransform samples) (legacy := exactTransform) rfl draw controls state

end
end DSP.Resynthesis.FrameRuntime
