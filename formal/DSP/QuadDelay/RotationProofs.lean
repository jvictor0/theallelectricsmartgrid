import DSP.QuadDelay
import Mathlib.Tactic.Linarith

namespace DSP.QuadDelay

open Codegen.Index

private abbrev Finite64 (x : Float) := x.isFinite = true
private abbrev Finite32 (x : Float32) := x.isFinite = true

private def Unit64 (read : Float → ℝ) (x : Float) : Prop :=
  Finite64 x ∧ 0 ≤ read x ∧ read x ≤ 1

private def Unit32 (read : Float32 → ℝ) (x : Float32) : Prop :=
  Finite32 x ∧ 0 ≤ read x ∧ read x ≤ 1

/-- The native operations used by the rotation proof. The binary64 operations
share a rounding interpretation, including the single rounding of FMA.
Subtraction near one uses Sterbenz's lemma. Multiplying a binary32 phase by
four is exact in this range, including for subnormals. -/
structure RotationArithmetic where
  read64 : Float → ℝ
  read32 : Float32 → ℝ
  round64 : ℝ → ℝ
  roundMonotone : Monotone round64
  roundZero : round64 0 = 0
  roundOne : round64 1 = 1
  roundOfFinite : ∀ x, Finite64 x → round64 (read64 x) = read64 x
  zero64 : Finite64 0 ∧ read64 0 = 0
  zero32 : Finite32 0 ∧ read32 0 = 0
  oneLiteral : (1.0 : Float) = 1
  quarter64 : Finite64 0.25 ∧ read64 0.25 = 1 / 4
  smallNat64 : ∀ n : Nat, n < 5 → Finite64 (Float.ofNat n) ∧ read64 (Float.ofNat n) = n
  subFromOne64 : ∀ x, Unit64 read64 x →
    Finite64 (1 - x) ∧ read64 (1 - x) = round64 (1 - read64 x)
  exactSubFromOne64 : ∀ x, Unit64 read64 x → 1 / 2 ≤ read64 x →
    round64 (1 - read64 x) = 1 - read64 x
  mul64 : ∀ x y, Finite64 x → Finite64 y → 0 ≤ read64 x * read64 y → read64 x * read64 y ≤ 1 →
    Finite64 (x * y) ∧ read64 (x * y) = round64 (read64 x * read64 y)
  fma64 : ∀ a x c, Unit64 read64 a → Unit64 read64 x → Unit64 read64 c →
    Finite64 (FMA.fma a x c) ∧ read64 (FMA.fma a x c) = round64 (read64 a * read64 x + read64 c)
  narrowUnit : ∀ x, Unit64 read64 x → Unit32 read32 x.toFloat32
  scale32Four : ∀ x, Unit32 read32 x → Finite32 (x * 4) ∧ read32 (x * 4) = 4 * read32 x
  widen32 : ∀ x, Finite32 x → Finite64 x.toFloat ∧ read64 x.toFloat = read32 x
  truncate64 : ∀ x, Finite64 x → 0 ≤ read64 x → read64 x ≤ 4 →
    x.toInt64.toInt = ⌊read64 x⌋

/-- The two represented blend coefficients sum to one in real arithmetic. -/
structure RotationAlphaValid (laws : RotationArithmetic) (alpha : Float) : Prop where
  weight : Unit64 laws.read64 alpha
  complement : Unit64 laws.read64 (1 - alpha)
  sum : laws.read64 alpha + laws.read64 (1 - alpha) = 1

structure RotationFilter.Valid (laws : RotationArithmetic) (state : RotationFilter) : Prop where
  alpha : RotationAlphaValid laws state.alpha
  phases : ∀ lane, Unit64 laws.read64 (state.phases.get lane)

def FilterCertified (state : RotationFilter) : Prop :=
  ∃ laws : RotationArithmetic, RotationFilter.Valid laws state

/-- The constructor computes the weight with one minus a native exp2 result.
Only this startup operation needs a numerical bound from the native library. -/
def RotationSmoothingInputValid (laws : RotationArithmetic) (ratio : Float) : Prop :=
  let decay := DelayMath.exp2Float (-((1.0 / (48000.0 * ratio)) * 6.283185307179586476925286766559) *
    1.4426950408889634)
  Unit64 laws.read64 decay ∧ 1 / 2 ≤ laws.read64 decay

