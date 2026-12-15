import DSP.Resynthesis.FramePackedAnalysisProof
import DSP.Resynthesis.FramePackedWindowProof

namespace DSP.Resynthesis.FrameRuntime

open SpectrumStorage (Lane Bin)
open FrameStorage (FrameIndex FrameAccess)

noncomputable section

set_option maxHeartbeats 30000

attribute [local irreducible] DSP.Resynthesis.ifft FrameStorage.applyWindow

def exactInverse (spectra : Lane → DFT ℝ 4096) (lane : Lane) (sample : FrameIndex) : ℝ :=
  (DSP.Resynthesis.ifft (m := 16384) (spectra lane)).sample sample.val

private theorem map_get {A B : Type} {n : Nat} (f : A → B) (xs : Vector A n) (i : Fin n) :
    (xs.map f).get i = f (xs.get i) :=
  Vector.getElem_map f i.isLt

private theorem ofFn_get {A : Type} {n : Nat} (f : Fin n → A) (i : Fin n) :
    (Vector.ofFn f).get i = f i :=
  Vector.getElem_ofFn i.isLt

theorem exactTransform_inverse_get (packed : FourierStorage.Spectrum (Lanes ℝ) 4096)
    (lane : Lane) (sample : FrameIndex) :
    ((exactTransform.inverse packed).table.get sample).get lane =
      exactInverse (viewDFT packed) lane sample := by
  let spectrum (channel : Lane) : DFT ℝ 4096 := ⟨fun k =>
    ⟨((packed.real.map Vector.get).get k) channel, ((packed.imag.map Vector.get).get k) channel⟩⟩
  let samples (i : FrameIndex) (channel : Lane) := exactInverse spectrum channel i
  change (((Vector.ofFn samples).map Vector.ofFn).get sample).get lane =
    exactInverse (viewDFT packed) lane sample
  rw [map_get, ofFn_get, ofFn_get]
  have equal : spectrum = viewDFT packed := by
    funext channel
    change DFT.mk _ = DFT.mk _
    apply congrArg DFT.mk
    funext k
    simp only [map_get]
  exact congrArg (fun transform => exactInverse transform lane sample) equal

theorem output_dft (state : ExactFrame)
    (dc : ∀ lane, ((state.transform.synthesis.real.get 0).get lane,
      (state.transform.synthesis.imag.get 0).get lane) = (0, 0)) :
    viewDFT state.transform.synthesis = fun lane =>
      (⟨fun (k : Fin 2048) => if h : 0 < k.val then
        (viewCoefficient state lane).get ⟨k.val - 1, by have := k.isLt; omega⟩
        else ⟨0, 0⟩⟩ : DFT ℝ 4096) := by
  funext lane
  change DFT.mk _ = DFT.mk _
  apply congrArg DFT.mk
  funext k
  by_cases positive : 0 < k.val
  · have same : ActiveBin.coefficient (n := 4096) ⟨k.val - 1, by have := k.isLt; omega⟩ = k := by
      apply Fin.ext
      change k.val - 1 + 1 = k.val
      omega
    simp [positive, viewCoefficient, BinTable.get, BinTable.ofFn, readBin, same]
  · have zero : k = 0 := by
      apply Fin.ext
      change k.val = 0
      omega
    subst k
    change (⟨(state.transform.synthesis.real.get 0).get lane,
      (state.transform.synthesis.imag.get 0).get lane⟩ : ComplexValue ℝ) = ⟨0, 0⟩
    exact congrArg (fun z : ℝ × ℝ => (⟨z.1, z.2⟩ : ComplexValue ℝ)) (dc lane)

attribute [local irreducible] exactTransform

private theorem packedScene_replace_output [FourierStorage.Transform (Lanes ℝ) 4096 16384]
    (draw : StateM Nat ℝ) (graph : Lane → PVDRGraph ℝ 4096)
    (inverse : (Lane → DFT ℝ 4096) → Lane → FrameIndex → ℝ)
    (state : ExactFrame) (table : Vector (Lanes ℝ) 16384) :
    packedScene draw graph inverse false { state with transform.output.table := table } =
      { packedScene draw graph inverse false state with
        frame := fun lane sample => (table.get sample).get lane } := rfl

