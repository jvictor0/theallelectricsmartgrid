import DSP.Wavefolder.Table
import DSP.Nonlinear.Real
import DSP.Widening.Real
import Mathlib.Analysis.SpecialFunctions.Pow.Real
import Mathlib.Analysis.SpecialFunctions.Integrals.Basic
import Mathlib.Tactic.FieldSimp
import Mathlib.Tactic.FunProp
import Mathlib.Tactic.Linarith
import Mathlib.Tactic.Ring
import Mathlib.Tactic.SplitIfs

namespace DSP.Wavefolder

noncomputable section

def physicalDrive (drive : ℝ) : ℝ := 0.125 * (64 : ℝ) ^ drive

/-- Signed sine amplitude over one period. The runtime table approximates
this operator with quadrature at the Drive knots and interpolation. -/
def sineProjection (waveform : ℝ → ℝ) : ℝ :=
  (∫ θ in (0 : ℝ)..2 * Real.pi, waveform θ * Real.sin θ) / Real.pi

def exactFundamental (drive : ℝ) (mix : SegmentPosition ℝ) : ℝ :=
  sineProjection (fun θ => rawSample Real.sin mix (Real.sin θ) (physicalDrive drive))

private theorem sineEnergy :
    (∫ θ in (0 : ℝ)..2 * Real.pi, Real.sin θ * Real.sin θ) = Real.pi := by
  simp only [← pow_two, integral_sin_sq, Real.sin_zero, Real.sin_two_mul, Real.sin_pi, mul_zero,
    zero_mul, sub_zero]
  ring

@[local fun_prop] private theorem continuousTanh : Continuous Real.tanh := by
  have negExp : Continuous (fun x : ℝ => Real.exp (-x)) := by fun_prop
  convert (Real.continuous_exp.sub negExp).div (Real.continuous_exp.add negExp)
    (fun x => ne_of_gt (add_pos (Real.exp_pos x) (Real.exp_pos (-x)))) using 1
  exact funext Real.tanh_eq

theorem replaceFundamental_projection (waveform : ℝ → ℝ) (continuousWaveform : Continuous waveform) :
    sineProjection (fun θ => replaceFundamental (Real.sin θ) (waveform θ) (sineProjection waveform)) = 1 := by
  let b := sineProjection waveform
  have hs := Real.continuous_sin
  have hh : IntervalIntegrable (fun θ => waveform θ * Real.sin θ) MeasureTheory.volume 0 (2 * Real.pi) :=
    (continuousWaveform.mul hs).intervalIntegrable 0 (2 * Real.pi)
  have hx : IntervalIntegrable (fun θ => Real.sin θ * Real.sin θ) MeasureTheory.volume 0 (2 * Real.pi) :=
    (hs.mul hs).intervalIntegrable 0 (2 * Real.pi)
  have hb : IntervalIntegrable (fun θ => b * (Real.sin θ * Real.sin θ))
      MeasureTheory.volume 0 (2 * Real.pi) :=
    ((continuous_const : Continuous (fun _ : ℝ => b)).mul (hs.mul hs)).intervalIntegrable 0 (2 * Real.pi)
  have distribute (θ : ℝ) :
      replaceFundamental (Real.sin θ) (waveform θ) b * Real.sin θ =
        Real.sin θ * Real.sin θ + (waveform θ * Real.sin θ - b * (Real.sin θ * Real.sin θ)) := by
    unfold replaceFundamental
    ring
  unfold sineProjection
  change (∫ θ in (0 : ℝ)..2 * Real.pi,
    replaceFundamental (Real.sin θ) (waveform θ) b * Real.sin θ) / Real.pi = 1
  simp_rw [distribute]
  rw [intervalIntegral.integral_add hx (hh.sub hb), intervalIntegral.integral_sub hh hb,
    intervalIntegral.integral_const_mul, sineEnergy]
  dsimp [b, sineProjection]
  field_simp [ne_of_gt Real.pi_pos]; ring

theorem correctedSample_fundamental (drive shape : ℝ) :
    sineProjection (fun θ => correctedSample Real.sin (shapeMix shape)
      (Real.sin θ) (physicalDrive drive) (exactFundamental drive (shapeMix shape))) = 1 := by
  let mix := shapeMix shape
  change sineProjection (fun θ => replaceFundamental (Real.sin θ)
    (rawSample Real.sin mix (Real.sin θ) (physicalDrive drive))
    (sineProjection (fun t => rawSample Real.sin mix (Real.sin t) (physicalDrive drive)))) = 1
  apply replaceFundamental_projection
  simp only [rawSample, morph, blend, landmarks, tanh_real, IfLess.ifLess]
  split_ifs <;> fun_prop

