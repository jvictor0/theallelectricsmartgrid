import DSP.Resynthesis.FramePackedAnalysisProof
import DSP.Resynthesis.FrameGraphColumnsProof
import DSP.Resynthesis.FrameWindowProof

namespace DSP.Resynthesis.FrameRuntime

open SpectrumStorage (Lane Bin Oscillator RenderStorage SynthesisMath Visit)

noncomputable section

local instance : RenderStorage ExactFrame ℝ ℝ := renderStorage exactSynthesisMath

private abbrev Model := SpectrumStorage.Scene ℝ ℝ
private abbrev modelMath : SynthesisMath Model ℝ ℝ := SpectrumStorage.renderSynthesisMath

/-- The packed synthesis state projects to the model, with all live graph
visits represented in order. -/
def SpectrumMatches (packed : ExactFrame) (model : Model) : Prop :=
  packedSpectrum packed model.graph = model ∧
    ∀ lane, GraphMatches packed.graph lane (model.graph lane)

/-- The omitted zero-frequency coefficient is zero in every packed lane. -/
def OutputDCZero (packed : ExactFrame) : Prop :=
  packed.transform.synthesis.real.get 0 = Vector.ofFn (fun _ => 0) ∧
    packed.transform.synthesis.imag.get 0 = Vector.ofFn (fun _ => 0)

private def RenderMatches (graph : Lane → PVDRGraph ℝ 4096) (packed : ExactFrame)
    (model : Model) : Prop :=
  SpectrumMatches packed model ∧ OutputDCZero packed ∧ model.graph = graph

variable {graph : Lane → PVDRGraph ℝ 4096}

private theorem observation {A : Type} (packed : ExactFrame → A) (model : Model → A)
    (same : ∀ state graph, packed state = model (packedSpectrum state graph)) :
    RelatedRun (RenderMatches graph) (fun state => (packed state, state)) (fun state => (model state, state)) :=
  fun state reference h => ⟨(same state reference.graph).trans (congrArg model h.1.1), h⟩

private theorem controls_related (lane : Lane) :
    RelatedRun (RenderMatches graph) (RenderStorage.controls lane) (RenderStorage.controls lane) :=
  observation _ _ fun _ _ => rfl

private theorem phase_related (lane : Lane) (osc : Oscillator) (bin : Bin) :
    RelatedRun (RenderMatches graph) (RenderStorage.phase lane osc bin) (RenderStorage.phase lane osc bin) :=
  observation _ _ fun _ _ => (laneBins_get _ _ _).symm

private theorem omega_related (lane : Lane) (bin : Bin) :
    RelatedRun (RenderMatches graph) (RenderStorage.omega lane bin) (RenderStorage.omega lane bin) :=
  observation _ _ fun _ _ => (laneBins_get _ _ _).symm

private theorem analysisPhase_related (lane : Lane) (bin : Bin) :
    RelatedRun (RenderMatches graph) (RenderStorage.analysisPhase lane bin) (RenderStorage.analysisPhase lane bin) :=
  observation _ _ fun _ _ => (laneBins_get _ _ _).symm

private theorem magnitude_related (lane : Lane) (bin : Bin) :
    RelatedRun (RenderMatches graph)
      (RenderStorage.synthesisMagnitude lane bin) (RenderStorage.synthesisMagnitude lane bin) :=
  observation _ _ fun _ _ => (laneBins_get _ _ _).symm

private theorem gate_related (lane : Lane) (bin : Bin) :
    RelatedRun (RenderMatches graph) (RenderStorage.gate lane bin) (RenderStorage.gate lane bin) :=
  observation _ _ fun state graph => by
    change _ = ((packedSpectrum state graph).gates lane).get bin
    simp [packedSpectrum, BinTable.get, BinTable.ofFn]

private theorem coefficient_related (lane : Lane) (bin : Bin) :
    RelatedRun (RenderMatches graph) (RenderStorage.coefficient lane bin) (RenderStorage.coefficient lane bin) :=
  observation _ _ fun state _ => by
    change _ = (viewCoefficient state lane).get bin
    simp [viewCoefficient, BinTable.get, BinTable.ofFn]

private theorem polar_related (radius angle : ℝ) :
    RelatedRun (RenderMatches graph) (exactSynthesisMath.polar radius angle) (modelMath.polar radius angle) :=
  observation _ _ fun _ _ => rfl

