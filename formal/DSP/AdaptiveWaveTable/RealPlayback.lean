import DSP.AdaptiveWaveTable
import DSP.FMA.Algebra
import DSP.IfLess.Real
import DSP.Widening.Real
import Mathlib.Algebra.Ring.Periodic
import Mathlib.Tactic.Linarith
import Mathlib.Tactic.Ring

/-! Exact-real playback of a frozen adaptive bank. For a fixed evaluation site,
mixing the band and morph weights commutes with interpolating adjacent knots. -/

namespace DSP.AdaptiveWaveTable.RealPlayback

open Set

noncomputable section

abbrev Lanes (lanes : Nat) := Fin lanes → ℝ

scoped instance : DelayBuffer.SampleIndex ℝ := ⟨Nat.cast, Nat.floor⟩

scoped instance {lanes : Nat} : ReadLane lanes (Lanes lanes) := ⟨fun x i => x i⟩

scoped instance {lanes : Nat} : IndexValues lanes (Lanes lanes) :=
  ⟨fun x i => (x.lane i).val⟩

scoped instance {lanes : Nat} : OfNat (ScalarType (Lanes lanes)) 0 :=
  inferInstanceAs (OfNat ℝ 0)

variable {lanes : Nat}

def lerp (weight a b : ℝ) : ℝ := weight * (b - a) + a

/-- The sample grid after combining the two adaptive bands and the two banks. -/
def knots (banks : MorphBanks (Lanes lanes) lanes) (site : EvalSite (Lanes lanes) lanes)
    (blend : Lanes lanes) (lane : Fin lanes) (index : Sample) : ℝ :=
  let atBand (bank : Bank (Lanes lanes)) (band : BandAddress) :=
    ((bank.levels.val band).table.get index) lane
  let atBank (bank : Bank (Lanes lanes)) :=
    lerp (site.wayThrough lane) (atBand bank (site.lower.lane lane)) (atBand bank (site.upper.lane lane))
  lerp (blend lane) (atBank (banks.left lane)) (atBank (banks.right lane))

theorem morph_eq_interpolate_knots (banks : MorphBanks (Lanes lanes) lanes)
    (input : MorphInput (Lanes lanes) lanes) (lane : Fin lanes) :
    ((morph input).run banks).1 lane =
      lerp (input.lookup.fraction lane)
        (knots banks input.site input.blend lane (input.lookup.index.lane lane))
        (knots banks input.site input.blend lane (nextSample (input.lookup.index.lane lane))) := by
  let read (bank : Bank (Lanes lanes)) (b : BandAddress) :=
    let a := ((bank.levels.val b).table.get (input.lookup.index.lane lane)) lane
    let z := ((bank.levels.val b).table.get (nextSample (input.lookup.index.lane lane))) lane
    lerp (input.lookup.fraction lane) a z
  let sample (bank : Bank (Lanes lanes)) :=
    lerp (input.site.wayThrough lane)
      (read bank (input.site.lower.lane lane)) (read bank (input.site.upper.lane lane))
  change lerp (input.blend lane) (sample (banks.left lane)) (sample (banks.right lane)) = _
  dsimp only [sample, read, knots, lerp]
  ring

/-- The stored knots extend to a periodic, piecewise-linear waveform. -/
def cell (phase : ℝ) : Sample :=
  ⟨⌊Int.fract phase * 1024⌋₊, by
    apply (Nat.floor_lt (mul_nonneg (Int.fract_nonneg phase) (by norm_num))).2
    norm_num
    linarith [Int.fract_lt_one phase]⟩

def fraction (phase : ℝ) : ℝ := Int.fract (Int.fract phase * 1024)

def interpolate (samples : Sample → ℝ) (phase : ℝ) : ℝ :=
  lerp (fraction phase) (samples (cell phase)) (samples (nextSample (cell phase)))

theorem interpolate_fract (samples : Sample → ℝ) (phase : ℝ) :
    interpolate samples (Int.fract phase) = interpolate samples phase := by
  simp [interpolate, cell, fraction, Int.fract_fract]

theorem interpolate_periodic (samples : Sample → ℝ) :
    Function.Periodic (interpolate samples) 1 := by
  intro phase
  simp [interpolate, cell, fraction, Int.fract_add_one]

private def nativeCell (phase : ℝ) : Sample :=
  ⟨(UInt32.ofNat ⌊(⌊phase * 1024⌋ : ℝ)⌋₊).toNat % 1024, Nat.mod_lt _ (by decide)⟩

private theorem fract_of_normalized (phase : ℝ) (hp : phase ∈ Ico (0 : ℝ) 1) :
    Int.fract phase = phase := by
  simp [Int.fract, Int.floor_eq_zero_iff.mpr hp]

private theorem normalized_address (phase : ℝ) (hp : phase ∈ Ico (0 : ℝ) 1) :
    nativeCell phase = cell phase := by
  have hfract := fract_of_normalized phase hp
  have hn : 0 ≤ phase * 1024 := mul_nonneg hp.1 (by norm_num)
  have hcast := natCast_floor_eq_intCast_floor hn
  apply Fin.ext
  simp only [nativeCell, cell, hfract, UInt32.toNat_ofNat']
  rw [← hcast, Nat.floor_natCast]
  have h : ⌊phase * 1024⌋₊ < 1024 := by
    apply (Nat.floor_lt hn).2
    norm_num
    linarith [hp.2]
  have hword : ⌊phase * 1024⌋₊ < 2 ^ 32 := by omega
  rw [Nat.mod_eq_of_lt hword, Nat.mod_eq_of_lt h]

/-- Sample the combined grid using precisely the reader's wrapped successor
and its fractional position. The site is computed from the actual input. -/
theorem readNormalized_eq_interpolate (banks : MorphBanks (Lanes lanes) lanes)
    (input : ReadInput (Lanes lanes)) (lane : Fin lanes)
    (hp : input.playback.phase lane ∈ Ico (0 : ℝ) 1) :
    ((readNormalized input).run banks).1 lane =
      interpolate (knots banks (prepareSite input.bands ⟨input.playback.frequency, input.playback.limit⟩)
        input.playback.blend lane) (input.playback.phase lane) := by
  let phase := input.playback.phase
  let site := prepareSite (lanes := lanes) input.bands ⟨input.playback.frequency, input.playback.limit⟩
  change ((morph ⟨⟨⟨fun i => nativeCell (phase i)⟩, fun i => Int.fract (phase i * 1024)⟩,
    site, input.playback.blend⟩).run banks).1 lane = _
  rw [morph_eq_interpolate_knots]
  change lerp (Int.fract (phase lane * 1024)) (knots banks site input.playback.blend lane (nativeCell (phase lane)))
    (knots banks site input.playback.blend lane (nextSample (nativeCell (phase lane)))) =
      interpolate (knots banks site input.playback.blend lane) (phase lane)
  rw [normalized_address (phase lane) hp]
  unfold interpolate fraction
  rw [fract_of_normalized (phase lane) hp]

theorem readNormalized_preserves_banks (banks : MorphBanks (Lanes lanes) lanes)
    (input : ReadInput (Lanes lanes)) : ((readNormalized input).run banks).2 = banks := rfl

end
end DSP.AdaptiveWaveTable.RealPlayback
