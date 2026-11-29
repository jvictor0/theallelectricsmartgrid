import DSP.AHD.HistoryProofs
import Mathlib.Data.Real.Basic
import Mathlib.Tactic.FieldSimp
import Mathlib.Tactic.NormNum
import Mathlib.Tactic.Ring

namespace DSP.AHD.Playback

noncomputable section

@[simp] private theorem val_silent : silent.val = 0 := rfl
@[simp] private theorem val_known : known.val = 1 := rfl
@[simp] private theorem val_releasing : releasing.val = 2 := rfl
@[simp] private theorem val_attackToIdle : attackToIdle.val = 3 := rfl
@[simp] private theorem val_decayToHold : decayToHold.val = 4 := rfl
@[simp] private theorem val_attackToSilence : attackToSilence.val = 5 := rfl
@[simp] private theorem val_attack : attack.val = 6 := rfl
@[simp] private theorem val_hold : hold.val = 7 := rfl
@[simp] private theorem val_decay : decay.val = 8 := rfl

structure SteadyTiming where
  settings : Settings ℝ
  holdFactor : ℝ
  attackPositive : 0 < settings.attackIncrement
  decayPositive : 0 < settings.decayIncrement

def SteadyTiming.curve (t : SteadyTiming) : Curve ℝ := t.settings.curve t.holdFactor

theorem SteadyTiming.attackEnd (t : SteadyTiming) :
    t.curve.attackEnd = 1 / t.curve.attackIncrement := rfl

theorem SteadyTiming.decayEnd (t : SteadyTiming) :
    t.curve.decayEnd = t.curve.holdEnd + 1 / t.curve.decayIncrement := rfl

theorem SteadyTiming.attack_pos (t : SteadyTiming) : 0 < t.curve.attackIncrement := t.attackPositive
theorem SteadyTiming.decay_pos (t : SteadyTiming) : 0 < t.curve.decayIncrement := t.decayPositive

theorem SteadyTiming.attackEnd_pos (t : SteadyTiming) : 0 < t.curve.attackEnd :=
  t.attackEnd ▸ div_pos one_pos t.attack_pos

theorem SteadyTiming.attack_before_hold (t : SteadyTiming) :
    t.curve.attackEnd ≤ t.curve.holdEnd := by
  have h : (0 : ℝ) ≤ if 0 < t.settings.holdLoops * t.holdFactor then
      t.settings.holdLoops * t.holdFactor else 0 := by split <;> linarith
  exact le_add_of_nonneg_right h

theorem SteadyTiming.hold_before_decay (t : SteadyTiming) :
    t.curve.holdEnd < t.curve.decayEnd := by
  rw [t.decayEnd]
  linarith [div_pos (one_pos : (0 : ℝ) < 1) t.decay_pos]

def silentEnvelope : Envelope ℝ := ⟨silent, 0, 0⟩

/-- Armed playback remembers its actual coordinate even in the silent tail. -/
def Envelope.steady (e : Envelope ℝ) : Prop :=
  e = silentEnvelope ∨ ∃ p : ℝ, 0 ≤ p ∧ e = atCoordinate p

theorem silent_steady : silentEnvelope.steady := .inl rfl

private theorem clamp_eq {y : ℝ} (lo : 0 ≤ y) (hi : y ≤ 1) : unitLevel y = y := by
  simp [unitLevel, nonnegative, not_lt_of_ge lo, not_lt_of_ge hi]

private theorem clamp_bounds (y : ℝ) : 0 ≤ unitLevel y ∧ unitLevel y ≤ 1 := by
  by_cases quiet : y < 0
  · norm_num [unitLevel, nonnegative, quiet]
  · by_cases high : 1 < y
    · simp [unitLevel, nonnegative, quiet, high]
    · simp [unitLevel, nonnegative, quiet, high, le_of_not_gt quiet, le_of_not_gt high]

theorem level_bounds (e : Envelope ℝ) (c : Curve ℝ) :
    0 ≤ e.level c ∧ e.level c ≤ 1 := by
  unfold Envelope.level
  split
  · exact clamp_bounds _
  · split
    · exact clamp_bounds _
    · norm_num

