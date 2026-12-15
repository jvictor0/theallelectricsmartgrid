import DSP.Resynthesis.FrameRuntime
import DSP.Resynthesis.FrameWindowProof
import DSP.Resynthesis.Real

namespace DSP.Resynthesis.FrameRuntime

open SpectrumStorage (Lane)

private def anyPresent (present : Lanes Bool) : Bool :=
  present.get 0 || present.get 1 || present.get 2 || present.get 3

private theorem resetUnavailable_ready {R P W G : Type} {samples : Nat} [OfNat R 0] [OfNat P 0]
    (present : Lanes Bool) (state : Frame R P W G samples true) :
    ((resetUnavailable present).run state).1 = anyPresent present := by
  have one : (0 : Fin 3).succ = (1 : Fin 4) := rfl
  have two : (0 : Fin 2).succ.succ = (2 : Fin 4) := rfl
  have three : (0 : Fin 1).succ.succ.succ = (3 : Fin 4) := rfl
  simp only [resetUnavailable, Fin.foldlM_succ, Fin.foldlM_zero, StorageRun.runBind, one, two, three]
  simp only [resetLane_ready, StorageRun.runPure, anyPresent, Bool.false_or, Bool.or_assoc, Bool.or_comm]

section Render

variable {R P W G : Type} {samples : Nat}
  [transform : FourierStorage.Transform (Lanes R) 4096 samples]
  [OfScientific R] [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfNat R 3]
  [Add R] [Sub R] [Mul R] [Div R] [IfLess R] [LT R] [DecidableLT R] [LE R] [DecidableLE R] [Max R]
  [OfScientific P] [OfNat P 0] [OfNat P 1] [OfNat P 1024]
  [Add P] [Sub P] [Mul P] [Div P] [Neg P] [IfLess P] [LT P] [DecidableLT P]

omit [OfNat R 2] [OfNat R 3] [Div R] [IfLess R] [LT R] [DecidableLT R] [LE R] [DecidableLE R] [Max R]
  [OfScientific P] [OfNat P 0] [OfNat P 1] [OfNat P 1024]
  [Add P] [Sub P] [Mul P] [Div P] [Neg P] [IfLess P] [LT P] [DecidableLT P] in
/-- The shared analysis buffer represents the requested captured window and
the transform never overwrites the input windows, synthesis bins, or output. -/
theorem ownedAnalysis_uses_window (math : CaptureMath R P G (Frame R P W G samples true))
    (state : Frame R P W G samples true) (previous : Bool) :
    let access := ownedFrameAccess math.sqrt math.angle math.slewAlpha (fun _ : Fin samples => 0)
    let after := ((access.fft previous).run state).2
    after = {state with transform.analysis :=
      ⟨transform.forward (if previous then state.transform.previous.samples else state.transform.current.samples)⟩} := by
  cases previous <;> rfl

/-- The owned renderer returns a grain exactly when a lane has captured history.
Its output is the inverse of its synthesis spectrum, and a missing grain leaves
the Fourier storage untouched. The scratch heap is local to the launch. -/
theorem renderOwnedWith_spec (math : CaptureMath R P G (Frame R P W G samples true))
    (input : CaptureInput R) (state : Frame R P W G samples true) :
    let (rendered, after) := (renderOwnedWith math input).run state
    rendered = anyPresent input.present ∧ after.queue = state.queue ∧
    if rendered then after.transform.output.samples = transform.inverse after.transform.synthesis.spectrum
    else after.transform = state.transform := by
  let ready := (resetUnavailable input.present).run {state with queue := ⟨Vector.ofFn (fun _ => ⟨0, 0⟩), 0⟩}
  have eqReady := resetUnavailable_ready input.present
    {state with queue := ⟨Vector.ofFn (fun _ => ⟨0, 0⟩), 0⟩}
  have preserve := resetUnavailable_preserves_transform input.present
    {state with queue := ⟨Vector.ofFn (fun _ => ⟨0, 0⟩), 0⟩}
  change ready.1 = anyPresent input.present at eqReady
  change ready.2.transform = state.transform at preserve
  let finish (available : Bool) : StateM (Frame R P W G samples true) Bool := do
    if available then
      synthesizeOwned math input.controls
      onShared FourierStorage.inverseShared
    pure available
  change let done := (finish ready.1).run ready.2
    done.1 = anyPresent input.present ∧ state.queue = state.queue ∧
    if done.1 then done.2.transform.output.samples = transform.inverse done.2.transform.synthesis.spectrum
    else done.2.transform = state.transform
  cases available : ready.1
  · rw [available] at eqReady
    exact ⟨eqReady, rfl, preserve⟩
  · rw [available] at eqReady
    exact ⟨eqReady, rfl, rfl⟩

theorem renderOwnedWith_capture (math : CaptureMath R P G (Frame R P W G samples true))
    (input : CaptureInput R) (state : Frame R P W G samples true)
    (ready : ((resetUnavailable input.present).run
      {state with queue := ⟨Vector.ofFn fun _ => ⟨0, 0⟩, 0⟩}).1 = true) :
    let initialized := ((resetUnavailable input.present).run
      {state with queue := ⟨Vector.ofFn fun _ => ⟨0, 0⟩, 0⟩}).2
    let spectral := ((synthesizeOwned math input.controls).run initialized).2
    let output := transform.inverse spectral.transform.synthesis.spectrum
    (renderOwnedWith math input).run state =
      (true, {spectral with transform.output := ⟨output⟩, queue := state.queue}) := by
  let before := (resetUnavailable input.present).run {state with queue := ⟨Vector.ofFn fun _ => ⟨0, 0⟩, 0⟩}
  let finish (available : Bool) : StateM (Frame R P W G samples true) Bool := do
    if available then
      synthesizeOwned math input.controls
      onShared FourierStorage.inverseShared
    pure available
  change (let after := (finish before.1).run before.2
    (after.1, {after.2 with queue := state.queue})) = _
  change before.1 = true at ready
  rw [ready]
  rfl

