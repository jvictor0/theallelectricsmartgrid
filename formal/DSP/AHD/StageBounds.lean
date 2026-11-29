import DSP.AHD.SteadyProofs
import Mathlib.Tactic.FieldSimp

namespace DSP.AHD

noncomputable section

@[simp] private theorem attack_val : attack.val = 1 := rfl
@[simp] private theorem hold_val : hold.val = 2 := rfl
@[simp] private theorem decay_val : decay.val = 3 := rfl
@[simp] private theorem idle_val : idle.val = 0 := rfl

private theorem run_bind {S A B : Type} (action : StateM S A)
    (next : A → StateM S B) (state : S) :
    (action >>= next).run state =
      (next (action.run state).1).run (action.run state).2 := rfl
private theorem run_get {S : Type} (state : S) :
    (get : StateM S S).run state = (state, state) := rfl
private theorem run_set {S : Type} (state value : S) :
    (set value : StateM S PUnit).run state = (⟨⟩, value) := rfl
private theorem run_pure {S A : Type} (state : S) (value : A) :
    (pure value : StateM S A).run state = (value, state) := rfl

@[simp] private theorem pure_id {A : Type} (a : A) : (pure a : Id A) = a := rfl

@[simp] private theorem map_id_eval {A B : Type} (f : A → B) (a : Id A) : (f <$> a) = f a := rfl

private theorem movingB (delta : ℝ) (d : delta ≠ 0) :
    (atMost delta 0 && atMost 0 delta) = false := by
  by_cases nonpos : delta ≤ 0
  · have neg : ¬ 0 ≤ delta := fun h => d (le_antisymm nonpos h)
    simp [atMost, nonpos, neg]
  · simp [atMost, nonpos]

structure ValidCore (s : Memory ℝ) : Prop where
  positionNonneg : 0 ≤ s.position
  positionAtMostOne : s.position ≤ 1
  startNonneg : 0 ≤ s.startOutput
  startAtMostOne : s.startOutput ≤ 1
  attackFloor : s.stage = attack → s.startOutput ≤ s.position
  stage : s.stage = attack ∨ s.stage = hold ∨ s.stage = decay ∨ s.stage = idle
  idlePosition : s.stage = idle → s.position = 0
  idleAge : s.stage = idle → 0 ≤ s.idlePhase

def PreservesCore (s next : Memory ℝ) : Prop :=
  ValidCore next ∧ next.holdFactor = s.holdFactor ∧ next.startOutput = s.startOutput ∧
    (next.stage = idle ∧ next.armed = false → s.stage = idle ∧ s.armed = false)

private theorem activeBounds (s : Memory ℝ) (valid : ValidCore s)
    (stage : Stage) (position : ℝ) (active : stage = attack ∨ stage = hold ∨ stage = decay)
    (lo : 0 ≤ position) (hi : position ≤ 1)
    (floor : stage = attack → s.startOutput ≤ position) :
    PreservesCore s {s with stage, position} := by
  have notIdle : stage ≠ idle := by
    rcases active with h | h | h <;> subst stage <;> decide
  refine ⟨⟨lo, hi, valid.startNonneg, valid.startAtMostOne, floor, ?_, ?_, ?_⟩, rfl, rfl, fun h => False.elim (notIdle h.1)⟩
  · rcases active with h | h | h
    · exact Or.inl h
    · exact Or.inr (Or.inl h)
    · exact Or.inr (Or.inr (Or.inl h))
  · exact fun h => False.elim (notIdle h)
  · exact fun h => False.elim (notIdle h)

private theorem toHold (s : Memory ℝ) (valid : ValidCore s)
    (position : ℝ) (lo : 0 ≤ position) (hi : position ≤ 1) :
    PreservesCore s {s with stage := hold, position} :=
  activeBounds s valid hold position (Or.inr (Or.inl rfl)) lo hi
    (fun h => False.elim ((by decide : hold ≠ attack) h))

