import DSP.GangedRandomLFO
import DSP.IfLess.Real
import DSP.Transcendental.Real
import DSP.Widening.Real
import Mathlib.Algebra.Order.Floor.Ring
import Mathlib.Tactic.Linarith
import Mathlib.Tactic.NormNum
import Mathlib.Tactic.Ring

namespace DSP.GangedRandomLFO

noncomputable section

local instance : LaneOps (WideType ℝ) := inferInstanceAs (LaneOps ℝ)
local instance : OfNat (WideType ℝ) 0 := inferInstanceAs (OfNat ℝ 0)
local instance : OfNat (WideType ℝ) 1 := inferInstanceAs (OfNat ℝ 1)
local instance : Sub (WideType ℝ) := inferInstanceAs (Sub ℝ)
local instance : Mul (WideType ℝ) := inferInstanceAs (Mul ℝ)
local instance : IfLess (WideType ℝ) := inferInstanceAs (IfLess ℝ)

private theorem sumWeighted_unit (a b w : ℝ) (ha : 0 ≤ a ∧ a ≤ 1)
    (hb : 0 ≤ b ∧ b ≤ 1) (hw : 0 ≤ w ∧ w ≤ 1) :
    0 ≤ a * w + b * (1 - w) ∧ a * w + b * (1 - w) ≤ 1 := by
  have hw' : 0 ≤ 1 - w := sub_nonneg.mpr hw.2
  refine ⟨add_nonneg (mul_nonneg ha.1 hw.1) (mul_nonneg hb.1 hw'), ?_⟩
  have h₁ := mul_le_mul_of_nonneg_right ha.2 hw.1
  have h₂ := mul_le_mul_of_nonneg_right hb.2 hw'
  linarith only [h₁, h₂]

/-- The exported endpoint expression stays in the unit interval with the
same arithmetic and branch structure interpreted over the reals. -/
theorem evaluate_unit (segment : Segment ℝ) (elapsed : ℝ)
    (source : 0 ≤ segment.source ∧ segment.source ≤ 1)
    (target : 0 ≤ segment.target ∧ segment.target ≤ 1)
    (shape : 0 ≤ segment.shape ∧ segment.shape ≤ 1)
    (increment : 0 ≤ (show ℝ from segment.movingIncrement)) :
    0 ≤ evaluate (R := ℝ) segment elapsed ∧ evaluate (R := ℝ) segment elapsed ≤ 1 := by
  let t : ℝ := elapsed - segment.waitingSamples
  let moving : ℝ := if t < 0 then 0 else t
  let progress := moving * (show ℝ from segment.movingIncrement)
  let phase : ℝ := if 1 < progress then 1 else progress
  let smooth := (0.5 : ℝ) - Trig.cos2pi (phase * 0.5) * 0.5
  let weight := segment.shape * smooth + (1 - segment.shape) * phase
  have moving_nonneg : 0 ≤ moving := by
    dsimp only [moving]
    split <;> linarith
  have progress_nonneg : 0 ≤ progress := mul_nonneg moving_nonneg increment
  have phase_unit : 0 ≤ phase ∧ phase ≤ 1 := by
    dsimp only [phase]
    split <;> constructor <;> linarith
  have smooth_unit : 0 ≤ smooth ∧ smooth ≤ 1 := by
    change 0 ≤ 0.5 - Real.cos (2 * Real.pi * (phase * 0.5)) * 0.5 ∧
      0.5 - Real.cos (2 * Real.pi * (phase * 0.5)) * 0.5 ≤ 1
    constructor <;> linarith [Real.neg_one_le_cos (2 * Real.pi * (phase * 0.5)),
      Real.cos_le_one (2 * Real.pi * (phase * 0.5))]
  have weight_unit : 0 ≤ weight ∧ weight ≤ 1 := by
    dsimp only [weight]
    rw [mul_comm segment.shape smooth, mul_comm (1 - segment.shape) phase]
    exact sumWeighted_unit smooth phase segment.shape smooth_unit phase_unit shape
  exact sumWeighted_unit segment.target segment.source weight target source weight_unit

/-- The expression used by the exported sample step preserves the unit
interval at any position within its frame. -/
theorem interpolateFrame_unit (left right fraction : ℝ)
    (hl : 0 ≤ left ∧ left ≤ 1) (hr : 0 ≤ right ∧ right ≤ 1)
    (hf : 0 ≤ fraction ∧ fraction ≤ 1) :
    0 ≤ interpolateFrame left (right - left) fraction ∧
      interpolateFrame left (right - left) fraction ≤ 1 := by
  have eq : interpolateFrame left (right - left) fraction =
      right * fraction + left * (1 - fraction) := by
    unfold interpolateFrame
    ring
  rw [eq]
  exact sumWeighted_unit right left fraction hr hl hf

/-- The endpoint sent to the packed clock is within the exact integer range
of its native double representation. -/
theorem frameEndSample_bound (start : FrameClock) : frameEndSample start ≤ 2 ^ 53 := by
  have h := start.isLt
  unfold frameEndSample Codegen.Index.addNat
  unfold frameClockBound at h
  unfold frameSize
  omega

/-- The checked native boundary publishes both integer coordinates unchanged
when the producer supplies coordinates within their bounds. -/
theorem boundedStartup_of_bounds (start position : Nat)
    (hs : start < frameClockBound) (hp : position < frameSize) :
    boundedStartup start position = (⟨start, hs⟩, ⟨position, hp⟩) := by
  simp [boundedStartup, hs, hp]

private def realFloor (x : ℝ) : ℝ := (⌊x⌋ : ℝ)

private theorem id_pure {A : Type} (a : A) : (pure a : Id A) = a := rfl
private theorem id_bind {A B : Type} (a : Id A) (f : A → Id B) : a >>= f = f a := rfl

/-- In the exact interpretation of the startup calculation, a valid phase
selects a sample in the round and splits it into aligned frame coordinates. -/
theorem startupCoordinates_exact (duration : Nat) (phase : ℝ)
    (positive : 0 < duration) (clock : duration ≤ frameClockBound)
    (phaseBounds : 0 ≤ phase ∧ phase < 1) :
    ∃ start position : Nat,
      startupCoordinates realFloor min 32 phase duration = ((start : ℝ), (position : ℝ)) ∧
        start % frameSize = 0 ∧ start + position < duration ∧
        (boundedStartup start position).1.val = start ∧
        (boundedStartup start position).2.val = position := by
  let elapsed := (⌊phase * (duration : ℝ)⌋ : ℤ).toNat
  have hd : (0 : ℝ) < duration := by exact_mod_cast positive
  have productLt : phase * (duration : ℝ) < duration := by
    simpa only [one_mul] using mul_lt_mul_of_pos_right phaseBounds.2 hd
  have floorNonneg : 0 ≤ ⌊phase * (duration : ℝ)⌋ :=
    Int.floor_nonneg.mpr (mul_nonneg phaseBounds.1 hd.le)
  have elapsedCast : (elapsed : ℝ) = realFloor (phase * (duration : ℝ)) := by
    calc
      (elapsed : ℝ) = ((elapsed : ℤ) : ℝ) := (Int.cast_natCast _).symm
      _ = realFloor (phase * (duration : ℝ)) :=
        congrArg (fun i : ℤ => (i : ℝ)) (Int.toNat_of_nonneg floorNonneg)
  have elapsedLt : elapsed < duration := by
    have h : (elapsed : ℝ) < duration := by
      rw [elapsedCast]
      exact (Int.floor_le _).trans_lt productLt
    exact_mod_cast h
  have minEq : min (realFloor (phase * (duration : ℝ))) ((duration : ℝ) - 1) =
      (elapsed : ℝ) := by
    rw [← elapsedCast]
    have h : (elapsed : ℝ) + 1 ≤ duration := by exact_mod_cast Nat.succ_le_of_lt elapsedLt
    exact min_eq_left (by linarith)
  let start := elapsed / 32 * 32
  let position := elapsed % 32
  have divLo : (elapsed / 32 : Nat) * 32 ≤ elapsed := by omega
  have divHi : elapsed < (elapsed / 32 + 1) * 32 := by omega
  have floorDiv : realFloor ((elapsed : ℝ) / 32) = ((elapsed / 32 : Nat) : ℝ) := by
    have lower : ((elapsed / 32 : Nat) : ℝ) ≤ (elapsed : ℝ) / 32 := by
      apply (le_div_iff₀ (by norm_num)).2
      exact_mod_cast divLo
    have upper : (elapsed : ℝ) / 32 < ((elapsed / 32 : Nat) : ℝ) + 1 := by
      apply (div_lt_iff₀ (by norm_num)).2
      exact_mod_cast divHi
    have e : ⌊(elapsed : ℝ) / 32⌋ = ((elapsed / 32 : Nat) : ℤ) := by
      rw [Int.floor_eq_iff]
      simpa only [Int.cast_natCast] using And.intro lower upper
    unfold realFloor
    rw [e, Int.cast_natCast]
  have grid : start % frameSize = 0 := by unfold start frameSize; omega
  have total : start + position = elapsed := by unfold start position; omega
  have hp : position < frameSize := by unfold position frameSize; omega
  have hs : start < frameClockBound := by omega
  have startCast : (((elapsed / 32 : Nat) : ℝ) * 32) = (start : ℝ) := by
    unfold start
    norm_cast
  have positionCast : (elapsed : ℝ) - (start : ℝ) = (position : ℝ) := by
    have e : (start : ℝ) + (position : ℝ) = (elapsed : ℝ) := by exact_mod_cast total
    linarith
  refine ⟨start, position, ?_, grid, ?_, ?_, ?_⟩
  · simp only [startupCoordinates, minEq, floorDiv, startCast, positionCast]
  · simpa only [total] using elapsedLt
  · rw [boundedStartup_of_bounds start position hs hp]
  · rw [boundedStartup_of_bounds start position hs hp]

/-- Connect the checked native startup coordinates to the round state used
by the installer. This is the action called by the generated round sampler. -/
theorem setInitialPosition_spec (state : RoundState) (phase : Float) (start position : Nat)
    (coordinates : startupFloatCoordinates phase state.roundSamples = (start, position))
    (hs : start < frameClockBound) (hp : position < frameSize) :
    let next := ((setInitialPosition phase).run state).2
    next.initialFrameStart.val = start ∧ next.initialPosition.val = position := by
  simp only [setInitialPosition, StateT.run_modify, id_pure, coordinates,
    boundedStartup_of_bounds start position hs hp]
  exact ⟨by trivial, by trivial⟩

/-- The exact endpoint and difference invariant carried by an installed frame. -/
structure FrameInvariant (state : PlaybackState ℝ) : Prop where
  left : 0 ≤ state.frameStart ∧ state.frameStart ≤ 1
  right : 0 ≤ state.frameEnd ∧ state.frameEnd ≤ 1
  delta : state.frameDelta = state.frameEnd - state.frameStart
  source : 0 ≤ state.source ∧ state.source ≤ 1
  target : 0 ≤ state.target ∧ state.target ≤ 1
  shape : 0 ≤ state.shape ∧ state.shape ≤ 1
  increment : 0 ≤ (show ℝ from state.movingIncrement)

theorem install_invariant (input : Install ℝ) (state : PlaybackState ℝ)
    (source : 0 ≤ input.source ∧ input.source ≤ 1)
    (target : 0 ≤ input.target ∧ input.target ≤ 1)
    (shape : 0 ≤ input.shape ∧ input.shape ≤ 1)
    (increment : 0 ≤ (show ℝ from input.movingIncrement)) :
    FrameInvariant ((install input).run state).2 := by
  constructor
  · exact evaluate_unit _ _ source target shape increment
  · exact evaluate_unit _ _ source target shape increment
  · rfl
  · exact source
  · exact target
  · exact shape
  · exact increment

theorem install_position (input : Install ℝ) (state : PlaybackState ℝ) :
    ((install input).run state).2.frameStartSamples = input.frameStartSamples ∧
    ((install input).run state).2.framePosition.val = input.position.val :=
  ⟨rfl, rfl⟩

theorem renewFrame_step (input : Sample) (state : PlaybackState ℝ)
    (valid : FrameInvariant state) :
    let next := (renewFrame input).run state
    FrameInvariant next.2 ∧ (next.1 = false → next.2.framePosition.val = 0 ∧
      next.2.frameStartSamples.val = frameEndSample state.frameStartSamples ∧
      next.2.frameStart = state.frameEnd) := by
  unfold renewFrame
  simp only [StateT.run_bind, StateT.run_get, id_bind, id_pure]
  split
  · split
    · refine ⟨?_, fun _ => ⟨rfl, rfl, rfl⟩⟩
      constructor
      · exact valid.right
      · exact evaluate_unit _ _ valid.source valid.target valid.shape valid.increment
      · rfl
      · exact valid.source
      · exact valid.target
      · exact valid.shape
      · exact valid.increment
    · refine ⟨⟨valid.left, valid.right, valid.delta, valid.source, valid.target, valid.shape, valid.increment⟩, ?_⟩
      intro impossible
      cases impossible
  · refine ⟨⟨valid.left, valid.right, valid.delta, valid.source, valid.target, valid.shape, valid.increment⟩, ?_⟩
    intro impossible
    cases impossible

theorem tick_step (state : PlaybackState ℝ) (h : state.framePosition.val < frameSize) :
    (tick (R := ℝ) ⟨⟩).run state =
      (true, { state with
        output := interpolateFrame state.frameStart state.frameDelta
          ((state.framePosition.val : ℝ) * 0.03125)
        framePosition := ⟨state.framePosition.val + 1, Nat.succ_lt_succ h⟩ }) := by
  simp only [tick, renderFrameSample, StateT.run_bind, StateT.run_get, StateT.run_pure, id_bind, id_pure,
    dif_pos h, Codegen.Index.addNat]
  rfl

theorem tick_exhausted (state : PlaybackState ℝ) (h : frameSize ≤ state.framePosition.val) :
    (tick (R := ℝ) ⟨⟩).run state = (false, state) := by
  simp only [tick, StateT.run_bind, StateT.run_get, StateT.run_pure, id_bind, id_pure,
    dif_neg (not_lt.mpr h)]

theorem tick_sample_unit (state : PlaybackState ℝ) (valid : FrameInvariant state)
    (h : state.framePosition.val < frameSize) :
    let next := ((tick (R := ℝ) ⟨⟩).run state).2
    FrameInvariant next ∧ next.framePosition.val = state.framePosition.val + 1 ∧
      0 ≤ next.output ∧ next.output ≤ 1 := by
  rw [tick_step state h]
  refine ⟨⟨valid.left, valid.right, valid.delta, valid.source, valid.target, valid.shape, valid.increment⟩,
    rfl, ?_⟩
  change 0 ≤ interpolateFrame state.frameStart state.frameDelta
      ((state.framePosition.val : ℝ) * 0.03125) ∧
    interpolateFrame state.frameStart state.frameDelta ((state.framePosition.val : ℝ) * 0.03125) ≤ 1
  rw [valid.delta]
  apply interpolateFrame_unit _ _ _ valid.left valid.right
  have hp : (state.framePosition.val : ℝ) < 32 := by exact_mod_cast h
  have h₀ : (0 : ℝ) ≤ state.framePosition.val := by positivity
  constructor <;> linarith

theorem tick_preserves (state : PlaybackState ℝ) (valid : FrameInvariant state) :
    FrameInvariant ((tick (R := ℝ) ⟨⟩).run state).2 := by
  by_cases h : state.framePosition.val < frameSize
  · exact (tick_sample_unit state valid h).1
  · rw [tick_exhausted state (Nat.le_of_not_gt h)]
    exact valid

/-- Installing an initial frame makes its chosen sample ready to render. -/
theorem installed_sample_unit (input : Install ℝ) (state : PlaybackState ℝ)
    (source : 0 ≤ input.source ∧ input.source ≤ 1)
    (target : 0 ≤ input.target ∧ input.target ≤ 1)
    (shape : 0 ≤ input.shape ∧ input.shape ≤ 1)
    (increment : 0 ≤ (show ℝ from input.movingIncrement)) :
    let start := ((install input).run state).2
    let sample := (tick (R := ℝ) ⟨⟩).run start
    sample.1 = true ∧ 0 ≤ sample.2.output ∧ sample.2.output ≤ 1 := by
  let start := ((install input).run state).2
  have h : start.framePosition.val < frameSize := by
    change ((install input).run state).2.framePosition.val < frameSize
    rw [(install_position input state).2]
    exact input.position.isLt
  have valid := install_invariant input state source target shape increment
  exact ⟨congrArg Prod.fst (tick_step start h), (tick_sample_unit start valid h).2.2⟩

/-- When renewal extends the current round, the next sample comes from the
new frame at cursor zero. -/
theorem renewed_sample_unit (input : Sample) (state : PlaybackState ℝ)
    (valid : FrameInvariant state) (advanced : ((renewFrame input).run state).1 = false) :
    let start := ((renewFrame input).run state).2
    let sample := (tick (R := ℝ) ⟨⟩).run start
    sample.1 = true ∧ 0 ≤ sample.2.output ∧ sample.2.output ≤ 1 := by
  let start := ((renewFrame input).run state).2
  have step := renewFrame_step input state valid
  have h : start.framePosition.val < frameSize := by
    change ((renewFrame input).run state).2.framePosition.val < frameSize
    rw [(step.2 advanced).1]
    decide
  exact ⟨congrArg Prod.fst (tick_step start h), (tick_sample_unit start step.1 h).2.2⟩

end
end DSP.GangedRandomLFO
