import DSP.AdaptiveWaveTable.RealPlayback
import DSP.Channels.Arithmetic
import DSP.Processor.Run
import DSP.Transcendental.Real
import DSP.VectorPhaseShaper.Processor
import DSP.VectorPhaseShaper.Spectrum

/-! Sample and streaming equations for the exact-real interpretation of the
exported packed oscillator. Inputs may change on every engine sample. -/

namespace DSP.VectorPhaseShaper

open Set
open AdaptiveWaveTable.RealPlayback
open scoped AdaptiveWaveTable.RealPlayback

noncomputable section

variable {lanes : Nat}

local instance {n : Nat} : OfNat (WideType (Lanes lanes)) n :=
  inferInstanceAs (OfNat (Lanes lanes) n)

local instance : Neg (WideType (Lanes lanes)) := inferInstanceAs (Neg (Lanes lanes))
local instance : Div (WideType (Lanes lanes)) := inferInstanceAs (Div (Lanes lanes))
local instance : IfLess (WideType (Lanes lanes)) := inferInstanceAs (IfLess (Lanes lanes))

def mappedControls (knobs : Knobs (Lanes lanes)) : Controls (Lanes lanes) :=
  ⟨knobs.dKnob, fun i => (1 - Real.cos (Real.pi * knobs.dKnob i)) / 2,
    knobs.vKnob, fun i => 4 * knobs.vKnob i⟩

def ControlsAgree (controls : Controls (Lanes lanes)) : Prop :=
  controls = mappedControls ⟨controls.dKnob, controls.vKnob⟩