private theorem ratio_related (shift : PitchRatio) :
    RelatedRun (RenderMatches graph) (exactSynthesisMath.ratio shift) (modelMath.ratio shift) :=
  observation _ _ fun _ _ => rfl

private theorem round_related (angle : ℝ) :
    RelatedRun (RenderMatches graph) (exactSynthesisMath.round angle) (modelMath.round angle) :=
  observation _ _ fun _ _ => rfl

private theorem setOmega_related (lane : Lane) (bin : Bin) (value : ℝ) :
    RelatedRun (RenderMatches graph) (RenderStorage.setOmega lane bin value)
      (RenderStorage.setOmega lane bin value) := by
  intro state reference agreement
  let next := {state with omega := writeBin state.omega lane bin value}
  let modelNext := ((SpectrumStorage.setOmega lane bin value : StateM Model PUnit).run reference).2
  change _ ∧ RenderMatches graph next modelNext
  have context : packedSpectrum state reference.graph = reference := agreement.1.1
  have modelGraph : modelNext.graph = reference.graph := rfl
  refine ⟨rfl, ⟨?_, ?_⟩, agreement.2.1, modelGraph.trans agreement.2.2⟩
  · rw [modelGraph]
    unfold modelNext
    rw [← context]
    have input : packedInput next = Function.update (packedInput state) lane
        {packedInput state lane with omega := (packedInput state lane).omega.set bin value} := by
      funext other
      by_cases equal : lane = other
      · subst other
        simp [next, packedInput, laneBins_write]
      · simp [next, packedInput, laneBins_write, Function.update_of_ne (Ne.symm equal)]
    simp only [packedSpectrum, SpectrumStorage.setOmega, StateT.run, input, SpectrumStorage.project_self,
      SpectrumStorage.replace_self]
    rfl
  · rw [modelGraph]
    exact agreement.1.2

private theorem setPhase_related (lane : Lane) (osc : Oscillator) (bin : Bin) (value : ℝ) :
    RelatedRun (RenderMatches graph) (RenderStorage.setPhase lane osc bin value)
      (RenderStorage.setPhase lane osc bin value) := by
  intro state reference agreement
  let phases := state.oscillatorPhase
  let next := {state with oscillatorPhase := phases.set osc (writeBin (phases.get osc) lane bin value)}
  let modelNext := ((SpectrumStorage.setPhase lane osc bin value : StateM Model PUnit).run reference).2
  change _ ∧ RenderMatches graph next modelNext
  have context : packedSpectrum state reference.graph = reference := agreement.1.1
  have modelGraph : modelNext.graph = reference.graph := rfl
  refine ⟨rfl, ⟨?_, ?_⟩, agreement.2.1, modelGraph.trans agreement.2.2⟩
  · rw [modelGraph]
    unfold modelNext
    rw [← context]
    have update : (fun l o => laneBins (next.oscillatorPhase.get o) l) =
        Function.update (fun l o => laneBins (phases.get o) l) lane
          (Function.update (fun o => laneBins (phases.get o) lane) osc
            ((laneBins (phases.get osc) lane).set bin value)) := by
      funext l o
      by_cases sameOsc : osc = o
      · subst o
        by_cases sameLane : lane = l
        · subst l
          have read : next.oscillatorPhase.get osc = writeBin (phases.get osc) lane bin value :=
            Vector.getElem_set_self osc.isLt
          simp [read, laneBins_write]
        · have read : next.oscillatorPhase.get osc = writeBin (phases.get osc) lane bin value :=
            Vector.getElem_set_self osc.isLt
          simp [read, laneBins_write, Function.update_of_ne (Ne.symm sameLane)]
      · have read : next.oscillatorPhase.get o = phases.get o :=
          Vector.getElem_set_ne osc.isLt o.isLt (fun h => sameOsc (Fin.ext h))
        by_cases sameLane : lane = l
        · subst l
          simp [read, Function.update_of_ne (Ne.symm sameOsc)]
        · simp [read, Function.update_of_ne (Ne.symm sameLane)]
    simp only [packedSpectrum, SpectrumStorage.setPhase, StateT.run, update, SpectrumStorage.project_self,
      SpectrumStorage.replace_self]
    rfl
  · rw [modelGraph]
    exact agreement.1.2

private theorem binTable_ext {A : Type} {x y : BinTable A 4096}
    (h : ∀ bin : Bin, x.get bin = y.get bin) : x = y := by
  cases x
  cases y
  congr
  ext i hi
  exact h ⟨i, hi⟩

