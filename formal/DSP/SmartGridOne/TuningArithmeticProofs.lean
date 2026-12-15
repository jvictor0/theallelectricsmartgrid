import DSP.SmartGridOne.TuningArithmetic
import DSP.SmartGridOne.FixedCurveProofs

namespace SmartGridOne.ParameterCurve

open DSP

private theorem realAllLE (a b : ℝ) : TuningRange.allLE a b ↔ a ≤ b := by
  simp [TuningRange.allLE, IfLess.ifLess, LaneOps.anyDifferent]

private theorem decimalPosReal (m : Nat) (sign : Bool) (e : Nat) (hm : 0 < m) :
    Positive (OfScientific.ofScientific m sign e : ℝ) := by
  apply (TuningRange.allLT_real ..).2
  change 0 < ((OfScientific.ofScientific m sign e : ℚ) : ℝ)
  have hr : 0 < (OfScientific.ofScientific m sign e : ℚ) := by
    rw [Rat.ofScientific_def_eq_if]
    split <;> positivity
  exact_mod_cast hr

private theorem aboveOneReal (m : Nat) (hm : 1 < m) :
    TuningRange.allLT (1 : ℝ) (OfScientific.ofScientific m false 0 : ℝ) := by
  apply (TuningRange.allLT_real ..).2
  change 1 < ((OfScientific.ofScientific m false 0 : ℚ) : ℝ)
  rw [Rat.ofScientific_def_eq_if]
  simpa using (show (1 : ℝ) < (m : ℝ) by exact_mod_cast hm)

private theorem zeroedUnitReal {base : ℝ} (h : TuningRange.allLT 1 base)
    (x : KnobValue ℝ) :
    UnitPhaseBounds.contains (zeroedPrepared (BinaryLog.log2 base) (base - 1) x.val) := by
  have hb := (TuningRange.allLT_real ..).1 h
  have hp : 0 < base := zero_lt_one.trans hb
  have hd : 0 < base - 1 := sub_pos.mpr hb
  have hl : 0 < Real.log 2 := Real.log_pos (by norm_num)
  have hlog : 0 ≤ BinaryLog.log2 base :=
    div_nonneg (Real.log_nonneg hb.le) hl.le
  obtain ⟨lo, hi⟩ := zeroed_range (BinaryLog.log2 base) (base - 1) hlog hd x
  have endpoint : zeroedPrepared (BinaryLog.log2 base) (base - 1) 1 = 1 := by
    change (Real.exp (Real.log 2 * (1 * (Real.log base / Real.log 2))) - 1) / (base - 1) = 1
    rw [one_mul, show Real.log 2 * (Real.log base / Real.log 2) = Real.log base by
      field_simp [ne_of_gt hl], Real.exp_log hp, div_self (ne_of_gt hd)]
  exact ⟨lo, hi.trans_eq endpoint⟩

instance realTuningArithmetic : TuningArithmetic ℝ where
  onePos := by simp [Positive]
  decimalPos := decimalPosReal
  expPos x := (TuningRange.allLT_real ..).2 (Real.exp_pos _)
  mulPos a b := (TuningRange.allLT_real ..).2
    (mul_pos ((TuningRange.allLT_real ..).1 a) ((TuningRange.allLT_real ..).1 b))
  divPos a b := (TuningRange.allLT_real ..).2
    (div_pos ((TuningRange.allLT_real ..).1 a) ((TuningRange.allLT_real ..).1 b))
  minPos {a b} ha hb := by
    change TuningRange.allLT 0 (if b < a then b else a)
    split <;> assumption
  posBetween {x a b} ha hb h := by
    apply (TuningRange.allLT_real ..).2
    have lo := h.1
    change (if b < a then b else a) ≤ x at lo
    split at lo
    · exact ((TuningRange.allLT_real ..).1 hb).trans_le lo
    · exact ((TuningRange.allLT_real ..).1 ha).trans_le lo
  normalized _ := Iff.rfl
  unit x := ⟨(realAllLE ..).2 x.property.1, (realAllLE ..).2 x.property.2⟩
  minCutoff {x} hx := by
    simp only [TuningRange.cutoff, TuningRange.allLT_real]
    change 0 < (if x < 0.499 then x else 0.499) ∧
      (if x < 0.499 then x else 0.499) < 0.5
    have hp := (TuningRange.allLT_real ..).1 hx
    split <;> constructor <;> norm_num at * <;> linarith
  zeroedUnit := zeroedUnitReal
  aboveOne := aboveOneReal

