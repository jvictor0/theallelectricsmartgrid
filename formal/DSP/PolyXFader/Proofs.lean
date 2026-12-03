import DSP.PolyXFader
import DSP.Channels.Arithmetic
import DSP.FMA.Algebra
import DSP.IfLess.Real
import DSP.Nonlinear.Real
import DSP.Widening.Real
import Mathlib.Algebra.Order.Archimedean.Real.Basic
import Mathlib.Algebra.Order.Floor.Ring
import Mathlib.Analysis.SpecialFunctions.Pow.Real
import Mathlib.Tactic.Linarith
import Mathlib.Tactic.NormNum
import Mathlib.Tactic.Ring

namespace DSP.PolyXFader

noncomputable section

example (n : Nat) : True := by
  letI : LaneOps (WideType (Fin n → ℝ)) := inferInstanceAs (LaneOps (Fin n → ℝ))
  letI : OfScientific (WideType (Fin n → ℝ)) := inferInstanceAs (OfScientific (Fin n → ℝ))
  letI : Add (WideType (Fin n → ℝ)) := inferInstanceAs (Add (Fin n → ℝ))
  letI : Sub (WideType (Fin n → ℝ)) := inferInstanceAs (Sub (Fin n → ℝ))
  letI : Mul (ScalarType (WideType (Fin n → ℝ))) := inferInstanceAs (Mul ℝ)
  let _ : (input : Input (Fin n → ℝ)) → input.BoundedRamps → StateM (State (Fin n → ℝ)) PUnit :=
    process (R := Fin n → ℝ)
  trivial

def realFloor (x : ℝ) : ℝ := (⌊x⌋ : ℝ)

theorem fractional_bounds (phase : ℝ) :
    0 ≤ fractional realFloor phase ∧ fractional realFloor phase < 1 := by
  have lower := Int.floor_le phase
  have upper := Int.lt_floor_add_one phase
  unfold fractional realFloor
  constructor <;> linarith

theorem fractional_add_int (phase : ℝ) (cycles : ℤ) :
    fractional realFloor (phase + cycles) = fractional realFloor phase := by
  unfold fractional realFloor
  rw [Int.floor_add_intCast, Int.cast_add]
  ring

theorem rampAt_bounds (position attack : ℝ) (hp : 0 ≤ position ∧ position ≤ 1)
    (ha : 0 < attack ∧ attack < 1) :
    UnitPhaseBounds.contains (rampAt position attack (1 / attack) (1 / (1 - attack))) := by
  change 0 ≤ rampAt position attack (1 / attack) (1 / (1 - attack)) ∧
    rampAt position attack (1 / attack) (1 / (1 - attack)) ≤ 1
  simp only [rampAt, IfLess.ifLess]
  by_cases h : attack < position
  · rw [if_pos h, ← div_eq_mul_one_div]
    have hd : 0 < 1 - attack := by linarith [ha.2]
    have hlo : 0 ≤ (position - attack) / (1 - attack) :=
      div_nonneg (sub_nonneg.mpr h.le) hd.le
    have hhi : (position - attack) / (1 - attack) ≤ 1 :=
      (div_le_one hd).2 (sub_le_sub_right hp.2 attack)
    constructor <;> linarith
  · rw [if_neg h, ← div_eq_mul_one_div]
    exact ⟨div_nonneg hp.1 ha.1.le, (div_le_one ha.1).2 (le_of_not_gt h)⟩

/-- The ramp producer fits the checked lookup interval in the exact
interpretation, including when the final lobe has a fractional multiplier. -/
theorem preparedRamp_bounds (control : Waveform ℝ) (phase : ℝ) (hm : 0 ≤ control.mult) :
    UnitPhaseBounds.contains
      (rampPreparedWith realFloor realFloor id (prepareWith realFloor id control) phase).1 := by
  let attack : ℝ := clamp 0.001 0.999 control.attackFrac
  let t := fractional realFloor (phase + control.phaseShift + 0.75) * control.mult
  let whole := realFloor control.mult
  let partialAmp := control.mult - whole
  let position := IfLess.ifLess whole t ((t - whole) * (1 / IfLess.ifLess 0 partialAmp partialAmp 1))
    (fractional realFloor t)
  change UnitPhaseBounds.contains (rampAt position attack (1 / attack) (1 / (1 - attack)))
  apply rampAt_bounds
  · have ht : t ≤ control.mult := by
      have h := (fractional_bounds (phase + control.phaseShift + 0.75)).2.le
      simpa only [one_mul] using mul_le_mul_of_nonneg_right h hm
    by_cases h : whole < t
    · have ha : 0 < partialAmp := sub_pos.mpr (h.trans_le ht)
      simp only [position, IfLess.ifLess, if_pos h, if_pos ha, ← div_eq_mul_one_div]
      exact ⟨div_nonneg (sub_nonneg.mpr h.le) ha.le,
        (div_le_one ha).2 (sub_le_sub_right ht whole)⟩
    · simp only [position, IfLess.ifLess, if_neg h]
      have hfrac := fractional_bounds t
      exact ⟨hfrac.1, hfrac.2.le⟩
  · simp only [attack, clamp, maxOf, minOf, IfLess.ifLess]
    split_ifs <;> constructor <;> linarith