private theorem toDecay (s : Memory ℝ) (valid : ValidCore s)
    (position : ℝ) (lo : 0 ≤ position) (hi : position ≤ 1) :
    PreservesCore s {s with stage := decay, position} :=
  activeBounds s valid decay position (Or.inr (Or.inr rfl)) lo hi
    (fun h => False.elim ((by decide : decay ≠ attack) h))

private theorem toAttack (s : Memory ℝ) (valid : ValidCore s)
    (position : ℝ) (floor : s.startOutput ≤ position) (hi : position ≤ 1) :
    PreservesCore s {s with stage := attack, position} :=
  activeBounds s valid attack position (Or.inl rfl) (valid.startNonneg.trans floor) hi (fun _ => floor)

private theorem toIdle (s : Memory ℝ) (valid : ValidCore s) (remaining : ℝ) (lo : 0 ≤ remaining) :
    PreservesCore s (finishDecay s remaining) := by
  refine ⟨⟨le_refl 0, zero_le_one, valid.startNonneg, valid.startAtMostOne, ?_,
    Or.inr (Or.inr (Or.inr rfl)), fun _ => rfl, fun _ => lo⟩, rfl, rfl,
    fun h => False.elim (Bool.noConfusion h.2)⟩
  exact fun h => False.elim ((by decide : idle ≠ attack) h)

private theorem posAdvance {x delta increment : ℝ}
    (deltaPos : 0 < delta) (incrementPos : 0 < increment) : x ≤ x + delta * increment :=
  le_add_of_nonneg_right (mul_nonneg deltaPos.le incrementPos.le)

private theorem negAdvance {x delta increment : ℝ}
    (deltaNonpos : ¬ 0 < delta) (incrementPos : 0 < increment) : x + delta * increment ≤ x :=
  add_le_of_nonpos_right (mul_nonpos_of_nonpos_of_nonneg (le_of_not_gt deltaNonpos) incrementPos.le)

