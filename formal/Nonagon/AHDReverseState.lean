import Mathlib.Algebra.Order.Floor.Ring
import Mathlib.Algebra.Order.Archimedean.Real.Basic
import Mathlib.Tactic.Linarith

noncomputable section

namespace Nonagon.AHDReverse

abbrev VoiceTick := Int

/-- The cell width and envelope settings are fixed for the modeled traversal. -/
structure Timing where
  cellWidth : ℝ
  attackIncrement : ℝ
  holdDuration : ℝ
  decayIncrement : ℝ
  releaseIncrement : ℝ
  cellWidth_pos : 0 < cellWidth
  attackIncrement_pos : 0 < attackIncrement
  holdDuration_nonneg : 0 ≤ holdDuration
  decayIncrement_pos : 0 < decayIncrement
  releaseIncrement_pos : 0 < releaseIncrement

def Timing.attackEnd (t : Timing) : ℝ := 1 / t.attackIncrement
def Timing.holdEnd (t : Timing) : ℝ := t.attackEnd + t.holdDuration
def Timing.decayEnd (t : Timing) : ℝ := t.holdEnd + 1 / t.decayIncrement

def Timing.cellPhase (t : Timing) (tick : VoiceTick) : ℝ := (tick : ℝ) * t.cellWidth

inductive Envelope where
  | silent
  /-- Phase coordinate on the AHD curve. Coordinates beyond its ends track known silence. -/
  | known (coordinate : ℝ)
  | waitingIdle (previousDecayEnd : Option ℝ)
  | waitingHold (previousAttackEnd nextHoldEnd : Option ℝ)
  | releasing (level : ℝ)

structure State where
  cell : VoiceTick
  phase : ℝ
  envelope : Envelope

def initial : State := ⟨0, 0, .silent⟩

def unitLevel (x : ℝ) : ℝ := min 1 (max 0 x)

def Envelope.level (t : Timing) : Envelope → ℝ
  | .silent | .waitingIdle _ => 0
  | .waitingHold _ _ => 1
  | .known p => unitLevel (if p ≤ t.attackEnd then p * t.attackIncrement
      else if p ≤ t.holdEnd then 1 else 1 - (p - t.holdEnd) * t.decayIncrement)
  | .releasing y => unitLevel y

def State.level (s : State) (t : Timing) : ℝ := s.envelope.level t

def State.inCell (s : State) (t : Timing) : Prop :=
  t.cellPhase s.cell ≤ s.phase ∧ s.phase ≤ t.cellPhase (s.cell + 1)

def State.canTickForward (s : State) (t : Timing) (delta : ℝ) : Prop :=
  0 < delta ∧ s.phase + delta ≤ t.cellPhase (s.cell + 1)

def State.canTickBackward (s : State) (t : Timing) (delta : ℝ) : Prop :=
  0 < delta ∧ t.cellPhase s.cell ≤ s.phase - delta

/-- In the forward direction use the endpoint in `[lower, upper)`. In the backward
direction use `(lower, upper]`. An endpoint on the departing edge is eligible. -/
def forecastSource (t : Timing) (cell : VoiceTick) (offset : ℝ) (forward : Bool) : VoiceTick :=
  if forward then ⌈(t.cellPhase cell - offset) / t.cellWidth⌉
  else ⌊(t.cellPhase (cell + 1) - offset) / t.cellWidth⌋

def forecast (t : Timing) (hasForwardTrigger : VoiceTick → Bool) (cell : VoiceTick)
    (offset : ℝ) (forward : Bool) : Option ℝ :=
  let source := forecastSource t cell offset forward
  if hasForwardTrigger source then some (t.cellPhase source + offset) else none

def planIdle (t : Timing) (hasForwardTrigger : VoiceTick → Bool) (cell : VoiceTick) : Envelope :=
  .waitingIdle (forecast t hasForwardTrigger cell t.decayEnd false)

def planHold (t : Timing) (hasForwardTrigger : VoiceTick → Bool) (cell : VoiceTick) : Envelope :=
  .waitingHold (forecast t hasForwardTrigger cell t.attackEnd false)
    (forecast t hasForwardTrigger cell t.holdEnd true)

def planWaiting (t : Timing) (hasForwardTrigger : VoiceTick → Bool) (cell : VoiceTick) :
    Envelope → Envelope
  | .waitingIdle _ => planIdle t hasForwardTrigger cell
  | .waitingHold _ _ => planHold t hasForwardTrigger cell
  | envelope => envelope

