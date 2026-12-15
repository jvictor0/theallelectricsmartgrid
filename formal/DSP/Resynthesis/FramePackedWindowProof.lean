import DSP.Resynthesis.FrameRuntime
import DSP.Resynthesis.FrameWindowProof

namespace DSP.Resynthesis.FrameRuntime

open SpectrumStorage (Lane forLanes)
open FrameStorage (FrameIndex)

variable {R P W G : Type} [OfNat R 0] [OfNat P 0] [Add R] [Mul R]
  [FourierStorage.Transform (Lanes R) 4096 16384]

private theorem get_set_self {A : Type} {n : Nat} (v : Vector A n) (i : Fin n) (value : A) :
    (v.set i value).get i = value :=
  Vector.getElem_set_self i.isLt

private theorem get_set_other {A : Type} {n : Nat} (v : Vector A n) (i j : Fin n) (value : A)
    (other : i ≠ j) : (v.set i value).get j = v.get j :=
  Vector.getElem_set_ne i.isLt j.isLt (fun h => other (Fin.ext h))

private theorem windowPoint (sqrt : R → R) (angle : R → R → R)
    (weight : W → R) (alpha : R → R) (state : Frame R P W G) (count : Fin 5)
    (frameSize : Fin 16385) (lane : Lane) (sample : FrameIndex) :
    let final := ((@FrameStorage.applyWindow R P (Frame R P W G) 16384
      (frameAccess sqrt angle weight alpha) _ count frameSize).run state).2
    {final with transform.output.table := state.transform.output.table} = state ∧
      (final.transform.output.table.get sample).get lane =
        if lane.val < count.val ∧ sample.val < frameSize.val then
          (state.transform.output.table.get sample).get lane * weight (state.windowCosine.get sample)
        else (state.transform.output.table.get sample).get lane := by
  let inv := fun (s : Frame R P W G) => {s with transform.output.table := state.transform.output.table} = state
  let observe := fun (s : Frame R P W G) => (s.transform.output.table.get sample).get lane
  let scale := fun (v : R) => v * weight (state.windowCosine.get sample)
  let sampleAt (i : Fin frameSize.val) : FrameIndex :=
    ⟨i.val, by have := i.isLt; have := frameSize.isLt; omega⟩
  let laneAt (i : Fin count.val) : Lane :=
    ⟨i.val, by have := i.isLt; have := count.isLt; omega⟩
  let sampleTarget := if h : sample.val < frameSize.val then some (⟨sample.val, h⟩ : Fin frameSize.val)
    else none
  let laneTarget := if h : lane.val < count.val then some (⟨lane.val, h⟩ : Fin count.val) else none
  have sampleHit (i : Fin frameSize.val) : some i = sampleTarget ↔ sampleAt i = sample := by
    by_cases h : sample.val < frameSize.val
    · simp [sampleTarget, sampleAt, h, Fin.ext_iff]
    · have neq : i.val ≠ sample.val := fun eq => h (eq ▸ i.isLt)
      simp [sampleTarget, sampleAt, h, Fin.ext_iff, neq]
  have laneHit (i : Fin count.val) : some i = laneTarget ↔ laneAt i = lane := by
    by_cases h : lane.val < count.val
    · simp [laneTarget, laneAt, h, Fin.ext_iff]
    · have neq : i.val ≠ lane.val := fun eq => h (eq ▸ i.isLt)
      simp [laneTarget, laneAt, h, Fin.ext_iff, neq]
  let modifyLane (p : FrameIndex) (w : R) (l : Lane) : StateM (Frame R P W G) PUnit := do
    let value ← (frameAccess sqrt angle weight alpha).getSample l p
    (frameAccess sqrt angle weight alpha).putSample l p (value * w)
  let modifySample (i : Fin frameSize.val) : StateM (Frame R P W G) PUnit := do
    let w ← (frameAccess sqrt angle weight alpha).window (sampleAt i)
    forLanes count (modifyLane (sampleAt i) w)
  let transform := if lane.val < count.val then scale else id
  have sample_ok (s : Frame R P W G) (valid : inv s) (i : Fin frameSize.val) :
      inv ((modifySample i).run s).2 ∧
        observe ((modifySample i).run s).2 =
          if some i = sampleTarget then transform (observe s) else observe s := by
    have unchanged : {s with transform.output.table := state.transform.output.table} = state := valid
    have sameWindow : s.windowCosine = state.windowCosine := by
      have h := congrArg Frame.windowCosine unchanged
      exact h
    let action := if sampleAt i = sample then scale else id
    let sampleWeight := weight (s.windowCosine.get (sampleAt i))
    have inner := FrameStorage.foldPrefix (fun l => modifyLane (sampleAt i) sampleWeight (laneAt l))
      laneTarget inv observe action (by
        intro t ht l
        simp only [laneHit]
        let output := t.transform.output.table
        let updated := output.set (sampleAt i)
          ((output.get (sampleAt i)).set (laneAt l)
            (((output.get (sampleAt i)).get (laneAt l)) * weight (s.windowCosine.get (sampleAt i))))
        change inv {t with transform.output.table := updated} ∧
          (updated.get sample).get lane = _
        refine ⟨ht, ?_⟩
        by_cases hSample : sampleAt i = sample
        · by_cases hLane : laneAt l = lane
          · simp only [updated, hSample, hLane, get_set_self, if_true, action, scale, sameWindow,
              observe, output]
          · simp only [updated, hSample, get_set_self, get_set_other _ _ _ _ hLane,
              if_neg hLane, observe, output]
        · simp only [updated, get_set_other _ _ _ _ hSample, action, if_neg hSample, id_eq,
            observe, output, ite_self]) s valid
    let final := ((forLanes count (modifyLane (sampleAt i) sampleWeight)).run s).2
    change inv final ∧ observe final = _
    dsimp only [final]
    unfold forLanes
    simp only [sampleHit]
    by_cases hLane : lane.val < count.val <;>
      by_cases hSample : sampleAt i = sample <;>
      simpa [laneTarget, action, transform, hLane, hSample] using inner
  have result := FrameStorage.foldPrefix modifySample sampleTarget inv observe transform sample_ok state rfl
  unfold FrameStorage.applyWindow
  by_cases hLane : lane.val < count.val <;>
    by_cases hSample : sample.val < frameSize.val <;>
    simpa [modifySample, modifyLane, sampleAt, sampleTarget, transform, inv, observe, scale,
      hLane, hSample] using result