theorem advanceOne_preserves (t : Travel ℝ) (delta : ℝ) (s : Memory ℝ)
    (valid : ValidCore s) (active : s.stage = attack ∨ s.stage = hold ∨ s.stage = decay)
    (attackPos : 0 < t.attackIncrement) (holdNonneg : 0 ≤ t.holdPhase)
    (decayPos : 0 < t.decayIncrement) :
    PreservesCore s ((advanceOne t delta).run s).2 := by
  by_cases zero : delta = 0
  · subst delta
    simp only [advanceOne, atMost, le_refl, ↓reduceIte, Bool.and_self, run_pure]
    exact ⟨valid, rfl, rfl, id⟩
  simp only [advanceOne, movingB _ zero, Bool.false_eq_true, ↓reduceIte, run_bind, run_get]
  rcases active with a | h | d
  · by_cases forward : 0 < delta
    · by_cases stay : s.position + delta * t.attackIncrement < 1
      · simpa [a, isStage, below, forward, not_le.mpr attackPos, stay, run_set, run_pure] using
          toAttack s valid _ ((valid.attackFloor a).trans (posAdvance forward attackPos)) stay.le
      · simpa [a, isStage, below, forward, not_le.mpr attackPos, stay, run_set, run_pure] using
          toHold s valid 0 (le_refl 0) zero_le_one
    · by_cases belowFloor : s.position + delta * t.attackIncrement < s.startOutput
      · simpa [a, isStage, below, forward, not_le.mpr attackPos, belowFloor,
          run_set, run_pure] using toAttack s valid _ (le_refl _) valid.startAtMostOne
      · simpa [a, isStage, below, forward, not_le.mpr attackPos, belowFloor, run_set, run_pure] using
          toAttack s valid _ (le_of_not_gt belowFloor)
            ((negAdvance forward attackPos).trans valid.positionAtMostOne)
  · by_cases holdPos : 0 < t.holdPhase
    · have ratePos : 0 < 1 / t.holdPhase := one_div_pos.mpr holdPos
      by_cases forward : 0 < delta
      · by_cases stay : s.position + delta * (1 / t.holdPhase) < 1
        · simpa [h, isStage, below, forward, atMost, not_le.mpr holdPos, not_le.mpr ratePos, stay, -one_div,
            run_set, run_pure] using toHold s valid _
              (valid.positionNonneg.trans (posAdvance forward ratePos)) stay.le
        · simpa [h, isStage, below, forward, atMost, not_le.mpr holdPos, not_le.mpr ratePos, stay, -one_div,
            run_set, run_pure] using toDecay s valid 0 (le_refl 0) zero_le_one
      · by_cases stay : 0 < s.position + delta * (1 / t.holdPhase)
        · simpa [h, isStage, below, forward, atMost, not_le.mpr holdPos, not_le.mpr ratePos, stay, -one_div,
            run_set, run_pure] using toHold s valid _ stay.le
              ((negAdvance forward ratePos).trans valid.positionAtMostOne)
        · simpa [h, isStage, below, forward, atMost, not_le.mpr holdPos, not_le.mpr ratePos, stay, -one_div,
            run_set, run_pure] using toAttack s valid 1 valid.startAtMostOne (le_refl 1)
    · have holdZero := le_antisymm (le_of_not_gt holdPos) holdNonneg
      by_cases forward : 0 < delta
      · simpa [h, isStage, below, forward, atMost, holdZero, run_set, run_pure] using
          toDecay s valid 0 (le_refl 0) zero_le_one
      · simpa [h, isStage, below, forward, atMost, holdZero, run_set, run_pure] using
          toAttack s valid 1 valid.startAtMostOne (le_refl 1)
  · by_cases forward : 0 < delta
    · by_cases stay : s.position + delta * t.decayIncrement < 1
      · simpa [d, isStage, below, forward, not_le.mpr decayPos, stay, run_set, run_pure] using
          toDecay s valid _ (valid.positionNonneg.trans (posAdvance forward decayPos)) stay.le
      · let rest := delta - (1 - s.position) / t.decayIncrement
        have nonneg : 0 ≤ (if rest < 0 then 0 else rest) := by
          split
          · exact le_refl 0
          · exact le_of_not_gt ‹¬ rest < 0›
        simpa [d, isStage, below, forward, not_le.mpr decayPos, stay, run_set, run_pure] using
          toIdle s valid (if delta - (1 - s.position) / t.decayIncrement < 0 then 0
            else delta - (1 - s.position) / t.decayIncrement) nonneg
    · by_cases stay : 0 < s.position + delta * t.decayIncrement
      · simpa [d, isStage, below, forward, not_le.mpr decayPos, stay, run_set, run_pure] using
          toDecay s valid _ stay.le ((negAdvance forward decayPos).trans valid.positionAtMostOne)
      · simpa [d, isStage, below, forward, not_le.mpr decayPos, stay, run_set, run_pure] using
          toHold s valid 1 zero_le_one (le_refl 1)

theorem PreservesCore.trans {s middle next : Memory ℝ}
    (first : PreservesCore s middle) (second : PreservesCore middle next) :
    PreservesCore s next :=
  ⟨second.1, second.2.1.trans first.2.1, second.2.2.1.trans first.2.2.1,
    fun h => first.2.2.2 (second.2.2.2 h)⟩