private theorem segment_first_bounds {position last : ℝ} (nonnegative : 0 ≤ position)
    (lastNonnegative : 0 ≤ last) :
    0 ≤ (segmentPosition position last).first ∧ (segmentPosition position last).first ≤ last := by
  have floorNonnegative : 0 ≤ (⌊position⌋ : ℝ) := by
    exact_mod_cast Int.floor_nonneg.mpr nonnegative
  change 0 ≤ (if last < (⌊position⌋ : ℝ) then last else (⌊position⌋ : ℝ)) ∧
    (if last < (⌊position⌋ : ℝ) then last else (⌊position⌋ : ℝ)) ≤ last
  by_cases pickLast : last < (⌊position⌋ : ℝ)
  · simpa only [if_pos pickLast] using And.intro lastNonnegative (le_refl last)
  · simpa only [if_neg pickLast] using And.intro floorNonnegative (le_of_not_gt pickLast)

theorem normalized_lookup_positions {lanes : Nat} (drive shape : Fin lanes → ℝ)
    (driveNormalized : ∀ i, 0 ≤ drive i ∧ drive i ≤ 1)
    (shapeNormalized : ∀ i, 0 ≤ shape i ∧ shape i ≤ 1) (lane : Fin lanes) :
    (0 ≤ (driveMix drive).first lane ∧ (driveMix drive).first lane ≤ 255) ∧
    (0 ≤ (shapeMix shape).first lane ∧ (shapeMix shape).first lane ≤ 5) := by
  change (0 ≤ (segmentPosition (drive lane * 256) 255).first ∧
    (segmentPosition (drive lane * 256) 255).first ≤ 255) ∧
    (0 ≤ (segmentPosition (shape lane * 6) 5).first ∧
    (segmentPosition (shape lane * 6) 5).first ≤ 5)
  exact ⟨segment_first_bounds (by linarith [(driveNormalized lane).1]) (by norm_num),
    segment_first_bounds (by linarith [(shapeNormalized lane).1]) (by norm_num)⟩

local instance : DelayBuffer.SampleIndex ℝ := ⟨Nat.cast, Nat.floor⟩

private theorem sampleAge_exact {lanes : Nat} (coordinate : Fin lanes → ℝ) (lane : Fin lanes)
    (nonnegative : 0 ≤ coordinate lane) {bound : Nat} (below : coordinate lane < (bound : ℝ))
    (fits : bound ≤ UInt32.size) :
    ((DelayBuffer.SampleAges.toAges coordinate).lane lane).val = ⌊coordinate lane⌋₊ := by
  change (UInt32.ofNat ⌊coordinate lane⌋₊).toNat = ⌊coordinate lane⌋₊
  exact UInt32.toNat_ofNat_of_lt' (((Nat.floor_lt nonnegative).mpr below).trans_le fits)

/-- The native lookup contract follows from the normalized controls in the
exact interpretation. Each conversion retains the integer segment position. -/
theorem normalized_lookup_bounds {lanes : Nat} (drive shape : Fin lanes → ℝ)
    (driveNormalized : ∀ i, 0 ≤ drive i ∧ drive i ≤ 1)
    (shapeNormalized : ∀ i, 0 ≤ shape i ∧ shape i ≤ 1) :
    LookupBounds (lanes := lanes) drive shape := by
  intro lane
  obtain ⟨⟨driveLo, driveHi⟩, ⟨shapeLo, shapeHi⟩⟩ :=
    normalized_lookup_positions drive shape driveNormalized shapeNormalized lane
  have driveBelow : (driveMix drive).first lane < (256 : ℝ) := by linarith
  have shapeBelow : (shapeMix shape).first lane < (6 : ℝ) := by linarith
  change ((DelayBuffer.SampleAges.toAges (driveMix drive).first).lane lane).val < 256 ∧
    ((DelayBuffer.SampleAges.toAges (shapeMix shape).first).lane lane).val < 6
  rw [sampleAge_exact _ lane driveLo driveBelow (by decide),
    sampleAge_exact _ lane shapeLo shapeBelow (by decide)]
  exact ⟨(Nat.floor_lt driveLo).mpr driveBelow, (Nat.floor_lt shapeLo).mpr shapeBelow⟩

end

end DSP.Wavefolder