set_option maxHeartbeats 40000 in
private theorem packedInverse_projects [transform : FourierStorage.Transform (Lanes ℝ) 4096 16384]
    (draw : StateM Nat ℝ) (graph : Lane → PVDRGraph ℝ 4096)
    (state : ExactFrame)
    (samples : ∀ lane sample, ((transform.inverse state.transform.synthesis).table.get sample).get lane =
      exactInverse (viewDFT state.transform.synthesis) lane sample)
    (dc : ∀ lane, ((state.transform.synthesis.real.get 0).get lane,
      (state.transform.synthesis.imag.get 0).get lane) = (0, 0)) :
    letI := exactFrameAccess
    let projection := packedScene draw graph exactInverse false
    projection ((FrameAccess.ifft (S := ExactFrame)).run state).2 =
      (FrameStorage.ifft.run (projection state)).2 := by
  letI := exactFrameAccess
  let output (table : FourierStorage.Samples (Lanes ℝ) 16384) : ExactFrame :=
    {state with transform.output := table}
  change packedScene draw graph exactInverse false (output (transform.inverse state.transform.synthesis)) =
    (FrameStorage.ifft.run (packedScene draw graph exactInverse false state)).2
  have replace (table : FourierStorage.Samples (Lanes ℝ) 16384) :
      packedScene draw graph exactInverse false (output table) =
        { packedScene draw graph exactInverse false state with
          frame := fun lane sample => (table.table.get sample).get lane } := rfl
  rw [replace]
  let result := packedScene draw graph exactInverse false state
  let spectrum (lane : Lane) : DFT ℝ 4096 := ⟨fun k =>
    if h : 0 < k.val then (viewCoefficient state lane).get ⟨k.val - 1, by have := k.isLt; omega⟩
    else ⟨0, 0⟩⟩
  change { result with
      frame := fun lane sample => ((transform.inverse state.transform.synthesis).table.get sample).get lane } =
    { result with frame := exactInverse spectrum }
  have frame :
      (fun lane sample => ((transform.inverse state.transform.synthesis).table.get sample).get lane) =
        exactInverse spectrum := by
    funext lane sample
    rw [samples, output_dft state dc]
  exact congrArg (fun frame => { result with frame }) frame

set_option maxHeartbeats 40000 in
private theorem packedWindow_projects [FourierStorage.Transform (Lanes ℝ) 4096 16384]
    (draw : StateM Nat ℝ) (graph : Lane → PVDRGraph ℝ 4096)
    (inverse : (Lane → DFT ℝ 4096) → Lane → FrameIndex → ℝ)
    (state : ExactFrame) (count : Fin 5) (size : Fin 16385) :
    letI := exactFrameAccess
    let projection := packedScene draw graph inverse false
    projection ((FrameStorage.applyWindow count size : StateM ExactFrame PUnit).run state).2 =
      ((FrameStorage.applyWindow count size).run (projection state)).2 := by
  letI := exactFrameAccess
  let projection := packedScene draw graph inverse false
  let table := Vector.ofFn fun (i : FrameIndex) => Vector.ofFn fun (l : Lane) =>
    if l.val < count.val ∧ i.val < size.val then
      (state.transform.output.table.get i).get l * (0.5 * (1 - state.windowCosine.get i))
    else (state.transform.output.table.get i).get l
  let expected (lane : Lane) (sample : FrameIndex) :=
    if lane.val < count.val ∧ sample.val < size.val then
      (projection state).frame lane sample * (projection state).window sample
    else (projection state).frame lane sample
  have left :
      ((FrameStorage.applyWindow count size : StateM ExactFrame PUnit).run state).2 =
        { state with transform.output.table := table } :=
    FrameRuntime.applyWindow_run Real.sqrt (fun imag real => exactMath.phase ⟨real, imag⟩)
      (fun cosine => 0.5 * (1 - cosine)) exactMath.slewCoefficient state count size
  have right : ((FrameStorage.applyWindow count size).run (projection state)).2 =
      { projection state with frame := expected } :=
    FrameStorage.applyWindow_run (projection state) count size
  have samples : (fun lane sample => (table.get sample).get lane) = expected := by
    funext lane sample
    dsimp only [table]
    rw [ofFn_get, ofFn_get]
    rfl
  exact (congrArg projection left).trans <|
    (packedScene_replace_output draw graph inverse state table).trans <|
      (congrArg (fun frame => { projection state with frame }) samples).trans right.symm

theorem packedOutput_projects [transform : FourierStorage.Transform (Lanes ℝ) 4096 16384]
    (draw : StateM Nat ℝ) (graph : Lane → PVDRGraph ℝ 4096)
    (state : ExactFrame) (count : Fin 5) (size : Fin 16385)
    (samples : ∀ lane sample, ((transform.inverse state.transform.synthesis).table.get sample).get lane =
      exactInverse (viewDFT state.transform.synthesis) lane sample)
    (dc : ∀ lane, ((state.transform.synthesis.real.get 0).get lane,
      (state.transform.synthesis.imag.get 0).get lane) = (0, 0)) :
    letI := exactFrameAccess
    let projection := packedScene draw graph exactInverse false
    let output : StateM ExactFrame PUnit := do FrameAccess.ifft; FrameStorage.applyWindow count size
    let model : StateM (FrameStorage.Scene ℝ ℝ) PUnit := do FrameStorage.ifft; FrameStorage.applyWindow count size
    projection (output.run state).2 = (model.run (projection state)).2 := by
  letI := exactFrameAccess
  simp only [StorageRun.runBind]
  rw [packedWindow_projects]
  exact congrArg (fun s : FrameStorage.Scene ℝ ℝ =>
    ((FrameStorage.applyWindow count size).run s).2) (packedInverse_projects draw graph state samples dc)

end
end DSP.Resynthesis.FrameRuntime
