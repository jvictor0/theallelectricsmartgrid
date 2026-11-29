import Nonagon.ClockTopology
import DSP.AHD.History
import Mathlib.Data.Nat.Totient
import Mathlib.Algebra.BigOperators.Group.Finset.Basic
import Mathlib.Data.Real.Basic
import Mathlib.Tactic.FieldSimp
import Mathlib.Tactic.Linarith
import Mathlib.Tactic.Ring

namespace Nonagon.ClockTopology

set_option maxRecDepth 8192

/-- Every factor is from the topology control's range, including 1 for an
unused edge. Divisors of these products cover every accepted global lattice. -/
def gridProducts : Nat → Finset Nat
  | 0 => {1}
  | n + 1 => (Finset.Icc 1 5).biUnion fun factor =>
      (gridProducts n).image (· * factor)

def gridDenominators : Finset Nat := (gridProducts 5).biUnion Nat.divisors

private theorem product_mem_gridProducts (edges : List Edge) :
    (edges.map Edge.factor).prod ∈ gridProducts edges.length := by
  induction edges with
  | nil => simp [gridProducts]
  | cons edge rest ih =>
    simp only [List.length_cons, gridProducts, List.map_cons, List.prod_cons]
    refine Finset.mem_biUnion.mpr ⟨edge.factor, Finset.mem_Icc.mpr ⟨?_, ?_⟩, ?_⟩
    · unfold Edge.factor
      omega
    · have := edge.multiplier.isLt
      unfold Edge.factor
      omega
    · exact Finset.mem_image.mpr ⟨_, ih, Nat.mul_comm ..⟩

private theorem factorProduct_pos (edges : List Edge) : 0 < (edges.map Edge.factor).prod := by
  induction edges with
  | nil => decide
  | cons edge rest ih =>
    rw [List.map_cons, List.prod_cons]
    exact Nat.mul_pos (Nat.succ_pos _) ih

theorem gridDivisor_mem (edges : List Edge) (length : edges.length = 5)
    (denominator : Nat) (divides : denominator ∣ globalPeriod edges) :
    denominator ∈ gridDenominators := by
  have member := product_mem_gridProducts edges
  rw [length] at member
  unfold gridDenominators
  apply Finset.mem_biUnion.mpr
  refine ⟨(edges.map Edge.factor).prod, member, Nat.mem_divisors.mpr ⟨?_, ?_⟩⟩
  · exact divides.trans (globalPeriod_dvd_factors edges)
  · exact Nat.ne_of_gt (factorProduct_pos edges)

def residueKeys : Finset (Nat × Nat) :=
  gridDenominators.biUnion fun denominator =>
    ((Finset.range denominator).filter (fun numerator => numerator.Coprime denominator)).image
      (fun numerator => (denominator, numerator))

theorem residueKeys_card : residueKeys.card = 16270 := by
  unfold residueKeys
  rw [Finset.card_biUnion]
  · have counts (d : Nat) :
        (((Finset.range d).filter (fun n => n.Coprime d)).image (fun n => (d, n))).card =
          d.totient := by
      rw [Finset.card_image_of_injective]
      · simp [Nat.totient, Nat.coprime_comm]
      · exact fun _ _ equal => congrArg Prod.snd equal
    simp_rw [counts]
    change ∑ d ∈ gridDenominators, d.totient = 16270
    decide +kernel
  · intro left _ right _ different
    apply Finset.disjoint_left.mpr
    intro pair hl hr
    obtain ⟨_, _, hleft⟩ := Finset.mem_image.mp hl
    obtain ⟨_, _, hright⟩ := Finset.mem_image.mp hr
    exact different (congrArg Prod.fst (hleft.trans hright.symm))

/-- Two half-open global cycles have two slots per residue class. Allow one
additional record for the preceding observation on a changed grid. -/
theorem historyCapacity_budget :
    2 * residueKeys.card + 1 = DSP.AHD.Playback.historyCapacity := by
  rw [residueKeys_card]

attribute [local irreducible] gridDenominators residueKeys

/-- Phases admitted by the clock contract. A sample stamp is modeled in
global phase, even when its grid was replaced by a later grid. -/
def SupportedPhase (phase : ℝ) : Prop :=
  ∃ (whole : Int) (residue : ↥residueKeys),
    phase = (whole : ℝ) + (residue.val.2 : ℝ) / (residue.val.1 : ℝ)

