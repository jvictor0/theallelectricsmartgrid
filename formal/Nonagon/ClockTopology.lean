import Nonagon.Time
import Mathlib.Data.Nat.GCD.Basic

namespace Nonagon.ClockTopology

/-- The five non-root loops in native index order. A parent offset counts from
the first loop after this edge, so each parent is computed before its child. -/
structure Edge where
  parentOffset : Nat
  multiplier : Fin 5

def Edge.factor (edge : Edge) : Nat := edge.multiplier.val + 1

def ratios : List Edge → List Nat
  | [] => [1]
  | edge :: rest =>
    let tail := ratios rest
    (tail[edge.parentOffset]?.getD 1 * edge.factor) :: tail

private def product : List Edge → Nat
  | [] => 1
  | edge :: rest => product rest * edge.factor

private theorem product_range (edges : List Edge) :
    0 < product edges ∧ product edges ≤ 5 ^ edges.length := by
  induction edges with
  | nil => decide
  | cons edge rest ih =>
    have factor : 0 < edge.factor ∧ edge.factor ≤ 5 := by
      unfold Edge.factor
      have := edge.multiplier.isLt
      omega
    refine ⟨Nat.mul_pos ih.1 factor.1, ?_⟩
    change product rest * edge.factor ≤ 5 ^ (rest.length + 1)
    rw [pow_succ]
    exact Nat.mul_le_mul ih.2 factor.2

private theorem ratio_dvd_product (edges : List Edge) (ratio : Nat) (mem : ratio ∈ ratios edges) :
    ratio ∣ product edges := by
  induction edges generalizing ratio with
  | nil => simpa [ratios, product] using mem
  | cons edge rest ih =>
    rw [ratios, List.mem_cons] at mem
    change ratio ∣ product rest * edge.factor
    rcases mem with rfl | mem
    · have parent : (ratios rest)[edge.parentOffset]?.getD 1 ∣ product rest := by
        cases get : (ratios rest)[edge.parentOffset]? with
        | none => exact Nat.one_dvd _
        | some parent =>
          exact ih parent (List.mem_of_getElem? get)
      obtain ⟨factor, eq⟩ := parent
      exact ⟨factor, by rw [eq]; ac_rfl⟩
    · exact (ih ratio mem).trans (dvd_mul_right _ _)

private theorem lcm_dvd {bound : Nat} (rs : List Nat) (acc : Nat) (seed : acc ∣ bound)
    (each : ∀ ratio ∈ rs, ratio ∣ bound) : rs.foldl Nat.lcm acc ∣ bound := by
  induction rs generalizing acc with
  | nil => exact seed
  | cons head tail ih =>
    apply ih _ (Nat.lcm_dvd seed (each head List.mem_cons_self))
    exact fun ratio mem => each ratio (List.mem_cons_of_mem _ mem)

private theorem dvd_lcm (rs : List Nat) (acc : Nat) :
    acc ∣ rs.foldl Nat.lcm acc ∧ ∀ ratio ∈ rs, ratio ∣ rs.foldl Nat.lcm acc := by
  induction rs generalizing acc with
  | nil => simp
  | cons head tail ih =>
    have result := ih (Nat.lcm acc head)
    refine ⟨(Nat.dvd_lcm_left _ _).trans result.1, fun ratio mem => ?_⟩
    rcases List.mem_cons.mp mem with rfl | mem
    · exact (Nat.dvd_lcm_right _ _).trans result.1
    · exact result.2 ratio mem

def globalPeriod (edges : List Edge) : Nat := (ratios edges).foldl Nat.lcm 1

theorem globalPeriod_dvd_factors (edges : List Edge) :
    globalPeriod edges ∣ (edges.map Edge.factor).prod := by
  have productEq : (edges.map Edge.factor).prod = product edges := by
    induction edges with
    | nil => rfl
    | cons edge rest ih => simp [product, ih, Nat.mul_comm]
  rw [productEq]
  exact lcm_dvd _ _ (Nat.one_dvd _) (ratio_dvd_product edges)

/-- The accepted parents are later loops and their multipliers are in `[1,5]`.
Every intermediate ratio and the global LCM divide the product of edge factors. -/
theorem period_range (edges : List Edge) (length : edges.length = 5)
    (ratio : Nat) (mem : ratio ∈ ratios edges) :
    0 < ratio ∧ ratio ≤ 3125 ∧ 0 < globalPeriod edges ∧ globalPeriod edges ≤ 3125 ∧
      0 < globalPeriod edges / ratio ∧ globalPeriod edges / ratio ≤ 3125 := by
  have bounds := product_range edges
  have upper : product edges ≤ 3125 := by simpa [length] using bounds.2
  have rDiv := ratio_dvd_product edges ratio mem
  have gDiv : globalPeriod edges ∣ product edges :=
    lcm_dvd _ _ (Nat.one_dvd _) (ratio_dvd_product edges)
  have ratioPos : 0 < ratio := Nat.pos_of_dvd_of_pos rDiv bounds.1
  have globalPos : 0 < globalPeriod edges := Nat.pos_of_dvd_of_pos gDiv bounds.1
  have globalLe := Nat.le_trans (Nat.le_of_dvd bounds.1 gDiv) upper
  have rGlobal : ratio ∣ globalPeriod edges := (dvd_lcm (ratios edges) 1).2 ratio mem
  exact ⟨ratioPos, Nat.le_trans (Nat.le_of_dvd bounds.1 rDiv) upper, globalPos, globalLe,
    Nat.div_pos (Nat.le_of_dvd globalPos rGlobal) ratioPos, Nat.le_trans (Nat.div_le_self ..) globalLe⟩

theorem period_fits (edges : List Edge) (length : edges.length = 5)
    (ratio : Nat) (mem : ratio ∈ ratios edges) :
    ∃ period : PeriodTicks, period.val = globalPeriod edges / ratio := by
  have bounds := period_range edges length ratio mem
  exact ⟨⟨_, bounds.2.2.2.2.1, lt_of_le_of_lt bounds.2.2.2.2.2 (by decide)⟩, rfl⟩

end Nonagon.ClockTopology