local instance {n : Nat} : LaneOps (WideType (Fin n → ℝ)) :=
  inferInstanceAs (LaneOps (Fin n → ℝ))
local instance {n : Nat} : OfScientific (WideType (Fin n → ℝ)) :=
  inferInstanceAs (OfScientific (Fin n → ℝ))
local instance {n : Nat} : Add (WideType (Fin n → ℝ)) :=
  inferInstanceAs (Add (Fin n → ℝ))
local instance {n : Nat} : Sub (WideType (Fin n → ℝ)) :=
  inferInstanceAs (Sub (Fin n → ℝ))
local instance {n : Nat} : Mul (ScalarType (WideType (Fin n → ℝ))) :=
  inferInstanceAs (Mul ℝ)

/-- Discharge the packed export's lookup contract in the exact interpretation.
The application supplies a nonnegative requested multiplier and per-loop caps. -/
theorem boundedRamps_of_nonnegative {n : Nat} (input : Input (Fin n → ℝ))
    (hm : ∀ lane, 0 ≤ input.mult lane)
    (hc : ∀ index, (0 : ℝ) ≤ (show ℝ from input.waveMultLimits.get index)) :
    input.BoundedRamps := by
  intro index limited lane
  let capped : Fin n → ℝ := waveMultiplier input.mult (LaneOps.splat (input.waveMultLimits.get index))
  let phase : ℝ := (show ℝ from input.masterPhase) * (show ℝ from input.cycleRatio.get index)
  have hcap : 0 ≤ capped lane := by
    change 0 ≤ IfLess.ifLess (input.mult lane) (input.waveMultLimits.get index)
      (input.mult lane) (input.waveMultLimits.get index)
    exact ite_nonneg (hm lane) (hc index)
  have original := preparedRamp_bounds
    ⟨input.phaseShift lane, input.mult lane, input.attackFrac lane, input.shape lane⟩ phase (hm lane)
  have clipped := preparedRamp_bounds
    ⟨input.phaseShift lane, capped lane, input.attackFrac lane, input.shape lane⟩ phase hcap
  let prepared := prepareInput input
  cases limited
  · exact original
  · change UnitPhaseBounds.contains
      ((rampPreparedWith LaneOps.floor LaneOps.floor Widening.narrow
        { prepared with multiplier := (if LaneOps.anyDifferent capped input.mult then
            prepareMultiplierWith LaneOps.floor capped else prepared.multiplier) }
        (LaneOps.splat phase)).1 lane)
    split
    · exact clipped
    · exact original

/-- The actual shaping definition reduces the phase before applying the
multiplier, so even the partial lobe repeats after any integer phase change. -/
theorem shapePrepared_periodic (p : PreparedWaveform ℝ ℝ) (curves : ℝ → ℝ × ℝ)
    (phase : ℝ) (cycles : ℤ) :
    shapePreparedWith realFloor realFloor id curves p (phase + cycles) =
      shapePreparedWith realFloor realFloor id curves p phase := by
  have h : phase + (cycles : ℝ) + p.phaseShift + 0.75 =
      phase + p.phaseShift + 0.75 + cycles := by ring
  simp only [shapePreparedWith, rampPreparedWith, h, fractional_add_int]

theorem holdAndBlend_dry (trigger live latched held alpha amplitude : ℝ) :
    let next := holdAndBlend trigger live latched held alpha 0 amplitude
    next.raw = live ∧
      next.latched = IfLess.ifLess 0 trigger live latched ∧
      next.held = OnePoleZOHLowPass.onePoleStep alpha next.latched held := by
  simp [holdAndBlend]

