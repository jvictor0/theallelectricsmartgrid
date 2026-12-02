import Mathlib.Analysis.SpecialFunctions.Integrals.Basic

namespace DSP.AHD.SegmentError

open MeasureTheory

noncomputable section

/-- A monotone partition of a phase interval with a bound on every sample
step. A reverse pass is stored in increasing phase order and uses the left
endpoint, which is the sample it arrived at. -/
inductive Grid (mesh : ℝ) : ℝ → ℝ → Type where
  | nil (phase : ℝ) : Grid mesh phase phase
  | cons {a b c : ℝ} (ordered : a ≤ b) (step : b - a ≤ mesh)
      (rest : Grid mesh b c) : Grid mesh a c

theorem Grid.ordered {h a b : ℝ} (grid : Grid h a b) : a ≤ b := by
  induction grid with
  | nil => exact le_rfl
  | cons ordered _ _ ih => exact ordered.trans ih

def rectangle (rate : ℝ → ℝ) (right : Bool) (a b : ℝ) : ℝ :=
  (b - a) * rate (if right then b else a)

def Grid.progress {h a b : ℝ} (grid : Grid h a b) (rate : ℝ → ℝ) (right : Bool) : ℝ :=
  match grid with
  | .nil _ => 0
  | .cons (a := a) (b := b) _ _ rest => rectangle rate right a b + rest.progress rate right

private theorem interval_subset {a b c d : ℝ} (ab : a ≤ b) (cd : c ≤ d)
    (ac : a ≤ c) (db : d ≤ b) : Set.uIcc c d ⊆ Set.uIcc a b := by
  rw [Set.uIcc_of_le ab, Set.uIcc_of_le cd]
  exact Set.Icc_subset_Icc ac db

private theorem rectangle_sub_integral {rate : ℝ → ℝ} {a b : ℝ}
    (integrable : IntervalIntegrable rate volume a b) (right : Bool) :
    rectangle rate right a b - (∫ t in a..b, rate t) =
      ∫ t in a..b, (rate (if right then b else a) - rate t) := by
  rw [intervalIntegral.integral_sub intervalIntegrable_const integrable,
    intervalIntegral.integral_const, smul_eq_mul, rectangle]

/-- Add a local quadrature error budget over the cells of a partition. -/
private theorem Grid.error_le {h a b : ℝ} (grid : Grid h a b) (rate budget : ℝ → ℝ)
    (right : Bool) (integrable : IntervalIntegrable rate volume a b)
    (budgetInt : IntervalIntegrable budget volume a b)
    (cell : ∀ x y, a ≤ x → x ≤ y → y ≤ b → y - x ≤ h →
      |rectangle rate right x y - ∫ t in x..y, rate t| ≤ ∫ t in x..y, budget t) :
    |grid.progress rate right - ∫ t in a..b, rate t| ≤ ∫ t in a..b, budget t := by
  induction grid with
  | nil => simp [Grid.progress]
  | @cons a mid b left size rest ih =>
    have endOrder := rest.ordered
    have fullOrder := left.trans endOrder
    have subLeft := interval_subset fullOrder left le_rfl endOrder
    have subRight := interval_subset fullOrder endOrder left le_rfl
    have localError := cell a mid le_rfl left endOrder size
    have restError := ih (integrable.mono_set subRight) (budgetInt.mono_set subRight)
      (fun x y lo sorted hi small => cell x y (left.trans lo) sorted hi small)
    rw [Grid.progress,
      ← intervalIntegral.integral_add_adjacent_intervals
        (integrable.mono_set subLeft) (integrable.mono_set subRight),
      ← intervalIntegral.integral_add_adjacent_intervals
        (budgetInt.mono_set subLeft) (budgetInt.mono_set subRight)]
    rw [show rectangle rate right a mid + rest.progress rate right -
        ((∫ t in a..mid, rate t) + ∫ t in mid..b, rate t) =
        (rectangle rate right a mid - ∫ t in a..mid, rate t) +
        (rest.progress rate right - ∫ t in mid..b, rate t) by ring]
    exact (abs_add_le _ _).trans (add_le_add localError restError)

