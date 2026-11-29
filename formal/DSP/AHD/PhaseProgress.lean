import DSP.AHD.StageBounds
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

private theorem run_modify {S : Type} (state : S) (update : S → S) :
    (modify update : StateM S PUnit).run state = (⟨⟩, update state) := rfl

/-- A geometric quantity used only in proofs. The integrator stores the
position within the current stage. -/
def phaseAt (t : Travel ℝ) (s : Memory ℝ) : ℝ :=
  if s.stage = attack then s.position / t.attackIncrement
  else if s.stage = hold then 1 / t.attackIncrement + s.position * t.holdPhase
  else if s.stage = decay then 1 / t.attackIncrement + t.holdPhase + s.position / t.decayIncrement
  else 1 / t.attackIncrement + t.holdPhase + 1 / t.decayIncrement + s.idlePhase

def stageRank (positive : Bool) (s : Memory ℝ) : Nat :=
  if positive then 4 - s.stage.val else s.stage.val

structure TimingValid (t : Travel ℝ) : Prop where
  attack_pos : 0 < t.attackIncrement
  hold_nonneg : 0 ≤ t.holdPhase
  decay_pos : 0 < t.decayIncrement

def activeStage (s : Memory ℝ) : Prop := s.stage = attack ∨ s.stage = hold ∨ s.stage = decay

/-- Within a visit to one stage, travel either consumes the whole leg or
returns exactly the signed phase that remains at the next stage. -/
def PhaseProgress (t : Travel ℝ) (delta : ℝ) (s : Memory ℝ)
    (result : ForInStep ℝ × Memory ℝ) : Prop :=
  let next := result.2
  match result.1 with
  | .done _ => phaseAt t next = phaseAt t s + delta
  | .yield rest => phaseAt t next + rest = phaseAt t s + delta ∧
      stageRank (decide (0 < delta)) next < stageRank (decide (0 < delta)) s ∧
      activeStage next ∧ (0 < delta → 0 ≤ rest) ∧ (delta < 0 → rest ≤ 0)

private theorem movingB (delta : ℝ) (d : delta ≠ 0) :
    (atMost delta 0 && atMost 0 delta) = false := by
  by_cases nonpos : delta ≤ 0
  · have neg : ¬ 0 ≤ delta := fun h => d (le_antisymm nonpos h)
    simp [atMost, nonpos, neg]
  · simp [atMost, nonpos]

private theorem posRemaining (rate pos delta : ℝ) (h : 0 < rate)
    (exit : 1 ≤ pos + delta * rate) :
    0 ≤ delta - (1 - pos) / rate := by
  apply sub_nonneg.mpr
  exact (div_le_iff₀ h).mpr (by linarith)

private theorem negRemaining (rate pos delta : ℝ) (h : 0 < rate)
    (exit : pos + delta * rate ≤ 0) :
    delta - (0 - pos) / rate ≤ 0 := by
  apply sub_nonpos.mpr
  exact (le_div_iff₀ h).mpr (by linarith)

private theorem attackContinue (t : Travel ℝ) (s : Memory ℝ) (delta : ℝ)
    (ok : TimingValid t) (a : s.stage = attack) (d : delta ≠ 0)
    (floor : s.startOutput ≤ s.position + delta * t.attackIncrement)
    (stay : 0 < delta → s.position + delta * t.attackIncrement < 1) :
    (advanceOne t delta).run s =
      (.done 0, { s with position := s.position + delta * t.attackIncrement }) := by
  simp only [advanceOne, movingB _ d, Bool.false_eq_true, ↓reduceIte, run_bind, run_get]
  by_cases sign : 0 < delta
  · simp [a, isStage, below, sign, not_le.mpr ok.attack_pos, stay sign]

  · simp [a, isStage, below, sign, not_le.mpr ok.attack_pos, not_lt_of_ge floor]


