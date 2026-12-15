import DSP.GrainManager

namespace DSP.GrainManager

open Codegen.Index

/-- Scalar binary64 facts needed where Lean's opaque Float operations meet
the native cast. The ordering facts include infinities and exclude NaN.
Rounded addition and subtraction by a finite nonnegative operand preserve
the indicated inequalities. A value in [0, 2^53] has a finite floor whose
integer value is strictly between the signed 64-bit saturation endpoints. -/
class TapeFloatLaws : Prop where
  le_trans : ∀ {x y z : Float}, x ≤ y → y ≤ z → x ≤ z
  le_refl : ∀ {x : Float}, x.isNaN = false → x ≤ x
  le_of_lt : ∀ {x y : Float}, x < y → x ≤ y
  le_notNaN : ∀ {x y : Float}, x ≤ y → x.isNaN = false ∧ y.isNaN = false
  le_of_not_lt : ∀ {x y : Float}, x.isNaN = false → y.isNaN = false → ¬ y < x → x ≤ y
  finite_notNaN : ∀ {x : Float}, x.isFinite = true → x.isNaN = false
  zero_le_ofNat : ∀ n : Nat, 0 ≤ Float.ofNat n
  ofNat_monotone : ∀ {m n : Nat}, m ≤ n → Float.ofNat m ≤ Float.ofNat n
  le_posInf : ∀ {x : Float}, x.isNaN = false → x ≤ 1 / 0
  negInf_le : ∀ {x : Float}, x.isNaN = false → -(1 / 0) ≤ x
  le_add_nat : ∀ {x : Float} (n : Nat), x.isNaN = false → n ≤ 2 ^ 53 → x ≤ x + Float.ofNat n
  sub_nat_le : ∀ {x : Float} (n : Nat), x.isNaN = false → n ≤ 2 ^ 53 → x - Float.ofNat n ≤ x
  floor_fits : ∀ {x : Float}, 0 ≤ x → x ≤ Float.ofNat (2 ^ 53) → FloatFits x.floor

private theorem first_nonnegative [TapeFloatLaws] (first : FirstTime) : 0 ≤ first.val := by
  obtain h | ⟨sample, h⟩ := first.property
  · rw [h]
    exact TapeFloatLaws.le_posInf (TapeFloatLaws.le_notNaN (TapeFloatLaws.zero_le_ofNat 0)).1
  · rw [h]
    exact TapeFloatLaws.zero_le_ofNat _

private theorem latest_bounded [TapeFloatLaws] (latest : LatestTime) :
    latest.val ≤ Float.ofNat (2 ^ 53) := by
  obtain h | ⟨sample, h⟩ := latest.property
  · rw [h]
    exact TapeFloatLaws.negInf_le (TapeFloatLaws.le_notNaN (TapeFloatLaws.zero_le_ofNat _)).2
  · rw [h]
    exact TapeFloatLaws.ofNat_monotone (Nat.le_of_lt sample.isLt)

private theorem oldest_nonnegative [TapeFloatLaws] (first : FirstTime) (latest : LatestTime) :
    0 ≤ oldest ⟨first.val, latest.val, 16777215⟩ := by
  dsimp only [oldest]
  split
  · rename_i selected
    exact TapeFloatLaws.le_trans (first_nonnegative first) (TapeFloatLaws.le_of_lt selected)
  · exact first_nonnegative first

private theorem resolve_bounds [TapeFloatLaws] (input : AnchorInput)
    (before : input.beforeAnchor = 4096)
    (oldestNonnegative : 0 ≤ input.oldest)
    (latestBounded : input.latest ≤ Float.ofNat (2 ^ 53))
    (available : (resolve input).available = true) :
    0 ≤ (resolve input).time ∧ (resolve input).time ≤ Float.ofNat (2 ^ 53) := by
  by_cases finite : (input.time + input.offset).isFinite = true
  · let requested := input.time + input.offset
    let anchor := if input.latest < requested then input.latest else requested
    let start := anchor - input.beforeAnchor
    have atMostLatest : anchor ≤ input.latest := by
      dsimp only [anchor]
      split
      · exact TapeFloatLaws.le_refl (TapeFloatLaws.le_notNaN latestBounded).1
      · rename_i keepRequested
        exact TapeFloatLaws.le_of_not_lt (TapeFloatLaws.finite_notNaN finite)
          (TapeFloatLaws.le_notNaN latestBounded).1 keepRequested
    have atMostBound := TapeFloatLaws.le_trans atMostLatest latestBounded
    have startUpper : start ≤ Float.ofNat (2 ^ 53) := by
      dsimp only [start]
      rw [before]
      exact TapeFloatLaws.le_trans
        (TapeFloatLaws.sub_nat_le 4096 (TapeFloatLaws.le_notNaN atMostBound).1 (by decide))
        atMostBound
    have step : input.oldest ≤ input.oldest + 1024 :=
      TapeFloatLaws.le_add_nat 1024 (TapeFloatLaws.le_notNaN oldestNonnegative).2 (by decide)
    have next : input.oldest + 1024 ≤ input.oldest + 1024 + 1 :=
      TapeFloatLaws.le_add_nat 1 (TapeFloatLaws.le_notNaN step).2 (by decide)
    have threshold := TapeFloatLaws.le_trans oldestNonnegative (TapeFloatLaws.le_trans step next)
    by_cases absent : (!start.isFinite || decide (start < input.oldest + 1024 + 1)) = true
    · dsimp only [start, anchor, requested] at absent
      simp only [resolve, if_pos finite, if_pos absent] at available
      contradiction
    · have keep := Bool.or_eq_false_iff.mp (Bool.eq_false_iff.mpr absent)
      have startLower := TapeFloatLaws.le_trans threshold
        (TapeFloatLaws.le_of_not_lt (TapeFloatLaws.le_notNaN threshold).2
          (TapeFloatLaws.finite_notNaN (by simpa using keep.1)) (by simpa using keep.2))
      dsimp only [start, anchor, requested] at absent
      simpa only [resolve, if_pos finite, if_neg absent] using And.intro startLower startUpper
  · simp [resolve, finite] at available

/-- A successful live-tape resolve has a floor that can be cast directly to
the native signed address type. This also covers empty-tape sentinels and
nonfinite requested times through the same resolver. -/
theorem resolve_retained [TapeFloatLaws] (time : Float) (first : FirstTime) (latest : LatestTime)
    (available :
      (resolve ⟨time, 0, 4096, oldest ⟨first.val, latest.val, 16777215⟩, latest.val⟩).available = true) :
    FloatFits (resolve ⟨time, 0, 4096, oldest ⟨first.val, latest.val, 16777215⟩, latest.val⟩).time.floor := by
  have bounds := resolve_bounds _ rfl (oldest_nonnegative first latest) (latest_bounded latest) available
  exact TapeFloatLaws.floor_fits bounds.1 bounds.2

end DSP.GrainManager
