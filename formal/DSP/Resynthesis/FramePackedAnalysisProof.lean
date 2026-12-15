import DSP.Resynthesis.FrameRuntimeProof
import DSP.Resynthesis.StorageSimulation

namespace DSP.Resynthesis.FrameRuntime

open SpectrumStorage (Lane Bin Oscillator forLanes)
open FrameStorage (Measurement RuntimeInput FrameAccess)

noncomputable section

def laneBins {A : Type} (table : Coefficients A) (lane : Lane) : BinTable A 4096 :=
  BinTable.ofFn (readBin table lane)

@[simp] theorem laneBins_get {A : Type} (table : Coefficients A) (lane : Lane) (bin : Bin) :
    (laneBins table lane).get bin = readBin table lane bin :=
  Vector.getElem_ofFn bin.isLt

theorem packedBinTable_ext {A : Type} {x y : BinTable A 4096}
    (h : ∀ bin : Bin, x.get bin = y.get bin) : x = y := by
  cases x
  cases y
  congr
  ext i hi
  exact h ⟨i, hi⟩

theorem laneBins_write {A : Type} (table : Coefficients A) (lane : Lane) (bin : Bin) (value : A) :
    laneBins (writeBin table lane bin value) =
      Function.update (laneBins table) lane ((laneBins table lane).set bin value) := by
  funext current
  apply packedBinTable_ext
  intro target
  rw [laneBins_get, readBin_write]
  by_cases sameLane : lane = current
  · subst current
    rw [Function.update_self]
    by_cases sameBin : bin = target
    · subst target
      simp [BinTable.get, BinTable.set]
    · have different : bin.val ≠ target.val := fun eq => sameBin (Fin.ext eq)
      simp [sameBin, different, BinTable.get, BinTable.set, laneBins, BinTable.ofFn]
  · simp [sameLane, Function.update_of_ne (Ne.symm sameLane)]

def packedInput (state : ExactFrame) (lane : Lane) : PVDRInput ℝ ℝ 4096 :=
  ⟨laneBins state.previousMagnitude lane, laneBins state.analysisMagnitude lane,
    laneBins state.analysisPhase lane, laneBins state.omega lane⟩

def viewDFT (spectrum : FourierStorage.Spectrum (Lanes ℝ) 4096) (lane : Lane) : DFT ℝ 4096 :=
  ⟨fun k => ⟨(spectrum.real.get k).get lane, (spectrum.imag.get k).get lane⟩⟩

def viewCoefficient (state : ExactFrame) (lane : Lane) : BinTable (ComplexValue ℝ) 4096 :=
  BinTable.ofFn fun bin =>
    ⟨readBin state.transform.synthesis.real lane bin, readBin state.transform.synthesis.imag lane bin⟩

def packedSpectrum (state : ExactFrame) (graph : Lane → PVDRGraph ℝ 4096) :
    SpectrumStorage.Scene ℝ ℝ where
  math := exactMath
  controls := state.controls.get
  input := packedInput state
  gates lane := BinTable.ofFn fun bin => (state.graph.gates.get lane).get bin.coefficient
  graph := graph
  magnitudes := laneBins state.synthesisMagnitude
  phases lane osc := laneBins (state.oscillatorPhase.get osc) lane
  output := viewCoefficient state
  drive := state.drive.get

theorem packedGates_get (state : ExactFrame) (graph : Lane → PVDRGraph ℝ 4096)
    (lane : Lane) (bin : Bin) :
    ((packedSpectrum state graph).gates lane).get bin = (state.graph.gates.get lane).get bin.coefficient :=
  Vector.getElem_ofFn bin.isLt

def packedScene [FourierStorage.Transform (Lanes ℝ) 4096 16384] (draw : StateM Nat ℝ) (graph : Lane → PVDRGraph ℝ 4096)
    (inverse : (Lane → DFT ℝ 4096) → Lane → FrameStorage.FrameIndex → ℝ)
    (previous : Bool) (state : ExactFrame) : FrameStorage.Scene ℝ ℝ where
  spectrum := packedSpectrum state graph
  forward previous := viewDFT (FourierStorage.Transform.forward (m := 16384)
    (if previous then state.previousTransform.input else state.transform.input))
  inverse := inverse
  window sample := 0.5 * (1 - state.windowCosine.get sample)
  draw := draw
  rng := state.rng
  dft := viewDFT (if previous then state.previousTransform.analysis else state.transform.analysis)
  frame lane sample := (state.transform.output.table.get sample).get lane
  prevPhase := laneBins state.previousPhase
  slew := state.slew.get