def forwardCell (t : Timing) (hasForwardTrigger : VoiceTick → Bool) (s : State) : State :=
  let tick := s.cell + 1
  let envelope := if hasForwardTrigger tick then
    .known (s.level t / t.attackIncrement)
  else planWaiting t hasForwardTrigger tick s.envelope
  { s with cell := tick, envelope }

/-- Undoing a routed forward trigger keeps the current level. Plateau recovery uses
the endpoints of a nominal attack from zero. At an interior level pick decay. -/
def undoTrigger (t : Timing) (hasForwardTrigger : VoiceTick → Bool) (cell : VoiceTick)
    (y : ℝ) : Envelope :=
  if y = 0 then planIdle t hasForwardTrigger cell
  else if y = 1 then planHold t hasForwardTrigger cell
  else .known (t.holdEnd + (1 - y) / t.decayIncrement)

def backwardCell (t : Timing) (hasForwardTrigger : VoiceTick → Bool) (s : State) : State :=
  let cell := s.cell - 1
  let envelope := match s.envelope with
    | .releasing _ => s.envelope
    | _ => if hasForwardTrigger s.cell then
        undoTrigger t hasForwardTrigger cell (s.level t)
      else planWaiting t hasForwardTrigger cell s.envelope
  { s with cell, envelope }

/-- Travel carries any phase past a scheduled endpoint into the resolved envelope. -/
def forwardTick (t : Timing) (s : State) (delta : ℝ) : State :=
  let phase := s.phase + delta
  let envelope := match s.envelope with
    | .known p => .known (p + delta)
    | .waitingHold _ (some endpoint) =>
        if s.phase ≤ endpoint ∧ endpoint ≤ phase then .known (t.holdEnd + (phase - endpoint))
        else s.envelope
    | _ => s.envelope
  { s with phase, envelope }

def backwardTick (t : Timing) (s : State) (delta : ℝ) : State :=
  let phase := s.phase - delta
  let envelope := match s.envelope with
    | .known p => .known (p - delta)
    | .waitingIdle (some endpoint) =>
        if phase ≤ endpoint ∧ endpoint ≤ s.phase then .known (t.decayEnd - (endpoint - phase))
        else s.envelope
    | .waitingHold (some endpoint) _ =>
        if phase ≤ endpoint ∧ endpoint ≤ s.phase then .known (t.attackEnd - (endpoint - phase))
        else s.envelope
    | _ => s.envelope
  { s with phase, envelope }

/-- Release uses elapsed release time independent of the direction of musical phase. -/
def release (t : Timing) (s : State) (delta : ℝ) : State :=
  { s with envelope := .releasing (unitLevel (s.level t - delta * t.releaseIncrement)) }

theorem unitLevel_bounds (x : ℝ) : 0 ≤ unitLevel x ∧ unitLevel x ≤ 1 :=
  ⟨le_min zero_le_one (le_max_left _ _), min_le_left _ _⟩

theorem unitLevel_eq (x : ℝ) (lo : 0 ≤ x) (hi : x ≤ 1) : unitLevel x = x := by
  simp [unitLevel, max_eq_right lo, min_eq_right hi]

theorem Envelope.level_bounds (t : Timing) (e : Envelope) : 0 ≤ e.level t ∧ e.level t ≤ 1 := by
  cases e <;> first | exact unitLevel_bounds _ | simp [level]

theorem State.level_bounds (s : State) (t : Timing) : 0 ≤ s.level t ∧ s.level t ≤ 1 :=
  s.envelope.level_bounds t