theorem gridPhase_supported (edges : List Edge) (length : edges.length = 5)
    (tick : Int) (positive : 0 < globalPeriod edges) :
    SupportedPhase ((tick : ℝ) / (globalPeriod edges : ℝ)) := by
  let period := globalPeriod edges
  let whole := tick / (period : Int)
  let leftover := tick % (period : Int)
  have posInt : 0 < (period : Int) := by exact_mod_cast positive
  have nonnegative : 0 ≤ leftover := Int.emod_nonneg _ (Int.ne_of_gt posInt)
  let n := leftover.toNat
  have leftAt : (n : Int) = leftover := Int.toNat_of_nonneg nonnegative
  have size : n < period := by
    have upper : (n : Int) < (period : Int) := by
      rw [leftAt]
      exact Int.emod_lt_of_pos tick posInt
    exact_mod_cast upper
  let gcd := n.gcd period
  let den := period / gcd
  let num := n / gcd
  have gcdPos : 0 < gcd := Nat.gcd_pos_of_pos_right _ positive
  have denPos : 0 < den := Nat.div_gcd_pos_of_pos_right _ positive
  have numerator : num * gcd = n := Nat.div_mul_cancel (Nat.gcd_dvd_left _ _)
  have denominator : den * gcd = period := Nat.div_mul_cancel (Nat.gcd_dvd_right _ _)
  have below : num < den := by
    apply (Nat.mul_lt_mul_right gcdPos).mp
    rwa [numerator, denominator]
  have coprime : num.Coprime den := Nat.coprime_div_gcd_div_gcd gcdPos
  have denMem : den ∈ gridDenominators :=
    gridDivisor_mem edges length den ⟨gcd, denominator.symm⟩
  have inKeys : (den, num) ∈ residueKeys := by
    unfold residueKeys
    apply Finset.mem_biUnion.mpr
    exact ⟨den, denMem, Finset.mem_image.mpr
      ⟨num, Finset.mem_filter.mpr ⟨Finset.mem_range.mpr below, coprime⟩, rfl⟩⟩
  refine ⟨whole, ⟨(den, num), inKeys⟩, ?_⟩
  have splitInt : leftover + (period : Int) * whole = tick := Int.emod_add_mul_ediv ..
  have splitNat : (n : Int) + (period : Int) * whole = tick := by simpa [leftAt] using splitInt
  have splitReal : (n : ℝ) + (period : ℝ) * (whole : ℝ) = (tick : ℝ) := by exact_mod_cast splitNat
  have nReal : (num : ℝ) * (gcd : ℝ) = (n : ℝ) := by exact_mod_cast numerator
  have dReal : (den : ℝ) * (gcd : ℝ) = (period : ℝ) := by exact_mod_cast denominator
  have nz : (den : ℝ) ≠ 0 := by exact_mod_cast Nat.ne_of_gt denPos
  have pnz : (period : ℝ) ≠ 0 := by exact_mod_cast Nat.ne_of_gt positive
  change (tick : ℝ) / (period : ℝ) = (whole : ℝ) + (num : ℝ) / (den : ℝ)
  field_simp
  rw [← splitReal, ← nReal, ← dReal]
  ring

/-- A half-open interval of length two contains at most two observations
per residue, regardless of which grids supplied the observations. -/
theorem twoCycleCount (latest : ℝ) (observations : Finset ℝ)
    (window : ∀ phase ∈ observations, latest - 2 < phase ∧ phase ≤ latest)
    (grid : ∀ phase ∈ observations, SupportedPhase phase) :
    observations.card ≤ 2 * residueKeys.card := by
  classical
  let whole (p : ↥observations) := Classical.choose (grid p.val p.property)
  let residue (p : ↥observations) := Classical.choose (Classical.choose_spec (grid p.val p.property))
  have represented (p : ↥observations) :
      p.val = (whole p : ℝ) + (residue p).val.2 / ((residue p).val.1 : ℝ) :=
    Classical.choose_spec (Classical.choose_spec (grid p.val p.property))
  let key (p : ↥observations) : Fin 2 × ↥residueKeys :=
    ⟨if p.val ≤ latest - 1 then 0 else 1, residue p⟩
  have injective : Function.Injective key := by
    intro p q same
    have sides := congrArg Prod.fst same
    have parts : residue p = residue q := congrArg Prod.snd same
    have close : p.val - q.val < 1 ∧ q.val - p.val < 1 := by
      obtain ⟨pLo, pHi⟩ := window p.val p.property
      obtain ⟨qLo, qHi⟩ := window q.val q.property
      change (if p.val ≤ latest - 1 then (0 : Fin 2) else 1) =
        (if q.val ≤ latest - 1 then (0 : Fin 2) else 1) at sides
      by_cases a : p.val ≤ latest - 1 <;> by_cases b : q.val ≤ latest - 1 <;>
        simp [a, b] at sides <;> constructor <;> linarith
    have equal : whole p = whole q := by
      rw [represented p, represented q, parts] at close
      by_contra distinct
      rcases lt_or_gt_of_ne distinct with low | high
      · have step : ((whole p : ℝ) + 1) ≤ (whole q : ℝ) := by
          exact_mod_cast Int.add_one_le_iff.mpr low
        linarith [close.2]
      · have step : ((whole q : ℝ) + 1) ≤ (whole p : ℝ) := by
          exact_mod_cast Int.add_one_le_iff.mpr high
        linarith [close.1]
    apply Subtype.ext
    rw [represented p, represented q, parts, equal]
  simpa using Fintype.card_le_of_injective key injective

theorem twoCycleHistory_room (latest : ℝ) (observations : Finset ℝ)
    (window : ∀ phase ∈ observations, latest - 2 < phase ∧ phase ≤ latest)
    (grid : ∀ phase ∈ observations, SupportedPhase phase) :
    observations.card + 1 ≤ DSP.AHD.Playback.historyCapacity := by
  rw [← historyCapacity_budget]
  exact Nat.add_le_add_right (twoCycleCount latest observations window grid) 1

/-- Theory of Time combines a monotone base phase with a nonpositive offset.
Its offset range bounds rewind within an uninterrupted transport run. -/
theorem phaseRewindBound (before after beforeOffset afterOffset : ℝ)
    (monotone : before ≤ after) (beforeNonpositive : beforeOffset ≤ 0)
    (afterBound : -2 ≤ afterOffset) :
    (before + beforeOffset) - (after + afterOffset) ≤ 2 := by
  linarith

end Nonagon.ClockTopology
