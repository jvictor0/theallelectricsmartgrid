import DSP.Resynthesis.FrameRuntimeProof
import DSP.Resynthesis.StorageSimulation

namespace DSP.Resynthesis.FrameRuntime

open SpectrumStorage (Lane Bin Oscillator)

noncomputable section

private def renderContext (base state : ExactFrame) : ExactFrame :=
  { state with
    omega := base.omega
    oscillatorPhase := base.oscillatorPhase
    transform.synthesis := base.transform.synthesis }

local notation "render" => renderStorage exactSynthesisMath
private def unskipped : SpectrumStorage.SynthesisMath ExactFrame ℝ ℝ :=
  { exactSynthesisMath with silentGain := fun _ => false }

private theorem visits_preserve (base : ExactFrame) (lane : Lane)
    (step : SpectrumStorage.Visit ℝ → StateM ExactFrame PUnit)
    (each : ∀ visit, Preserves (renderContext base) (step visit)) :
    Preserves (renderContext base) (@SpectrumStorage.forVisits ExactFrame ℝ ℝ render lane step) := by
  unfold SpectrumStorage.forVisits
  apply Preserves.bind (fun _ => rfl)
  intro size
  apply Preserves.finFold
  intro _ _
  exact Preserves.bind (fun _ => rfl) each

private theorem fixup_preserves (base : ExactFrame) (lane : Lane) (osc : Oscillator) (detune : ℝ) :
    letI := render
    Preserves (renderContext base) (SpectrumStorage.fixup id lane osc detune) := by
  letI := render
  unfold SpectrumStorage.fixup
  apply visits_preserve
  intro visit
  dsimp only
  split
  · apply Preserves.bind (fun _ => rfl)
    intro old
    apply Preserves.bind (fun _ => rfl)
    intro analysis
    apply Preserves.bind (fun _ => rfl)
    intro gate state
    rfl
  · apply Preserves.bind (fun _ => rfl)
    intro rootPhase
    apply Preserves.bind (fun _ => rfl)
    intro rootOmega
    apply Preserves.bind (fun _ => rfl)
    intro _ state
    rfl

private theorem scatter_preserves (base : ExactFrame) (lane : Lane) (bin : Bin) (radius angle : ℝ) :
    letI := render
    Preserves (renderContext base) (SpectrumStorage.scatter lane bin radius angle unskipped.polar) := by
  letI := render
  unfold SpectrumStorage.scatter
  apply Preserves.bind (fun _ => rfl)
  intro prior
  apply Preserves.bind (fun _ => rfl)
  intro addend state
  rfl

private theorem dry_preserves (base : ExactFrame) (lane : Lane) (osc : Oscillator) (gain : ℝ) :
    letI := render
    Preserves (renderContext base) (SpectrumStorage.accumulateDry lane osc gain unskipped.polar) := by
  letI := render
  unfold SpectrumStorage.accumulateDry
  apply Preserves.finFold
  intro _ bin
  apply Preserves.bind (fun _ => rfl)
  intro magnitude
  apply Preserves.bind (fun _ => rfl)
  intro angle
  exact scatter_preserves base lane bin (gain * magnitude) angle

private theorem shifted_preserves (base : ExactFrame) (lane : Lane) (osc : Oscillator)
    (gain : ℝ) (ratio : PitchRatio) :
    letI := render
    Preserves (renderContext base) (SpectrumStorage.accumulateShifted id Nat.cast Nat.cast lane osc gain ratio unskipped) := by
  letI := render
  unfold SpectrumStorage.accumulateShifted
  apply Preserves.bind (fun _ => rfl)
  intro scale
  apply visits_preserve
  intro visit
  dsimp only
  split
  · exact Preserves.pure _
  · apply Preserves.bind (fun _ => rfl)
    intro frequency
    apply Preserves.bind (fun _ => rfl)
    intro rounded
    apply Preserves.bind (fun _ => rfl)
    intro phase
    split
    · exact Preserves.pure _
    · apply Preserves.bind (fun _ => rfl)
      intro magnitude
      exact scatter_preserves base lane _ (gain * magnitude) _

private theorem accumulate_preserves (base : ExactFrame) (lane : Lane) (osc : Oscillator)
    (gain : ℝ) (ratio : PitchRatio) :
    letI := render
    Preserves (renderContext base) (SpectrumStorage.accumulate id Nat.cast Nat.cast lane osc gain ratio unskipped) := by
  letI := render
  unfold SpectrumStorage.accumulate
  split
  · exact dry_preserves base lane osc gain
  · exact shifted_preserves base lane osc gain ratio

private theorem clear_preserves (base : ExactFrame) :
    Preserves (renderContext base) (render).clearOutput := by
  intro state
  -- The frame focus installs the modified spectrum, which the observation erases.
  rfl

theorem packedSynthesis_preserves (state : ExactFrame) (count : Fin 5) :
    letI := render
    let next :=
      (SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt count exactSynthesisMath).run state |>.2
    { next with
      omega := state.omega
      oscillatorPhase := state.oscillatorPhase
      transform.synthesis := state.transform.synthesis } = state := by
  letI := render
  have preserved : Preserves (renderContext state)
      (SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt count unskipped) := by
    unfold SpectrumStorage.synthesize
    simp only [unskipped, Bool.false_eq_true, if_false]
    apply Preserves.bind (clear_preserves state)
    intro _
    unfold SpectrumStorage.forLanes
    apply Preserves.finFold
    intro _ _
    apply Preserves.bind (fun _ => rfl)
    intro controls
    apply Preserves.bind (Preserves.finFold (fun _ osc => fixup_preserves state _ osc _) _)
    intro _
    apply Preserves.finFold
    intro _ osc
    apply Preserves.bind (dry_preserves state _ osc _)
    exact fun _ => accumulate_preserves state _ osc _ controls.shift
  change renderContext state
    ((SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt count exactSynthesisMath).run state).2 = state
  rw [exactSynthesis_zeroGain]
  exact preserved state

end
end DSP.Resynthesis.FrameRuntime