private theorem advanceOne_yield_active (t : Travel ℝ) (delta : ℝ) (s : Memory ℝ)
    (active : s.stage = attack ∨ s.stage = hold ∨ s.stage = decay)
    (attackPos : 0 < t.attackIncrement) (decayPos : 0 < t.decayIncrement) (rest : ℝ) :
    ((advanceOne t delta).run s).1 = .yield rest →
    let next := ((advanceOne t delta).run s).2
    next.stage = attack ∨ next.stage = hold ∨ next.stage = decay := by
  by_cases zero : delta = 0
  · simp [zero, advanceOne, atMost]
  simp only [advanceOne, movingB _ zero, Bool.false_eq_true, ↓reduceIte, run_bind, run_get]
  rcases active with a | h | d
  · by_cases forward : 0 < delta
    · by_cases stay : s.position + delta * t.attackIncrement < 1 <;>
        simp [a, isStage, below, forward, not_le.mpr attackPos, stay]
    · by_cases floor : s.position + delta * t.attackIncrement < s.startOutput <;>
        simp [a, isStage, below, forward, not_le.mpr attackPos, floor]
  · by_cases holdPos : 0 < t.holdPhase
    · have ratePos : 0 < 1 / t.holdPhase := one_div_pos.mpr holdPos
      by_cases forward : 0 < delta
      · by_cases stay : s.position + delta * (1 / t.holdPhase) < 1 <;>
          simp [h, isStage, below, forward, atMost, not_le.mpr holdPos, not_le.mpr ratePos,
            stay, -one_div]
      · by_cases stay : 0 < s.position + delta * (1 / t.holdPhase) <;>
          simp [h, isStage, below, forward, atMost, not_le.mpr holdPos, not_le.mpr ratePos,
            stay, -one_div]
    · by_cases forward : 0 < delta <;>
        simp [h, isStage, below, forward, atMost, le_of_not_gt holdPos]
  · by_cases forward : 0 < delta
    · by_cases stay : s.position + delta * t.decayIncrement < 1 <;>
        simp [d, isStage, below, forward, not_le.mpr decayPos, stay]
    · by_cases stay : 0 < s.position + delta * t.decayIncrement <;>
        simp [d, isStage, below, forward, not_le.mpr decayPos, stay]

theorem advanceFold_preserves (t : Travel ℝ)
    (attackPos : 0 < t.attackIncrement) (holdNonneg : 0 ≤ t.holdPhase)
    (decayPos : 0 < t.decayIncrement) :
    ∀ fuel delta s, ValidCore s → (s.stage = attack ∨ s.stage = hold ∨ s.stage = decay) →
      PreservesCore s ((DSP.foldUntilM fuel (advanceOne t) delta).run s).2 := by
  intro fuel
  induction fuel with
  | zero =>
    intro delta s valid _
    exact ⟨valid, rfl, rfl, id⟩
  | succ fuel ih =>
    intro delta s valid active
    have preserves := advanceOne_preserves t delta s valid active attackPos holdNonneg decayPos
    simp only [DSP.foldUntilM, run_bind]
    set r := (advanceOne t delta).run s with hr
    change PreservesCore s r.2 at preserves
    cases action : r.1 with
    | done _ => exact preserves
    | yield rest =>
      have activeNext := advanceOne_yield_active t delta s active attackPos decayPos rest
        (hr.symm ▸ action)
      rw [← hr] at activeNext
      exact preserves.trans (ih rest r.2 preserves.1 activeNext)

private theorem run_modify {S : Type} (f : S → S) (state : S) :
    (modify f : StateM S PUnit).run state = (⟨⟩, f state) := rfl

private theorem advance_preserves (t : Travel ℝ) (s : Memory ℝ) (valid : ValidCore s)
    (active : s.stage = attack ∨ s.stage = hold ∨ s.stage = decay)
    (attackPos : 0 < t.attackIncrement) (holdNonneg : 0 ≤ t.holdPhase)
    (decayPos : 0 < t.decayIncrement) :
    let next := ((advance (id : ℝ → ℝ) t).run s).2
    PreservesCore s next ∧ next.rawOutput = stageOutput next := by
  have prior := advanceFold_preserves t attackPos holdNonneg decayPos 3 t.delta s valid active
  simp only [advance, run_bind, run_modify, id_eq]
  exact ⟨⟨⟨prior.1.positionNonneg, prior.1.positionAtMostOne, prior.1.startNonneg,
    prior.1.startAtMostOne, prior.1.attackFloor, prior.1.stage, prior.1.idlePosition,
    prior.1.idleAge⟩, prior.2⟩, rfl⟩