theorem rotationSmoothing_alphaValid (laws : RotationArithmetic) (ratio : Float)
    (startup : RotationSmoothingInputValid laws ratio) :
    RotationAlphaValid laws (rotationSmoothing ⟨ratio⟩).alpha := by
  unfold RotationSmoothingInputValid at startup
  rw [rotationSmoothing_alpha]
  generalize DelayMath.exp2Float _ = decay at startup ⊢
  rw [laws.oneLiteral]
  have hs := laws.subFromOne64 decay startup.1
  have exactSub := hs.2.trans (laws.exactSubFromOne64 decay startup.1 startup.2)
  have hd := startup.1
  rcases hd with ⟨finite, lower, upper⟩
  have weight : Unit64 laws.read64 (1 - decay) := ⟨hs.1, by rw [exactSub]; linarith, by rw [exactSub]; linarith⟩
  have complement := laws.subFromOne64 _ weight
  have recovered : laws.read64 (1 - (1 - decay)) = laws.read64 decay := by
    rw [complement.2, exactSub]
    convert laws.roundOfFinite decay finite using 2
    ring
  exact ⟨weight, ⟨complement.1, by rw [recovered]; exact lower, by rw [recovered]; exact upper⟩,
    by rw [exactSub, recovered]; ring⟩

private theorem get_ofFn {α : Type} (f : Fin 4 → α) (i : Fin 4) :
    (Vector.ofFn f).get i = f i := Vector.getElem_ofFn i.isLt

private theorem roundUnit (laws : RotationArithmetic) (r : ℝ) (lower : 0 ≤ r) (upper : r ≤ 1) :
    0 ≤ laws.round64 r ∧ laws.round64 r ≤ 1 := by
  constructor
  · rw [← laws.roundZero]
    exact laws.roundMonotone lower
  · rw [← laws.roundOne]
    exact laws.roundMonotone upper

private theorem quarterTurn_unit (laws : RotationArithmetic) (choice : Fin 5) :
    Unit64 laws.read64 (Float.ofNat choice.val * 0.25) := by
  have hn := laws.smallNat64 choice.val choice.isLt
  have lower : (0 : ℝ) ≤ choice.val := Nat.cast_nonneg _
  have upper : (choice.val : ℝ) ≤ 4 := by
    exact_mod_cast (show choice.val ≤ 4 by omega)
  have hlo : 0 ≤ laws.read64 (Float.ofNat choice.val) * laws.read64 0.25 := by
    rw [hn.2, laws.quarter64.2]
    linarith
  have hhi : laws.read64 (Float.ofNat choice.val) * laws.read64 0.25 ≤ 1 := by
    rw [hn.2, laws.quarter64.2]
    linarith
  have hm := laws.mul64 _ _ hn.1 laws.quarter64.1 hlo hhi
  have hr := roundUnit laws _ hlo hhi
  exact ⟨hm.1, hm.2 ▸ hr.1, hm.2 ▸ hr.2⟩

private theorem blend_unit (laws : RotationArithmetic) (alpha target prior : Float)
    (ha : RotationAlphaValid laws alpha) (ht : Unit64 laws.read64 target)
    (hp : Unit64 laws.read64 prior) :
    Unit64 laws.read64 (OnePoleZOHLowPass.onePoleStep alpha target prior) := by
  rcases ha.weight with ⟨_, alo, _⟩
  rcases ha.complement with ⟨cf, clo, chi⟩
  rcases ht with ⟨tf, tlo, thi⟩
  rcases hp with ⟨pf, plo, phi⟩
  have hprodLo := mul_nonneg clo plo
  have hprodHi : laws.read64 (1 - alpha) * laws.read64 prior ≤ laws.read64 (1 - alpha) := by
    simpa only [mul_one] using mul_le_mul_of_nonneg_left phi clo
  have hm := laws.mul64 (1 - alpha) prior cf pf hprodLo (hprodHi.trans chi)
  have hrlo : 0 ≤ laws.read64 ((1 - alpha) * prior) := by
    rw [hm.2, ← laws.roundZero]
    exact laws.roundMonotone hprodLo
  have hrhi : laws.read64 ((1 - alpha) * prior) ≤ laws.read64 (1 - alpha) := by
    rw [hm.2]
    exact (laws.roundMonotone hprodHi).trans_eq (laws.roundOfFinite (1 - alpha) cf)
  have hf := laws.fma64 alpha target ((1 - alpha) * prior) ha.weight ⟨tf, tlo, thi⟩
    ⟨hm.1, hrlo, hrhi.trans chi⟩
  have hlo := add_nonneg (mul_nonneg alo tlo) hrlo
  have hterm : laws.read64 alpha * laws.read64 target ≤ laws.read64 alpha := by
    simpa only [mul_one] using mul_le_mul_of_nonneg_left thi alo
  have hhi := (add_le_add hterm hrhi).trans_eq ha.sum
  have hr := roundUnit laws _ hlo hhi
  rw [OnePoleZOHLowPass.onePoleStep_eq]
  refine ⟨hf.1, ?_, ?_⟩ <;> rw [hf.2]
  · exact hr.1
  · exact hr.2