private theorem rectangle_error_lipschitz {rate : ℝ → ℝ} {a b : ℝ} {L : NNReal}
    (ab : a ≤ b) (lip : LipschitzOnWith L rate (Set.Icc a b)) (right : Bool) :
    |rectangle rate right a b - ∫ t in a..b, rate t| ≤ (L : ℝ) * (b - a)^2 / 2 := by
  rw [rectangle_sub_integral (lip.continuousOn.intervalIntegrable_of_Icc ab)]
  cases right
  · have bound := intervalIntegral.norm_integral_le_of_norm_le (μ := volume) ab
      (f := fun t => rate a - rate t) (g := fun t => (L : ℝ) * (t - a))
      (Filter.Eventually.of_forall fun t ht => by
          have near := lip.dist_le_mul a ⟨le_rfl, ab⟩ t ⟨ht.1.le, ht.2⟩
          simpa [Real.dist_eq, Real.norm_eq_abs, abs_of_nonpos (sub_nonpos.mpr ht.1.le),
            neg_sub] using near)
      ((continuous_const.mul (continuous_id.sub continuous_const)).intervalIntegrable a b)
    rw [intervalIntegral.integral_const_mul,
      intervalIntegral.integral_sub (f := fun t : ℝ => t) (g := fun _ => a)
        (continuous_id.intervalIntegrable a b) intervalIntegrable_const,
      integral_id, intervalIntegral.integral_const, smul_eq_mul] at bound
    simpa [Real.norm_eq_abs, show (L : ℝ) * ((b^2 - a^2) / 2 - (b - a) * a) =
      (L : ℝ) * (b - a)^2 / 2 by ring] using bound
  · have bound := intervalIntegral.norm_integral_le_of_norm_le (μ := volume) ab
      (f := fun t => rate b - rate t) (g := fun t => (L : ℝ) * (b - t))
      (Filter.Eventually.of_forall fun t ht => by
          have near := lip.dist_le_mul b ⟨ab, le_rfl⟩ t ⟨ht.1.le, ht.2⟩
          simpa [Real.dist_eq, Real.norm_eq_abs, abs_of_nonneg (sub_nonneg.mpr ht.2)] using near)
      ((continuous_const.mul (continuous_const.sub continuous_id)).intervalIntegrable a b)
    rw [intervalIntegral.integral_const_mul,
      intervalIntegral.integral_sub (f := fun _ => b) (g := fun t : ℝ => t)
        intervalIntegrable_const (continuous_id.intervalIntegrable a b),
      integral_id, intervalIntegral.integral_const, smul_eq_mul] at bound
    simpa [Real.norm_eq_abs, show (L : ℝ) * ((b - a) * b - (b^2 - a^2) / 2) =
      (L : ℝ) * (b - a)^2 / 2 by ring] using bound

theorem Grid.error_lipschitz {h a b : ℝ} (grid : Grid h a b) {rate : ℝ → ℝ} {L : NNReal}
    (lip : LipschitzOnWith L rate (Set.Icc a b)) (right : Bool) :
    |grid.progress rate right - ∫ t in a..b, rate t| ≤ (L : ℝ) * h * (b - a) / 2 := by
  have bound := grid.error_le rate (fun _ => (L : ℝ) * h / 2) right
    (lip.continuousOn.intervalIntegrable_of_Icc grid.ordered) intervalIntegrable_const
    (fun x y lo sorted hi small => by
      rw [intervalIntegral.integral_const, smul_eq_mul]
      have localError := rectangle_error_lipschitz sorted (lip.mono (Set.Icc_subset_Icc lo hi)) right
      apply localError.trans
      have scaled := mul_le_mul_of_nonneg_left small
        (mul_nonneg L.coe_nonneg (sub_nonneg.mpr sorted))
      nlinarith)
  rw [intervalIntegral.integral_const, smul_eq_mul] at bound
  simpa only [show (b - a) * ((L : ℝ) * h / 2) = (L : ℝ) * h * (b - a) / 2 by ring] using bound

private theorem difference_le {a b u v i B₁ B₂ : ℝ}
    (first : |u - i| ≤ B₁) (second : |v - i| ≤ B₂) :
    |(a + u) - (b + v)| ≤ |a - b| + (B₁ + B₂) := by
  rw [show a + u - (b + v) = (a - b) + ((u - i) + -(v - i)) by ring]
  have inner := abs_add_le (u - i) (-(v - i))
  rw [abs_neg] at inner
  exact (abs_add_le _ _).trans (add_le_add le_rfl (inner.trans (add_le_add first second)))