/-- The packed window stage scales the selected output cells and preserves all
remaining samples and storage fields. -/
theorem applyWindow_run (sqrt : R → R) (angle : R → R → R) (weight : W → R)
    (alpha : R → R) (state : Frame R P W G) (count : Fin 5) (frameSize : Fin 16385) :
    ((@FrameStorage.applyWindow R P (Frame R P W G) 16384
      (frameAccess sqrt angle weight alpha) _ count frameSize).run state).2 =
      {state with transform.output.table := Vector.ofFn fun sample => Vector.ofFn fun lane =>
        let value := (state.transform.output.table.get sample).get lane
        if lane.val < count.val ∧ sample.val < frameSize.val then
          value * weight (state.windowCosine.get sample)
        else value} := by
  let final := ((@FrameStorage.applyWindow R P (Frame R P W G) 16384
      (frameAccess sqrt angle weight alpha) _ count frameSize).run state).2
  have unchanged : {final with transform.output.table := state.transform.output.table} = state :=
    (windowPoint sqrt angle weight alpha state count frameSize 0 0).1
  let output : Vector (Lanes R) 16384 := Vector.ofFn fun sample => Vector.ofFn fun lane =>
    let value := (state.transform.output.table.get sample).get lane
    if lane.val < count.val ∧ sample.val < frameSize.val then
      value * weight (state.windowCosine.get sample)
    else value
  have sameOutput : final.transform.output.table = output := by
    apply Vector.ext
    intro sample sampleBound
    apply Vector.ext
    intro lane laneBound
    have point := (windowPoint sqrt angle weight alpha state count frameSize
      ⟨lane, laneBound⟩ ⟨sample, sampleBound⟩).2
    simp only [output, Vector.getElem_ofFn]
    exact point
  let replaceOutput (s : Frame R P W G) : Frame R P W G := {s with transform.output.table := output}
  have updated := congrArg replaceOutput unchanged
  change final = {state with transform.output.table := output}
  dsimp only [replaceOutput] at updated
  rw [← updated, ← sameOutput]
  rfl

end DSP.Resynthesis.FrameRuntime