private theorem angle_fits (laws : RotationArithmetic) (x : Float32) (hx : Unit32 laws.read32 x) :
    FloatFits ((x * 4 : Float32).toFloat) := by
  have timesFour := laws.scale32Four x hx
  have widened := laws.widen32 _ timesFour.1
  have lower : 0 ≤ laws.read64 ((x * 4 : Float32).toFloat) := by
    rw [widened.2, timesFour.2]
    exact mul_nonneg (by norm_num) hx.2.1
  have upper : laws.read64 ((x * 4 : Float32).toFloat) ≤ 4 := by
    rw [widened.2, timesFour.2]
    linarith [hx.2.2]
  have cast := laws.truncate64 _ widened.1 lower upper
  have castLower := Int.floor_nonneg.mpr lower
  have castUpper : ⌊laws.read64 ((x * 4 : Float32).toFloat)⌋ ≤ 4 := by
    have floorLe := (Int.floor_le _).trans upper
    exact_mod_cast floorLe
  exact ⟨widened.1, by omega, by omega⟩

theorem rotationFilter_zero (laws : RotationArithmetic) (alpha : Float) (started : RotationAlphaValid laws alpha) :
    RotationFilter.Valid laws ⟨alpha, Vector.ofFn fun _ => 0⟩ := by
  refine ⟨started, fun i => ?_⟩
  rw [get_ofFn]
  exact ⟨laws.zero64.1, by rw [laws.zero64.2], by rw [laws.zero64.2]; norm_num⟩

theorem rotationFits_zero (laws : RotationArithmetic) :
    RotationFits (Vector.ofFn fun _ => 0) := by
  rw [rotationFits_iff]
  intro i
  rw [get_ofFn]
  exact angle_fits laws 0 ⟨laws.zero32.1, by rw [laws.zero32.2], by rw [laws.zero32.2]; norm_num⟩

theorem mapKnobsWithScales_rotation {R : Type} [DelayMath R] [LaneOps R]
    [OfNat R 1] [OfNat R 3] [OfNat R 8] [OfNat R 10] [OfNat R 11] [OfNat R 19]
    [OfScientific R] [Sub R] [Mul R] [Div R] [IfLess R]
    (laws : RotationArithmetic) (input : Knobs R) (scales : MappingScales R)
    (old : RotationFilter) (hold : RotationFilter.Valid laws old) :
    let result := (mapKnobsWithScales input scales).run old
    RotationFilter.Valid laws result.2 ∧ RotationFits result.1.rotation := by
  dsimp only
  have run := mapKnobsWithScales_rotation_run input scales old
  rw [run.1, run.2, rotationFits_iff]
  have step (i : Fin 4) := blend_unit laws old.alpha _ _ hold.alpha
    (quarterTurn_unit laws (input.rotateSwitch.get i)) (hold.phases i)
  constructor
  · refine ⟨hold.alpha, fun i => ?_⟩
    simpa only [get_ofFn] using step i
  · intro i
    rw [get_ofFn, get_ofFn]
    exact angle_fits laws _ (laws.narrowUnit _ (step i))

end DSP.QuadDelay