/-- Difference in stage progress after the same monotone phase segment on two
sample grids. Either endpoint can be selected independently on each grid. -/
theorem segment_lipschitz {h₁ h₂ a b : ℝ} (g₁ : Grid h₁ a b) (g₂ : Grid h₂ a b)
    {rate : ℝ → ℝ} {L : NNReal} (lip : LipschitzOnWith L rate (Set.Icc a b))
    (right₁ right₂ : Bool) (start₁ start₂ : ℝ) :
    |(start₁ + g₁.progress rate right₁) - (start₂ + g₂.progress rate right₂)| ≤
      |start₁ - start₂| + (L : ℝ) * (h₁ + h₂) * (b - a) / 2 := by
  have bound := difference_le (a := start₁) (b := start₂)
    (g₁.error_lipschitz lip right₁) (g₂.error_lipschitz lip right₂)
  convert bound using 1
  ring

/-- The sampled representative of a one-dimensional Sobolev function.
The primitive identity specifies its actual point values. -/
def HasIntegralDerivative (rate derivative : ℝ → ℝ) (a b : ℝ) : Prop :=
  ∀ x y, a ≤ x → x ≤ y → y ≤ b → rate y - rate x = ∫ t in x..y, derivative t

private theorem rectangle_error_derivative {rate derivative : ℝ → ℝ} {a b : ℝ}
    (ab : a ≤ b) (rateInt : IntervalIntegrable rate volume a b)
    (derivativeInt : IntervalIntegrable derivative volume a b)
    (primitive : HasIntegralDerivative rate derivative a b) (right : Bool) :
    |rectangle rate right a b - ∫ t in a..b, rate t| ≤
      (b - a) * ∫ t in a..b, |derivative t| := by
  have pointBound (x y : ℝ) (lo : a ≤ x) (xy : x ≤ y) (hi : y ≤ b) :
      |rate y - rate x| ≤ ∫ t in a..b, |derivative t| := by
    rw [primitive x y lo xy hi]
    have localBound := intervalIntegral.norm_integral_le_integral_norm (μ := volume) xy
      (f := derivative)
    have monotone := intervalIntegral.integral_mono_interval lo xy hi
      (by exact Filter.Eventually.of_forall (fun t => abs_nonneg (derivative t)))
      derivativeInt.abs
    exact (by simpa only [Real.norm_eq_abs] using localBound :
      |∫ t in x..y, derivative t| ≤ ∫ t in x..y, |derivative t|).trans monotone
  rw [rectangle_sub_integral rateInt]
  have bound := intervalIntegral.norm_integral_le_of_norm_le_const
    (a := a) (b := b) (f := fun t => rate (if right then b else a) - rate t)
    (C := ∫ t in a..b, |derivative t|) (by
      intro t ht
      rw [Set.uIoc_of_le ab] at ht
      rw [Real.norm_eq_abs]
      cases right
      · simpa only [Bool.false_eq_true, if_false, abs_sub_comm] using pointBound a t le_rfl ht.1.le ht.2
      · simpa using pointBound t b ht.1.le ht.2 le_rfl)
  simpa only [Real.norm_eq_abs, abs_of_nonneg (sub_nonneg.mpr ab), mul_comm] using bound

theorem Grid.error_integral_derivative {h a b : ℝ} (grid : Grid h a b) {rate derivative : ℝ → ℝ}
    (rateInt : IntervalIntegrable rate volume a b)
    (derivativeInt : IntervalIntegrable derivative volume a b)
    (primitive : HasIntegralDerivative rate derivative a b) (right : Bool) :
    |grid.progress rate right - ∫ t in a..b, rate t| ≤ h * ∫ t in a..b, |derivative t| := by
  rw [← intervalIntegral.integral_const_mul]
  apply grid.error_le rate (fun t => h * |derivative t|) right rateInt (derivativeInt.abs.const_mul h)
  intro x y lo xy hi small
  have sub := interval_subset grid.ordered xy lo hi
  have localBound := rectangle_error_derivative xy (rateInt.mono_set sub)
    (derivativeInt.mono_set sub)
    (fun p q xp pq qy => primitive p q (lo.trans xp) pq (qy.trans hi)) right
  rw [intervalIntegral.integral_const_mul]
  exact localBound.trans (mul_le_mul_of_nonneg_right small
    (intervalIntegral.integral_nonneg xy (fun t _ => abs_nonneg (derivative t))))

