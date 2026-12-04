import DSP.Filters.LinkwitzRileySplitter.Runtime
import DSP.Filters.LinkwitzRileySplitter.Weights
import DSP.Response.Proofs

namespace DSP.LinkwitzRileySplitter.Runtime

variable {R : Type} [OfNat R 0]

@[simp] theorem savePhase_restore (t : Topology) (s : PhaseState R t) :
    savePhase t (restorePhase t s) = s := by
  induction t with
  | leaf => cases s; rfl
  | branch low high hl hh =>
    simp only [savePhase, restorePhase, TPTSVF.Runtime.save_restore, hl, hh]

@[simp] theorem saveTree_restore (t : Topology) (s : TreeState R t) :
    saveTree t (restoreTree t s) = s := by
  induction t with
  | leaf => cases s; rfl
  | branch low high hl hh =>
    simp only [saveTree, restoreTree, TPTSVF.Runtime.save_restore, savePhase_restore, hl, hh]

@[simp] theorem save_restore {n : Nat} (s : State n R) : save (restore s) = s := by
  simp only [save, restore, saveTree_restore]

theorem installPhase_save (t : Topology) (c : TreeData (PreparedSection R) t)
    (s : LinkwitzRileySplitter.PhaseState R t) :
    savePhase t (installPhase t c (restorePhase t (savePhase t s))) = savePhase t (installPhase t c s) := by
  induction t with
  | leaf => rfl
  | branch low high hl hh =>
    simp only [installPhase, restorePhase, savePhase, hl, hh,
      installSection, TPTSVF.Runtime.save, TPTSVF.Runtime.restore]

theorem installTree_save (t : Topology) (c : TreeData (PreparedSection R) t)
    (s : LinkwitzRileySplitter.TreeState R t) :
    saveTree t (installTree t c (restoreTree t (saveTree t s))) = saveTree t (installTree t c s) := by
  induction t with
  | leaf => rfl
  | branch low high hl hh =>
    simp only [installTree, restoreTree, saveTree, installPhase_save, hl, hh,
      installSection, TPTSVF.Runtime.save, TPTSVF.Runtime.restore]

theorem install_save {n : Nat} [OfNat R 1] [Add R] [Mul R] [Div R] [FMA R]
    (c : CertifiedSpec (PreparedSpec n R) PreparedSpec.Valid) (s : LinkwitzRileySplitter.State n R) :
    installPrepared c (save s) = save (LinkwitzRileySplitter.installPrepared c.val s) := by
  simp only [installPrepared, LinkwitzRileySplitter.installPrepared, save, restore, installTree_save]

theorem resetPhase_save (t : Topology) (s : LinkwitzRileySplitter.PhaseState R t) :
    savePhase t (resetPhase t (restorePhase t (savePhase t s))) = savePhase t (resetPhase t s) := by
  induction t with
  | leaf => rfl
  | branch low high hl hh =>
    simp only [resetPhase, restorePhase, savePhase, hl, hh,
      resetSection, TPTSVF.Runtime.save, TPTSVF.Runtime.restore]

theorem resetTree_save (t : Topology) (s : LinkwitzRileySplitter.TreeState R t) :
    saveTree t (resetTree t (restoreTree t (saveTree t s))) = saveTree t (resetTree t s) := by
  induction t with
  | leaf => rfl
  | branch low high hl hh =>
    simp only [resetTree, restoreTree, saveTree, resetPhase_save, hl, hh,
      resetSection, TPTSVF.Runtime.save, TPTSVF.Runtime.restore]

theorem reset_save {n : Nat} (s : LinkwitzRileySplitter.State n R) :
    reset (save s) = save (LinkwitzRileySplitter.reset s) := by
  simp only [reset, LinkwitzRileySplitter.reset, save, restore, resetTree_save]

section Tuning
variable [OfNat R 1] [OfNat R 8] [Add R] [Mul R] [Div R] [FMA R] [Trig R]

theorem tunePhase_save (t : Topology) (c : TreeData R t) (s : LinkwitzRileySplitter.PhaseState R t) :
    savePhase t (tunePhase t c (restorePhase t (savePhase t s))) = savePhase t (tunePhase t c s) := by
  induction t with
  | leaf => rfl
  | branch low high hl hh =>
    simp only [tunePhase, restorePhase, savePhase, hl, hh,
      TPTSVF.computeCoefficients, TPTSVF.computePreparedCoefficients,
      TPTSVF.Runtime.save, TPTSVF.Runtime.restore]

theorem tuneTree_save (t : Topology) (c : TreeData R t) (s : LinkwitzRileySplitter.TreeState R t) :
    saveTree t (tuneTree t c (restoreTree t (saveTree t s))) = saveTree t (tuneTree t c s) := by
  induction t with
  | leaf => rfl
  | branch low high hl hh =>
    simp only [tuneTree, restoreTree, saveTree, tunePhase_save, hl, hh,
      TPTSVF.computeCoefficients, TPTSVF.computePreparedCoefficients,
      TPTSVF.Runtime.save, TPTSVF.Runtime.restore]

theorem computeCoefficients_save {n : Nat} (c : LogicalSpec n R) (s : LinkwitzRileySplitter.State n R) :
    computeCoefficients c (save s) = save (LinkwitzRileySplitter.computeCoefficients c s) := by
  simp only [computeCoefficients, LinkwitzRileySplitter.computeCoefficients, save, restore, tuneTree_save]