private def Projects {S T A : Type} (before after : S → T)
    (action : StateM S A) (model : StateM T A) : Prop :=
  ∀ state, ((action.run state).1, after (action.run state).2) = model.run (before state)

namespace Projects

variable {S T A B : Type} {before between after : S → T}
  {action : StateM S A} {model : StateM T A}
  {next : A → StateM S B} {nextModel : A → StateM T B}

theorem bind (first : Projects before between action model)
    (rest : ∀ a, Projects between after (next a) (nextModel a)) :
    Projects before after (action >>= next) (model >>= nextModel) := by
  intro state
  have base := first state
  have value := congrArg Prod.fst base
  have updated := congrArg Prod.snd base
  change _ = (nextModel (model.run (before state)).1).run (model.run (before state)).2
  rw [← value, ← updated]
  exact rest _ _

theorem finFold {n : Nat} {steps : A → Fin n → StateM S A} {modelSteps : A → Fin n → StateM T A}
    (step : ∀ value i, Projects before before (steps value i) (modelSteps value i)) (initial : A) :
    Projects before before (Fin.foldlM n steps initial) (Fin.foldlM n modelSteps initial) := by
  induction n generalizing initial with
  | zero => simp only [Fin.foldlM_zero]; intro state; rfl
  | succ n ih =>
    rw [Fin.foldlM_succ, Fin.foldlM_succ]
    exact bind (step initial 0) (fun value => ih (fun acc i => step acc i.succ) value)

end Projects

private theorem measure_view (spectrum : FourierStorage.Spectrum (Lanes ℝ) 4096)
    (lane : Lane) (bin : Bin) :
    let coefficient := (viewDFT spectrum lane).coeff bin.coefficient
    Real.sqrt (coefficient.real * coefficient.real + coefficient.imag * coefficient.imag) =
      exactMath.magnitude coefficient := by
  intro coefficient
  simp [exactMath, Complex.norm_def, Complex.normSq]

private theorem branch_bind {M : Type → Type} [Monad M] {A B : Type} (p : Prop) [Decidable p]
    (left right : M A) (next : A → M B) :
    (if p then left >>= next else right >>= next) = ((if p then left else right) >>= next) := by
  split <;> rfl

section ProjectAnalysis

variable [FourierStorage.Transform (Lanes ℝ) 4096 16384]
variable (draw : StateM Nat ℝ) (graph : Lane → PVDRGraph ℝ 4096)
variable (inverse : (Lane → DFT ℝ 4096) → Lane → FrameStorage.FrameIndex → ℝ)

local notation "project " prev => packedScene draw graph inverse prev
local notation "access" => (exactFrameAccess : FrameAccess ExactFrame ℝ ℝ (samples := 16384))

private theorem prepare_projects (lane : Lane) (cutoff : ℝ) :
    Projects (project false) (project false)
      ((access).setSlewCutoff lane cutoff) (FrameStorage.setSlewCutoff lane cutoff) := by
  intro state
  have slew : (state.slew.set lane cutoff).get = Function.update state.slew.get lane cutoff := by
    funext other
    by_cases equal : lane = other
    · subst other
      simp [Vector.get]
    · have different : lane.val ≠ other.val := fun eq => equal (Fin.ext eq)
      simp [Vector.get, different, Function.update_of_ne (Ne.symm equal)]
  change (PUnit.unit, (project false) { state with slew := state.slew.set lane cutoff }) =
    (PUnit.unit, { (project false) state with slew := Function.update state.slew.get lane cutoff })
  simp only [packedScene, slew]
  rfl

private theorem fft_previous_projects :
    Projects (project false) (project true) ((access).fft true) (FrameStorage.fft true) :=
  fun _ => rfl

private theorem fft_current_projects :
    Projects (project true) (project false) ((access).fft false) (FrameStorage.fft false) :=
  fun _ => rfl

private theorem read_previous_projects (lane : Lane) (bin : Bin) :
    Projects (project false) (project false)
      ((access).previousPhase lane bin) (FrameStorage.previousPhase lane bin) := by
  intro state
  change (readBin state.previousPhase lane bin, (project false) state) =
    ((laneBins state.previousPhase lane).get bin, (project false) state)
  rw [laneBins_get]