theorem advancePhase_preserves (i : Input ℝ) (s : Memory ℝ) (valid : ValidCore s)
    (attackPos : 0 < i.attackIncrement) (holdNonneg : 0 ≤ i.holdLoops * s.holdFactor)
    (decayPos : 0 < i.decayIncrement) :
    let next := ((advancePhase (advance (id : ℝ → ℝ)) i).run s).2
    PreservesCore s next ∧
      (s.rawOutput = stageOutput s → next.rawOutput = stageOutput next) := by
  simp only [advancePhase, run_bind, run_get]
  by_cases atIdle : s.stage = idle
  · cases armed : s.armed with
    | false =>
      simp only [atIdle, isStage, Bool.not_false, Bool.and_self,
        ↓reduceIte, run_pure]
      exact ⟨⟨valid, rfl, rfl, id⟩, id⟩
    | true =>
      by_cases resumes : advanceIdle s i.deltaPhase < 0
      · let t : Travel ℝ := ⟨advanceIdle s i.deltaPhase, i.attackIncrement,
          i.holdLoops * s.holdFactor, i.decayIncrement⟩
        have initial : PreservesCore s (resumeDecay s) := by
          have facts := (toDecay s valid 1 zero_le_one (le_refl 1)).1
          exact ⟨⟨facts.positionNonneg, facts.positionAtMostOne, facts.startNonneg,
            facts.startAtMostOne, facts.attackFloor, facts.stage, facts.idlePosition,
            facts.idleAge⟩, rfl, rfl,
              fun h => False.elim ((by decide : decay ≠ idle) h.1)⟩
        have advanced :=
          advance_preserves t (resumeDecay s) initial.1 (Or.inr (Or.inr rfl))
            attackPos holdNonneg decayPos
        simp only [atIdle, isStage, Bool.not_true, Bool.and_false,
          Bool.false_eq_true, ↓reduceIte, resumes, run_bind, run_set]
        exact ⟨initial.trans advanced.1, fun _ => advanced.2⟩
      · have nonneg := le_of_not_gt resumes
        simp only [atIdle, isStage, Bool.not_true, Bool.and_false,
          Bool.false_eq_true, ↓reduceIte, resumes, run_set]
        refine ⟨⟨⟨valid.positionNonneg, valid.positionAtMostOne, valid.startNonneg,
          valid.startAtMostOne, fun h => False.elim ((by decide : idle ≠ attack) h),
          Or.inr (Or.inr (Or.inr rfl)), fun _ => valid.idlePosition atIdle,
          fun _ => nonneg⟩, rfl, rfl,
          fun h => False.elim (Bool.noConfusion h.2)⟩, ?_⟩
        intro raw
        simpa only [stageOutput, atIdle] using raw
  · have inactive : isStage s.stage idle = false :=
      Bool.eq_false_iff.mpr (mt (Playback.isStage_iff _ _).mp atIdle)
    have active : s.stage = attack ∨ s.stage = hold ∨ s.stage = decay := by
      rcases valid.stage with a | h | d | idleStage
      · exact Or.inl a
      · exact Or.inr (Or.inl h)
      · exact Or.inr (Or.inr d)
      · exact False.elim (atIdle idleStage)
    let t : Travel ℝ := ⟨i.deltaPhase, i.attackIncrement, i.holdLoops * s.holdFactor, i.decayIncrement⟩
    have advanced := advance_preserves t s valid active attackPos holdNonneg decayPos
    simp only [inactive, Bool.false_and, Bool.false_eq_true, ↓reduceIte]
    exact ⟨advanced.1, fun _ => advanced.2⟩

end
end DSP.AHD
