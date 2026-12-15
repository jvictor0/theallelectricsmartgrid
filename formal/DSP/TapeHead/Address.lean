import DSP.TapeHead
import DSP.Codegen.Index
import Mathlib.Tactic.NormNum
import Mathlib.Tactic.Positivity

namespace DSP.TapeHead

/-- Interpretation of the native binary64 primitives. The error allowance covers one
round-to-nearest operation, including subnormals. All uses are far below overflow. -/
structure Binary64Arithmetic where
  value : Float → ℝ
  natLiteral : ∀ (n : Nat) (_ : n ≤ 2 ^ 53), let f := @OfNat.ofNat Float n inferInstance
    f.isFinite = true ∧ value f = n
  decimal : ∀ m e : Nat, m ≤ 40 → e ≤ 2 → let f := (OfScientific.ofScientific m true e : Float)
    let x : ℝ := m / 10 ^ e
    (∃ k : Nat, k ≤ 16 ∧ ∃ i : Nat, i ≤ 2 ^ 52 ∧ x = i / (2 : ℝ)^k) →
    f.isFinite = true ∧ value f = x
  neg : ∀ x : Float, x.isFinite = true → (-x).isFinite = true ∧ value (-x) = -value x
  sub : ∀ {x y : Float} {scale : ℝ}, x.isFinite = true → y.isFinite = true →
    1 ≤ scale → scale ≤ 2^61 → |value x - value y| ≤ scale →
    (x - y).isFinite = true ∧ |value (x - y) - (value x - value y)| ≤ scale / 2^52
  mul : ∀ {x y : Float} {scale : ℝ}, x.isFinite = true → y.isFinite = true →
    1 ≤ scale → scale ≤ 2^61 → |value x * value y| ≤ scale →
    (x * y).isFinite = true ∧ |value (x * y) - (value x * value y)| ≤ scale / 2^52
  div : ∀ {x y : Float} {scale : ℝ}, x.isFinite = true → y.isFinite = true → value y ≠ 0 →
    1 ≤ scale → scale ≤ 2^61 → |value x / value y| ≤ scale →
    (x / y).isFinite = true ∧ |value (x / y) - (value x / value y)| ≤ scale / 2^52
  floor : ∀ x : Float, x.isFinite = true →
    x.floor.isFinite = true ∧ value x - 1 ≤ value x.floor ∧ value x.floor ≤ value x
  castFloor : ∀ x : Float, x.isFinite = true → |value x| ≤ 2 ^ 61 → Codegen.Index.FloatFits x.floor
  unit32 : ∀ x : Float32, 0 ≤ x → x ≤ 1 → x.toFloat.isFinite = true ∧ 0 ≤ value x.toFloat ∧ value x.toFloat ≤ 1

namespace Binary64Arithmetic

def Within (a : Binary64Arithmetic) (x : Float) (lo hi : ℝ) : Prop :=
  x.isFinite = true ∧ lo ≤ a.value x ∧ a.value x ≤ hi

theorem one (a : Binary64Arithmetic) : (1 : Float).isFinite = true ∧ a.value 1 = 1 := by
  simpa only [Nat.cast_one] using a.natLiteral 1 (by decide)

/-- All six topology ratios are products of at most five multipliers in [1,5]. -/
theorem period (a : Binary64Arithmetic) {ratio : Float} (h : a.Within ratio 1 3125) :
    a.Within (1 / ratio) (1/4096) 2 := by
  obtain ⟨finite, low, high⟩ := h
  have pos : 0 < a.value ratio := by linarith
  have lo : 1 / (3125 : ℝ) ≤ 1 / a.value ratio := one_div_le_one_div_of_le pos high
  have hi : 1 / a.value ratio ≤ 1 := (div_le_one pos).mpr low
  have qr := a.div a.one.1 finite pos.ne' (scale := 1) (le_refl _) (by norm_num)
    (by rw [a.one.2]; exact abs_le.mpr ⟨by linarith, hi⟩)
  obtain ⟨ql, qu⟩ := abs_le.mp qr.2
  rw [a.one.2] at ql qu
  exact ⟨qr.1, by linarith, by linarith⟩

