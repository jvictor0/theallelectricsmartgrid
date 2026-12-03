import DSP.Resynthesis.SpectrumStageProof
import DSP.Resynthesis.Real

namespace DSP.Resynthesis.SpectrumStorage

noncomputable section

variable {S : Type}

private theorem runBind {A B : Type} (action : StateM S A) (next : A → StateM S B)
    (state : S) :
    (action >>= next).run state = (next (action.run state).1).run (action.run state).2 := rfl

private theorem fold_run_eq {I : Type} (step : I → StateM S PUnit)
    (unchanged : ∀ index state, (step index).run state = (⟨⟩, state))
    (indices : List I) (state : S) :
    (indices.foldlM (fun _ index => step index) PUnit.unit).run state = (⟨⟩, state) := by
  induction indices with
  | nil => rfl
  | cons index rest ih => simpa only [List.foldlM_cons, runBind, unchanged] using ih

variable [RenderStorage S ℝ ℝ]

/-- Storage operations used by a zero-gain pass leave state unchanged. -/
structure ZeroGainContract (math : SynthesisMath S ℝ ℝ) : Prop where
  graphSize : ∀ lane (state : S), ((RenderStorage.graphSize lane).run state).2 = state
  visitAt : ∀ lane bin (state : S), ((RenderStorage.visitAt lane bin).run state).2 = state
  phase : ∀ lane osc bin (state : S), ((RenderStorage.phase lane osc bin).run state).2 = state
  omega : ∀ lane bin (state : S), ((RenderStorage.omega lane bin).run state).2 = state
  synthesisMagnitude : ∀ lane bin (state : S),
    ((RenderStorage.synthesisMagnitude lane bin).run state).2 = state
  ratio : ∀ shift state, ((math.ratio shift).run state).2 = state
  round : ∀ angle state, ((math.round angle).run state).2 = state
  polar : ∀ angle state, (math.polar 0 angle).run state = (⟨0, 0⟩, state)
  coefficient : ∀ lane bin (state : S), ((RenderStorage.coefficient lane bin).run state).2 = state
  setCoefficient : ∀ lane bin (state : S),
    (RenderStorage.setCoefficient lane bin ((RenderStorage.coefficient lane bin).run state).1).run
      state = (⟨⟩, state)

variable {math : SynthesisMath S ℝ ℝ}

private theorem scatter_zero_run (contract : ZeroGainContract math) (lane : Lane)
    (bin : Bin) (angle : ℝ) (state : S) :
    (scatter lane bin 0 angle math.polar).run state = (⟨⟩, state) := by
  have addZero (prior : ComplexValue ℝ) : ComplexValue.add prior ⟨0, 0⟩ = prior := by
    cases prior
    simp [ComplexValue.add]
  simp only [scatter, runBind, contract.coefficient, contract.polar, addZero,
    contract.setCoefficient]

private theorem accumulateDry_zero (contract : ZeroGainContract math) (lane : Lane)
    (osc : Oscillator) : accumulateDry lane osc 0 math.polar = pure ⟨⟩ := by
  funext state
  unfold accumulateDry
  rw [Fin.foldlM_eq_foldlM_finRange]
  apply fold_run_eq
  intro bin current
  simp only [runBind, contract.synthesisMagnitude, contract.phase, zero_mul,
    scatter_zero_run contract]

private theorem accumulateShifted_zero (contract : ZeroGainContract math) (lane : Lane)
    (osc : Oscillator) (shift : PitchRatio) :
    accumulateShifted id Nat.cast Nat.cast lane osc 0 shift math = pure ⟨⟩ := by
  funext state
  change (accumulateShifted id Nat.cast Nat.cast lane osc 0 shift math).run state = (⟨⟩, state)
  unfold accumulateShifted forVisits
  simp only [runBind, contract.ratio, contract.graphSize]
  rw [Fin.foldlM_eq_foldlM_finRange]
  apply fold_run_eq
  intro index current
  simp only [runBind, contract.visitAt]
  split
  · rfl
  · simp only [runBind, contract.omega, contract.round, contract.phase]
    split
    · rfl
    · simp only [runBind, contract.synthesisMagnitude, zero_mul, scatter_zero_run contract]

private theorem accumulate_zero (contract : ZeroGainContract math) (lane : Lane)
    (osc : Oscillator) (shift : PitchRatio) :
    accumulate id Nat.cast Nat.cast lane osc 0 shift math = pure ⟨⟩ := by
  unfold accumulate
  split
  · exact accumulateDry_zero contract lane osc
  · exact accumulateShifted_zero contract lane osc shift

private theorem skipZero_conditional
    (count : Fin 5) (math : SynthesisMath S ℝ ℝ)
    (decision : ∀ gain, math.silentGain gain = true → gain = 0)
    (dryZero : ∀ lane osc, accumulateDry lane osc 0 math.polar = pure ⟨⟩)
    (shiftZero : ∀ lane osc shift,
      accumulate id Nat.cast Nat.cast lane osc 0 shift math = pure ⟨⟩) :
    synthesize id Nat.cast Nat.cast Real.sqrt count math =
    synthesize id Nat.cast Nat.cast Real.sqrt count { math with silentGain := fun _ => false } := by
  have mathUse : ∀ lane osc gain shift,
      accumulate id Nat.cast Nat.cast lane osc gain shift math =
      accumulate id Nat.cast Nat.cast lane osc gain shift { math with silentGain := fun _ => false } := by
    intro lane osc gain shift
    cases math
    rfl
  have passes : ∀ (dryGain shiftedGain : ℝ) lane osc shift,
      (do
        unless math.silentGain dryGain do accumulateDry lane osc dryGain math.polar
        unless math.silentGain shiftedGain do
          accumulate id Nat.cast Nat.cast lane osc shiftedGain shift math : StateM S PUnit) =
      (do
        accumulateDry lane osc dryGain math.polar
        accumulate id Nat.cast Nat.cast lane osc shiftedGain shift { math with silentGain := fun _ => false }) := by
    intro dryGain shiftedGain lane osc shift
    rw [← mathUse]
    by_cases hd : math.silentGain dryGain = true <;> by_cases hs : math.silentGain shiftedGain = true
    · simp [decision dryGain hd, decision shiftedGain hs, dryZero, shiftZero]
    · simp [hs, decision dryGain hd, dryZero]
    · simp [hd, decision shiftedGain hs, shiftZero]
    · simp [hd, hs]
  unfold synthesize
  simp only [passes, Bool.false_eq_true, if_false]


/-- Skipping passes with zero gain preserves the exact synthesis action. -/
theorem synthesize_skipZero_eq (count : Fin 5) (contract : ZeroGainContract math)
    (decision : ∀ gain, math.silentGain gain = true → gain = 0) :
    synthesize id Nat.cast Nat.cast Real.sqrt count math =
      synthesize id Nat.cast Nat.cast Real.sqrt count { math with silentGain := fun _ => false } :=
  skipZero_conditional count math decision (accumulateDry_zero contract) (accumulate_zero contract)

end
end DSP.Resynthesis.SpectrumStorage