private theorem measure_previous_projects (lane : Lane) (bin : Bin) :
    Projects (project true) (project true)
      ((access).previousMeasurement lane bin) (FrameStorage.measurement lane bin) := by
  intro state
  let value := (viewDFT state.previousTransform.analysis lane).coeff bin.coefficient
  change ((⟨Real.sqrt (value.real * value.real + value.imag * value.imag), exactMath.phase value⟩ : Measurement ℝ),
      (project true) state) = ((⟨exactMath.magnitude value, exactMath.phase value⟩ : Measurement ℝ), (project true) state)
  rw [measure_view]

private theorem measure_current_projects (lane : Lane) (bin : Bin) :
    Projects (project false) (project false)
      ((access).measurement lane bin) (FrameStorage.measurement lane bin) := by
  intro state
  let value := (viewDFT state.transform.analysis lane).coeff bin.coefficient
  change ((⟨Real.sqrt (value.real * value.real + value.imag * value.imag), exactMath.phase value⟩ : Measurement ℝ),
      (project false) state) = ((⟨exactMath.magnitude value, exactMath.phase value⟩ : Measurement ℝ), (project false) state)
  rw [measure_view]

private theorem set_previous_projects (lane : Lane) (bin : Bin) (value : Measurement ℝ) :
    Projects (project true) (project true)
      ((access).setPrevious lane bin value) (FrameStorage.setPrevious lane bin value) := by
  intro state
  let next := { state with
    previousMagnitude := writeBin state.previousMagnitude lane bin value.magnitude
    previousPhase := writeBin state.previousPhase lane bin value.phase }
  have input : packedInput next = Function.update (packedInput state) lane
      { packedInput state lane with prevMagnitude := (laneBins state.previousMagnitude lane).set bin value.magnitude } := by
    funext other
    by_cases same : lane = other
    · subst other
      simp [packedInput, next, laneBins_write]
    · simp [packedInput, next, laneBins_write, Function.update_of_ne (Ne.symm same)]
  change (PUnit.unit, (project true) next) = (FrameStorage.setPrevious lane bin value).run ((project true) state)
  simp only [packedScene, packedSpectrum, FrameStorage.setPrevious, StateT.run, input, next, laneBins_write]
  rfl

private theorem set_current_projects (lane : Lane) (bin : Bin) (value : Measurement ℝ) (omega : ℝ) :
    Projects (project false) (project false)
      ((access).setCurrent lane bin value omega) (FrameStorage.setCurrent lane bin value omega) := by
  intro state
  let next := { state with
    analysisMagnitude := writeBin state.analysisMagnitude lane bin value.magnitude
    analysisPhase := writeBin state.analysisPhase lane bin value.phase
    omega := writeBin state.omega lane bin omega }
  have input : packedInput next = Function.update (packedInput state) lane
      { packedInput state lane with
        magnitude := (laneBins state.analysisMagnitude lane).set bin value.magnitude
        phase := (laneBins state.analysisPhase lane).set bin value.phase
        omega := (laneBins state.omega lane).set bin omega } := by
    funext other
    by_cases same : lane = other
    · subst other
      simp [packedInput, next, laneBins_write]
    · simp [packedInput, next, laneBins_write, Function.update_of_ne (Ne.symm same)]
  change (PUnit.unit, (project false) next) = (FrameStorage.setCurrent lane bin value omega).run ((project false) state)
  simp only [packedScene, packedSpectrum, FrameStorage.setCurrent, StateT.run, input, next]
  rfl

private theorem magnitude_projects (lane : Lane) (bin : Bin) :
    Projects (project false) (project false)
      ((access).magnitude lane bin) (FrameStorage.magnitude lane bin) := by
  intro state
  change (readBin state.synthesisMagnitude lane bin, (project false) state) =
    ((laneBins state.synthesisMagnitude lane).get bin, (project false) state)
  rw [laneBins_get]

private theorem set_magnitude_projects (lane : Lane) (bin : Bin) (value : ℝ) :
    Projects (project false) (project false)
      ((access).setMagnitude lane bin value) (FrameStorage.setMagnitude lane bin value) := by
  intro state
  change (PUnit.unit, (project false) { state with
      synthesisMagnitude := writeBin state.synthesisMagnitude lane bin value }) =
    (FrameStorage.setMagnitude lane bin value).run ((project false) state)
  simp only [packedScene, packedSpectrum, FrameStorage.setMagnitude, StateT.run, laneBins_write]
  rfl

private theorem slew_projects (lane : Lane) :
    Projects (project false) (project false)
      ((access).slewCutoff lane) (FrameStorage.slewCutoff lane) := fun _ => rfl