/-- Bound the actual order of the rounded projection, including the width obtained by
subtracting the rounded left edge. The discarded quotient can be large, so multiply
its error back by that same positive width before bounding the final subtraction. -/
theorem project (a : Binary64Arithmetic) {write period speed fraction : Float}
    (hw : a.Within write (-(2^34)) (2^34)) (ht : a.Within period (1/4096) 2)
    (hs : a.Within speed (-4) 4) (hf : a.Within fraction 0 1) :
    Codegen.Index.FloatFits ((projectWithFloor Float.floor ⟨period, speed, fraction⟩ write) * 262144).floor := by
  obtain ⟨wf, wl, wu⟩ := hw
  obtain ⟨tf, tl, tu⟩ := ht
  obtain ⟨sf, sl, su⟩ := hs
  obtain ⟨ff, fl, fu⟩ := hf
  have ws := a.mul wf sf (scale := 2^36) (by norm_num) (by norm_num) (by
    rw [abs_mul]; exact (mul_le_mul (abs_le.mpr ⟨wl, wu⟩) (abs_le.mpr ⟨sl, su⟩)
      (abs_nonneg _) (by positivity)).trans (by norm_num))
  have tfp := a.mul tf ff (scale := 2) (by norm_num) (by norm_num) (by
    rw [abs_mul]; exact (mul_le_mul (abs_le.mpr ⟨by linarith, tu⟩) (abs_le.mpr ⟨by linarith, fu⟩)
      (abs_nonneg _) (by norm_num)).trans (by norm_num))
  have wsAbs : |a.value (write * speed)| ≤ 2^36 + 1 := by
    have h := abs_mul (a.value write) (a.value speed)
    have h' := mul_le_mul (abs_le.mpr ⟨wl,wu⟩) (abs_le.mpr ⟨sl,su⟩) (abs_nonneg _) (by positivity : (0:ℝ) ≤ 2^34)
    rw [← h] at h'
    obtain ⟨u,v⟩ := abs_le.mp h'
    obtain ⟨l,r⟩ := abs_le.mp ws.2
    exact abs_le.mpr ⟨by linarith, by linarith⟩
  have pfAbs : |a.value (period * fraction)| ≤ 3 := by
    have lo := mul_nonneg (by linarith : 0 ≤ a.value period) fl
    have hi := mul_le_mul tu fu fl (by norm_num)
    obtain ⟨l,r⟩ := abs_le.mp tfp.2
    exact abs_le.mpr ⟨by linarith, by linarith⟩
  let p := write * speed - period * fraction
  have pr := a.sub ws.1 tfp.1 (scale := 2^37) (by norm_num) (by norm_num) (by
    exact (abs_sub _ _).trans (by linarith [wsAbs,pfAbs]))
  have pAbs : |a.value p| ≤ 2^37 := by
    obtain ⟨l,r⟩ := abs_le.mp pr.2
    dsimp only [p]
    obtain ⟨s₁,s₂⟩ := abs_le.mp wsAbs
    obtain ⟨f₁,f₂⟩ := abs_le.mp pfAbs
    exact abs_le.mpr ⟨by linarith, by linarith⟩
  let left := write - period
  have lr := a.sub wf tf (scale := 2^35) (by norm_num) (by norm_num) (abs_le.mpr ⟨by linarith, by linarith⟩)
  obtain ⟨ll,lu⟩ := abs_le.mp lr.2
  let width := write - left
  have delta : 1/8192 ≤ a.value write - a.value left ∧ a.value write - a.value left ≤ 3 := by
    dsimp only [left]; constructor <;> linarith
  have wr := a.sub wf lr.1 (scale := 4) (by norm_num) (by norm_num) (abs_le.mpr ⟨by linarith [delta.1], by linarith [delta.2]⟩)
  have widthBounds : 1/16384 ≤ a.value width ∧ a.value width ≤ 4 := by
    obtain ⟨l,r⟩ := abs_le.mp wr.2
    dsimp only [width]
    constructor <;> linarith [delta.1,delta.2]
  have positive : 0 < a.value width := by linarith [widthBounds.1]
  have leftAbs : |a.value left| ≤ 2^35 := by
    dsimp only [left]
    exact abs_le.mpr ⟨by linarith, by linarith⟩
  let num := p - left
  have nr := a.sub pr.1 lr.1 (scale := 2^38) (by norm_num) (by norm_num)
    ((abs_sub _ _).trans (by linarith [pAbs,leftAbs]))
  have numAbs : |a.value num| ≤ 2^38 := by
    obtain ⟨l,r⟩ := abs_le.mp nr.2
    obtain ⟨pl,pu⟩ := abs_le.mp pAbs
    obtain ⟨bl,bu⟩ := abs_le.mp leftAbs
    dsimp only [num]
    exact abs_le.mpr ⟨by linarith, by linarith⟩
  let q := num / width
  have qr := a.div nr.1 wr.1 positive.ne' (scale := 2^52) (by norm_num) (by norm_num) (by
    rw [abs_div, abs_of_pos positive]
    apply (div_le_iff₀ positive).mpr
    linarith [numAbs,widthBounds.1])
  obtain ⟨floorFinite, floorLo, floorHi⟩ := a.floor q qr.1
  have qErr : |a.value q.floor - a.value num / a.value width| ≤ 2 := by
    obtain ⟨l,r⟩ := abs_le.mp qr.2
    exact abs_le.mpr ⟨by linarith, by linarith⟩
  have distance : |a.value q.floor * a.value width - a.value num| ≤ 2 * a.value width := by
    calc
      _ = |(a.value q.floor - a.value num / a.value width) * a.value width| := by
        rw [sub_mul, div_mul_cancel₀ _ positive.ne']
      _ ≤ _ := by rw [abs_mul, abs_of_pos positive]; exact mul_le_mul_of_nonneg_right qErr positive.le
  have prodAbs : |a.value width * a.value q.floor| ≤ 2^39 := by
    rw [mul_comm]
    obtain ⟨l,r⟩ := abs_le.mp distance
    obtain ⟨x,y⟩ := abs_le.mp numAbs
    exact abs_le.mpr ⟨by linarith [widthBounds.2], by linarith [widthBounds.2]⟩
  have mr := a.mul wr.1 floorFinite (scale := 2^39) (by norm_num) (by norm_num) prodAbs
  have prodRound : |a.value (width * q.floor)| ≤ 2^39 + 1 := by
    obtain ⟨l,r⟩ := abs_le.mp mr.2
    obtain ⟨x,y⟩ := abs_le.mp prodAbs
    exact abs_le.mpr ⟨by linarith, by linarith⟩
  have read := a.sub pr.1 mr.1 (scale := 2^40) (by norm_num) (by norm_num) ((abs_sub _ _).trans (by linarith))
  have readAbs : |a.value (p - width*q.floor)| ≤ 2^40 := by
    obtain ⟨l,r⟩ := abs_le.mp read.2
    obtain ⟨x,y⟩ := abs_le.mp pAbs
    obtain ⟨i,j⟩ := abs_le.mp prodRound
    exact abs_le.mpr ⟨by linarith, by linarith⟩
  have scale := a.natLiteral 262144 (by decide)
  have grid := a.mul read.1 scale.1 (scale := 2^58) (by norm_num) (by norm_num) (by
    rw [abs_mul, scale.2]; norm_num; linarith [readAbs])
  apply a.castFloor _ grid.1
  obtain ⟨l,r⟩ := abs_le.mp grid.2
  rw [scale.2] at l r
  obtain ⟨x,y⟩ := abs_le.mp readAbs
  exact abs_le.mpr ⟨by linarith, by linarith⟩

theorem zeroAddress (a : Binary64Arithmetic) : Codegen.Index.FloatFits (((0 : Float) * 262144).floor) := by
  have z := a.natLiteral 0 (by decide)
  have scale := a.natLiteral 262144 (by decide)
  obtain ⟨finite, err⟩ := a.mul z.1 scale.1 (scale := 1) (by norm_num) (by norm_num)
    (by rw [z.2]; norm_num)
  apply a.castFloor _ finite
  rw [z.2] at err
  norm_num at err ⊢
  linarith

end Binary64Arithmetic

/-- The only live numerical facts needed from the clock and the controls. -/
structure AddressInputs (a : Binary64Arithmetic) (input : Input) : Prop where
  write : a.Within input.writePhase (-(2^34)) (2^34)
  ratios : ∀ i, a.Within (input.cycleRatio.get i) 1 3125
  speeds : ∀ i, a.Within (input.speed.get i) (-4) 4
  fractions : ∀ i, 0 ≤ input.fraction.get i ∧ input.fraction.get i ≤ 1

def Addressable (out : Output) : Prop :=
  ∀ i, Codegen.Index.FloatFits ((out.readPhase.get i * 262144).floor)

/-- Switching a loop chooses another one of the six certified periods. -/
theorem process_addressable (a : Binary64Arithmetic) (input : Input) (before : State)
    (valid : AddressInputs a input) : Addressable ((process input).run before).1 := by
  let selected := Vector.ofFn fun i : Fin 4 => selectLoop input.crossed (before.loopSelector.get i) (input.requestedLoop.get i)
  let periods := Vector.ofFn fun i : Fin 4 => 1 / input.cycleRatio.get (selected.get i)
  intro lane
  let f := input.fraction.get lane
  let frac := if f == 0 then (1 : Float) else f.toFloat
  change Codegen.Index.FloatFits (((Vector.ofFn _).get lane * 262144 : Float).floor)
  rw [show (Vector.ofFn _).get lane = projectWithFloor Float.floor
      ⟨periods.get lane, input.speed.get lane, frac⟩ input.writePhase from Vector.getElem_ofFn lane.isLt]
  have periodBound : a.Within (periods.get lane) (1/4096) 2 := by
    rw [show periods.get lane = 1 / input.cycleRatio.get (selected.get lane) from Vector.getElem_ofFn lane.isLt]
    exact a.period (valid.ratios _)
  apply a.project valid.write periodBound (valid.speeds lane)
  dsimp only [frac]
  split
  · exact ⟨a.one.1, by rw [a.one.2]; norm_num, by rw [a.one.2]⟩
  · exact a.unit32 f (valid.fractions lane).1 (valid.fractions lane).2
end DSP.TapeHead