theorem attackPhaseProgress (t : Travel ℝ) (s : Memory ℝ) (delta : ℝ)
    (ok : TimingValid t) (a : s.stage = attack)
    (floor : s.startOutput ≤ s.position + delta * t.attackIncrement) :
    PhaseProgress t delta s ((advanceOne t delta).run s) := by
  by_cases nonzero : delta = 0
  · subst delta
    simp only [advanceOne, atMost, le_refl, ↓reduceIte, Bool.and_self, run_pure,
      PhaseProgress, add_zero]
  by_cases exits : 0 < delta ∧ 1 ≤ s.position + delta * t.attackIncrement
  · obtain ⟨sign, endAt⟩ := exits
    have left := posRemaining _ _ _ ok.attack_pos endAt
    have action :
        (advanceOne t delta).run s =
          (.yield (delta - (1 - s.position) / t.attackIncrement), { s with stage := hold, position := 0 }) := by
      simp only [advanceOne, movingB _ nonzero, Bool.false_eq_true, ↓reduceIte, run_bind, run_get]
      simp [a, isStage, below, sign, not_le.mpr ok.attack_pos, not_lt_of_ge endAt, not_lt_of_ge left]

    rw [action]
    simp [PhaseProgress, phaseAt, stageRank, activeStage, a, sign, left, not_lt_of_ge sign.le,
      (by decide : hold ≠ attack)]
    field_simp [ok.attack_pos.ne']
    ring
  · have stay : 0 < delta → s.position + delta * t.attackIncrement < 1 := by
      intro positive
      exact lt_of_not_ge fun h => exits ⟨positive, h⟩
    rw [attackContinue t s delta ok a nonzero floor stay]
    simp [PhaseProgress, phaseAt, a]
    field_simp [ok.attack_pos.ne']

theorem holdPhaseProgress (t : Travel ℝ) (s : Memory ℝ) (delta : ℝ)
    (ok : TimingValid t) (h : s.stage = hold) :
    PhaseProgress t delta s ((advanceOne t delta).run s) := by
  by_cases nonzero : delta = 0
  · subst delta
    simp only [advanceOne, atMost, le_refl, ↓reduceIte, Bool.and_self, run_pure,
      PhaseProgress, add_zero]
  by_cases absent : t.holdPhase = 0
  · by_cases sign : 0 < delta
    · have action : (advanceOne t delta).run s =
          (.yield delta, { s with stage := decay, position := 0 }) := by
        simp only [advanceOne, movingB _ nonzero, Bool.false_eq_true, ↓reduceIte, run_bind, run_get]
        simp [h, isStage, atMost, below, absent, sign]
      rw [action]
      simp [PhaseProgress, phaseAt, stageRank, activeStage, h, sign, absent, sign.le,
        not_lt_of_ge sign.le, Fin.ext_iff]
    · have action : (advanceOne t delta).run s =
          (.yield delta, { s with stage := attack, position := 1 }) := by
        simp only [advanceOne, movingB _ nonzero, Bool.false_eq_true, ↓reduceIte, run_bind, run_get]
        simp [h, isStage, atMost, below, absent, sign]
      rw [action]
      simp [PhaseProgress, phaseAt, stageRank, activeStage, h, sign, absent, le_of_not_gt sign,
        attack, hold, decay]
  · have duration : 0 < t.holdPhase := lt_of_le_of_ne ok.hold_nonneg (Ne.symm absent)
    have rate : 0 < 1 / t.holdPhase := one_div_pos.mpr duration
    by_cases sign : 0 < delta
    · by_cases stay : s.position + delta * (1 / t.holdPhase) < 1
      · have action : (advanceOne t delta).run s =
            (.done 0, { s with position := s.position + delta * (1 / t.holdPhase) }) := by
          simp only [advanceOne, movingB _ nonzero, Bool.false_eq_true, ↓reduceIte, run_bind, run_get]
          simp [h, isStage, below, atMost, sign, not_le.mpr duration, not_le.mpr rate, stay,
            -one_div]

        rw [action]
        simp [PhaseProgress, phaseAt, h, attack, hold]
        field_simp [absent]
        ring
      · have left := posRemaining _ _ _ rate (le_of_not_gt stay)
        have action : (advanceOne t delta).run s =
            (.yield (delta - (1 - s.position) / (1 / t.holdPhase)),
              { s with stage := decay, position := 0 }) := by
          simp only [advanceOne, movingB _ nonzero, Bool.false_eq_true, ↓reduceIte, run_bind, run_get]
          simp [h, isStage, below, atMost, sign, not_le.mpr duration, not_le.mpr rate, stay,
            not_lt_of_ge left, -one_div]

        rw [action]
        have conserve : 1 / t.attackIncrement + t.holdPhase +
            (delta - (1 - s.position) / (1 / t.holdPhase)) =
            1 / t.attackIncrement + s.position * t.holdPhase + delta := by
          simp
          ring
        simpa [PhaseProgress, phaseAt, stageRank, activeStage, h, sign,
          not_lt_of_ge sign.le, Fin.ext_iff, -one_div, -sub_nonneg] using
          And.intro conserve left
    · by_cases stay : 0 < s.position + delta * (1 / t.holdPhase)
      · have action : (advanceOne t delta).run s =
            (.done 0, { s with position := s.position + delta * (1 / t.holdPhase) }) := by
          simp only [advanceOne, movingB _ nonzero, Bool.false_eq_true, ↓reduceIte, run_bind, run_get]
          simp [h, isStage, below, atMost, sign, not_le.mpr duration, not_le.mpr rate, stay,
            -one_div]

        rw [action]
        simp [PhaseProgress, phaseAt, h, attack, hold]
        field_simp [absent]
        ring
      · have left := negRemaining _ _ _ rate (le_of_not_gt stay)
        have unclamped : ¬ -s.position / (1 / t.holdPhase) < delta := by
          simpa only [zero_sub] using not_lt_of_ge (sub_nonpos.mp left)
        have action : (advanceOne t delta).run s =
            (.yield (delta - (0 - s.position) / (1 / t.holdPhase)),
              { s with stage := attack, position := 1 }) := by
          simp only [advanceOne, movingB _ nonzero, Bool.false_eq_true, ↓reduceIte, run_bind, run_get]
          simp [h, isStage, below, atMost, sign, not_le.mpr duration, not_le.mpr rate, stay,
            unclamped, -one_div]

        rw [action]
        have conserve : 1 / t.attackIncrement +
            (delta - (0 - s.position) / (1 / t.holdPhase)) =
            1 / t.attackIncrement + s.position * t.holdPhase + delta := by
          simp
          ring
        simpa [PhaseProgress, phaseAt, stageRank, activeStage, h, sign, Fin.ext_iff] using
          And.intro conserve (fun _ : delta < 0 => left)


theorem decayPhaseProgress (t : Travel ℝ) (s : Memory ℝ) (delta : ℝ)
    (ok : TimingValid t) (d : s.stage = decay) :
    PhaseProgress t delta s ((advanceOne t delta).run s) := by
  by_cases nonzero : delta = 0
  · subst delta
    simp only [advanceOne, atMost, le_refl, ↓reduceIte, Bool.and_self, run_pure,
      PhaseProgress, add_zero]
  by_cases forward : 0 < delta
  · by_cases interior : s.position + delta * t.decayIncrement < 1
    · have action : (advanceOne t delta).run s =
          (.done 0, { s with position := s.position + delta * t.decayIncrement }) := by
        simp only [advanceOne, movingB _ nonzero, Bool.false_eq_true, ↓reduceIte, run_bind, run_get]
        simp [d, isStage, below, forward, interior, not_le.mpr ok.decay_pos]

      rw [action]
      simp [PhaseProgress, phaseAt, d, Fin.ext_iff]
      field_simp [ok.decay_pos.ne']
      ring
    · have left := posRemaining _ _ _ ok.decay_pos (le_of_not_gt interior)
      have action : (advanceOne t delta).run s =
          (.done 0, finishDecay s (delta - (1 - s.position) / t.decayIncrement)) := by
        simp only [advanceOne, movingB _ nonzero, Bool.false_eq_true, ↓reduceIte, run_bind, run_get]
        simp [d, isStage, below, forward, interior, not_le.mpr ok.decay_pos, not_lt_of_ge left]

      rw [action]
      simp [PhaseProgress, phaseAt, d, finishDecay, Fin.ext_iff]
      field_simp [ok.decay_pos.ne']
      ring
  · by_cases interior : 0 < s.position + delta * t.decayIncrement
    · have action : (advanceOne t delta).run s =
          (.done 0, { s with position := s.position + delta * t.decayIncrement }) := by
        simp only [advanceOne, movingB _ nonzero, Bool.false_eq_true, ↓reduceIte, run_bind, run_get]
        simp [d, isStage, below, forward, interior, not_le.mpr ok.decay_pos]

      rw [action]
      simp [PhaseProgress, phaseAt, d, Fin.ext_iff]
      field_simp [ok.decay_pos.ne']
      ring
    · have left := negRemaining _ _ _ ok.decay_pos (le_of_not_gt interior)
      have leftLe : delta ≤ -s.position / t.decayIncrement := by
        simpa only [zero_sub] using sub_nonpos.mp left
      have action : (advanceOne t delta).run s =
          (.yield (delta - (0 - s.position) / t.decayIncrement),
            { s with stage := hold, position := 1 }) := by
        simp only [advanceOne, movingB _ nonzero, Bool.false_eq_true, ↓reduceIte, run_bind, run_get]
        simp [d, isStage, below, forward, interior, not_le.mpr ok.decay_pos, not_lt_of_ge leftLe]

      rw [action]
      simp [PhaseProgress, phaseAt, stageRank, activeStage, d, forward, leftLe, Fin.ext_iff]
      field_simp [ok.decay_pos.ne']
      ring

private theorem activeRank_pos (positive : Bool) (s : Memory ℝ) (h : activeStage s) :
    0 < stageRank positive s := by
  rcases h with h | h | h <;> cases positive <;> simp [stageRank, h]

private theorem fold_no_phase (t : Travel ℝ) (n : Nat) (s : Memory ℝ) :
    ((DSP.foldUntilM n (advanceOne t) 0).run s).2 = s := by
  cases n
  · rfl
  · simp only [DSP.foldUntilM, run_bind, run_pure, advanceOne, atMost, le_refl, ↓reduceIte,
      Bool.and_self]

/-- Local carry conservation composes across the bounded native fold. The
first upcoming stage has rank at most three in either direction. -/
theorem fold_phase (t : Travel ℝ) (timing : TimingValid t)
    (conserve : ∀ s delta, activeStage s →
      s.startOutput / t.attackIncrement ≤ phaseAt t s + delta →
      PhaseProgress t delta s ((advanceOne t delta).run s)) :
    ∀ n s delta, ValidCore s → activeStage s → stageRank (decide (0 < delta)) s ≤ n →
      s.startOutput / t.attackIncrement ≤ phaseAt t s + delta →
      phaseAt t ((DSP.foldUntilM n (advanceOne t) delta).run s).2 =
        phaseAt t s + delta := by
  intro n
  induction n with
  | zero =>
    intro s delta _ active enough _
    exact False.elim ((Nat.not_lt_zero _) ((activeRank_pos _ _ active).trans_le enough))
  | succ n ih =>
    intro s delta valid active enough floor
    let r : ForInStep ℝ × Memory ℝ := (advanceOne t delta).run s
    have progress := conserve s delta active floor
    change PhaseProgress t delta s r at progress
    have stays := advanceOne_preserves t delta s valid active timing.attack_pos timing.hold_nonneg timing.decay_pos
    change PreservesCore s r.2 at stays
    have fixed := stays.2.2.1
    simp only [DSP.foldUntilM, run_bind]
    have evaluated : (advanceOne t delta).run s = r := rfl
    rw [evaluated]
    cases action : r.1 with
    | done value =>
      simp only [PhaseProgress, action] at progress
      simpa only [run_pure] using progress
    | yield rest =>
      simp only [PhaseProgress, action] at progress
      obtain ⟨total, smaller, nextActive, forwardSign, backwardSign⟩ := progress
      by_cases zero : rest = 0
      · subst rest
        rw [fold_no_phase]
        simpa using total
      · have sameSign : (0 < rest) = (0 < delta) := propext (by
          constructor
          · intro restPos
            by_contra notForward
            have neg : delta < 0 := lt_of_le_of_ne (le_of_not_gt notForward) (by
              intro d
              simp only [r, d, advanceOne, atMost, le_refl, ↓reduceIte, Bool.and_self, run_pure] at action
              contradiction)
            exact (not_lt_of_ge (backwardSign neg)) restPos
          · intro pos
            exact lt_of_le_of_ne (forwardSign pos) (Ne.symm zero))
        have within : stageRank (decide (0 < rest)) r.2 ≤ n := by
          simp only [sameSign]
          exact Nat.le_of_lt_succ (smaller.trans_le enough)
        have nextFloor : r.2.startOutput / t.attackIncrement ≤ phaseAt t r.2 + rest := by
          rw [fixed, total]
          exact floor
        rw [ih r.2 rest stays.1 nextActive within nextFloor, total]

private theorem stageRank_le_three (positive : Bool) (s : Memory ℝ) (active : activeStage s) :
    stageRank positive s ≤ 3 := by
  rcases active with h | h | h <;> cases positive <;> simp [stageRank, h]

theorem advance_phase (t : Travel ℝ) (s : Memory ℝ) (valid : TimingValid t)
    (bounded : ValidCore s) (active : activeStage s) (floor : s.startOutput / t.attackIncrement ≤ phaseAt t s + t.delta) :
    phaseAt t ((advance id t).run s).2 = phaseAt t s + t.delta := by
  have conserve (m : Memory ℝ) (delta : ℝ) (stage : activeStage m)
      (allowed : m.startOutput / t.attackIncrement ≤ phaseAt t m + delta) :
      PhaseProgress t delta m ((advanceOne t delta).run m) := by
    rcases stage with h | h | h
    · apply attackPhaseProgress t m delta valid h
      simp only [phaseAt, h, if_true] at allowed
      have divided := (div_le_iff₀ valid.attack_pos).mp allowed
      rw [add_mul, div_mul_cancel₀ _ valid.attack_pos.ne'] at divided
      exact divided
    · exact holdPhaseProgress t m delta valid h
    · exact decayPhaseProgress t m delta valid h
  have main := fold_phase t valid conserve
    3 s t.delta bounded active (stageRank_le_three _ _ active) floor
  simp only [advance, run_bind, run_modify]
  exact main

def travelFor (s : Memory ℝ) (i : Input ℝ) : Travel ℝ :=
  ⟨i.deltaPhase, i.attackIncrement, i.holdLoops * s.holdFactor, i.decayIncrement⟩

theorem advancePhase_phase (i : Input ℝ) (s : Memory ℝ)
    (timing : TimingValid (travelFor s i)) (valid : ValidCore s)
    (stage : activeStage s ∨ (s.stage = idle ∧ s.armed = true))
    (floor : s.startOutput / i.attackIncrement ≤ phaseAt (travelFor s i) s + i.deltaPhase)
    (active_advance : ∀ (t : Travel ℝ) (m : Memory ℝ), TimingValid t → ValidCore m → activeStage m →
      m.startOutput / t.attackIncrement ≤ phaseAt t m + t.delta →
      phaseAt t ((advance id t).run m).2 = phaseAt t m + t.delta) :
    phaseAt (travelFor s i) ((advancePhase (advance id) i).run s).2 =
      phaseAt (travelFor s i) s + i.deltaPhase := by
  rcases stage with active | ⟨idleStage, armed⟩
  · have notIdle : isStage s.stage idle = false := by
      rcases active with h | h | h <;> simp [h, isStage]
    simp only [advancePhase, run_bind, run_get, notIdle, Bool.false_eq_true,
      Bool.false_and, ↓reduceIte]
    exact active_advance (travelFor s i) s timing valid active floor
  · have idleTest : isStage s.stage idle = true := by simp [idleStage, isStage]
    by_cases reverse : advanceIdle s i.deltaPhase < 0
    · let t := { travelFor s i with delta := advanceIdle s i.deltaPhase }
      have endpoint : phaseAt t (resumeDecay s) + t.delta =
          phaseAt (travelFor s i) s + i.deltaPhase := by
        simp [t, phaseAt, resumeDecay, Fin.ext_iff, idleStage, advanceIdle, add_assoc]
      have resumedFloor : (resumeDecay s).startOutput / t.attackIncrement ≤
          phaseAt t (resumeDecay s) + t.delta := by
        rw [endpoint]
        exact floor
      have resumedTiming : TimingValid t := ⟨timing.attack_pos, timing.hold_nonneg, timing.decay_pos⟩
      have resumedValid : ValidCore (resumeDecay s) := by
        refine ⟨zero_le_one, le_refl _, valid.startNonneg, valid.startAtMostOne, ?_,
          Or.inr (Or.inr (Or.inl rfl)), ?_, ?_⟩
        · exact fun h => False.elim ((by decide : decay ≠ attack) h)
        · exact fun h => False.elim ((by decide : decay ≠ idle) h)
        · exact fun h => False.elim ((by decide : decay ≠ idle) h)
      have progress := active_advance t (resumeDecay s) resumedTiming resumedValid
        (Or.inr (Or.inr rfl)) resumedFloor
      rw [endpoint] at progress
      simp only [advancePhase, run_bind, run_get, idleTest,
        armed, Bool.not_true, Bool.true_and, Bool.false_eq_true, ↓reduceIte, reverse, run_set]
      exact progress
    · simp only [advancePhase, run_bind, run_get, idleTest,
        armed, Bool.not_true, Bool.true_and, Bool.false_eq_true, ↓reduceIte, reverse, run_set]
      simp [phaseAt, Fin.ext_iff, idleStage, advanceIdle, add_assoc]

theorem integrated_phase (i : Input ℝ) (s : Memory ℝ)
    (timing : TimingValid (travelFor s i)) (valid : ValidCore s) (stage : activeStage s ∨ (s.stage = idle ∧ s.armed = true))
    (floor : s.startOutput / i.attackIncrement ≤ phaseAt (travelFor s i) s + i.deltaPhase) :
    phaseAt (travelFor s i) ((advancePhase (advance id) i).run s).2 =
      phaseAt (travelFor s i) s + i.deltaPhase :=
  advancePhase_phase i s timing valid stage floor advance_phase

/-- The real-valued level as a function of the proof-only phase coordinate. -/
def levelAtPhase (t : Travel ℝ) (phase : ℝ) : ℝ :=
  max 0 (min 1 (min (phase * t.attackIncrement)
    (1 - (phase - (1 / t.attackIncrement + t.holdPhase)) * t.decayIncrement)))

/-- Different ownership of a shared stage endpoint still gives the same
level. This is the observation map for both directions of the trace. -/
theorem stageOutput_eq_levelAtPhase (t : Travel ℝ) (s : Memory ℝ)
    (ok : TimingValid t) (lo : 0 ≤ s.position) (hi : s.position ≤ 1)
    (idleAge : s.stage = idle → 0 ≤ s.idlePhase)
    (stage : activeStage s ∨ s.stage = idle) :
    stageOutput s = levelAtPhase t (phaseAt t s) := by
  have apos := ok.attack_pos
  have dpos := ok.decay_pos
  have hh := ok.hold_nonneg
  have attackEnd : 1 / t.attackIncrement * t.attackIncrement = 1 := div_mul_cancel₀ _ apos.ne'
  have decayEnd : 1 / t.decayIncrement * t.decayIncrement = 1 := div_mul_cancel₀ _ dpos.ne'
  rcases stage with (a | h | d) | i
  · have eq : s.position / t.attackIncrement * t.attackIncrement = s.position :=
        div_mul_cancel₀ _ apos.ne'
    have attackLe : s.position / t.attackIncrement ≤ 1 / t.attackIncrement := by
      exact div_le_div_of_nonneg_right hi apos.le
    have decNotBegun : s.position / t.attackIncrement ≤ 1 / t.attackIncrement + t.holdPhase := by
      linarith
    have decLine : 1 ≤ 1 - (s.position / t.attackIncrement -
        (1 / t.attackIncrement + t.holdPhase)) * t.decayIncrement := by
      have bound := mul_nonpos_of_nonpos_of_nonneg (sub_nonpos.mpr decNotBegun) dpos.le
      linarith
    have smaller : s.position ≤ 1 - (s.position / t.attackIncrement -
        (1 / t.attackIncrement + t.holdPhase)) * t.decayIncrement := hi.trans decLine
    have level : levelAtPhase t (s.position / t.attackIncrement) = s.position := by
      unfold levelAtPhase
      rw [eq, min_eq_left smaller, min_eq_right hi, max_eq_right lo]
    simpa [stageOutput, phaseAt, a, isStage] using level.symm
  · let x := 1 / t.attackIncrement + s.position * t.holdPhase
    have left : 1 / t.attackIncrement ≤ x := by dsimp [x]; linarith [mul_nonneg lo hh]
    have right : x ≤ 1 / t.attackIncrement + t.holdPhase := by
      dsimp [x]
      linarith [mul_le_mul_of_nonneg_right hi hh]
    have attackLine : 1 ≤ x * t.attackIncrement := by
      have bound := mul_le_mul_of_nonneg_right left apos.le
      linarith
    have decayLine : 1 ≤ 1 - (x - (1 / t.attackIncrement + t.holdPhase)) * t.decayIncrement := by
      have bound := mul_nonpos_of_nonpos_of_nonneg (sub_nonpos.mpr right) dpos.le
      linarith
    have atkNot : hold ≠ attack := by decide
    have level : levelAtPhase t x = 1 := by
      unfold levelAtPhase
      rw [min_eq_left (le_min attackLine decayLine), max_eq_right zero_le_one]
    simpa [stageOutput, phaseAt, h, isStage, atkNot, x] using level.symm
  · let x := 1 / t.attackIncrement + t.holdPhase + s.position / t.decayIncrement
    have left : 1 / t.attackIncrement ≤ x := by dsimp [x]; linarith [div_nonneg lo dpos.le]
    have attackLine : 1 ≤ x * t.attackIncrement := by
      have bound := mul_le_mul_of_nonneg_right left apos.le
      linarith
    have decayLine : 1 - (x - (1 / t.attackIncrement + t.holdPhase)) * t.decayIncrement =
        1 - s.position := by
      have eq : s.position / t.decayIncrement * t.decayIncrement = s.position :=
        div_mul_cancel₀ _ dpos.ne'
      have diff : x - (1 / t.attackIncrement + t.holdPhase) = s.position / t.decayIncrement := by
        dsimp [x]; ring
      rw [diff, eq]
    have upper : 1 - s.position ≤ 1 := by linarith
    have smaller := upper.trans attackLine
    have level : levelAtPhase t x = 1 - s.position := by
      unfold levelAtPhase
      rw [decayLine, min_eq_right smaller, min_eq_right upper, max_eq_right (sub_nonneg.mpr hi)]
    simpa [stageOutput, phaseAt, d, isStage, x, (by decide : decay ≠ attack), (by decide : decay ≠ hold)] using level.symm
  · let x := 1 / t.attackIncrement + t.holdPhase + 1 / t.decayIncrement + s.idlePhase
    have left : 1 / t.decayIncrement ≤ x - (1 / t.attackIncrement + t.holdPhase) := by
      dsimp [x]
      linarith [idleAge i]
    have bound : 1 ≤ (x - (1 / t.attackIncrement + t.holdPhase)) * t.decayIncrement := by
      have ordered := mul_le_mul_of_nonneg_right left dpos.le
      linarith
    have level : levelAtPhase t x = 0 := by
      have right : 1 - (x - (1 / t.attackIncrement + t.holdPhase)) * t.decayIncrement ≤ 0 := by linarith
      have small := (min_le_right (x * t.attackIncrement) _).trans right
      unfold levelAtPhase
      exact max_eq_left ((min_le_right (1 : ℝ) _).trans small)
    simpa [stageOutput, phaseAt, i, isStage, x, (by decide : idle ≠ attack),
      (by decide : idle ≠ hold), (by decide : idle ≠ decay)] using level.symm

end
end DSP.AHD
