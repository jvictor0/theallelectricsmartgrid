import DSP.Resynthesis.OwnedFrameProofs

namespace DSP.Resynthesis.FrameRuntime

open SpectrumStorage (Lane forLanes)

private theorem get_set_self {A : Type} {n : Nat} (v : Vector A n) (i : Fin n) (value : A) :
    (v.set i value).get i = value :=
  Vector.getElem_set_self i.isLt

private theorem get_set_other {A : Type} {n : Nat} (v : Vector A n) (i j : Fin n) (value : A)
    (other : i ≠ j) : (v.set i value).get j = v.get j :=
  Vector.getElem_set_ne i.isLt j.isLt (fun h => other (Fin.ext h))

/-- The full owned window scales every sample in each of the four lanes. -/
theorem exactOwnedWindow_law (samples : Nat) [NeZero samples] : OwnedWindowLaw samples := by
  intro state cosine sample lane
  letI := exactOwnedTransform samples
  let access : FrameStorage.FrameAccess (ExactOwnedFrame samples) ℝ ℝ (samples := samples) :=
    ownedFrameAccess Real.sqrt (fun imag real => exactMath.phase ⟨real, imag⟩)
      exactMath.slewCoefficient cosine.get
  let observe (s : ExactOwnedFrame samples) := (s.transform.output.samples.table.get sample).get lane
  let scale (i : Fin samples) (value : ℝ) := value * (0.5 * (1 - cosine.get i))
  let modifyLane (i : Fin samples) (l : Lane) : StateM (ExactOwnedFrame samples) PUnit := do
    let value ← access.getSample l i
    access.putSample l i (scale i value)
  let modifySample (i : Fin samples) := forLanes 4 (modifyLane i)
  have sample_ok (s : ExactOwnedFrame samples) (_ : True) (i : Fin samples) :
      True ∧ observe ((modifySample i).run s).2 =
        if some i = some sample then scale sample (observe s) else observe s := by
    let update := if i = sample then scale sample else id
    have inner := FrameStorage.foldPrefix (modifyLane i) (some lane) (fun _ => True) observe update
      (by
        intro t _ l
        refine ⟨True.intro, ?_⟩
        let output := t.transform.output.samples.table
        let written := output.set i ((output.get i).set l (scale i ((output.get i).get l)))
        change (written.get sample).get lane = _
        by_cases hSample : i = sample
        · subst i
          by_cases hLane : l = lane
          · subst l
            simp [written, get_set_self, update, observe, output]
          · simp [written, get_set_self, get_set_other _ _ _ _ hLane, hLane, observe, output]
        · simp [written, get_set_other _ _ _ _ hSample, update, hSample, observe, output]) s True.intro
    change True ∧ observe ((Fin.foldlM 4 (fun _ l => modifyLane i l) ⟨⟩).run s).2 = _
    by_cases hSample : i = sample <;> simpa [update, hSample] using inner
  have result := FrameStorage.foldPrefix modifySample (some sample) (fun _ => True) observe
    (scale sample) sample_ok state True.intro
  change observe ((Fin.foldlM samples (fun _ i => modifySample i) ⟨⟩).run state).2 = _
  simpa [observe, scale] using result.2

theorem renderExactOwned_windowed {samples : Nat} [NeZero samples]
    (draw : StateM Nat ℝ) (input : CaptureInput ℝ) (state : ExactOwnedFrame samples)
    (cosine : Vector ℝ samples) (sample : Fin samples) (lane : Lane)
    (rendered : ((renderExactOwned draw input).run state).1 = true) :
    let spectrumFrame := ((renderExactOwned draw input).run state).2
    let after := ((exactOwnedWindow (samples := samples) ⟨samples, Nat.lt_succ_self _⟩ cosine).run spectrumFrame).2
    let spectrum : DFT ℝ 4096 := ⟨fun k =>
      ⟨(spectrumFrame.transform.synthesis.spectrum.real.get k).get lane,
        (spectrumFrame.transform.synthesis.spectrum.imag.get k).get lane⟩⟩
    (after.transform.output.samples.table.get sample).get lane =
      (DSP.Resynthesis.ifft (m := samples) spectrum).sample (sample.val : ZMod samples) *
        (0.5 * (1 - cosine.get sample)) := by
  refine (exactOwnedWindow_law samples _ cosine sample lane).trans (congrArg (fun sampleValue =>
    sampleValue * (0.5 * (1 - cosine.get sample))) ?_)
  exact renderExactOwned_sample draw input state lane sample rendered

end DSP.Resynthesis.FrameRuntime