private theorem setCoefficient_related (lane : Lane) (bin : Bin) (value : ComplexValue ℝ) :
    RelatedRun (RenderMatches graph) (RenderStorage.setCoefficient lane bin value)
      (RenderStorage.setCoefficient lane bin value) := by
  intro state reference agreement
  let real := state.transform.synthesis.real
  let imag := state.transform.synthesis.imag
  let next : ExactFrame :=
    {state with transform.synthesis := ⟨writeBin real lane bin value.real, writeBin imag lane bin value.imag⟩}
  let modelNext := ((SpectrumStorage.setCoefficient lane bin value : StateM Model PUnit).run reference).2
  change _ ∧ RenderMatches graph next modelNext
  have context : packedSpectrum state reference.graph = reference := agreement.1.1
  have modelGraph : modelNext.graph = reference.graph := rfl
  refine ⟨rfl, ⟨?_, ?_⟩, ?_, modelGraph.trans agreement.2.2⟩
  · rw [modelGraph]
    unfold modelNext
    rw [← context]
    have update : viewCoefficient next = Function.update (viewCoefficient state) lane
        ((viewCoefficient state lane).set bin value) := by
      funext l
      apply binTable_ext
      intro b
      have getView (s : ExactFrame) (l : Lane) (b : Bin) : (viewCoefficient s l).get b =
          ⟨readBin s.transform.synthesis.real l b, readBin s.transform.synthesis.imag l b⟩ :=
        Vector.getElem_ofFn b.isLt
      rw [getView]
      change (⟨readBin (writeBin real lane bin value.real) l b,
        readBin (writeBin imag lane bin value.imag) l b⟩ : ComplexValue ℝ) = _
      rw [readBin_write, readBin_write]
      by_cases sameLane : lane = l
      · subst l
        rw [Function.update_self]
        by_cases sameBin : bin = b
        · subst b
          cases value
          simp [BinTable.get, BinTable.set]
        · have ne : bin.val ≠ b.val := fun h => sameBin (Fin.ext h)
          simp [sameBin, ne, BinTable.get, BinTable.set, viewCoefficient, BinTable.ofFn, real, imag]
      · simp [sameLane, Function.update_of_ne (Ne.symm sameLane), getView, real, imag]
    simp only [packedSpectrum, SpectrumStorage.setCoefficient, StateT.run, update, SpectrumStorage.project_self,
      SpectrumStorage.replace_self]
    rfl
  · rw [modelGraph]
    exact agreement.1.2
  · have preserve (table : Coefficients ℝ) (v : ℝ) :
        (writeBin table lane bin v).get 0 = table.get 0 := by
      change (table.set bin.coefficient ((table.get bin.coefficient).set lane v)).get 0 = table.get 0
      exact Vector.getElem_set_ne bin.coefficient.isLt (by decide) (by
        change bin.val + 1 ≠ 0
        omega)
    change (writeBin real lane bin value.real).get 0 = _ ∧
      (writeBin imag lane bin value.imag).get 0 = _
    exact ⟨(preserve real value.real).trans agreement.2.1.1, (preserve imag value.imag).trans agreement.2.1.2⟩

