import DSP.Resynthesis.OwnedFrameProjection

namespace DSP.Resynthesis.FrameRuntime

open SpectrumStorage (Lane Bin Oscillator RenderStorage SynthesisMath Visit)

noncomputable section

section Render

variable {S T : Type} [left : RenderStorage S ℝ ℝ] [right : RenderStorage T ℝ ℝ]
  (related : S → T → Prop) (lm : SynthesisMath S ℝ ℝ) (rm : SynthesisMath T ℝ ℝ)

/-- Reads agree and every write maintains the representation relation. -/
structure SynthesisAgreement : Prop where
  controls : ∀ lane, RelatedRun related (left.controls lane) (right.controls lane)
  size : ∀ lane, RelatedRun related (left.graphSize lane) (right.graphSize lane)
  visit : ∀ lane index, RelatedRun related (left.visitAt lane index) (right.visitAt lane index)
  gate : ∀ lane index, RelatedRun related (left.gate lane index) (right.gate lane index)
  analysisPhase : ∀ lane index, RelatedRun related (left.analysisPhase lane index) (right.analysisPhase lane index)
  omega : ∀ lane index, RelatedRun related (left.omega lane index) (right.omega lane index)
  setOmega : ∀ lane index value, RelatedRun related (left.setOmega lane index value) (right.setOmega lane index value)
  magnitude : ∀ lane index, RelatedRun related (left.synthesisMagnitude lane index) (right.synthesisMagnitude lane index)
  phase : ∀ lane osc index, RelatedRun related (left.phase lane osc index) (right.phase lane osc index)
  setPhase : ∀ lane osc index value, RelatedRun related (left.setPhase lane osc index value)
    (right.setPhase lane osc index value)
  clear : RelatedRun related left.clearOutput right.clearOutput
  coefficient : ∀ lane bin, RelatedRun related (left.coefficient lane bin) (right.coefficient lane bin)
  setCoefficient : ∀ lane bin c, RelatedRun related (left.setCoefficient lane bin c) (right.setCoefficient lane bin c)
  polar : ∀ r p, RelatedRun related (lm.polar r p) (rm.polar r p)
  ratio : ∀ shift, RelatedRun related (lm.ratio shift) (rm.ratio shift)
  round : ∀ x, RelatedRun related (lm.round x) (rm.round x)
  silent : lm.silentGain = rm.silentGain

variable {related lm rm} (h : SynthesisAgreement related lm rm)
include h

private theorem visits_projects (lane : Lane) {l : Visit ℝ → StateM S PUnit} {r : Visit ℝ → StateM T PUnit}
    (step : ∀ visit, RelatedRun related (l visit) (r visit)) :
    RelatedRun related (SpectrumStorage.forVisits lane l) (SpectrumStorage.forVisits lane r) := by
  unfold SpectrumStorage.forVisits
  apply RelatedRun.bind (h.size lane)
  intro count
  apply RelatedRun.finFold
  intro _ index
  exact RelatedRun.bind (h.visit lane _) step

private theorem fixup_projects (lane : Lane) (osc : Oscillator) (detune : ℝ) :
    RelatedRun related (SpectrumStorage.fixup id lane osc detune)
      (SpectrumStorage.fixup id lane osc detune) := by
  unfold SpectrumStorage.fixup
  apply visits_projects h
  intro visit
  dsimp only
  split
  · apply RelatedRun.bind (h.phase lane osc _)
    intro _
    apply RelatedRun.bind (h.analysisPhase lane _)
    intro _
    apply RelatedRun.bind (h.gate lane _)
    intro _
    exact h.setPhase lane osc _ _
  · apply RelatedRun.bind (h.phase lane osc _)
    intro _
    apply RelatedRun.bind (h.omega lane _)
    intro _
    apply RelatedRun.bind (h.setOmega lane _ _)
    intro _
    exact h.setPhase lane osc _ _

private theorem scatter_projects (lane : Lane) (bin : Bin) (radius angle : ℝ) :
    RelatedRun related (SpectrumStorage.scatter lane bin radius angle lm.polar)
      (SpectrumStorage.scatter lane bin radius angle rm.polar) := by
  unfold SpectrumStorage.scatter
  apply RelatedRun.bind (h.coefficient lane bin)
  intro _
  apply RelatedRun.bind (h.polar radius angle)
  intro _
  exact h.setCoefficient lane bin _

