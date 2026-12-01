import DSP.Filters.SquiggleBoyQuadReverb.Frozen.Modal

namespace DSP.SquiggleBoyQuadReverb.Frozen

open Matrix

noncomputable section

private theorem tapeMode_zero (n : ℕ) (q : ℂ) : tapeMode n q 0 = 0 := by
  funext i
  exact smul_zero _

private theorem tape_eq_of_push {n : ℕ} (q : ℂ) (hq : q ≠ 0)
    (h : Tape n ℂ) (x : Lanes ℂ) (he : push (h, x) = q⁻¹ • h) :
    h = tapeMode n q x := by
  cases n with
  | zero => exact funext fun j => j.elim0
  | succ n =>
    rw [push_eq_shift] at he
    funext j
    induction j using Fin.induction with
    | zero =>
      have hj := congrFun he 0
      change x = q⁻¹ • h 0 at hj
      rw [tapeMode, Fin.val_zero, zero_add, pow_one, hj, smul_smul, mul_inv_cancel₀ hq, one_smul]
    | succ j ih =>
      have hj := congrFun he j.succ
      change h j.castSucc = q⁻¹ • h j.succ at hj
      calc
        h j.succ = q • h j.castSucc := by rw [hj, smul_smul, mul_inv_cancel₀ hq, one_smul]
        _ = tapeMode (n + 1) q x j.succ := by
          rw [ih]
          change q • (q ^ (j.val + 1) • x) = q ^ (j.val + 1 + 1) • x
          rw [smul_smul, pow_succ' q (j.val + 1)]

private theorem allPass_eq_mode {n : ℕ} (p : Tap n ℂ) (q : ℂ) (hq : q ≠ 0)
    (hd : ∀ i, 1 - allPassGain * tapResponse p q i ≠ 0)
    (h : Tape n ℂ) (x : Lanes ℂ)
    (he : (allPass p allPassGain (h, x)).1 = q⁻¹ • h) :
    h = apfMode p q x ∧ (allPass p allPassGain (h, x)).2 = allPassResponse p q * x := by
  let y := (allPass p allPassGain (h, x)).2
  have ht : h = tapeMode n q (x + (allPassGain : ℂ) • y) :=
    tape_eq_of_push q hq h _ he
  have hy : y = allPassResponse p q * x := by
    have hread : y = tapRead p h - (allPassGain : ℂ) • x := rfl
    rw [ht, tapRead_tapeMode] at hread
    funext i
    have hi := congrFun hread i
    simp only [Pi.mul_apply, Pi.add_apply, Pi.sub_apply, Pi.smul_apply, smul_eq_mul] at hi
    change y i = allPassResponse p q i * x i
    simp only [allPassResponse, SchroederAllPass.response, pow_one, div_mul_eq_mul_div]
    apply (eq_div_iff (hd i)).2
    linear_combination hi
  exact ⟨by simpa only [apfMode, hy] using ht, hy⟩

private theorem intro_eq_zero_of_mode (q : ℂ) (hq : q ≠ 0) (order : List (Fin 8))
    (p : IntroTaps order ℂ) (hd : ∀ j i, 1 - allPassGain * tapResponse (p j) q i ≠ 0)
    (h : IntroHistory order ℂ) (he : (intro allPassGain order p (h, 0)).1 = q⁻¹ • h) :
    h = 0 := by
  induction order with
  | nil => exact funext fun i => i.elim0
  | cons i order ih =>
    rw [intro_cons] at he
    have hhead : (allPass (p 0) allPassGain (h 0, 0)).1 = q⁻¹ • h 0 := congrFun he 0
    obtain ⟨hs, hy⟩ := allPass_eq_mode (p 0) q hq (hd 0) (h 0) 0 hhead
    rw [mul_zero] at hy
    have htail : (intro allPassGain order (fun j => p j.succ) ((fun j => h j.succ), 0)).1 =
        q⁻¹ • (fun j : Fin order.length => h j.succ) := by
      funext j
      have hj := congrFun he j.succ
      change (intro allPassGain order (fun j => p j.succ)
        ((fun j => h j.succ), (allPass (p 0) allPassGain (h 0, 0)).2)).1 j =
          q⁻¹ • h j.succ at hj
      rw [hy] at hj
      exact hj
    have hz := ih (fun j => p j.succ) (fun j => hd j.succ) (fun j => h j.succ) htail
    funext j
    refine Fin.cases ?_ (fun k => congrFun hz k) j
    change h 0 = (0 : Tape _ ℂ)
    simpa only [apfMode, mul_zero, smul_zero, add_zero, tapeMode_zero] using hs

private theorem lowPass_memory_unique (alpha : Lanes ℂ) (q : ℂ) (hq : q ≠ 0)
    (hd : ∀ i, 1 + (2 * alpha i - 1) * q ≠ 0)
    (h k x : Lanes ℂ) (hh : (lowPass alpha (h, x)).1 = q⁻¹ • h)
    (hk : (lowPass alpha (k, x)).1 = q⁻¹ • k) : h = k := by
  funext i
  have hi := congrFun hh i
  have ki := congrFun hk i
  change h i + alpha i * (x i - h i) + alpha i * (x i - h i) = q⁻¹ * h i at hi
  change k i + alpha i * (x i - k i) + alpha i * (x i - k i) = q⁻¹ * k i at ki
  have hq' := mul_inv_cancel₀ hq
  have hmul : (1 + (2 * alpha i - 1) * q) * (h i - k i) = 0 := by
    linear_combination -q * hi + q * ki - (h i - k i) * hq'
  exact sub_eq_zero.mp ((mul_eq_zero.mp hmul).resolve_left (hd i))

private theorem damping_eq_mode (p : Spec ℂ) (q : ℂ) (hq : q ≠ 0)
    (hd : BlockDenominators p q) (h : Lanes ℂ × Lanes ℂ) (x : Lanes ℂ)
    (he : (damping p.highAlpha p.lowAlpha (h, x)).1 = q⁻¹ • h) :
    h = dampingMode p q x ∧
      (damping p.highAlpha p.lowAlpha (h, x)).2 = dampingResponse p q * x := by
  let k := dampingMode p q x
  have hm := damping_dampingMode p q hq hd x
  have hk : (damping p.highAlpha p.lowAlpha (k, x)).1 = q⁻¹ • k := congrArg Prod.fst hm
  have hhigh := lowPass_memory_unique p.highAlpha q hq hd.high h.1 k.1 x
    (congrArg Prod.fst he) (congrArg Prod.fst hk)
  let high := (lowPass p.highAlpha (k.1, x)).2
  have hlow : (lowPass p.lowAlpha (h.2, x - high)).1 = q⁻¹ • h.2 := by
    have he' := congrArg Prod.snd he
    change (lowPass p.lowAlpha (h.2, x - (lowPass p.highAlpha (h.1, x)).2)).1 = _ at he'
    rw [hhigh] at he'
    exact he'
  have hmem : h = k := Prod.ext hhigh (lowPass_memory_unique p.lowAlpha q hq hd.low
    h.2 k.2 (x - high) hlow (congrArg Prod.snd hk))
  exact ⟨hmem, by rw [hmem]; exact congrArg Prod.snd hm⟩

set_option maxRecDepth 2500 in
set_option maxHeartbeats 1200000 in
/-- Regularity of the constituent blocks and the return equation rules out
every nonzero homogeneous mode at the corresponding nonzero frequency. -/
theorem homogeneousMode_eq_zero (p : Spec ℂ) (q : ℂ) (hq : q ≠ 0)
    (hd : BlockDenominators p q) (hret : IsUnit (returnDen p q).det)
    (h : History ℂ) (he : tangent p (h, 0) = q⁻¹ • h) : h = 0 := by
  let introStep := intro allPassGain _ p.intro (h.1, 0)
  let write := laneGain p.feedback h.wet
  let main := push (h.2.1, write)
  let firstIn := mix (tapRead p.main main)
  let first := allPass p.first allPassGain (h.2.2.1, firstIn)
  let sat := laneGain p.satGain first.2
  let damp := damping p.highAlpha p.lowAlpha (h.2.2.2.1, sat)
  let second := allPass p.second allPassGain (h.2.2.2.2.1, damp.2)
  have hi : h.1 = 0 := intro_eq_zero_of_mode q hq _ p.intro hd.intro h.1 (congrArg Prod.fst he)
  have hIntro : introStep = 0 := by
    change intro allPassGain _ p.intro (h.1, 0) = 0
    rw [hi]
    exact map_zero _
  rw [tangent_apply, beforeSAT_apply] at he
  dsimp only at he
  have hIntroOut : (intro allPassGain _ p.intro (h.1, 0)).2 = 0 := congrArg Prod.snd hIntro
  simp only [hIntroOut, zero_add] at he
  rw [afterSAT_apply] at he
  change (introStep.1, main, first.1, damp.1, second.1, second.2) = q⁻¹ • h at he
  have hm : main = q⁻¹ • h.2.1 := congrArg (fun x : History ℂ => x.2.1) he
  have hmt := tape_eq_of_push q hq h.2.1 write hm
  have ht : tapRead p.main main = q⁻¹ • (tapResponse p.main q * write) := by
    rw [hm, map_smul, hmt, tapRead_tapeMode]
  obtain ⟨hf, hfo⟩ := allPass_eq_mode p.first q hq hd.first h.2.2.1 firstIn
    (congrArg (fun x : History ℂ => x.2.2.1) he)
  obtain ⟨hds, hdo⟩ := damping_eq_mode p q hq hd h.2.2.2.1 sat
    (congrArg (fun x : History ℂ => x.2.2.2.1) he)
  obtain ⟨hs, hso⟩ := allPass_eq_mode p.second q hq hd.second h.2.2.2.2.1 damp.2
    (congrArg (fun x : History ℂ => x.2.2.2.2.1) he)
  have hw : second.2 = q⁻¹ • h.wet := congrArg History.wet he
  have hout : second.2 = forward p q *ᵥ write := by
    rw [hso, hdo]
    change allPassResponse p.second q * (dampingResponse p q * laneGain p.satGain first.2) = _
    rw [hfo]
    have hIn : firstIn = mix ((q⁻¹ • tapResponse p.main q) * write) := by
      change mix (tapRead p.main main) = _
      rw [ht]
      congr 1
      funext i
      simp only [Pi.smul_apply, Pi.mul_apply, smul_eq_mul, mul_assoc]
    have hgain (x : Lanes ℂ) : laneGain p.satGain x = p.satGain * x := rfl
    rw [hIn, hgain, forward, ← mulVec_mulVec, ← mulVec_mulVec, diagonal_mulLanes,
      LinearMap.toMatrix'_mulVec, diagonal_mulLanes]
    funext i
    simp only [Pi.mul_apply]
    ring
  have hzero : returnDen p q *ᵥ h.wet = 0 := by
    rw [returnDen, sub_mulVec, one_mulVec, smul_mulVec, ← mulVec_mulVec, diagonal_mulLanes]
    change h.wet - q • (forward p q *ᵥ write) = 0
    rw [← hout, hw, smul_smul, mul_inv_cancel₀ hq, one_smul, sub_self]
  have hw0 : h.wet = 0 := by
    have hh := congrArg (fun y => (returnDen p q)⁻¹ *ᵥ y) hzero
    rwa [mulVec_mulVec, nonsing_inv_mul _ hret, one_mulVec, mulVec_zero] at hh
  have hwrt : write = 0 := by
    change laneGain p.feedback h.wet = 0
    rw [hw0, map_zero]
  have hmain : h.2.1 = 0 := by rw [hmt, hwrt, tapeMode_zero]
  have hinput : firstIn = 0 := by
    change mix (tapRead p.main main) = 0
    rw [ht, hwrt, mul_zero, smul_zero, map_zero]
  have hfirst : h.2.2.1 = 0 := by rw [hf, hinput]; simp [apfMode, tapeMode_zero]
  have hsat : sat = 0 := by
    change laneGain p.satGain first.2 = 0
    rw [hfo, hinput, mul_zero, map_zero]
  have hdamp : h.2.2.2.1 = 0 := by
    rw [hds, hsat]
    apply Prod.ext <;> (funext i; simp [dampingMode, lowMemoryMode])
  have hsecond : h.2.2.2.2.1 = 0 := by
    rw [hs, hdo, hsat, mul_zero]
    simp [apfMode, tapeMode_zero]
  exact Prod.ext hi (Prod.ext hmain (Prod.ext hfirst (Prod.ext hdamp (Prod.ext hsecond hw0))))

end

end DSP.SquiggleBoyQuadReverb.Frozen