private theorem forVisits_related (lane : Lane) {packedStep : Visit ℝ → StateM ExactFrame PUnit}
    {modelStep : Visit ℝ → StateM Model PUnit}
    (step : ∀ visit, RelatedRun (RenderMatches graph) (packedStep visit) (modelStep visit)) :
    RelatedRun (RenderMatches graph) (SpectrumStorage.forVisits lane packedStep)
      (SpectrumStorage.forVisits lane modelStep) := by
  intro state reference agreement
  let count : Fin 2048 := ⟨(graph lane).order.length, by
    rw [← congrFun agreement.2.2 lane, ← (agreement.1.2 lane).size]
    exact (state.graph.size.get lane).isLt⟩
  have pCount : (FrameRuntime.graphSize lane).run state = (count, state) := by
    rw [graphSize_run]
    congr 1
    exact Fin.ext ((agreement.1.2 lane).size.trans (congrArg (fun g => (g lane).order.length) agreement.2.2))
  have mCount : (SpectrumStorage.graphSize lane : StateM Model (Fin 2048)).run reference =
      (count, reference) := by
    have graphAt : reference.graph lane = graph lane := congrFun agreement.2.2 lane
    have lt : (graph lane).order.length < 2048 := count.isLt
    have bound : (graph lane).order.length ≤ 2047 := by omega
    change ((⟨min (reference.graph lane).order.length 2047, by omega⟩ : Fin 2048), reference) = _
    congr 1
    apply Fin.ext
    change min (reference.graph lane).order.length 2047 = (graph lane).order.length
    rw [graphAt, Nat.min_eq_left bound]
  unfold RelatedRun SpectrumStorage.forVisits at *
  simp only [StorageRun.runBind]
  have pRead :
      ((RenderStorage.graphSize lane : StateM ExactFrame (Fin 2048)).run state) = (count, state) := pCount
  have mRead :
      ((RenderStorage.graphSize lane : StateM Model (Fin 2048)).run reference) = (count, reference) := mCount
  rw [pRead, mRead]
  refine ⟨trivial, (RelatedRun.finFold ?_ _ state reference agreement).2⟩
  intro _ i
  let index : Bin := ⟨i.val, by have := i.isLt; have := count.isLt; omega⟩
  have inside : index.val < (graph lane).order.length := i.isLt
  let bin := (graph lane).order[index.val]
  let visit : Visit ℝ := ⟨bin, (graph lane).link.get bin⟩
  apply RelatedRun.bind (left := (RenderStorage.visitAt lane index : StateM ExactFrame (Visit ℝ)))
    (right := (RenderStorage.visitAt lane index : StateM Model (Visit ℝ)))
  · intro s t h
    have point : t.graph lane = graph lane := congrFun h.2.2 lane
    have atIndex : (t.graph lane).order[index.val]? = some bin := by
      rw [point]
      exact List.getElem?_eq_some_iff.mpr ⟨inside, rfl⟩
    have left : (FrameRuntime.visitAt lane index).run s = (visit, s) := by
      have eq := (h.1.2 lane).visitAt atIndex
      rw [point] at eq
      rw [visitAt_run] at eq ⊢
      exact Prod.ext eq rfl
    have right : (SpectrumStorage.visitAt lane index : StateM Model (Visit ℝ)).run t =
        (visit, t) := by
      change ((⟨((t.graph lane).order[index.val]?).getD 0,
        (t.graph lane).link.get (((t.graph lane).order[index.val]?).getD 0)⟩ : Visit ℝ), t) = _
      rw [atIndex, point]
      rfl
    change (StateT.run (FrameRuntime.visitAt lane index) s).1 =
      (StateT.run (SpectrumStorage.visitAt lane index : StateM Model (Visit ℝ)) t).1 ∧
        RenderMatches graph (StateT.run (FrameRuntime.visitAt lane index) s).2
          (StateT.run (SpectrumStorage.visitAt lane index : StateM Model (Visit ℝ)) t).2
    rw [left, right]
    exact ⟨rfl, h⟩
  · exact step

private theorem fixup_related (lane : Lane) (osc : Oscillator) (detune : ℝ) :
    RelatedRun (RenderMatches graph) (SpectrumStorage.fixup id lane osc detune)
      (SpectrumStorage.fixup id lane osc detune) := by
  unfold SpectrumStorage.fixup
  apply forVisits_related
  intro visit
  dsimp only
  split
  · apply RelatedRun.bind (phase_related _ _ _)
    intro _
    apply RelatedRun.bind (analysisPhase_related _ _)
    intro _
    exact RelatedRun.bind (gate_related _ _) fun _ => setPhase_related _ _ _ _
  · apply RelatedRun.bind (phase_related _ _ _)
    intro _
    apply RelatedRun.bind (omega_related _ _)
    intro _
    exact RelatedRun.bind (setOmega_related _ _ _) fun _ => setPhase_related _ _ _ _

private theorem scatter_related (lane : Lane) (bin : Bin) (radius angle : ℝ) :
    RelatedRun (RenderMatches graph) (SpectrumStorage.scatter lane bin radius angle exactSynthesisMath.polar)
      (SpectrumStorage.scatter lane bin radius angle modelMath.polar) := by
  unfold SpectrumStorage.scatter
  apply RelatedRun.bind (coefficient_related _ _)
  intro _
  exact RelatedRun.bind (polar_related _ _) fun _ => setCoefficient_related _ _ _

private theorem dry_related (lane : Lane) (osc : Oscillator) (gain : ℝ) :
    RelatedRun (RenderMatches graph) (SpectrumStorage.accumulateDry lane osc gain exactSynthesisMath.polar)
      (SpectrumStorage.accumulateDry lane osc gain modelMath.polar) := by
  unfold SpectrumStorage.accumulateDry
  apply RelatedRun.finFold
  intro _ _
  apply RelatedRun.bind (magnitude_related _ _)
  intro _
  exact RelatedRun.bind (phase_related _ _ _) fun _ => scatter_related _ _ _ _