private theorem integral_abs_le_sqrt_energy {a b : ℝ} (ab : a ≤ b) {v : ℝ → ℝ}
    (vInt : IntervalIntegrable v volume a b)
    (squareInt : IntervalIntegrable (fun t => v t ^ 2) volume a b) :
    (∫ t in a..b, |v t|) ≤ Real.sqrt (b - a) * Real.sqrt (∫ t in a..b, v t ^ 2) := by
  rcases ab.eq_or_lt with rfl | ordered
  · simp
  let length := b - a
  let area := ∫ t in a..b, |v t|
  let energy := ∫ t in a..b, v t ^ 2
  have lengthPos : 0 < length := sub_pos.mpr ordered
  have square : 0 ≤ ∫ t in a..b, (length * |v t| - area)^2 :=
    intervalIntegral.integral_nonneg ordered.le (fun t _ => sq_nonneg _)
  have expand : (∫ t in a..b, (length * |v t| - area)^2) =
      length * (length * energy - area^2) := by
    calc
      _ = ∫ t in a..b, (length^2 * v t^2 - (2 * length * area) * |v t|) + area^2 := by
        apply intervalIntegral.integral_congr
        intro t _
        change (length * |v t| - area)^2 = (length^2 * v t^2 - (2 * length * area) * |v t|) + area^2
        rw [sub_sq, mul_pow, sq_abs]
        ring
      _ = _ := by
        rw [intervalIntegral.integral_add
          ((squareInt.const_mul (length^2)).sub (vInt.abs.const_mul (2 * length * area)))
          intervalIntegrable_const,
          intervalIntegral.integral_sub (squareInt.const_mul (length^2))
            (vInt.abs.const_mul (2 * length * area)),
          intervalIntegral.integral_const_mul, intervalIntegral.integral_const_mul,
          intervalIntegral.integral_const, smul_eq_mul]
        change length^2 * energy - 2 * length * area * area + length * area^2 = _
        ring
  rw [expand] at square
  have energyBound : area^2 ≤ length * energy := by
    by_contra! bad
    exact (not_lt_of_ge square) (mul_neg_of_pos_of_neg lengthPos (sub_neg.mpr bad))
  change area ≤ Real.sqrt length * Real.sqrt energy
  rw [← Real.sqrt_mul lengthPos.le]
  exact Real.le_sqrt_of_sq_le energyBound

theorem Grid.error_sobolev {h a b : ℝ} (grid : Grid h a b) (mesh : 0 ≤ h)
    {rate derivative : ℝ → ℝ} (continuous : ContinuousOn rate (Set.Icc a b))
    (derivativeInt : IntervalIntegrable derivative volume a b)
    (squareInt : IntervalIntegrable (fun t => derivative t ^ 2) volume a b)
    (primitive : HasIntegralDerivative rate derivative a b) (right : Bool) :
    |grid.progress rate right - ∫ t in a..b, rate t| ≤ h * Real.sqrt (b - a) *
      Real.sqrt (∫ t in a..b, derivative t ^ 2) := by
  have rateInt := continuous.intervalIntegrable_of_Icc (μ := volume) grid.ordered
  have bound := grid.error_integral_derivative rateInt derivativeInt primitive right
  rw [mul_assoc]
  exact bound.trans (mul_le_mul_of_nonneg_left
    (integral_abs_le_sqrt_energy grid.ordered derivativeInt squareInt) mesh)

/-- The Sobolev bound uses phase RMS derivative energy instead of a pointwise
slope bound. It keeps first-order convergence in the maximum sample step. -/
theorem segment_sobolev {h₁ h₂ a b : ℝ} (g₁ : Grid h₁ a b) (g₂ : Grid h₂ a b)
    (mesh₁ : 0 ≤ h₁) (mesh₂ : 0 ≤ h₂) {rate derivative : ℝ → ℝ}
    (continuous : ContinuousOn rate (Set.Icc a b))
    (derivativeInt : IntervalIntegrable derivative volume a b)
    (squareInt : IntervalIntegrable (fun t => derivative t ^ 2) volume a b)
    (primitive : HasIntegralDerivative rate derivative a b)
    (right₁ right₂ : Bool) (start₁ start₂ : ℝ) :
    |(start₁ + g₁.progress rate right₁) - (start₂ + g₂.progress rate right₂)| ≤
      |start₁ - start₂| + (h₁ + h₂) * Real.sqrt (b - a) *
        Real.sqrt (∫ t in a..b, derivative t ^ 2) := by
  have rateInt := continuous.intervalIntegrable_of_Icc (μ := volume) g₁.ordered
  have bound := difference_le (a := start₁) (b := start₂)
    (g₁.error_integral_derivative rateInt derivativeInt primitive right₁)
    (g₂.error_integral_derivative rateInt derivativeInt primitive right₂)
  refine bound.trans (add_le_add le_rfl ?_)
  rw [← add_mul, mul_assoc]
  exact mul_le_mul_of_nonneg_left
    (integral_abs_le_sqrt_energy g₁.ordered derivativeInt squareInt) (add_nonneg mesh₁ mesh₂)