private theorem dry_projects (lane : Lane) (osc : Oscillator) (gain : ℝ) :
    RelatedRun related (SpectrumStorage.accumulateDry lane osc gain lm.polar)
      (SpectrumStorage.accumulateDry lane osc gain rm.polar) := by
  unfold SpectrumStorage.accumulateDry
  apply RelatedRun.finFold
  intro _ bin
  apply RelatedRun.bind (h.magnitude lane bin)
  intro _
  apply RelatedRun.bind (h.phase lane osc bin)
  intro _
  exact scatter_projects h lane bin _ _

private theorem shifted_projects (lane : Lane) (osc : Oscillator) (gain : ℝ) (shift : PitchRatio) :
    RelatedRun related (SpectrumStorage.accumulateShifted id Nat.cast Nat.cast lane osc gain shift lm)
      (SpectrumStorage.accumulateShifted id Nat.cast Nat.cast lane osc gain shift rm) := by
  unfold SpectrumStorage.accumulateShifted
  apply RelatedRun.bind (h.ratio shift)
  intro scale
  apply visits_projects h
  intro visit
  split
  · exact RelatedRun.pure _
  · apply RelatedRun.bind (h.omega lane _)
    intro _
    apply RelatedRun.bind (h.round _)
    intro _
    apply RelatedRun.bind (h.phase lane osc _)
    intro _
    dsimp only
    split
    · exact RelatedRun.pure _
    · apply RelatedRun.bind (h.magnitude lane _)
      intro _
      exact scatter_projects h lane _ _ _

private theorem accumulate_projects (lane : Lane) (osc : Oscillator) (gain : ℝ) (shift : PitchRatio) :
    RelatedRun related (SpectrumStorage.accumulate id Nat.cast Nat.cast lane osc gain shift lm)
      (SpectrumStorage.accumulate id Nat.cast Nat.cast lane osc gain shift rm) := by
  unfold SpectrumStorage.accumulate
  split
  · exact dry_projects h lane osc gain
  · exact shifted_projects h lane osc gain shift

theorem spectrum_projects (count : Fin 5) :
    RelatedRun related (SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt count lm)
      (SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt count rm) := by
  unfold SpectrumStorage.synthesize
  apply RelatedRun.bind h.clear
  intro _
  unfold SpectrumStorage.forLanes
  apply RelatedRun.finFold
  intro _ index
  let lane : Lane := ⟨index.val, by have := index.isLt; have := count.isLt; omega⟩
  apply RelatedRun.bind (h.controls lane)
  intro controls
  apply RelatedRun.bind (RelatedRun.finFold (fun _ osc => fixup_projects h _ osc _) _)
  intro _
  apply RelatedRun.finFold
  intro _ osc
  dsimp only
  simp only [h.silent]
  let gain := max 0 (fadeWeight controls.fade) * gainFor Real.sqrt controls.unisonGain osc
  have wet : RelatedRun related
      (if rm.silentGain gain then pure () else SpectrumStorage.accumulate id Nat.cast Nat.cast lane osc gain controls.shift lm)
      (if rm.silentGain gain then pure () else SpectrumStorage.accumulate id Nat.cast Nat.cast lane osc gain controls.shift rm) := by
    split
    · exact RelatedRun.pure _
    · exact accumulate_projects h lane osc gain controls.shift
  split
  · exact wet
  · exact RelatedRun.bind (dry_projects h lane osc _) (fun _ => wet)

end Render

private abbrev ExactSpectrum := FourierStorage.Spectrum (Lanes ℝ) 4096

private def clearColumnBin (bin : Fin 2048) : StateM ExactSpectrum PUnit :=
  modify fun spectrum =>
    ⟨spectrum.real.set bin (Vector.ofFn fun _ => 0), spectrum.imag.set bin (Vector.ofFn fun _ => 0)⟩

