import DSP.Resynthesis.FrameRuntime
import DSP.Resynthesis.FrameExactProof
import DSP.Resynthesis.SpectrumSilentGainProof

namespace DSP.Resynthesis.FrameRuntime

open FrameStorage (RuntimeInput)
open SpectrumStorage (Lane Bin forLanes)

noncomputable section

/-- The frame's packed state in the exact arithmetic interpretation. -/
abbrev ExactFrame := Frame ℝ ℝ ℝ Nat

@[implicit_reducible] def exactTransform : FourierStorage.Transform (Lanes ℝ) 4096 16384 where
  forward input :=
    let transform := FourierStorage.exact (n := 4096) (m := 16384) (lanes := 4)
    let result := transform.forward ⟨input.table.map Vector.get⟩
    ⟨result.real.map Vector.ofFn, result.imag.map Vector.ofFn⟩
  inverse input :=
    let transform := FourierStorage.exact (n := 4096) (m := 16384) (lanes := 4)
    let result := transform.inverse ⟨input.real.map Vector.get, input.imag.map Vector.get⟩
    ⟨result.table.map Vector.ofFn⟩

def exactSynthesisMath : SpectrumStorage.SynthesisMath ExactFrame ℝ ℝ where
  ratio shift := pure (exactMath.intPhase shift.numerator / exactMath.intPhase shift.denominator)
  round angle := pure (exactMath.phaseRound angle)
  polar magnitude angle := pure (exactMath.polar magnitude angle)
  silentGain gain := decide (gain = 0)

@[implicit_reducible] def exactFrameAccess [FourierStorage.Transform (Lanes ℝ) 4096 16384] :
    FrameStorage.FrameAccess ExactFrame ℝ ℝ (samples := 16384) :=
  frameAccess Real.sqrt (fun imag real => exactMath.phase ⟨real, imag⟩)
    (fun cosine => 0.5 * (1 - cosine)) exactMath.slewCoefficient

@[implicit_reducible] def exactTraversal (draw : Nat → ℝ × Nat) :
    PVDR.Storage.Traversal ExactFrame ℝ ℝ 4096 := traversal draw

def runExact [FourierStorage.Transform (Lanes ℝ) 4096 16384]
    (draw : StateM Nat ℝ) (input : RuntimeInput ℝ ℝ) : StateM ExactFrame PUnit :=
  run id id Nat.cast Nat.cast exactMath.phaseFloor
    Real.sqrt (fun imag real => exactMath.phase ⟨real, imag⟩)
    (fun cosine => 0.5 * (1 - cosine)) exactMath.slewCoefficient draw.run exactSynthesisMath input

/-- In the packed layout, all observations during zero gain preserve the
state, and writing back the same complex coefficient preserves the row. -/
theorem exactSynthesis_zeroGain (count : Fin 5) :
    letI := renderStorage exactSynthesisMath
    SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt count exactSynthesisMath =
    SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt count
      { exactSynthesisMath with silentGain := fun _ => false } := by
  letI := renderStorage exactSynthesisMath
  apply SpectrumStorage.synthesize_skipZero_eq count
  · refine ⟨?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_⟩
    · intros; rfl
    · intros; rfl
    · intros; rfl
    · intros; rfl
    · intros; rfl
    · intros; rfl
    · intros; rfl
    · intro angle state
      change (exactMath.polar 0 angle, state) = _
      simp [exactMath]
    · intros; rfl
    · exact setCoefficient_read
  · intro gain equal
    exact of_decide_eq_true equal

private theorem oneLane {S : Type} (step : Lane → StateM S PUnit) : forLanes 1 step = step 0 := by
  unfold forLanes
  change Fin.foldlM (0 + 1) _ _ = _
  simp [Fin.foldlM_succ]

/-- The exact process entry uses the packed accessors for the same five
stages as the exported numeric specializations. -/
theorem runExact_process_mono [FourierStorage.Transform (Lanes ℝ) 4096 16384]
    (draw : StateM Nat ℝ) (requested : Lanes ℝ) :
    letI := exactFrameAccess
    letI := exactTraversal draw.run
    letI := renderStorage exactSynthesisMath
    let input : RuntimeInput ℝ ℝ := ⟨⟨.process, 1, 16384, 0, 0⟩, requested, 0, true, 0⟩
    runExact draw input = (do
      FrameStorage.analyzeFrame id Nat.cast Nat.cast exactMath.phaseFloor 1 input.prepareLane
      FrameStorage.trackLane (S := ExactFrame) (samples := 16384) id id (1024 : ℝ) true 0 0
      SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt 1
        { exactSynthesisMath with silentGain := fun _ => false }
      FrameStorage.FrameAccess.ifft
      FrameStorage.applyWindow 1 16384) := by
  letI := exactFrameAccess
  letI := exactTraversal draw.run
  letI := renderStorage exactSynthesisMath
  have hop : exactMath.natPhase 1024 = (1024 : ℝ) := by norm_num [exactMath]
  dsimp only
  unfold runExact run FrameStorage.runRuntime FrameStorage.run
  simp only [FrameStorage.processFrame, bind_assoc]
  change (do
      FrameStorage.analyzeFrame id Nat.cast Nat.cast exactMath.phaseFloor 1 _
      forLanes 1 (FrameStorage.trackLane id id (exactMath.natPhase 1024) true 0)
      SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt 1 exactSynthesisMath
      FrameStorage.FrameAccess.ifft
      FrameStorage.applyWindow 1 16384) = _
  simp only [hop, oneLane, exactSynthesis_zeroGain]

end
end DSP.Resynthesis.FrameRuntime