/-- Pointwise oscillation bound, which also accepts a fractional Hölder
modulus. The interval may be shorter than a modulator period. -/
def HasModulus (rate modulus : ℝ → ℝ) (a b : ℝ) : Prop :=
  ∀ x ∈ Set.Icc a b, ∀ y ∈ Set.Icc a b, |rate x - rate y| ≤ modulus |x - y|

theorem hasModulus_lipschitz {rate : ℝ → ℝ} {a b : ℝ} {L : NNReal}
    (lip : LipschitzOnWith L rate (Set.Icc a b)) : HasModulus rate (fun t => L * t) a b := by
  intro x hx y hy
  simpa only [Real.dist_eq] using lip.dist_le_mul x hx y hy

/-- An absolutely continuous representative with square-integrable phase
derivative has a square-root modulus controlled by its derivative energy. -/
theorem hasModulus_sobolev {rate derivative : ℝ → ℝ} {a b : ℝ}
    (derivativeInt : IntervalIntegrable derivative volume a b)
    (squareInt : IntervalIntegrable (fun t => derivative t ^ 2) volume a b)
    (primitive : HasIntegralDerivative rate derivative a b) :
    HasModulus rate (fun t => Real.sqrt t * Real.sqrt (∫ q in a..b, derivative q ^ 2)) a b := by
  have ordered (x y : ℝ) (hx : x ∈ Set.Icc a b) (hy : y ∈ Set.Icc a b) (xy : x ≤ y) :
      |rate y - rate x| ≤ Real.sqrt |y - x| * Real.sqrt (∫ q in a..b, derivative q ^ 2) := by
    have sub := interval_subset (hx.1.trans hx.2) xy hx.1 hy.2
    have localEnergy := intervalIntegral.integral_mono_interval hx.1 xy hy.2
      (Filter.Eventually.of_forall (fun t => sq_nonneg (derivative t))) squareInt
    rw [primitive x y hx.1 xy hy.2, abs_of_nonneg (sub_nonneg.mpr xy)]
    have normBound := intervalIntegral.norm_integral_le_integral_norm (μ := volume) xy (f := derivative)
    have bound := integral_abs_le_sqrt_energy xy (derivativeInt.mono_set sub) (squareInt.mono_set sub)
    exact ((by simpa only [Real.norm_eq_abs] using normBound :
      |∫ t in x..y, derivative t| ≤ ∫ t in x..y, |derivative t|).trans bound).trans
        (mul_le_mul_of_nonneg_left (Real.sqrt_le_sqrt localEnergy) (Real.sqrt_nonneg _))
  intro x hx y hy
  rcases le_total x y with xy | yx
  · simpa only [abs_sub_comm x y, abs_sub_comm (rate x) (rate y)] using ordered x y hx hy xy
  · exact ordered y x hy hx yx

theorem Grid.error_modulus {h a b : ℝ} (grid : Grid h a b) {rate modulus : ℝ → ℝ}
    (continuous : ContinuousOn rate (Set.Icc a b))
    (monotone : MonotoneOn modulus (Set.Ici 0))
    (oscillation : HasModulus rate modulus a b) (right : Bool) :
    |grid.progress rate right - ∫ t in a..b, rate t| ≤ (b - a) * modulus h := by
  rw [← smul_eq_mul, ← intervalIntegral.integral_const]
  have rateInt := continuous.intervalIntegrable_of_Icc (μ := volume) grid.ordered
  apply grid.error_le rate (fun _ => modulus h) right rateInt intervalIntegrable_const
  intro x y lo xy hi small
  rw [rectangle_sub_integral (rateInt.mono_set (interval_subset grid.ordered xy lo hi)),
    intervalIntegral.integral_const, smul_eq_mul]
  let endpoint := if right then y else x
  have inCell : endpoint ∈ Set.Icc x y := by
    cases right
    · exact ⟨le_rfl, xy⟩
    · exact ⟨xy, le_rfl⟩
  have nonnegative := (sub_nonneg.mpr xy).trans small
  have bound := intervalIntegral.norm_integral_le_of_norm_le_const
    (a := x) (b := y) (f := fun t => rate endpoint - rate t) (C := modulus h) (by
      intro t ht
      rw [Set.uIoc_of_le xy] at ht
      have close : |endpoint - t| ≤ h := abs_le.mpr (by constructor <;> linarith [inCell.1, inCell.2, ht.1, ht.2])
      rw [Real.norm_eq_abs]
      exact (oscillation endpoint ⟨lo.trans inCell.1, inCell.2.trans hi⟩
        t ⟨lo.trans ht.1.le, ht.2.trans hi⟩).trans
          (monotone (Set.mem_Ici.mpr (abs_nonneg _)) (Set.mem_Ici.mpr nonnegative) close))
  simpa only [endpoint, Real.norm_eq_abs, abs_of_nonneg (sub_nonneg.mpr xy), mul_comm] using bound