private theorem shifted_related (lane : Lane) (osc : Oscillator) (gain : ℝ) (tune : PitchRatio) :
    RelatedRun (RenderMatches graph)
      (SpectrumStorage.accumulateShifted id Nat.cast Nat.cast lane osc gain tune exactSynthesisMath)
      (SpectrumStorage.accumulateShifted id Nat.cast Nat.cast lane osc gain tune modelMath) := by
  unfold SpectrumStorage.accumulateShifted
  apply RelatedRun.bind (ratio_related _)
  intro scale
  apply forVisits_related
  intro visit
  split
  · exact RelatedRun.pure _
  · apply RelatedRun.bind (omega_related _ _)
    intro frequency
    apply RelatedRun.bind (round_related _)
    intro rounded
    apply RelatedRun.bind (phase_related _ _ _)
    intro phase
    dsimp only
    generalize acceptedBinWith (n := 4096) id (Nat.cast : Nat → ℝ) Nat.cast
      (frequency * scale) _ = accepted
    cases accepted
    · exact RelatedRun.pure _
    · exact RelatedRun.bind (magnitude_related _ _) fun _ => scatter_related _ _ _ _

private theorem accumulate_related (lane : Lane) (osc : Oscillator) (gain : ℝ) (tune : PitchRatio) :
    RelatedRun (RenderMatches graph)
      (SpectrumStorage.accumulate id Nat.cast Nat.cast lane osc gain tune exactSynthesisMath)
      (SpectrumStorage.accumulate id Nat.cast Nat.cast lane osc gain tune modelMath) := by
  unfold SpectrumStorage.accumulate
  split
  · exact dry_related _ _ _
  · exact shifted_related _ _ _ _

private theorem get_set_self {A : Type} {n : Nat} (v : Vector A n) (i : Fin n) (value : A) :
    (v.set i value).get i = value :=
  Vector.getElem_set_self i.isLt

private theorem get_set_other {A : Type} {n : Nat} (v : Vector A n) (i j : Fin n) (value : A)
    (other : i ≠ j) : (v.set i value).get j = v.get j :=
  Vector.getElem_set_ne i.isLt j.isLt (fun h => other (Fin.ext h))

private theorem viewCoefficient_get (state : ExactFrame) (lane : Lane) (bin : Bin) :
    (viewCoefficient state lane).get bin =
      ⟨readBin state.transform.synthesis.real lane bin, readBin state.transform.synthesis.imag lane bin⟩ :=
  Vector.getElem_ofFn bin.isLt

private theorem clear_related (state : ExactFrame) (reference : Model)
    (agreement : SpectrumMatches state reference) :
    RenderMatches reference.graph
      ((RenderStorage.clearOutput : StateM ExactFrame PUnit).run state).2
      ((RenderStorage.clearOutput : StateM Model PUnit).run reference).2 := by
  let zero : Lanes ℝ := Vector.ofFn fun _ => 0
  let clear (row : Fin 2048) : StateM (FourierStorage.Spectrum (Lanes ℝ) 4096) PUnit :=
    fun spectrum => (⟨⟩, ⟨spectrum.real.set row zero, spectrum.imag.set row zero⟩)
  let modelNext := {reference with output := fun _ => BinTable.ofFn fun _ => ⟨0, 0⟩}
  change RenderMatches reference.graph
    {state with transform.synthesis :=
      ((Fin.foldlM 2048 (fun _ row => clear row) ⟨⟩).run state.transform.synthesis).2} modelNext
  generalize hs : ((Fin.foldlM 2048 (fun _ row => clear row) ⟨⟩).run state.transform.synthesis).2 = spectrum
  let next : ExactFrame := {state with transform.synthesis := spectrum}
  change RenderMatches reference.graph next modelNext
  have rows (row : Fin 2048) : (spectrum.real.get row, spectrum.imag.get row) = (zero, zero) := by
    rw [← hs]
    apply (FrameStorage.foldPrefix clear (some row) (fun _ => True)
      (fun s => (s.real.get row, s.imag.get row)) (fun _ => (zero, zero)) ?_
      state.transform.synthesis trivial).2
    intro s _ i
    change True ∧ ((s.real.set i zero).get row, (s.imag.set i zero).get row) = _
    by_cases eq : i = row
    · subst i
      simp only [get_set_self, if_true, true_and]
    · have notSome : some i ≠ some row := fun same => eq (Option.some.inj same)
      simp only [if_neg notSome, get_set_other _ _ _ _ eq, true_and]
  refine ⟨⟨?_, agreement.2⟩, ⟨congrArg Prod.fst (rows 0), congrArg Prod.snd (rows 0)⟩, rfl⟩
  have output : viewCoefficient next = modelNext.output := by
    funext lane
    apply binTable_ext
    intro bin
    have zeroBin : (modelNext.output lane).get bin = ⟨0, 0⟩ :=
      Vector.getElem_ofFn bin.isLt
    rw [viewCoefficient_get, zeroBin]
    change (⟨(spectrum.real.get bin.coefficient).get lane,
      (spectrum.imag.get bin.coefficient).get lane⟩ : ComplexValue ℝ) = ⟨0, 0⟩
    have realRow : spectrum.real.get bin.coefficient = zero :=
      congrArg Prod.fst (rows bin.coefficient)
    have imagRow : spectrum.imag.get bin.coefficient = zero :=
      congrArg Prod.snd (rows bin.coefficient)
    rw [realRow, imagRow]
    simp [zero, Vector.get]
  have projected := congrArg (fun m : Model => {m with output := modelNext.output}) agreement.1
  unfold modelNext at output projected ⊢
  rw [← projected]
  simp only [packedSpectrum, output]
  rfl