@[local simp] private theorem bind_run {S A B : Type} (action : StateM S A)
    (next : A → StateM S B) (state : S) :
    (action >>= next).run state = (next (action.run state).1).run (action.run state).2 := by
  change (match action.run state with | (value, state') => (next value).run state') = _
  cases action.run state
  rfl

@[local simp] private theorem pure_run {S A : Type} (value : A) (state : S) :
    (pure value : StateM S A).run state = (value, state) := rfl

@[local simp] private theorem map_run {S A B : Type} (f : A → B) (action : StateM S A) (state : S) :
    (f <$> action).run state = (f (action.run state).1, (action.run state).2) := by
  change (match action.run state with | (value, state') => (f value, state')) = _
  cases action.run state
  rfl

@[local simp] private theorem get_run {S : Type} (state : S) :
    (get : StateM S S).run state = (state, state) := rfl

@[local simp] private theorem set_run {S : Type} (state next : S) :
    (set next : StateM S PUnit).run state = (⟨⟩, next) := rfl

@[local simp] private theorem modify_run {S : Type} (f : S → S) (state : S) :
    (modify f : StateM S PUnit).run state = (⟨⟩, f state) := rfl

@[local simp] private theorem focus_run {S T A : Type} (getChild : S → T) (setChild : S → T → S)
    (action : StateM T A) (state : S) :
    (focus getChild setChild action).run state =
      ((action.run (getChild state)).1, setChild state (action.run (getChild state)).2) := rfl

private theorem fold_or_false {n : Nat} (f : Fin n → Bool) (init : Bool)
    (h : Fin.foldl n (fun value i => value || f i) init = false) :
    init = false ∧ ∀ i, f i = false := by
  revert f init
  induction n with
  | zero => intro f init h; exact ⟨by simpa using h, fun i => i.elim0⟩
  | succ n ih =>
    intro f init h
    rw [Fin.foldl_succ] at h
    obtain ⟨head, tail⟩ := ih (fun i => f i.succ) (init || f 0) h
    simp only [Bool.or_eq_false_iff] at head
    exact ⟨head.1, fun i => Fin.cases head.2 tail i⟩

private theorem eq_of_not_different (a b : Lanes lanes) (h : LaneOps.anyDifferent a b = false) :
    a = b := by
  classical
  funext i
  have hi := (fold_or_false (fun i => decide (a i ≠ b i)) false h).2 i
  simpa using hi

private theorem mapped_duty (knobs : Knobs (Lanes lanes)) :
    (1 - Trig.cos2pi (knobs.dKnob * 0.5)) * 0.5 = (mappedControls knobs).d := by
  funext i
  change (1 - Real.cos (2 * Real.pi * (knobs.dKnob i * 0.5))) * 0.5 = _
  rw [show 2 * Real.pi * (knobs.dKnob i * 0.5) = Real.pi * knobs.dKnob i by ring]
  unfold mappedControls
  ring

private theorem mapped_height (knobs : Knobs (Lanes lanes)) :
    knobs.vKnob * 4 = (mappedControls knobs).v := by
  funext i
  change knobs.vKnob i * 4 = 4 * knobs.vKnob i
  ring

theorem updateControls_agrees (state : Controls (Lanes lanes)) (knobs : Knobs (Lanes lanes))
    (hstate : ControlsAgree state) :
    (updateControls knobs).run state = ((mappedControls knobs).d, mappedControls knobs) := by
  have hdCache := congrArg Controls.d hstate
  have hvCache := congrArg Controls.v hstate
  cases hd : LaneOps.anyDifferent knobs.dKnob state.dKnob <;>
    cases hv : LaneOps.anyDifferent knobs.vKnob state.vKnob
  · have ed := eq_of_not_different _ _ hd
    have ev := eq_of_not_different _ _ hv
    have e : knobs = ⟨state.dKnob, state.vKnob⟩ := by cases knobs; congr
    simp [updateControls, hd, hv]
    rw [e]
    exact Prod.ext hdCache hstate
  · have ed := eq_of_not_different _ _ hd
    simp [updateControls, hd, hv, mapped_height]
    simp [hdCache, mappedControls, ed]; rfl
  · have ev := eq_of_not_different _ _ hv
    simp [updateControls, hd, hv, mapped_duty]
    simp [hvCache, mappedControls, ev]; rfl
  · simp [updateControls, hd, hv, mapped_duty, mapped_height, mappedControls]; rfl

private theorem advance_phase (clock : Clock (Lanes lanes)) (frequency : Lanes lanes)
    (lane : Fin lanes) (h : 0 ≤ clock.phase lane + frequency lane) :
    ((advance ⟨frequency⟩).run clock).2.phase lane =
      Int.fract (clock.phase lane + frequency lane) := by
  let x := clock.phase lane + frequency lane
  have he : (if x < 1 then x else Int.fract x) = Int.fract x := by
    split
    · exact (Int.fract_eq_self.mpr ⟨h, ‹x < 1›⟩).symm
    · rfl
  unfold advance
  simp only [bind_run, get_run, set_run]
  split <;> exact he

def effectiveDuty (input : Input (Lanes lanes)) (lane : Fin lanes) : ℝ :=
  ((mappedControls input.knobs).d lane - 0.5) *
    (prepareDutyScale ⟨input.frequency lane, input.scalePerFrequency lane⟩).scale + 0.5

theorem effectiveDuty_mem (input : Input (Lanes lanes)) (lane : Fin lanes)
    (hf : 0 < input.frequency lane) (hs : 0 < input.scalePerFrequency lane) :
    effectiveDuty input lane ∈ Ioo (0 : ℝ) 1 := by
  have hd : (mappedControls input.knobs).d lane ∈ Icc (0 : ℝ) 1 := by
    change (1 - Real.cos (Real.pi * input.knobs.dKnob lane)) / 2 ∈ Icc (0 : ℝ) 1
    exact ⟨by linarith [Real.cos_le_one (Real.pi * input.knobs.dKnob lane)],
      by linarith [Real.neg_one_le_cos (Real.pi * input.knobs.dKnob lane)]⟩
  exact effectiveDuty_bounds ⟨input.frequency lane, input.scalePerFrequency lane⟩ _ hf hs hd

def playbackKnots (banks : AdaptiveWaveTable.MorphBanks (Lanes lanes) lanes)
    (input : Input (Lanes lanes)) (lane : Fin lanes) : AdaptiveWaveTable.Sample → ℝ :=
  knots banks (AdaptiveWaveTable.prepareSite input.bands ⟨input.frequency, input.harmonicLimit⟩)
    input.blend lane

private theorem step_run (state : State (Lanes lanes) lanes) (input : Input (Lanes lanes))
    (h : ControlsAgree state.controls) :
    (step input).run state =
      let mapped := mappedControls input.knobs
      let advanced := (advance ⟨input.frequency⟩).run state.clock
      let clock := advanced.2
      let scale := (prepareDutyScale ⟨input.frequency, input.scalePerFrequency⟩).scale
      let warped := (readPhase ⟨clock.phase, input.phaseMod, mapped.v, mapped.d, scale⟩).phase
      let sampled := (AdaptiveWaveTable.readNormalized ⟨input.bands,
        ⟨warped, input.frequency, input.harmonicLimit, input.blend⟩⟩).run state.banks
      (⟨-sampled.1⟩, ⟨clock, mapped, advanced.1, scale, sampled.2⟩) := by
  have hr := updateControls_agrees state.controls input.knobs h
  simp only [step, stepWith, SetsCoefficients.setCoefficients, setControls,
    bind_run, focus_run, hr, get_run, modify_run, pure_run]

/-- The exported oscillator reads the actual band and morph mixture on the
current sample, using the updated clock and the updated control values. -/
theorem step_sample (state : State (Lanes lanes) lanes) (input : Input (Lanes lanes))
    (h : ControlsAgree state.controls) (lane : Fin lanes)
    (hclock : 0 ≤ state.clock.phase lane + input.frequency lane) :
    ((step input).run state).1.sample lane =
      -interpolate (playbackKnots state.banks input lane)
        (warp ⟨Int.fract (Int.fract (state.clock.phase lane + input.frequency lane) + input.phaseMod lane),
          (mappedControls input.knobs).v lane, effectiveDuty input lane⟩).phase := by
  rw [step_run state input h]
  let clock := ((advance ⟨input.frequency⟩).run state.clock).2
  let mapped := mappedControls input.knobs
  let scale := (prepareDutyScale ⟨input.frequency, input.scalePerFrequency⟩).scale
  let warped := (readPhase ⟨clock.phase, input.phaseMod, mapped.v, mapped.d, scale⟩).phase
  have phase_eq : warped lane =
      (readPhase ⟨clock.phase lane, input.phaseMod lane, mapped.v lane, mapped.d lane, scale lane⟩).phase :=
    rfl
  have bounds : warped lane ∈ Ico (0 : ℝ) 1 := by rw [phase_eq]; exact readPhase_bounds _
  change -((AdaptiveWaveTable.readNormalized ⟨input.bands,
    ⟨warped, input.frequency, input.harmonicLimit, input.blend⟩⟩).run state.banks).1 lane = _
  rw [readNormalized_eq_interpolate _ _ lane bounds]
  change -interpolate (playbackKnots state.banks input lane) (warped lane) = _
  have hc : clock.phase lane = Int.fract (state.clock.phase lane + input.frequency lane) :=
    advance_phase state.clock input.frequency lane hclock
  rw [phase_eq, readPhase_exact, interpolate_fract, hc]
  rfl

theorem step_preserves_playback (state : State (Lanes lanes) lanes) (input : Input (Lanes lanes))
    (h : ControlsAgree state.controls) (lane : Fin lanes)
    (hclock : 0 ≤ state.clock.phase lane + input.frequency lane) :
    let next := ((step input).run state).2
    ControlsAgree next.controls ∧ next.banks = state.banks ∧
      next.clock.phase lane = Int.fract (state.clock.phase lane + input.frequency lane) := by
  rw [step_run state input h]
  exact ⟨rfl, rfl, advance_phase state.clock input.frequency lane hclock⟩

private theorem fract_fract_add (x offset : ℝ) :
    Int.fract (Int.fract x + offset) = Int.fract (x + offset) := by
  rw [show Int.fract x + offset = (x + offset) - (⌊x⌋ : ℝ) by unfold Int.fract; ring,
    sub_eq_add_neg, ← Int.cast_neg, Int.fract_add_intCast]

/-- The warp at a carrier phase, including this sample's phase modulation. -/
def phaseWarp (input : Input (Lanes lanes)) (lane : Fin lanes) (phase : ℝ) : ℝ :=
  (warp ⟨Int.fract (phase + input.phaseMod lane), (mappedControls input.knobs).v lane,
    effectiveDuty input lane⟩).phase

def phaseWaveform (banks : AdaptiveWaveTable.MorphBanks (Lanes lanes) lanes)
    (input : Input (Lanes lanes)) (lane : Fin lanes) (phase : ℝ) : ℝ :=
  -interpolate (playbackKnots banks input lane) (phaseWarp input lane phase)

theorem step_sample_eq_phaseWaveform (state : State (Lanes lanes) lanes) (input : Input (Lanes lanes))
    (h : ControlsAgree state.controls) (lane : Fin lanes)
    (hclock : 0 ≤ state.clock.phase lane + input.frequency lane) :
    ((step input).run state).1.sample lane =
      phaseWaveform state.banks input lane (state.clock.phase lane + input.frequency lane) := by
  rw [step_sample state input h lane hclock, phaseWaveform, phaseWarp, fract_fract_add]

/-- Evaluate the exported transition with the clock positioned to read at
the given carrier phase on this sample. -/
def sampleAtPhase (state : State (Lanes lanes) lanes) (input : Input (Lanes lanes))
    (lane : Fin lanes) (phase : ℝ) : ℝ :=
  ((step input).run {state with clock := ⟨fun i => Int.fract (phase - input.frequency i)⟩}).1.sample lane

theorem sampleAtPhase_eq (state : State (Lanes lanes) lanes) (input : Input (Lanes lanes))
    (h : ControlsAgree state.controls) (lane : Fin lanes) (hf : 0 ≤ input.frequency lane)
    (phase : ℝ) :
    sampleAtPhase state input lane phase = phaseWaveform state.banks input lane phase := by
  let positioned : State (Lanes lanes) lanes :=
    {state with clock := ⟨fun i => Int.fract (phase - input.frequency i)⟩}
  change ((step input).run positioned).1.sample lane = _
  have hc : 0 ≤ positioned.clock.phase lane + input.frequency lane :=
    add_nonneg (Int.fract_nonneg _) hf
  rw [step_sample_eq_phaseWaveform positioned input h lane hc]
  change phaseWaveform state.banks input lane (Int.fract (phase - input.frequency lane) + input.frequency lane) = _
  unfold phaseWaveform phaseWarp
  rw [add_assoc (Int.fract _) _ _, fract_fract_add, ← add_assoc, sub_add_cancel]

def runtimeProcessor : Processor (State (Lanes lanes) lanes) (Input (Lanes lanes)) (Output (Lanes lanes)) :=
  Processor.transition StatefulProcessor.process

/-- Unwrapped phase immediately before sample `n`. -/
def clockTurns (initial : ℝ) (frequency : Nat → ℝ) : Nat → ℝ
  | 0 => initial
  | n + 1 => clockTurns initial frequency n + frequency n

private theorem runState_agrees (state : State (Lanes lanes) lanes) (input : Nat → Input (Lanes lanes))
    (h : ControlsAgree state.controls) (lane : Fin lanes) (hphase : state.clock.phase lane ∈ Ico (0 : ℝ) 1)
    (hf : ∀ n, 0 ≤ (input n).frequency lane) (n : Nat) :
    let current := runtimeProcessor.runState input state n
    ControlsAgree current.controls ∧ current.banks = state.banks ∧
      current.clock.phase lane = Int.fract (clockTurns (state.clock.phase lane)
        (fun time => (input time).frequency lane) n) := by
  induction n with
  | zero => exact ⟨h, rfl, (Int.fract_eq_self.mpr hphase).symm⟩
  | succ n ih =>
    let current := runtimeProcessor.runState input state n
    obtain ⟨hc, hb, hp⟩ := ih
    have hn : 0 ≤ current.clock.phase lane + (input n).frequency lane := by
      rw [hp]
      exact add_nonneg (Int.fract_nonneg _) (hf n)
    obtain ⟨hc', hb', hp'⟩ := step_preserves_playback current (input n) hc lane hn
    exact ⟨hc', hb'.trans hb, by
      change (((step (input n)).run current).2).clock.phase lane = _
      rw [hp', hp, fract_fract_add]
      rfl⟩

/-- The discrete stream uses the control, phase modulation, and band weights
of the current sample. Its read phase includes the current clock increment. -/
theorem runtime_sample (state : State (Lanes lanes) lanes) (input : Nat → Input (Lanes lanes))
    (h : ControlsAgree state.controls) (lane : Fin lanes) (hphase : state.clock.phase lane ∈ Ico (0 : ℝ) 1)
    (hf : ∀ n, 0 ≤ (input n).frequency lane) (n : Nat) :
    (runtimeProcessor.run input state n).sample lane =
      phaseWaveform state.banks (input n) lane (clockTurns (state.clock.phase lane)
        (fun time => (input time).frequency lane) (n + 1)) := by
  let current := runtimeProcessor.runState input state n
  obtain ⟨hc, hb, hp⟩ := runState_agrees state input h lane hphase hf n
  have hn : 0 ≤ current.clock.phase lane + (input n).frequency lane := by
    rw [hp]
    exact add_nonneg (Int.fract_nonneg _) (hf n)
  change ((step (input n)).run current).1.sample lane = _
  rw [step_sample_eq_phaseWaveform current (input n) hc lane hn, hb, hp]
  unfold phaseWaveform phaseWarp
  rw [add_assoc (Int.fract _) _ _, fract_fract_add, ← add_assoc]
  rfl

theorem runtime_fixedSample (state : State (Lanes lanes) lanes) (input : Input (Lanes lanes))
    (h : ControlsAgree state.controls) (lane : Fin lanes) (hphase : state.clock.phase lane ∈ Ico (0 : ℝ) 1)
    (hf : 0 ≤ input.frequency lane) (n : Nat) :
    (runtimeProcessor.run (fun _ => input) state n).sample lane =
      sampleAtPhase state input lane (state.clock.phase lane + (n + 1 : ℕ) * input.frequency lane) := by
  have phase_eq (k : ℕ) :
      clockTurns (state.clock.phase lane) (fun _ => input.frequency lane) k =
        state.clock.phase lane + k * input.frequency lane := by
    induction k with
    | zero => simp [clockTurns]
    | succ k ih =>
      rw [clockTurns, ih, Nat.cast_succ]
      ring
  rw [runtime_sample state (fun _ => input) h lane hphase (fun _ => hf),
    sampleAtPhase_eq state input h lane hf]
  rw [phase_eq]

end
end DSP.VectorPhaseShaper