private theorem foldOrFalse {n : Nat} (f : Fin n → Bool) (init : Bool) :
    Fin.foldl n (fun v i => v || f i) init = false ↔ init = false ∧ ∀ i, f i = false := by
  induction n generalizing init with
  | zero => simp
  | succ n ih =>
    rw [Fin.foldl_succ, ih, Bool.or_eq_false_iff]
    exact ⟨fun ⟨⟨h, head⟩, tail⟩ => ⟨h, fun i => Fin.cases head tail i⟩,
      fun ⟨h, all⟩ => ⟨⟨h, all 0⟩, fun i => all i.succ⟩⟩

private theorem pointwiseSame {n : Nat} (a b : Fin n → ℝ) :
    LaneOps.anyDifferent a b = false ↔ ∀ i, LaneOps.anyDifferent (a i) (b i) = false := by
  change Fin.foldl n (fun changed i => changed || LaneOps.anyDifferent (a i) (b i)) false = false ↔ _
  simp only [foldOrFalse, true_and]

private theorem pointwiseAllLT {n : Nat} (a b : Fin n → ℝ) :
    TuningRange.allLT a b ↔ ∀ i, TuningRange.allLT (a i) (b i) :=
  pointwiseSame _ _

private theorem pointwiseAllLE {n : Nat} (a b : Fin n → ℝ) :
    TuningRange.allLE a b ↔ ∀ i, TuningRange.allLE (a i) (b i) := by
  simp only [TuningRange.allLE, pointwiseSame]
  exact ⟨fun ⟨ha, hb, h⟩ i => ⟨ha i, hb i, h i⟩,
    fun h => ⟨fun i => (h i).1, fun i => (h i).2.1, fun i => (h i).2.2⟩⟩

instance pointwiseRealTuningArithmetic {n : Nat} : TuningArithmetic (Fin n → ℝ) where
  onePos := (pointwiseAllLT ..).2 fun _ => realTuningArithmetic.onePos
  decimalPos m sign e hm := (pointwiseAllLT ..).2 fun _ => realTuningArithmetic.decimalPos m sign e hm
  expPos x := (pointwiseAllLT ..).2 fun i => realTuningArithmetic.expPos (x i)
  mulPos ha hb := (pointwiseAllLT ..).2 fun i =>
    realTuningArithmetic.mulPos ((pointwiseAllLT ..).1 ha i) ((pointwiseAllLT ..).1 hb i)
  divPos ha hb := (pointwiseAllLT ..).2 fun i =>
    realTuningArithmetic.divPos ((pointwiseAllLT ..).1 ha i) ((pointwiseAllLT ..).1 hb i)
  minPos ha hb := (pointwiseAllLT ..).2 fun i =>
    realTuningArithmetic.minPos ((pointwiseAllLT ..).1 ha i) ((pointwiseAllLT ..).1 hb i)
  posBetween ha hb h := (pointwiseAllLT ..).2 fun i =>
    realTuningArithmetic.posBetween ((pointwiseAllLT ..).1 ha i) ((pointwiseAllLT ..).1 hb i) ⟨h.1 i, h.2 i⟩
  normalized _ := ⟨fun h => ⟨fun i => (h i).1, fun i => (h i).2⟩, fun h i => ⟨h.1 i, h.2 i⟩⟩
  unit x :=
    ⟨(pointwiseAllLE ..).2 fun i => (realTuningArithmetic.unit ⟨x.val i, x.property i⟩).1,
      (pointwiseAllLE ..).2 fun i => (realTuningArithmetic.unit ⟨x.val i, x.property i⟩).2⟩
  minCutoff hx :=
    ⟨(pointwiseAllLT ..).2 fun i => (realTuningArithmetic.minCutoff ((pointwiseAllLT ..).1 hx i)).1,
      (pointwiseAllLT ..).2 fun i => (realTuningArithmetic.minCutoff ((pointwiseAllLT ..).1 hx i)).2⟩
  zeroedUnit hb x := fun i => realTuningArithmetic.zeroedUnit
    ((pointwiseAllLT ..).1 hb i) ⟨x.val i, x.property i⟩
  aboveOne m hm := (pointwiseAllLT ..).2 fun _ => realTuningArithmetic.aboveOne m hm

end SmartGridOne.ParameterCurve

namespace SmartGridOne.Reverb

open DSP ParameterCurve
set_option allowUnsafeReducibility true in
attribute [local reducible] Widening.Wide LaneOps.Scalar