private theorem linkProduct_le (links : List ℕ) (h : ∀ m ∈ links, m ≤ 5) :
    links.prod ≤ 5 ^ links.length := by
  induction links with
  | nil => simp
  | cons m links ih =>
    rw [List.prod_cons, List.length_cons, pow_succ']
    exact Nat.mul_le_mul (h m (by simp)) (ih (by
      intro i hi
      exact h i (by simp [hi])))

/-- Each topology link advances strictly through six loop nodes. The five
available links may each use the largest grid multiplier, five. -/
theorem gridTopologyRatio_le (links : List ℕ) (nodes : Fin (links.length + 1) → Fin 6)
    (ordered : StrictMono nodes) (h : ∀ m ∈ links, m ≤ 5) : links.prod ≤ 3125 := by
  have hcard := Fintype.card_le_of_injective nodes ordered.injective
  simp only [Fintype.card_fin] at hcard
  have hlen : links.length ≤ 5 := by omega
  exact (linkProduct_le links h).trans (Nat.pow_le_pow_right (by decide) hlen)

/-- The fastest grid topology has five multiplier-five links. Internal tempo
is host Nyquist divided by 8192 and the engine oversamples by four. -/
theorem nominalWaveLimit_eq :
    ((48000 : ℝ) / 2 / 8192) * 5 ^ (5 : ℕ) / (48000 * 4) = 3125 / 65536 := by
  norm_num

/-- The exact exponential control maps the normalized encoder range to 1–16. -/
theorem mappedMult_of_normalized (normalized : ℝ) (h : normalized ∈ Set.Icc 0 1) :
    MappedMult ((maxMappedMult : ℝ) ^ normalized) := by
  change 1 ≤ (16 : ℝ) ^ normalized ∧ (16 : ℝ) ^ normalized ≤ 16
  constructor
  · simpa using Real.rpow_le_rpow_of_exponent_le (show (1 : ℝ) ≤ 16 by norm_num) h.1
  · simpa using Real.rpow_le_rpow_of_exponent_le (show (1 : ℝ) ≤ 16 by norm_num) h.2

/-- Each multiplier cap comes from the nominal rate of the loop it limits. -/
theorem waveMultiplier_rate_le (requested limit rate cap : ℝ)
    (hrate : 0 ≤ rate) (hcap : limit * rate ≤ cap) :
    waveMultiplier requested limit * rate ≤ cap := by
  have hmin : waveMultiplier requested limit = min requested limit := by
    rw [waveMultiplier, minOf]
    change (if requested < limit then requested else limit) = _
    split
    · exact (min_eq_left (le_of_lt ‹_›)).symm
    · exact (min_eq_right (le_of_not_gt ‹_›)).symm
  rw [hmin]
  exact (mul_le_mul_of_nonneg_right (min_le_right _ _) hrate).trans hcap

theorem waveMultiplier_nominalRate_le (requested rate cap : ℝ) (hrate : 0 < rate) :
    waveMultiplier requested (cap / rate) * rate ≤ cap := by
  apply waveMultiplier_rate_le requested (cap / rate) rate cap hrate.le
  rw [div_mul_cancel₀ _ hrate.ne']

theorem minimumWaveMultLimit_le (budget ratio fastest : ℝ)
    (hb : 0 ≤ budget) (hr : 0 < ratio) (hf : ratio ≤ fastest) :
    budget / fastest ≤ budget / ratio :=
  div_le_div_of_nonneg_left hb hr hf

theorem waveMultiplier_eq_of_below_minimum (requested minimum loopLimit : ℝ)
    (hreq : requested ≤ minimum) (hmin : minimum ≤ loopLimit) :
    waveMultiplier requested loopLimit = requested := by
  rw [waveMultiplier, minOf]
  change (if requested < loopLimit then requested else loopLimit) = requested
  split
  · rfl
  · exact le_antisymm (le_of_not_gt ‹_›) (hreq.trans hmin)

theorem waveMultiplier_eq_of_mapped (requested loopLimit : ℝ)
    (hreq : MappedMult requested) (hlimit : (maxMappedMult : ℝ) ≤ loopLimit) :
    waveMultiplier requested loopLimit = requested :=
  waveMultiplier_eq_of_below_minimum requested (maxMappedMult : ℝ) loopLimit hreq.2 hlimit

end
end DSP.PolyXFader