theorem segment_modulus {h₁ h₂ a b : ℝ} (g₁ : Grid h₁ a b) (g₂ : Grid h₂ a b)
    {rate modulus : ℝ → ℝ} (continuous : ContinuousOn rate (Set.Icc a b))
    (monotone : MonotoneOn modulus (Set.Ici 0))
    (oscillation : HasModulus rate modulus a b) (right₁ right₂ : Bool) (start₁ start₂ : ℝ) :
    |(start₁ + g₁.progress rate right₁) - (start₂ + g₂.progress rate right₂)| ≤
      |start₁ - start₂| + (b - a) * (modulus h₁ + modulus h₂) := by
  have bound := difference_le (a := start₁) (b := start₂)
    (g₁.error_modulus continuous monotone oscillation right₁)
    (g₂.error_modulus continuous monotone oscillation right₂)
  rw [mul_add]
  exact bound

/-- The power-law modulus used for a Hölder or fractional Besov bound. -/
theorem segment_holder {h₁ h₂ a b : ℝ} (g₁ : Grid h₁ a b) (g₂ : Grid h₂ a b)
    {rate : ℝ → ℝ} {C exponent : ℝ}
    (continuous : ContinuousOn rate (Set.Icc a b)) (coefficient : 0 ≤ C) (power : 0 ≤ exponent)
    (oscillation : HasModulus rate (fun t => C * t^exponent) a b)
    (right₁ right₂ : Bool) (start₁ start₂ : ℝ) :
    |(start₁ + g₁.progress rate right₁) - (start₂ + g₂.progress rate right₂)| ≤
      |start₁ - start₂| + C * (b - a) * (h₁^exponent + h₂^exponent) := by
  have monotone : MonotoneOn (fun t : ℝ => C * t^exponent) (Set.Ici 0) := by
    intro x hx y _ xy
    exact mul_le_mul_of_nonneg_left (Real.rpow_le_rpow (Set.mem_Ici.mp hx) xy power) coefficient
  have bound := segment_modulus g₁ g₂ continuous monotone oscillation right₁ right₂ start₁ start₂
  convert bound using 1
  ring

/-- An unmatched slice at the start of a comparison contributes at most
its phase length times the maximum absolute stage rate. -/
theorem start_offset {rate : ℝ → ℝ} {a later b bound : ℝ}
    (lo : a ≤ later) (hi : later ≤ b)
    (integrable : IntervalIntegrable rate volume a b)
    (bounded : ∀ q ∈ Set.Icc a later, |rate q| ≤ bound) :
    |(∫ q in a..b, rate q) - (∫ q in later..b, rate q)| ≤ bound * (later - a) := by
  have ordered := lo.trans hi
  rw [← intervalIntegral.integral_add_adjacent_intervals
    (integrable.mono_set (interval_subset ordered lo le_rfl hi))
    (integrable.mono_set (interval_subset ordered hi lo le_rfl)), add_sub_cancel_right]
  have estimate := intervalIntegral.norm_integral_le_of_norm_le_const
    (a := a) (b := later) (f := rate) (C := bound) (by
      intro q hq
      rw [Set.uIoc_of_le lo] at hq
      simpa only [Real.norm_eq_abs] using bounded q ⟨hq.1.le, hq.2⟩)
  simpa only [Real.norm_eq_abs, abs_of_nonneg (sub_nonneg.mpr lo)] using estimate

end
end DSP.AHD.SegmentError
