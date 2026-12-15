import DSP.SmartGridOne.FixedCurve
import DSP.SmartGridOne.PolyXFader
import DSP.SmartGridOne.Reverb
import DSP.PolyXFader.Proofs
import DSP.SmartGridOne.ParameterCurveProofs

namespace SmartGridOne.ParameterCurve

open DSP

private theorem realBounds (v a b : ℝ) :
    InBounds v (lower a b) (upper a b) ↔ min a b ≤ v ∧ v ≤ max a b := by
  change ((if b < a then b else a) ≤ v ∧ v ≤ (if a < b then b else a)) ↔ _
  rcases le_total a b with h | h
  · rw [min_eq_left h, max_eq_right h, if_neg (not_lt_of_ge h)]
    split <;> rename_i h'
    · rfl
    · rw [le_antisymm h (le_of_not_gt h')]
  · rw [min_eq_right h, max_eq_left h, if_neg (not_lt_of_ge h)]
    split <;> rename_i h'
    · rfl
    · rw [le_antisymm h (le_of_not_gt h')]

private theorem affineBounds {t a b : ℝ} (h : min a b ≤ t ∧ t ≤ max a b)
    (origin slope : ℝ) :
    InBounds ((t - origin) * slope)
      (lower ((a - origin) * slope) ((b - origin) * slope))
      (upper ((a - origin) * slope) ((b - origin) * slope)) := by
  rw [realBounds]
  rcases le_total a b with hab | hba
  · rw [min_eq_left hab, max_eq_right hab] at h
    rcases le_total 0 slope with hs | hs
    · exact ⟨(min_le_left _ _).trans (mul_le_mul_of_nonneg_right (sub_le_sub_right h.1 _) hs),
        (mul_le_mul_of_nonneg_right (sub_le_sub_right h.2 _) hs).trans (le_max_right _ _)⟩
    · exact ⟨(min_le_right _ _).trans (mul_le_mul_of_nonpos_right (sub_le_sub_right h.2 _) hs),
        (mul_le_mul_of_nonpos_right (sub_le_sub_right h.1 _) hs).trans (le_max_left _ _)⟩
  · rw [min_eq_right hba, max_eq_left hba] at h
    rcases le_total 0 slope with hs | hs
    · exact ⟨(min_le_right _ _).trans (mul_le_mul_of_nonneg_right (sub_le_sub_right h.1 _) hs),
        (mul_le_mul_of_nonneg_right (sub_le_sub_right h.2 _) hs).trans (le_max_left _ _)⟩
    · exact ⟨(min_le_left _ _).trans (mul_le_mul_of_nonpos_right (sub_le_sub_right h.2 _) hs),
        (mul_le_mul_of_nonpos_right (sub_le_sub_right h.1 _) hs).trans (le_max_right _ _)⟩

private theorem exp2Bounds (rate : ℝ) (knob : KnobValue ℝ) :
    min 1 (DelayMath.exp2 ((1 : ℝ) * rate)) ≤ DelayMath.exp2 (knob.val * rate) ∧
      DelayMath.exp2 (knob.val * rate) ≤ max 1 (DelayMath.exp2 ((1 : ℝ) * rate)) := by
  simpa only [exponential, mul_one] using exponential_range 1 rate zero_le_one knob

private theorem affineUnit (a b : ℝ) (k : KnobValue ℝ) :
    InBounds (k.val * a + b) (lower b (a + b)) (upper b (a + b)) := by
  rw [realBounds]
  obtain ⟨hk0, hk1⟩ : 0 ≤ k.val ∧ k.val ≤ 1 := k.property
  rcases le_total 0 a with ha | ha
  · rw [min_eq_left (by linarith), max_eq_right (by linarith)]
    exact ⟨by linarith [mul_nonneg hk0 ha], by nlinarith [mul_nonneg (sub_nonneg.2 hk1) ha]⟩
  · rw [min_eq_right (by linarith), max_eq_left (by linarith)]
    exact ⟨by nlinarith [mul_nonpos_of_nonneg_of_nonpos (sub_nonneg.2 hk1) ha],
           by linarith [mul_nonpos_of_nonneg_of_nonpos hk0 ha]⟩

instance realAffineLaws : AffineLaws ℝ where
  half := by change 0 ≤ (0.5 : ℝ) ∧ (0.5 : ℝ) ≤ 1; norm_num
  add := affineUnit
  sub a b k := by simpa [sub_eq_add_neg] using affineUnit a (-b) k
  shift b k := by
    obtain ⟨lo, hi⟩ : 0 ≤ k.val ∧ k.val ≤ 1 := k.property
    exact ⟨le_add_of_nonneg_right lo, by change b + k.val ≤ b + 1; linarith⟩

instance {n : Nat} : AffineLaws (Fin n → ℝ) where
  half := fun _ => realAffineLaws.half
  add a b k := ⟨fun i => (realAffineLaws.add (a i) (b i) ⟨k.val i, k.property i⟩).1,
                fun i => (realAffineLaws.add (a i) (b i) ⟨k.val i, k.property i⟩).2⟩
  sub a b k := ⟨fun i => (realAffineLaws.sub (a i) (b i) ⟨k.val i, k.property i⟩).1,
                fun i => (realAffineLaws.sub (a i) (b i) ⟨k.val i, k.property i⟩).2⟩
  shift b k := ⟨fun i => (realAffineLaws.shift (b i) ⟨k.val i, k.property i⟩).1,
               fun i => (realAffineLaws.shift (b i) ⟨k.val i, k.property i⟩).2⟩

instance realIntervalLaws : IntervalLaws ℝ where
  zero := by change 0 ≤ (0 : ℝ) ∧ (0 : ℝ) ≤ 1; norm_num
  one := by change 0 ≤ (1 : ℝ) ∧ (1 : ℝ) ≤ 1; norm_num
  reverse x := by
    obtain ⟨h0, h1⟩ : 0 ≤ x.val ∧ x.val ≤ 1 := x.property
    change 0 ≤ 1 - x.val ∧ 1 - x.val ≤ 1
    constructor <;> linarith
  start a b := (realBounds a a b).2 ⟨min_le_left _ _, le_max_left _ _⟩
  includePoint seed lo hi := by
    change (if seed < lo then seed else lo) ≤ seed ∧ seed ≤ (if hi < seed then seed else hi)
    constructor <;> split <;> grind
  includeRange {x lo hi} seed h := by
    obtain ⟨hx, hy⟩ : lo ≤ x ∧ x ≤ hi := h
    change (if seed < lo then seed else lo) ≤ x ∧ x ≤ (if hi < seed then seed else hi)
    constructor <;> split <;> grind
  exponential a r x := by
    simpa only [exponential, sub_zero, one_mul] using affineBounds (exp2Bounds r x) 0 a
  cappedExp {a r cap} h := by
    obtain ⟨ha, hcap⟩ := h
    have hm : upper 1 (DelayMath.exp2 r) = max 1 (DelayMath.exp2 r) := by
      change (if (1 : ℝ) < _ then _ else _) = _
      split <;> rename_i h
      · exact (max_eq_right h.le).symm
      · exact (max_eq_left (le_of_not_gt h)).symm
    change a ≤ cap / upper 1 (DelayMath.exp2 r) at hcap
    rw [hm] at hcap
    have hmpos : (0 : ℝ) < max 1 (DelayMath.exp2 r) := lt_of_lt_of_le zero_lt_one (le_max_left ..)
    have top := (le_div_iff₀ hmpos).1 hcap
    have ha0 : 0 ≤ a := ha
    constructor
    · exact ⟨ha, (le_mul_of_one_le_right ha0 (le_max_left ..)).trans top⟩
    · intro k
      have hk := (exp2Bounds r k).2
      simp only [one_mul] at hk
      exact ⟨mul_nonneg (Real.exp_nonneg _) ha0, (mul_le_mul_of_nonneg_right hk ha0).trans
        ((mul_comm _ a) ▸ top)⟩
  zeroed r d s x := by
    have eq (t : ℝ) : zeroedPrepared r d t * s =
        (DelayMath.exp2 (t * r) - 1) * (d⁻¹ * s) := by
      rw [zeroedPrepared, div_eq_mul_inv, mul_assoc]
    rw [eq, eq]
    simpa only [sub_self, zero_mul] using affineBounds (exp2Bounds r x) 1 (d⁻¹ * s)

instance pointwiseDelayMath {n : Nat} {R : Type} [DelayMath R] : DelayMath (Fin n → R) where
  exp2 x i := DelayMath.exp2 (x i)
  floor x i := DelayMath.floor (x i)
  phaseTurns y x i := DelayMath.phaseTurns (y i) (x i)
  decay x i := DelayMath.decay (x i)

instance pointwiseRealIntervalLaws {n : Nat} : IntervalLaws (Fin n → ℝ) where
  zero := fun _ => realIntervalLaws.zero
  one := fun _ => realIntervalLaws.one
  reverse x := fun i => realIntervalLaws.reverse ⟨x.val i, x.property i⟩
  start a b :=
    ⟨fun i => (realIntervalLaws.start (a i) (b i)).1,
      fun i => (realIntervalLaws.start (a i) (b i)).2⟩
  includePoint seed lo hi := ⟨fun i => (realIntervalLaws.includePoint (seed i) (lo i) (hi i)).1,
                               fun i => (realIntervalLaws.includePoint (seed i) (lo i) (hi i)).2⟩
  includeRange {x lo hi} seed h := ⟨fun i => (realIntervalLaws.includeRange (x := x i) (lo := lo i) (hi := hi i)
    (seed i) ⟨h.1 i, h.2 i⟩).1, fun i => (realIntervalLaws.includeRange (x := x i) (lo := lo i) (hi := hi i)
    (seed i) ⟨h.1 i, h.2 i⟩).2⟩
  exponential a r x :=
    ⟨fun i => (realIntervalLaws.exponential (a i) (r i) ⟨x.val i, x.property i⟩).1,
      fun i => (realIntervalLaws.exponential (a i) (r i) ⟨x.val i, x.property i⟩).2⟩
  cappedExp {a r cap} h := by
    have bounds (i : Fin n) := realIntervalLaws.cappedExp (a := a i) (r := r i) (cap := cap i) ⟨h.1 i, h.2 i⟩
    exact ⟨⟨fun i => (bounds i).1.1, fun i => (bounds i).1.2⟩,
      fun k => ⟨fun i => ((bounds i).2 ⟨k.val i, k.property i⟩).1,
                 fun i => ((bounds i).2 ⟨k.val i, k.property i⟩).2⟩⟩
  zeroed r d s x :=
    ⟨fun i => (realIntervalLaws.zeroed (r i) (d i) (s i) ⟨x.val i, x.property i⟩).1,
      fun i => (realIntervalLaws.zeroed (r i) (d i) (s i) ⟨x.val i, x.property i⟩).2⟩

instance realMapping : MappingLaws ℝ where
  pow r k := (realBounds ..).2 (by simpa only [one_mul] using exp2Bounds r k)
  powLeft r k := by
    rw [mul_comm r k.val, realBounds]
    simpa only [one_mul] using exp2Bounds r k
  capped n k := by
    obtain ⟨lo, _⟩ : 0 ≤ k.val ∧ k.val ≤ 1 := k.property
    change 0 ≤ (if k.val * (n : ℝ) < 1 then k.val * n else 1) ∧ (if k.val * (n : ℝ) < 1 then k.val * n else 1) ≤ 1
    split
    · exact ⟨mul_nonneg lo (Nat.cast_nonneg n), (by assumption : k.val * n < 1).le⟩
    · exact ⟨zero_le_one, le_rfl⟩
  zeroedRaw r d k := by
    simpa only [mul_one] using (realIntervalLaws.zeroed r d 1 k)
  select x y a b lo hi ha hb := by
    change InBounds (if x < y then a else b) lo hi
    split <;> assumption
  signedScale s k := by
    obtain ⟨lo, hi⟩ : -1 ≤ k.val ∧ k.val ≤ 1 := k.property
    rw [realBounds]
    rcases le_total 0 s with h | h
    · exact ⟨(min_le_left ..).trans (by simpa using mul_le_mul_of_nonneg_right lo h),
             (by simpa using mul_le_mul_of_nonneg_right hi h : k.val * s ≤ s).trans (le_max_right ..)⟩
    · exact ⟨(min_le_right ..).trans (by simpa using mul_le_mul_of_nonpos_right hi h),
             (by simpa using mul_le_mul_of_nonpos_right lo h : k.val * s ≤ -s).trans (le_max_left ..)⟩

instance {n : Nat} : MappingLaws (Fin n → ℝ) where
  pow r k := ⟨fun i => (realMapping.pow (r i) ⟨k.val i, k.property i⟩).1,
              fun i => (realMapping.pow (r i) ⟨k.val i, k.property i⟩).2⟩
  powLeft r k := ⟨fun i => (realMapping.powLeft (r i) ⟨k.val i, k.property i⟩).1,
                  fun i => (realMapping.powLeft (r i) ⟨k.val i, k.property i⟩).2⟩
  capped n k i := realMapping.capped n ⟨k.val i, k.property i⟩
  zeroedRaw r d k := ⟨fun i => (realMapping.zeroedRaw (r i) (d i) ⟨k.val i, k.property i⟩).1,
                     fun i => (realMapping.zeroedRaw (r i) (d i) ⟨k.val i, k.property i⟩).2⟩
  select x y a b lo hi ha hb := ⟨fun i => (realMapping.select (x i) (y i) (a i) (b i) (lo i) (hi i)
    ⟨ha.1 i, ha.2 i⟩ ⟨hb.1 i, hb.2 i⟩).1, fun i => (realMapping.select (x i) (y i) (a i) (b i) (lo i) (hi i)
    ⟨ha.1 i, ha.2 i⟩ ⟨hb.1 i, hb.2 i⟩).2⟩
  signedScale s k := ⟨fun i => (realMapping.signedScale (s i) ⟨k.val i, k.property i⟩).1,
                     fun i => (realMapping.signedScale (s i) ⟨k.val i, k.property i⟩).2⟩

end SmartGridOne.ParameterCurve

namespace SmartGridOne.Envelope

open ParameterCurve

theorem fixedRanges_real (excitation : Bool) : RangesValid (fixedRanges ℝ excitation) := by
  let r := fixedRanges ℝ excitation
  change RangesValid r
  have holdBound (k : KnobValue ℝ) : InBounds (holdAt r k.val) 0 (holdAt r 1) := by
    have h := zeroed_range r.holdLogBase r.holdDenominator (by norm_num [r, fixedRanges])
      (by norm_num [r, fixedRanges]) k
    exact ⟨mul_nonneg h.1 (by norm_num), mul_le_mul_of_nonneg_right h.2 (by norm_num)⟩
  exact {
    profile := ⟨excitation, rfl⟩
    zero := IntervalLaws.zero
    reverse := IntervalLaws.reverse
    attackMin := IntervalLaws.start _ _
    decayMin := IntervalLaws.start _ _
    holdZero := ⟨le_rfl, (holdBound ⟨1, IntervalLaws.one⟩).1⟩
    attack := IntervalLaws.exponential _ _
    decay := IntervalLaws.exponential _ _
    hold := holdBound }

instance : FixedProfiles ℝ := ⟨fixedRanges_real⟩

instance {n : Nat} : FixedProfiles (Fin n → ℝ) where
  valid excitation := by
    have h := fixedRanges_real excitation
    cases excitation <;> exact {
      profile := ⟨_, rfl⟩
      zero := fun _ => h.zero
      reverse := fun k i => h.reverse ⟨k.val i, k.property i⟩
      attackMin := ⟨fun _ => h.attackMin.1, fun _ => h.attackMin.2⟩
      decayMin := ⟨fun _ => h.decayMin.1, fun _ => h.decayMin.2⟩
      holdZero := ⟨fun _ => h.holdZero.1, fun _ => h.holdZero.2⟩
      attack := fun k => ⟨fun i => (h.attack ⟨k.val i, k.property i⟩).1, fun i => (h.attack ⟨k.val i, k.property i⟩).2⟩
      decay := fun k => ⟨fun i => (h.decay ⟨k.val i, k.property i⟩).1, fun i => (h.decay ⟨k.val i, k.property i⟩).2⟩
      hold := fun k => ⟨fun i => (h.hold ⟨k.val i, k.property i⟩).1, fun i => (h.hold ⟨k.val i, k.property i⟩).2⟩ }

end SmartGridOne.Envelope

namespace SmartGridOne.PolyXFader

open DSP
set_option allowUnsafeReducibility true in
attribute [local reducible] Widening.Wide LaneOps.Scalar

instance {n : Nat} : RampArithmetic (Fin n → ℝ) where
  multiplier x i := by
    have h := x.property.1 i
    change (if _ < (1 : ℝ) then _ else 1) ≤ x.val i at h
    apply le_trans _ h
    split
    · exact mul_nonneg (Real.exp_nonneg _) zero_le_one
    · exact zero_le_one
  ramps := DSP.PolyXFader.boundedRamps_of_nonnegative

end SmartGridOne.PolyXFader

noncomputable local instance : DSP.DelayBuffer.SampleIndex ℝ := ⟨Nat.cast, Nat.floor⟩

instance {n : Nat} : SmartGridOne.Sub.TableArithmetic (Fin n → ℝ) where
  lookup drive shape := DSP.Wavefolder.normalized_lookup_bounds drive.val shape.val drive.property shape.property

namespace SmartGridOne.Reverb

open DSP
set_option allowUnsafeReducibility true in
attribute [local reducible] Widening.Wide LaneOps.Scalar

instance realSmoothing : Smoothing ℝ where
  zero := ⟨le_rfl, zero_le_one⟩
  narrow x := x.property
  blend a x p := by
    have ha : 0 ≤ a.val ∧ a.val ≤ 1 := a.property
    have hx : 0 ≤ x.val ∧ x.val ≤ 1 := x.property
    have hp : 0 ≤ p.val ∧ p.val ≤ 1 := p.property
    change 0 ≤ a.val * x.val + (1 - a.val) * p.val ∧ a.val * x.val + (1 - a.val) * p.val ≤ 1
    exact ⟨add_nonneg (mul_nonneg ha.1 hx.1) (mul_nonneg (sub_nonneg.2 ha.2) hp.1),
      by nlinarith [mul_nonneg ha.1 (sub_nonneg.2 hx.2), mul_nonneg (sub_nonneg.2 ha.2) (sub_nonneg.2 hp.2)]⟩

instance {n : Nat} : Smoothing (Fin n → ℝ) where
  zero := fun _ => realSmoothing.zero
  narrow x := x.property
  blend a x p i := realSmoothing.blend ⟨a.val i, a.property i⟩ ⟨x.val i, x.property i⟩ ⟨p.val i, p.property i⟩

end SmartGridOne.Reverb
