import PhaseTime.InverseAtomicWriter

namespace PhaseTime.InverseRuntime

open InverseResolution

/-- Numeric interpretation at the native boundary. The formulas use the
    evaluation order of `interpolateUsing`, including separate rounding of
    multiplication and addition. Conversions and the rounding of ordinary
    arithmetic are contracts of the native scalar operations. -/
structure WriterRounding where
  value64 : Float → EReal
  value32 : Float32 → EReal
  binary64 : TimestampRounding Binary64
  binary32 : TimestampRounding Binary32
  finite64 : ∀ v (x : ℝ), value64 v = (x : EReal) → v.isFinite = true
  finite32 : ∀ v (x : ℝ), value32 v = (x : EReal) → v.toFloat.isFinite = true
  phase : ∀ v (bound : PhaseInGrid v),
    ∃ x : ℝ, value64 v = (x : EReal) ∧ |x| ≤ (2 : ℝ) ^ 52 ∧
      (gridCeil v bound).val = ⌈x⌉ ∧ (gridFloor v bound).val = ⌊x⌋ ∧
      value64 v.floor = ((⌊x⌋ : ℤ) : ℝ)
  ofIndex : ∀ i, GridBound i → value64 (Arithmetic.ofIndex i : Float) = ((i : ℤ) : ℝ)
  width : ∀ (a b : Float) (x y : ℝ), value64 a = (x : EReal) → value64 b = (y : EReal) →
    0 < b - a → 0 < (binary64.round (y - x)).toReal
  interpolate : ∀ (left right : Point Float) (i : Int) (l r : Point ℝ),
    value64 left.phase = (l.phase : EReal) → value64 right.phase = (r.phase : EReal) →
    value64 left.time = (l.time : EReal) → value64 right.time = (r.time : EReal) →
    value64 (Arithmetic.ofIndex i : Float) = ((i : ℤ) : ℝ) →
    0 < right.phase - left.phase →
    value64 (edgeAt left right i).time =
      interpolateUsing (fun x y => (binary64.round (x - y)).toReal)
        (fun x y => (binary64.round (x / y)).toReal) (fun x y => (binary64.round (x * y)).toReal)
        (fun x y => binary64.round (x + y)) l r (i : ℝ)
  encode : ∀ (base time : Float) (x y : ℝ), value64 base = (x : EReal) → value64 time = (y : EReal) →
    value32 (Arithmetic.encode base time) = binary32.round (binary64.round (y - x)).toReal
  decode : ∀ base delta (x y : ℝ), value64 base = (x : EReal) → value32 delta = (y : EReal) →
    value64 (decodeTimestamp base delta) = binary64.round (x + y)

namespace WriterRounding

def numbers (rounding : WriterRounding) : WriterNumbers where
  value64 := rounding.value64
  value32 := rounding.value32
  finite64 := rounding.finite64
  finite32 := rounding.finite32
  round64 := rounding.binary64
  decode := rounding.decode
  encodeBound base time hbase htime := by
    obtain ⟨x, hx, xb⟩ := hbase
    obtain ⟨y, hy, yb⟩ := htime
    obtain ⟨delta, encoded, bounded⟩ := roundedEncodeBound rounding.binary64 rounding.binary32 xb yb
    exact ⟨delta, (rounding.encode base time x y hx hy).trans encoded, bounded⟩
  phaseFinite phase bound := by
    obtain ⟨x, hx, _⟩ := rounding.phase phase bound
    exact rounding.finite64 phase x hx
  scatterBound left right index lo hi width afterFirst beforeLast hleft hright := by
    obtain ⟨lp, hlp, lbound, ceil, _, _⟩ := rounding.phase left.phase lo
    obtain ⟨rp, hrp, rbound, _, floor, _⟩ := rounding.phase right.phase hi
    obtain ⟨lt, hlt, ltime⟩ := hleft
    obtain ⟨rt, hrt, rtime⟩ := hright
    have within : ⌈lp⌉ ≤ index ∧ index ≤ ⌊rp⌋ :=
      ⟨ceil ▸ afterFirst, floor ▸ beforeLast⟩
    have indexBound : GridBound index := by
      obtain ⟨first, _⟩ := (gridCeil left.phase lo).property
      obtain ⟨_, last⟩ := (gridFloor right.phase hi).property
      exact ⟨first.trans afterFirst, beforeLast.trans last⟩
    have hwidth := rounding.width left.phase right.phase lp rp hlp hrp width
    obtain ⟨time, result, bounded⟩ := roundedInterpolationBound rounding.binary64
      ⟨lp, lt⟩ ⟨rp, rt⟩ index lbound rbound ltime rtime within hwidth
    exact ⟨time, (rounding.interpolate left right index ⟨lp, lt⟩ ⟨rp, rt⟩ hlp hrp hlt hrt
      (rounding.ofIndex index indexBound) width).trans result, bounded⟩

/-- The checks formerly in `StoreSeed`: the phase lies inside the grid range
    and conversion of the index back to binary64 equals the rounded-down phase
    in the native numeric interpretation. -/
theorem seedStoreRange (rounding : WriterRounding) (phase : Float) (bound : PhaseInGrid phase)
    (index : {i : Int // i = Arithmetic.floor phase}) :
    (∃ x : ℝ, rounding.value64 phase = (x : EReal) ∧ |x| ≤ (2 : ℝ) ^ 52) ∧
    rounding.value64 (Arithmetic.ofIndex index.val : Float) = rounding.value64 phase.floor := by
  obtain ⟨x, hx, bounded, _, floor, floorValue⟩ := rounding.phase phase bound
  have indexEq : index.val = (gridFloor phase bound).val := index.property
  refine ⟨⟨x, hx, bounded⟩, ?_⟩
  rw [rounding.ofIndex _ (indexEq ▸ (gridFloor phase bound).property), indexEq, floor, floorValue]

end WriterRounding

end PhaseTime.InverseRuntime