private theorem clearSpectrumAgrees (initial : ExactSpectrum) :
    ((Fin.foldlM 2048 (fun _ bin => FourierStorage.OwnedSpectrum.clearBin bin) PUnit.unit).run
      (⟨initial⟩ : FourierStorage.OwnedSpectrum (Lanes ℝ) 4096)).2.spectrum =
    ((Fin.foldlM 2048 (fun _ bin => clearColumnBin bin) PUnit.unit).run initial).2 := by
  have cleared := StorageRun.finFold (embed := FourierStorage.OwnedSpectrum.mk)
    (left := fun _ bin => FourierStorage.OwnedSpectrum.clearBin (n := 4096) bin)
    (right := fun _ bin => clearColumnBin bin)
    (fun _ _ _ => rfl) PUnit.unit
  exact congrArg (fun result => result.2.spectrum) (cleared initial)

theorem ownedSynthesis_projects {samples : Nat} [NeZero samples]
    (draw : StateM Nat ℝ) (controls : Lanes (Controls ℝ)) :
    letI := exactOwnedTransform samples
    ProjectsView controls (synthesizeOwnedSpectrum (exactOwnedMath (samples := samples) draw) controls) synthesisView := by
  letI := exactOwnedTransform samples
  let lm := (exactOwnedMath (samples := samples) draw).synthesis
  letI lhs := ownedRenderStorage lm controls
  letI rhs := renderStorage exactSynthesisMath
  let related (s : ExactOwnedFrame samples) (t : ExactFrame) := spectralView controls s = t
  have agreement : SynthesisAgreement related lm exactSynthesisMath := by
    refine ⟨?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, rfl⟩
    · rintro lane state _ rfl
      exact ⟨rfl, rfl⟩
    · rintro lane state _ rfl
      refine ⟨?_, rfl⟩
      change (state.graph.get lane).size = (graphColumns state.graph).size.get lane
      simp [graphColumns, Vector.get]
    · rintro lane bin state _ rfl
      refine ⟨?_, rfl⟩
      let slot : Fin 2048 := ⟨bin.val, by have := bin.isLt; omega⟩
      let visit := (state.graph.get lane).visits.get slot
      change (⟨activeBin visit.bin.index, ⟨activeBin visit.parent.index, visit.delta, visit.small⟩⟩ : Visit ℝ) =
        ⟨activeBin (((graphColumns state.graph).bins.get lane).get slot),
          readLink (graphColumns state.graph) lane slot⟩
      simp [visit, readLink, graphColumns, Vector.get]
    · rintro lane bin state _ rfl
      refine ⟨?_, rfl⟩
      change ((state.graph.get lane).gates.get bin.coefficient).tag =
        ((graphColumns state.graph).gates.get lane).get bin.coefficient
      simp [graphColumns, Vector.get]
    · rintro lane bin state _ rfl; exact ⟨rfl, rfl⟩
    · rintro lane bin state _ rfl; exact ⟨rfl, rfl⟩
    · rintro lane bin value state _ rfl; exact ⟨rfl, rfl⟩
    · rintro lane bin state _ rfl; exact ⟨rfl, rfl⟩
    · rintro lane osc bin state _ rfl; exact ⟨rfl, rfl⟩
    · rintro lane osc bin value state _ rfl; exact ⟨rfl, rfl⟩
    · rintro state _ rfl
      refine ⟨Subsingleton.elim _ _, ?_⟩
      let view := spectralView controls state
      let update (spectrum : ExactSpectrum) : ExactFrame := {view with transform.synthesis := spectrum}
      exact congrArg update (clearSpectrumAgrees state.transform.synthesis.spectrum)
    · rintro lane bin state _ rfl; exact ⟨rfl, rfl⟩
    · rintro lane bin value state _ rfl; exact ⟨rfl, rfl⟩
    · rintro r p state _ rfl; exact ⟨rfl, rfl⟩
    · rintro shift state _ rfl; exact ⟨rfl, rfl⟩
    · rintro x state _ rfl; exact ⟨rfl, rfl⟩
  intro state
  exact (spectrum_projects agreement 4 state (spectralView controls state) rfl).2

end
end DSP.Resynthesis.FrameRuntime