private theorem coordinate_level (p : ℝ) (c : Curve ℝ) :
    (atCoordinate p).level c =
      unitLevel (if p ≤ c.attackEnd then p * c.attackIncrement
        else if p ≤ c.holdEnd then 1 else 1 - (p - c.holdEnd) * c.decayIncrement) := by
  simp [Envelope.level, Envelope.onCurve, atCoordinate, isStage]

private theorem silent_level (c : Curve ℝ) : silentEnvelope.level c = 0 := by
  norm_num [Envelope.level, Envelope.onCurve, silentEnvelope, isStage]

private theorem attack_end_level (t : SteadyTiming) :
    t.curve.attackEnd * t.curve.attackIncrement = 1 := by
  rw [t.attackEnd, div_mul_cancel₀ _ t.attack_pos.ne']

private theorem level_attack (t : SteadyTiming) (p : ℝ) (lo : 0 ≤ p)
    (hi : p ≤ t.curve.attackEnd) : (atCoordinate p).level t.curve = p * t.curve.attackIncrement := by
  rw [coordinate_level, if_pos hi]
  apply clamp_eq (mul_nonneg lo t.attack_pos.le)
  linarith [mul_le_mul_of_nonneg_right hi t.attack_pos.le, attack_end_level t]

private theorem level_hold (t : SteadyTiming) (p : ℝ) (lo : t.curve.attackEnd ≤ p)
    (hi : p ≤ t.curve.holdEnd) : (atCoordinate p).level t.curve = 1 := by
  by_cases attackSide : p ≤ t.curve.attackEnd
  · rw [le_antisymm attackSide lo, level_attack t _ t.attackEnd_pos.le le_rfl, attack_end_level]
  · rw [coordinate_level, if_neg attackSide, if_pos hi]
    exact clamp_eq zero_le_one le_rfl

private theorem level_decay (t : SteadyTiming) (p : ℝ) (lo : t.curve.holdEnd ≤ p)
    (hi : p ≤ t.curve.decayEnd) :
    (atCoordinate p).level t.curve = 1 - (p - t.curve.holdEnd) * t.curve.decayIncrement := by
  by_cases holdSide : p ≤ t.curve.holdEnd
  · rw [le_antisymm holdSide lo, level_hold t _ t.attack_before_hold le_rfl]
    ring
  · rw [coordinate_level, if_neg (fun left => holdSide (left.trans t.attack_before_hold)), if_neg holdSide]
    have endDelta : (t.curve.decayEnd - t.curve.holdEnd) * t.curve.decayIncrement = 1 := by
      rw [t.decayEnd, add_sub_cancel_left, div_mul_cancel₀ _ t.decay_pos.ne']
    have nonneg := mul_nonneg (sub_nonneg.mpr lo) t.decay_pos.le
    have cap := mul_le_mul_of_nonneg_right (sub_le_sub_right hi t.curve.holdEnd) t.decay_pos.le
    exact clamp_eq (by linarith) (by linarith)

private theorem level_idle (t : SteadyTiming) (p : ℝ) (lo : t.curve.decayEnd ≤ p) :
    (atCoordinate p).level t.curve = 0 := by
  have h : t.curve.holdEnd < p := t.hold_before_decay.trans_le lo
  have endDelta : (t.curve.decayEnd - t.curve.holdEnd) * t.curve.decayIncrement = 1 := by
    rw [t.decayEnd, add_sub_cancel_left, div_mul_cancel₀ _ t.decay_pos.ne']
  have floor := mul_le_mul_of_nonneg_right (sub_le_sub_right lo t.curve.holdEnd) t.decay_pos.le
  have raw : 1 - (p - t.curve.holdEnd) * t.curve.decayIncrement ≤ 0 := by linarith
  rw [coordinate_level, if_neg (not_le.mpr (t.attack_before_hold.trans_lt h)), if_neg h.not_ge]
  by_cases low : 1 - (p - t.curve.holdEnd) * t.curve.decayIncrement < 0
  · simp [unitLevel, nonnegative, low]
  · rw [le_antisymm raw (le_of_not_gt low)]
    exact clamp_eq le_rfl zero_le_one

/-- The forward trigger starts at the arriving level, including a retrigger
during attack, hold, or decay. -/
def startAttack (t : SteadyTiming) (e : Envelope ℝ) : Envelope ℝ :=
  atCoordinate (e.level t.curve / t.curve.attackIncrement)

theorem startAttack_steady (t : SteadyTiming) (e : Envelope ℝ) : (startAttack t e).steady :=
  .inr ⟨_, div_nonneg (level_bounds e t.curve).1 t.attack_pos.le, rfl⟩

theorem startAttack_preserves_level (t : SteadyTiming) (e : Envelope ℝ) :
    (startAttack t e).level t.curve = e.level t.curve := by
  have bounds := level_bounds e t.curve
  unfold startAttack
  rw [level_attack t _ (div_nonneg bounds.1 t.attack_pos.le)
    (t.attackEnd ▸ (div_le_div_of_nonneg_right bounds.2 t.attack_pos.le))]
  exact div_mul_cancel₀ _ t.attack_pos.ne'

/-- An observation identifies the original coordinate, including when its
level alone would identify several different stages. -/
theorem observe_restore (t : SteadyTiming) (e : Envelope ℝ) (phase : ℝ) (stable : e.steady) :
    restore t.curve (observe e t.curve t.holdFactor phase).recorded phase (e.level t.curve) = e := by
  rcases stable with rfl | ⟨p, nonneg, rfl⟩
  · rw [silent_level]
    norm_num [observe, restore, Observation.recorded, silentEnvelope, isStage]
  · have nonnegativeP : ¬ p < 0 := not_lt_of_ge nonneg
    by_cases a : p < t.curve.attackEnd
    · rw [level_attack t p nonneg a.le]
      have canceled : (p * t.curve.attackIncrement) / t.curve.attackIncrement = p :=
        mul_div_cancel_right₀ _ t.attack_pos.ne'
      norm_num [observe, atCoordinate, isStage, nonnegativeP,
        a, Observation.recorded, restore, canceled]
    · by_cases h : p < t.curve.holdEnd
      · rw [level_hold t p (le_of_not_gt a) h.le]
        have age : phase - (phase - (p - t.curve.attackEnd)) = p - t.curve.attackEnd := by ring
        have ageNonneg : ¬p - t.curve.attackEnd < 0 := by linarith [le_of_not_gt a]
        have beforeEnd : ¬t.curve.holdEnd - t.curve.attackEnd < p - t.curve.attackEnd := by linarith
        norm_num [observe, isStage, atCoordinate, Observation.recorded, restore, nonnegativeP, a, h, holdAt,
          age, nonnegative, ageNonneg, beforeEnd]
      · by_cases d : p < t.curve.decayEnd
        · rw [level_decay t p (le_of_not_gt h) d.le]
          simp [observe, atCoordinate, isStage, Observation.recorded, restore, nonnegativeP, a, h, d, t.decay_pos.ne']
        · rw [level_idle t p (le_of_not_gt d)]
          have age : phase - (phase - (p - t.curve.decayEnd)) = p - t.curve.decayEnd := by ring
          have ageNonneg : ¬p - t.curve.decayEnd < 0 := by linarith [le_of_not_gt d]
          norm_num [observe, atCoordinate, isStage, Observation.recorded, restore, nonnegativeP, a, h, d, idleAt, age, nonnegative, ageNonneg]

theorem undo_forward_trigger (t : SteadyTiming) (prior : Envelope ℝ) (phase : ℝ)
    (stable : prior.steady) :
    restore t.curve (observe prior t.curve t.holdFactor phase).recorded phase
      ((startAttack t prior).level t.curve) = prior := by
  rw [startAttack_preserves_level]
  exact observe_restore t prior phase stable

theorem retime_same (c : Curve ℝ) (e : Envelope ℝ) : retime c c e = e := by
  cases e with
  | mk mode p entry =>
    by_cases hasCurve : (Envelope.mk mode p entry).onCurve = true
    · by_cases a : p ≤ c.attackEnd
      · simp [retime, hasCurve, a]
      · by_cases h : p ≤ c.holdEnd
        · have duration : ¬ c.holdEnd - c.attackEnd ≤ 0 := by linarith [lt_of_not_ge a]
          simp [retime, hasCurve, a, h, duration]
        · by_cases d : p ≤ c.decayEnd <;> simp [retime, hasCurve, a, h, d]
    · have hasNone : (Envelope.mk mode p entry).onCurve = false := Bool.eq_false_iff.mpr hasCurve
      simp [retime, hasNone]

end
end DSP.AHD.Playback