private theorem alpha_projects (cutoff : ℝ) :
    Projects (project false) (project false)
      (if (0.5 : ℝ) ≤ cutoff then pure 1 else (access).slewCoefficient cutoff)
      (if (0.5 : ℝ) ≤ cutoff then pure 1 else FrameStorage.slewCoefficient cutoff) := by
  intro state
  split <;> rfl

theorem packedAnalysis_projects (input : RuntimeInput ℝ ℝ) :
    letI := exactFrameAccess
    Projects (project false) (project false)
      (FrameStorage.analyzeFrame id Nat.cast Nat.cast exactMath.phaseFloor
        input.frame.count input.prepareLane : StateM ExactFrame PUnit)
      (FrameStorage.analyzeFrame id Nat.cast Nat.cast exactMath.phaseFloor
        input.frame.count input.prepareLane) := by
  letI := exactFrameAccess
  unfold FrameStorage.analyzeFrame
  apply Projects.bind
  · unfold forLanes
    exact Projects.finFold (fun _ _ => prepare_projects draw graph inverse _ _) _
  intro _
  apply Projects.bind (fft_previous_projects draw graph inverse)
  intro _
  apply Projects.bind
  · unfold FrameStorage.primeCoefficients forLanes FrameStorage.forBins
    apply Projects.finFold
    intro _ lane
    apply Projects.finFold
    intro _ bin
    exact Projects.bind (measure_previous_projects draw graph inverse _ bin)
      (fun value => set_previous_projects draw graph inverse _ bin value)
  intro _
  apply Projects.bind (fft_current_projects draw graph inverse)
  intro _
  unfold FrameStorage.analyzeCoefficients forLanes FrameStorage.forBins
  apply Projects.finFold
  intro _ lane
  apply Projects.bind (slew_projects draw graph inverse _)
  intro cutoff
  simp only [branch_bind]
  apply Projects.bind (alpha_projects draw graph inverse cutoff)
  intro alpha
  apply Projects.finFold
  intro _ bin
  apply Projects.bind (measure_current_projects draw graph inverse _ bin)
  intro value
  apply Projects.bind (read_previous_projects draw graph inverse _ bin)
  intro previous
  apply Projects.bind (set_current_projects draw graph inverse _ bin value _)
  intro _
  apply Projects.bind (magnitude_projects draw graph inverse _ bin)
  intro old
  exact set_magnitude_projects draw graph inverse _ bin (slewMagnitude old value.magnitude alpha)


end ProjectAnalysis

theorem packedAnalysis_graph_queue [FourierStorage.Transform (Lanes ℝ) 4096 16384]
    (input : RuntimeInput ℝ ℝ) (state : ExactFrame) :
    letI := exactFrameAccess
    let action := (FrameStorage.analyzeFrame id Nat.cast Nat.cast exactMath.phaseFloor
      input.frame.count input.prepareLane : StateM ExactFrame PUnit)
    (action.run state).2.graph = state.graph ∧ (action.run state).2.queue = state.queue := by
  letI := exactFrameAccess
  let observe := fun s : ExactFrame => (s.graph, s.queue)
  have preserved : Preserves observe (FrameStorage.analyzeFrame id Nat.cast Nat.cast
      exactMath.phaseFloor input.frame.count input.prepareLane : StateM ExactFrame PUnit) := by
    unfold FrameStorage.analyzeFrame
    apply Preserves.bind
    · unfold forLanes
      exact Preserves.finFold (fun _ _ _ => rfl) _
    intro _
    apply Preserves.bind (fun _ => rfl)
    intro _
    apply Preserves.bind
    · unfold FrameStorage.primeCoefficients forLanes FrameStorage.forBins
      apply Preserves.finFold
      intro _ _
      apply Preserves.finFold
      intro _ _
      exact Preserves.bind (fun _ => rfl) (fun _ _ => rfl)
    intro _
    apply Preserves.bind (fun _ => rfl)
    intro _
    unfold FrameStorage.analyzeCoefficients forLanes FrameStorage.forBins
    apply Preserves.finFold
    intro _ _
    apply Preserves.bind (fun _ => rfl)
    intro cutoff
    simp only [branch_bind]
    apply Preserves.bind
    · intro _
      split <;> rfl
    intro _
    apply Preserves.finFold
    intro _ _
    repeat' first | apply Preserves.bind (fun _ => rfl) | intro _
    rfl
  exact Prod.mk.inj (preserved state)

end
end DSP.Resynthesis.FrameRuntime