private theorem finish_related (count : Fin 5) :
    RelatedRun (RenderMatches graph)
      (SpectrumStorage.forLanes count fun lane => do
        let controls ← RenderStorage.controls lane
        let _ ← Fin.foldlM 3 (fun _ osc =>
          SpectrumStorage.fixup id lane osc (oscillatorDetune controls osc)) (⟨⟩ : PUnit)
        let fade := fadeWeight controls.fade
        Fin.foldlM 3 (fun _ osc => do
          let gain := gainFor Real.sqrt controls.unisonGain osc
          SpectrumStorage.accumulateDry lane osc (max 0 (1 - fade) * gain) exactSynthesisMath.polar
          SpectrumStorage.accumulate id Nat.cast Nat.cast lane osc (max 0 fade * gain) controls.shift
            {exactSynthesisMath with silentGain := fun _ => false}) ⟨⟩)
      (SpectrumStorage.forLanes count fun lane => do
        let controls ← RenderStorage.controls lane
        let _ ← Fin.foldlM 3 (fun _ osc =>
          SpectrumStorage.fixup id lane osc (oscillatorDetune controls osc)) (⟨⟩ : PUnit)
        let fade := fadeWeight controls.fade
        Fin.foldlM 3 (fun _ osc => do
          let gain := gainFor Real.sqrt controls.unisonGain osc
          SpectrumStorage.accumulateDry lane osc (max 0 (1 - fade) * gain) modelMath.polar
          SpectrumStorage.accumulate id Nat.cast Nat.cast lane osc (max 0 fade * gain) controls.shift
            modelMath) ⟨⟩) := by
  unfold SpectrumStorage.forLanes
  apply RelatedRun.finFold
  intro _ _
  apply RelatedRun.bind (controls_related _)
  intro _
  apply RelatedRun.bind (RelatedRun.finFold (fun _ osc => fixup_related _ osc _) _)
  intro _
  apply RelatedRun.finFold
  intro _ _
  apply RelatedRun.bind (dry_related _ _ _)
  exact fun _ => accumulate_related _ _ _ _

/-- Packed exact synthesis agrees with reference synthesis and zeros DC. -/
theorem packedSynthesis_related (count : Fin 5) (state : ExactFrame) (reference : Model)
    (agreement : SpectrumMatches state reference) :
    let packed := ((SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt count exactSynthesisMath).run state).2
    let model := ((SpectrumStorage.synthesize id Nat.cast Nat.cast Real.sqrt count modelMath).run reference).2
    SpectrumMatches packed model ∧ OutputDCZero packed := by
  rw [exactSynthesis_zeroGain]
  unfold SpectrumStorage.synthesize
  simp only [Bool.false_eq_true, if_false, StorageRun.runBind]
  have result := finish_related (graph := reference.graph) count _ _ (clear_related state reference agreement)
  exact ⟨result.2.1, result.2.2.1⟩

end
end DSP.Resynthesis.FrameRuntime