end Render

noncomputable section

abbrev ExactOwnedFrame (samples : Nat) := Frame ℝ ℝ ℝ Nat samples true

@[implicit_reducible] def exactOwnedTransform (samples : Nat) [NeZero samples] :
    FourierStorage.Transform (Lanes ℝ) 4096 samples where
  forward input :=
    let forward := (FourierStorage.exact (n := 4096) (m := samples) (lanes := 4)).forward
    let result := forward ⟨input.table.map Vector.get⟩
    ⟨result.real.map Vector.ofFn, result.imag.map Vector.ofFn⟩
  inverse input :=
    let inverse := (FourierStorage.exact (n := 4096) (m := samples) (lanes := 4)).inverse
    let result := inverse ⟨input.real.map Vector.get, input.imag.map Vector.get⟩
    ⟨result.table.map Vector.ofFn⟩

def exactOwnedMath {samples : Nat} (draw : StateM Nat ℝ) :
    CaptureMath ℝ ℝ Nat (ExactOwnedFrame samples) :=
  ⟨id, id, Nat.cast, Nat.cast, exactMath.phaseFloor, Real.sqrt,
    fun imag real => exactMath.phase ⟨real, imag⟩, exactMath.slewCoefficient, draw.run,
    { ratio := fun shift => pure (exactMath.intPhase shift.numerator / exactMath.intPhase shift.denominator)
      round := fun angle => pure (exactMath.phaseRound angle)
      polar := fun magnitude angle => pure (exactMath.polar magnitude angle)
      silentGain := fun gain => decide (gain = 0) }⟩

def renderExactOwned {samples : Nat} [NeZero samples] (draw : StateM Nat ℝ) (input : CaptureInput ℝ) :
    StateM (ExactOwnedFrame samples) Bool :=
  letI := exactOwnedTransform samples
  renderOwnedWith (exactOwnedMath draw) input

private theorem exactOwnedInverse_get {samples : Nat} [NeZero samples]
    (spectrum : FourierStorage.Spectrum (Lanes ℝ) 4096) (lane : Lane) (sample : Fin samples) :
    (((exactOwnedTransform samples).inverse spectrum).table.get sample).get lane =
      (DSP.Resynthesis.ifft (m := samples) (⟨fun k =>
        ⟨(spectrum.real.get k).get lane, (spectrum.imag.get k).get lane⟩⟩ : DFT ℝ 4096)).sample
        (sample.val : ZMod samples) := by
  let source (channel : Lane) : DFT ℝ 4096 := ⟨fun k =>
    ⟨((spectrum.real.map Vector.get).get k) channel, ((spectrum.imag.map Vector.get).get k) channel⟩⟩
  let render (i : Fin samples) (channel : Lane) :=
    (DSP.Resynthesis.ifft (m := samples) (source channel)).sample (i.val : ZMod samples)
  change (((Vector.ofFn render).map Vector.ofFn).get sample).get lane = _
  simp [render, source, Vector.get]

/-- Each slot of a rendered owned frame is the finite inverse Fourier sum of
its synthesized spectrum on the chosen output grid. This applies to both
engine layouts with the same missing-lane and four-lane scheduling as native. -/
theorem renderExactOwned_sample {samples : Nat} [NeZero samples] (draw : StateM Nat ℝ)
    (input : CaptureInput ℝ) (state : ExactOwnedFrame samples) (lane : Lane) (sample : Fin samples)
    (rendered : ((renderExactOwned draw input).run state).1 = true) :
    let after := ((renderExactOwned draw input).run state).2
    let spectrum : DFT ℝ 4096 := ⟨fun k =>
      ⟨(after.transform.synthesis.spectrum.real.get k).get lane,
        (after.transform.synthesis.spectrum.imag.get k).get lane⟩⟩
    (after.transform.output.samples.table.get sample).get lane =
      (DSP.Resynthesis.ifft (m := samples) spectrum).sample (sample.val : ZMod samples) := by
  letI := exactOwnedTransform samples
  let actual := (renderOwnedWith (exactOwnedMath draw) input).run state
  have rendered' : actual.1 = true := rendered
  have spec : if actual.1 then actual.2.transform.output.samples =
      (exactOwnedTransform samples).inverse actual.2.transform.synthesis.spectrum
      else actual.2.transform = state.transform :=
    (renderOwnedWith_spec (exactOwnedMath draw) input state).2.2
  rw [if_pos rendered'] at spec
  exact (congrArg (fun samples => (samples.table.get sample).get lane) spec).trans
    (exactOwnedInverse_get _ lane sample)

def exactOwnedWindow {samples : Nat} [NeZero samples] (size : Fin (samples + 1)) (cosine : Vector ℝ samples) :
    StateM (ExactOwnedFrame samples) PUnit :=
  letI := exactOwnedTransform samples
  windowOwnedWith Real.sqrt (fun imag real => exactMath.phase ⟨real, imag⟩) exactMath.slewCoefficient size cosine

def OwnedWindowLaw (samples : Nat) [NeZero samples] : Prop :=
  ∀ (state : ExactOwnedFrame samples) (cosine : Vector ℝ samples) (sample : Fin samples) (lane : Lane),
    let after := ((exactOwnedWindow (samples := samples) ⟨samples, Nat.lt_succ_self _⟩ cosine).run state).2
    (after.transform.output.samples.table.get sample).get lane =
      (state.transform.output.samples.table.get sample).get lane * (0.5 * (1 - cosine.get sample))

end
end DSP.Resynthesis.FrameRuntime