private theorem widenerFloor (factor : ℝ) (lo : 0.97 ≤ factor)
    (w : ExpRange (1 : ℝ) (BinaryLog.constant factor)) : 0.97 ≤ w.val := by
  have pos : 0 < factor := by linarith
  have logPos : 0 < Real.log 2 := Real.log_pos (by norm_num)
  have endpoint : exponential (1 : ℝ) (BinaryLog.constant factor) 1 = factor := by
    change Real.exp (Real.log 2 * (1 * (Real.log factor / Real.log 2))) * 1 = factor
    rw [one_mul, mul_one, show Real.log 2 * (Real.log factor / Real.log 2) = Real.log factor by
      field_simp [logPos.ne'], Real.exp_log pos]
  have h := w.property.1
  change (if exponential (1 : ℝ) (BinaryLog.constant factor) 1 < 1 then
    exponential 1 (BinaryLog.constant factor) 1 else 1) ≤ w.val at h
  apply le_trans _ h
  rw [endpoint]
  split <;> linarith

private theorem delayFloor (minimum : ℝ) (hm : 0 ≤ minimum) (v : ExpRange minimum 10) :
    minimum ≤ v.val := by
  have bound : minimum ≤ exponential minimum 10 1 := by
    change minimum ≤ Real.exp (Real.log 2 * (1 * 10)) * minimum
    have h : 1 ≤ Real.exp (Real.log 2 * (1 * 10)) := Real.one_le_exp (by positivity)
    simpa using mul_le_mul_of_nonneg_right h hm
  have h : (if exponential minimum 10 1 < minimum then exponential minimum 10 1 else minimum) ≤ v.val :=
    v.property.1
  rwa [if_neg (not_lt_of_ge bound)] at h

private theorem timeAlpha_mem (host : Bool) : 0 ≤ timeAlpha (W := ℝ) host ∧ timeAlpha (W := ℝ) host ≤ 1 := by
  cases host <;> constructor <;>
    unfold timeAlpha <;> simp only [Bool.false_eq_true, ↓reduceIte] <;>
    first
    | apply sub_nonneg.mpr; apply Real.exp_le_one_iff.mpr; apply mul_nonpos_of_nonneg_of_nonpos (Real.log_nonneg (by norm_num)); norm_num
    | apply sub_le_self; exact (Real.exp_pos _).le

instance quadStartupLaws : StartupLaws (Fin 4 → ℝ) where
  alpha host i := by
    cases host
    · exact timeAlpha_mem false
    · exact timeAlpha_mem true
  safe host alpha := by
    constructor
    · apply (ParameterCurve.pointwiseAllLT ..).2
      intro lane
      apply (TuningRange.allLT_real ..).2
      cases host
      · change 0 < (0.0001220703125 : ℝ); norm_num
      · change 0 < (0.00048828125 : ℝ); norm_num
    · intro d offset w
      let c := parameters (R := Fin 4 → ℝ) host alpha
      have hf (i : Fin 4) : c.minimumDelay i ≤ d.val i := by
        apply delayFloor (c.minimumDelay i) _ ⟨d.val i, d.property.1 i, d.property.2 i⟩
        cases host
        · change 0 ≤ (240.0 : ℝ); norm_num
        · change 0 ≤ (60.0 : ℝ); norm_num
      have hw : ∀ i : Fin 4, (0.97 : ℝ) ≤
          (if i.val == 0 then w.first.val else if i.val == 1 then w.second.val else
           if i.val == 2 then w.third.val else w.fourth.val) := by
        intro i
        split
        · exact widenerFloor 0.978615137775 (by norm_num) w.first
        split
        · exact widenerFloor 1.0 (by norm_num) w.second
        split
        · exact widenerFloor 0.986803398875 (by norm_num) w.third
        · exact widenerFloor 0.989701964951 (by norm_num) w.fourth
      apply (ParameterCurve.pointwiseAllLT ..).2
      intro i
      apply (TuningRange.allLT_real ..).2
      let width := if i.val == 0 then w.first.val else if i.val == 1 then w.second.val else
        if i.val == 2 then w.third.val else w.fourth.val
      change 0 < d.val i * width + (offset.val i * 2 - 1) * c.modulationSamples i
      have hwidth : (0.97 : ℝ) ≤ width := hw i
      have hx : 0 ≤ offset.val i := (offset.property i).1
      have hd := hf i
      cases host
      · change (240.0 : ℝ) ≤ d.val i at hd
        change 0 < d.val i * width + (offset.val i * 2 - 1) * 200.0
        nlinarith [mul_nonneg (sub_nonneg.mpr hd) (sub_nonneg.mpr hwidth)]
      · change (60.0 : ℝ) ≤ d.val i at hd
        change 0 < d.val i * width + (offset.val i * 2 - 1) * 50.0
        nlinarith [mul_nonneg (sub_nonneg.mpr hd) (sub_nonneg.mpr hwidth)]

end SmartGridOne.Reverb