theorem attack_level (t : Timing) (y : ℝ) (lo : 0 ≤ y) (hi : y ≤ 1) :
    (Envelope.known (y / t.attackIncrement)).level t = y := by
  have b : y / t.attackIncrement ≤ t.attackEnd :=
    div_le_div_of_nonneg_right hi t.attackIncrement_pos.le
  simp only [Envelope.level, if_pos b, div_mul_cancel₀ _ t.attackIncrement_pos.ne']
  exact unitLevel_eq y lo hi

theorem undoTrigger_level (t : Timing) (f : VoiceTick → Bool) (cell : VoiceTick) (y : ℝ)
    (lo : 0 ≤ y) (hi : y ≤ 1) : (undoTrigger t f cell y).level t = y := by
  by_cases atZero : y = 0
  · simp [undoTrigger, atZero, planIdle, Envelope.level]
  by_cases atOne : y = 1
  · simp [undoTrigger, atOne, planHold, Envelope.level]
  have hHead : t.attackEnd ≤ t.holdEnd := le_add_of_nonneg_right t.holdDuration_nonneg
  have hTail : t.holdEnd < t.holdEnd + (1 - y) / t.decayIncrement :=
    lt_add_of_pos_right _ (div_pos (sub_pos.mpr (lt_of_le_of_ne hi atOne)) t.decayIncrement_pos)
  simp only [undoTrigger, if_neg atZero, if_neg atOne, Envelope.level,
    if_neg (not_le_of_gt (lt_of_le_of_lt hHead hTail)), if_neg (not_le_of_gt hTail),
    add_sub_cancel_left, div_mul_cancel₀ _ t.decayIncrement_pos.ne', sub_sub_cancel]
  exact unitLevel_eq y lo hi

theorem planWaiting_level (t : Timing) (f : VoiceTick → Bool) (cell : VoiceTick) (e : Envelope) :
    (planWaiting t f cell e).level t = e.level t := by
  cases e <;> rfl

theorem forwardCell_level (t : Timing) (f : VoiceTick → Bool) (s : State) :
    (forwardCell t f s).level t = s.level t := by
  change (if f (s.cell + 1) then Envelope.known (s.level t / t.attackIncrement)
    else planWaiting t f (s.cell + 1) s.envelope).level t = s.level t
  split
  · exact attack_level t _ (s.level_bounds t).1 (s.level_bounds t).2
  · exact planWaiting_level t f _ _

theorem forwardCell_trigger_during_attack (t : Timing) (f : VoiceTick → Bool) (s : State)
    (p : ℝ) (attacking : s.envelope = .known p) (lo : 0 ≤ p) (hi : p ≤ t.attackEnd)
    (fired : f (s.cell + 1) = true) : (forwardCell t f s).envelope = s.envelope := by
  have bounded : p * t.attackIncrement ≤ 1 := (le_div_iff₀ t.attackIncrement_pos).mp hi
  simp [forwardCell, fired, State.level, attacking, Envelope.level, hi,
    unitLevel_eq _ (mul_nonneg lo t.attackIncrement_pos.le) bounded,
    mul_div_cancel_right₀ _ t.attackIncrement_pos.ne']

theorem backwardCell_level (t : Timing) (f : VoiceTick → Bool) (s : State) :
    (backwardCell t f s).level t = s.level t := by
  have undo := undoTrigger_level t f (s.cell - 1) (s.level t)
    (s.level_bounds t).1 (s.level_bounds t).2
  cases h : s.envelope <;> simp only [backwardCell, State.level, h] <;> split
  all_goals first | simpa only [State.level, h] using undo | exact planWaiting_level t f _ _

theorem release_level_le (t : Timing) (s : State) (delta : ℝ) (h : 0 ≤ delta) :
    (release t s delta).level t ≤ s.level t := by
  change unitLevel (unitLevel (s.level t - delta * t.releaseIncrement)) ≤ s.level t
  rw [unitLevel_eq _ (unitLevel_bounds _).1 (unitLevel_bounds _).2]
  calc
    _ ≤ unitLevel (s.level t) :=
      min_le_min_left _ (max_le_max_left _ (sub_le_self _ (mul_nonneg h t.releaseIncrement_pos.le)))
    _ = s.level t := unitLevel_eq _ (s.level_bounds t).1 (s.level_bounds t).2

theorem backward_after_forward_known (t : Timing) (s : State) (p delta : ℝ)
    (known : s.envelope = .known p) : backwardTick t (forwardTick t s delta) delta = s := by
  rcases s with ⟨_, _, envelope⟩
  change envelope = .known p at known
  subst envelope
  simp [forwardTick, backwardTick]

theorem Timing.cellPhase_step (t : Timing) (tick : VoiceTick) :
    t.cellPhase (tick + 1) = t.cellPhase tick + t.cellWidth := by
  simp [cellPhase, add_mul]

theorem forecast_sound (t : Timing) (f : VoiceTick → Bool) (cell : VoiceTick)
    (offset endpoint : ℝ) (forward : Bool) (found : forecast t f cell offset forward = some endpoint) :
    (∃ source, f source = true ∧ endpoint = t.cellPhase source + offset) ∧
      (if forward then t.cellPhase cell ≤ endpoint ∧ endpoint < t.cellPhase (cell + 1)
      else t.cellPhase cell < endpoint ∧ endpoint ≤ t.cellPhase (cell + 1)) := by
  cases forward
  · let x := (t.cellPhase (cell + 1) - offset) / t.cellWidth
    let source := ⌊x⌋
    change (if f source then some (t.cellPhase source + offset) else none) = some endpoint at found
    split at found
    · rename_i fired
      obtain rfl := Option.some.inj found
      have scaled : x * t.cellWidth = t.cellPhase (cell + 1) - offset :=
        div_mul_cancel₀ _ t.cellWidth_pos.ne'
      have lo := mul_lt_mul_of_pos_right (Int.sub_one_lt_floor x) t.cellWidth_pos
      have hi := mul_le_mul_of_nonneg_right (Int.floor_le x) t.cellWidth_pos.le
      rw [sub_mul, one_mul, scaled, t.cellPhase_step] at lo
      rw [scaled] at hi
      refine ⟨⟨source, fired, rfl⟩, ?_⟩
      change t.cellPhase cell < (source : ℝ) * t.cellWidth + offset ∧
        (source : ℝ) * t.cellWidth + offset ≤ t.cellPhase (cell + 1)
      exact ⟨by linarith, by linarith⟩
    · contradiction
  · let x := (t.cellPhase cell - offset) / t.cellWidth
    let source := ⌈x⌉
    change (if f source then some (t.cellPhase source + offset) else none) = some endpoint at found
    split at found
    · rename_i fired
      obtain rfl := Option.some.inj found
      have scaled : x * t.cellWidth = t.cellPhase cell - offset :=
        div_mul_cancel₀ _ t.cellWidth_pos.ne'
      have lo := mul_le_mul_of_nonneg_right (Int.le_ceil x) t.cellWidth_pos.le
      have hi := mul_lt_mul_of_pos_right (Int.ceil_lt_add_one x) t.cellWidth_pos
      rw [scaled] at lo
      rw [add_mul, one_mul, scaled] at hi
      refine ⟨⟨source, fired, rfl⟩, ?_⟩
      change t.cellPhase cell ≤ (source : ℝ) * t.cellWidth + offset ∧
        (source : ℝ) * t.cellWidth + offset < t.cellPhase (cell + 1)
      rw [t.cellPhase_step]
      exact ⟨by linarith, by linarith⟩
    · contradiction

theorem initial_inCell (t : Timing) : initial.inCell t := by
  simpa [initial, State.inCell, Timing.cellPhase] using t.cellWidth_pos.le

theorem forwardTick_inCell (t : Timing) (s : State) (delta : ℝ)
    (h : s.inCell t) (step : s.canTickForward t delta) : (forwardTick t s delta).inCell t :=
  ⟨le_trans h.1 (le_add_of_nonneg_right step.1.le), step.2⟩

theorem backwardTick_inCell (t : Timing) (s : State) (delta : ℝ)
    (h : s.inCell t) (step : s.canTickBackward t delta) : (backwardTick t s delta).inCell t :=
  ⟨step.2, le_trans (sub_le_self _ step.1.le) h.2⟩

theorem forwardCell_inCell (t : Timing) (f : VoiceTick → Bool) (s : State)
    (atEdge : s.phase = t.cellPhase (s.cell + 1)) : (forwardCell t f s).inCell t := by
  simp only [forwardCell, State.inCell, atEdge, le_refl, true_and]
  rw [t.cellPhase_step (s.cell + 1)]
  exact le_add_of_nonneg_right t.cellWidth_pos.le

theorem backwardCell_inCell (t : Timing) (f : VoiceTick → Bool) (s : State)
    (atEdge : s.phase = t.cellPhase s.cell) : (backwardCell t f s).inCell t := by
  simp only [backwardCell, State.inCell, atEdge, sub_add_cancel, le_refl, and_true]
  have step := t.cellPhase_step (s.cell - 1)
  rw [sub_add_cancel] at step
  rw [step]
  exact le_add_of_nonneg_right t.cellWidth_pos.le

theorem release_inCell (t : Timing) (s : State) (delta : ℝ) (h : s.inCell t) :
    (release t s delta).inCell t := h

end Nonagon.AHDReverse