end Tuning

/-- Bound the actual normalization with monotone rounding after addition and
division. The input weights are representable values in the unit interval. -/
theorem normalizeWeights_bounded_rounding (round : ℝ → ℝ) (mono : Monotone round)
    (hzero : round 0 = 0) (hone : round 1 = 1) (htwo : round 2 = 2)
    (low high : ℝ) (hl : low ∈ Set.Icc 0 1) (hh : high ∈ Set.Icc 0 1)
    (rlow : round low = low) (rhigh : round high = high) :
    let add : Add ℝ := ⟨fun a b => round (a + b)⟩
    let div : Div ℝ := ⟨fun a b => round (a / b)⟩
    let d := @normalizationDenominator ℝ _ _ add _ low high
    let weights := @normalizeWeights ℝ _ _ add div _ low high
    0 < d ∧ d ≤ 2 ∧ weights.1 ∈ Set.Icc 0 1 ∧ weights.2 ∈ Set.Icc 0 1 := by
  let total := round (low + high)
  let d := if 0 < total then total else 1
  change 0 < d ∧ d ≤ 2 ∧ round (low / d) ∈ Set.Icc 0 1 ∧ round (high / d) ∈ Set.Icc 0 1
  have hlTotal : low ≤ total := calc
    low = round low := rlow.symm
    _ ≤ total := mono (le_add_of_nonneg_right hh.1)
  have hhTotal : high ≤ total := calc
    high = round high := rhigh.symm
    _ ≤ total := mono (le_add_of_nonneg_left hl.1)
  have htotal : total ≤ 2 := (mono (by linarith [hl.2, hh.2] : low + high ≤ 2)).trans_eq htwo
  have hd : 0 < d ∧ d ≤ 2 ∧ low ≤ d ∧ high ≤ d := by
    by_cases hp : 0 < total
    · simp only [d, if_pos hp]
      exact ⟨hp, htotal, hlTotal, hhTotal⟩
    · simp only [d, if_neg hp]
      exact ⟨by norm_num, by norm_num, hl.2, hh.2⟩
  obtain ⟨hdPos, hdMax, hld, hhd⟩ := hd
  have quotient (n : ℝ) (hn : 0 ≤ n) (hnd : n ≤ d) : round (n / d) ∈ Set.Icc 0 1 :=
    ⟨hzero ▸ mono (div_nonneg hn hdPos.le), hone ▸ mono ((div_le_one hdPos).2 hnd)⟩
  exact ⟨hdPos, hdMax, quotient low hl.1 hld, quotient high hh.1 hhd⟩

theorem PreparedWeight.evaluate_dc (s : PreparedWeight ℝ) (h : 0 < s.low) :
    s.evaluate 0 1 = (1, 0) := by
  simp [evaluate, normalizeWeights, normalizationDenominator, IfLess.ifLess, h, h.ne']

theorem splitWeight_eq_ideal (s : TPTSVF.Runtime.Snapshot ℝ) (g : ℝ) (f : ResponseFrequency ℝ)
    (ha1 : s.a1 ≠ 0) (ha3 : s.a3 = s.a1 * g * g) :
    (prepareWeight s).evaluate ((f.sinHalf * f.sinHalf) * (f.sinHalf * f.sinHalf))
        ((f.cosHalf * f.cosHalf) * (f.cosHalf * f.cosHalf)) =
      LinkwitzRileySplitter.splitWeight g f.sinHalf f.cosHalf := by
  let low := s.a3 * s.a3 * ((f.cosHalf * f.cosHalf) * (f.cosHalf * f.cosHalf))
  let high := s.a1 * s.a1 * ((f.sinHalf * f.sinHalf) * (f.sinHalf * f.sinHalf))
  have hlow : low = s.a1 ^ 2 * ((g * f.cosHalf) ^ 4) := by
    dsimp only [low]
    rw [ha3]
    ring
  have hhigh : high = s.a1 ^ 2 * f.sinHalf ^ 4 := by dsimp only [high]; ring
  change normalizeWeights low high = _
  have unguarded : normalizeWeights low high = (low / (low + high), high / (low + high)) := by
    by_cases h : 0 < low + high
    · simp [normalizeWeights, normalizationDenominator, IfLess.ifLess, h]
    · have hl : 0 ≤ low := by rw [hlow]; positivity
      have hh : 0 ≤ high := by rw [hhigh]; positivity
      have hl0 : low = 0 := by linarith
      have hh0 : high = 0 := by linarith
      simp [normalizeWeights, hl0, hh0]
  rw [unguarded, hlow, hhigh]
  unfold LinkwitzRileySplitter.splitWeight
  apply Prod.ext
  · calc
      _ = (s.a1 ^ 2 * _) / (s.a1 ^ 2 * _) := by ring
      _ = _ := mul_div_mul_left _ _ (pow_ne_zero 2 ha1)
  · calc
      _ = (s.a1 ^ 2 * _) / (s.a1 ^ 2 * _) := by ring
      _ = _ := mul_div_mul_left _ _ (pow_ne_zero 2 ha1)

end DSP.LinkwitzRileySplitter.Runtime
