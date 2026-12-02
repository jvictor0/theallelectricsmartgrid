import DSP.AHD.IntegratorProofs
import DSP.AHD.SegmentError

namespace DSP.AHD.SegmentError

open MeasureTheory

noncomputable section

/-- Directed phase legs in playback order. Each pair stores the departing
and arriving phase of one sample. -/
def Grid.legs {h a b : ℝ} (grid : Grid h a b) (forward : Bool) : List (ℝ × ℝ) :=
  match grid with
  | .nil _ => []
  | .cons (a := a) (b := mid) _ _ rest =>
    if forward then (a, mid) :: rest.legs forward else rest.legs forward ++ [(mid, a)]

private def legProgress (rate : ℝ → ℝ) (leg : ℝ × ℝ) : ℝ :=
  (leg.2 - leg.1) * rate leg.2

private theorem Grid.legs_progress {h a b : ℝ} (grid : Grid h a b) (rate : ℝ → ℝ)
    (forward : Bool) :
    ((grid.legs forward).map (legProgress rate)).sum =
      if forward then grid.progress rate true else -grid.progress rate false := by
  cases forward
  · induction grid with
    | nil => simp [Grid.legs, Grid.progress]
    | cons _ _ rest ih =>
      simp only [Grid.legs, Bool.false_eq_true, if_false, List.map_append, List.sum_append,
        List.map_cons, List.map_nil, List.sum_cons, List.sum_nil, add_zero] at ih ⊢
      rw [ih]
      simp only [Grid.progress, rectangle, legProgress, Bool.false_eq_true, if_false]
      ring
  · induction grid with
    | nil => simp [Grid.legs, Grid.progress]
    | cons _ _ rest ih =>
      simp only [Grid.legs, if_true, List.map_cons, List.sum_cons] at ih ⊢
      rw [ih]
      rfl

private theorem Grid.arrival_mem {h a b : ℝ} (grid : Grid h a b) (forward : Bool)
    {leg : ℝ × ℝ} (member : leg ∈ grid.legs forward) : leg.2 ∈ Set.Icc a b := by
  induction grid with
  | nil => simp [Grid.legs] at member
  | @cons a mid b ordered _ rest ih =>
    cases forward
    · simp only [Grid.legs, Bool.false_eq_true, if_false, List.mem_append, List.mem_singleton] at member
      rcases member with tail | rfl
      · exact ⟨ordered.trans (ih tail).1, (ih tail).2⟩
      · exact ⟨le_rfl, ordered.trans rest.ordered⟩
    · simp only [Grid.legs, if_true, List.mem_cons] at member
      rcases member with rfl | tail
      · exact ⟨ordered, rest.ordered⟩
      · exact ⟨ordered.trans (ih tail).1, (ih tail).2⟩

private def atPosition (s : Memory ℝ) (position : ℝ) : Memory ℝ :=
  let next := { s with position }
  { next with rawOutput := stageOutput next }

/-- One ordinary shared integrator step with the controls at the arriving phase. -/
def sample (inputAt : ℝ → Input ℝ) (s : Memory ℝ) (leg : ℝ × ℝ) : Memory ℝ :=
  ((advancePhase (advance id) { inputAt leg.2 with deltaPhase := leg.2 - leg.1 }).run s).2

/-- Run the exact-real specialization of the phase step used by generated
ordinary AHD playback, supplying the settings at each arriving phase. -/
def Grid.render {h a b : ℝ} (grid : Grid h a b) (inputAt : ℝ → Input ℝ)
    (forward : Bool) (s : Memory ℝ) : Memory ℝ :=
  (grid.legs forward).foldl (sample inputAt) s

private def Interior (s : Memory ℝ) (position : ℝ) : Prop :=
  0 < position ∧ position < 1 ∧ (s.stage = attack → s.startOutput ≤ position)

/-- A condition on the input rate and grid alone. Each arriving sample's
predicted position stays in the stage and respects the attack floor. -/
def Grid.StaysInStage {h a b : ℝ} (grid : Grid h a b) (rate : ℝ → ℝ)
    (forward : Bool) (s : Memory ℝ) : Prop :=
  ∀ n < (grid.legs forward).length,
    Interior s (s.position + (((grid.legs forward).take (n + 1)).map (legProgress rate)).sum)

private theorem sample_eq (inputAt : ℝ → Input ℝ) (rate : ℝ → ℝ) (s : Memory ℝ)
    (leg : ℝ × ℝ) (active : activeStage s)
    (sampled : (travelFor s (inputAt leg.2)).positionRate s.stage = rate leg.2)
    (positive : 0 < rate leg.2) (inside : Interior s (s.position + legProgress rate leg)) :
    sample inputAt s leg = atPosition s (s.position + legProgress rate leg) := by
  let i := { inputAt leg.2 with deltaPhase := leg.2 - leg.1 }
  have sameRate : (travelFor s i).positionRate s.stage = rate leg.2 := sampled
  have ratePositive : 0 < (travelFor s i).positionRate s.stage := sameRate.symm ▸ positive
  have holdPositive (holding : s.stage = hold) : 0 < (travelFor s i).holdPhase := by
    apply one_div_pos.mp
    simpa [Travel.positionRate, holding, (by decide : hold ≠ attack)] using ratePositive
  have within : 0 < s.position + i.deltaPhase * (travelFor s i).positionRate s.stage ∧
      s.position + i.deltaPhase * (travelFor s i).positionRate s.stage < 1 := by
    rw [sameRate]
    exact ⟨inside.1, inside.2.1⟩
  have floor (attacking : s.stage = attack) :
      s.startOutput ≤ s.position + i.deltaPhase * i.attackIncrement := by
    have attackRate : i.attackIncrement = rate leg.2 := by
      simpa [travelFor, Travel.positionRate, attacking] using sameRate
    rw [attackRate]
    exact inside.2.2 attacking
  have updated := advancePhase_interior i s active holdPositive ratePositive within floor
  simpa only [sameRate, sample, atPosition, legProgress, i] using updated

private theorem render_eq (inputAt : ℝ → Input ℝ) (rate : ℝ → ℝ) (legs : List (ℝ × ℝ))
    (s : Memory ℝ) (active : activeStage s) (raw : s.rawOutput = stageOutput s)
    (sampled : ∀ leg ∈ legs, (travelFor s (inputAt leg.2)).positionRate s.stage = rate leg.2)
    (positive : ∀ leg ∈ legs, 0 < rate leg.2)
    (inside : ∀ n < legs.length,
      Interior s (s.position + ((legs.take (n + 1)).map (legProgress rate)).sum)) :
    legs.foldl (sample inputAt) s = atPosition s (s.position + (legs.map (legProgress rate)).sum) := by
  induction legs generalizing s with
  | nil => simp [atPosition, ← raw]
  | cons first rest ih =>
    let next := atPosition s (s.position + legProgress rate first)
    have firstInside : Interior s (s.position + legProgress rate first) := by
      simpa using inside 0 (by simp)
    have firstStep : sample inputAt s first = next :=
      sample_eq inputAt rate s first active (sampled first (by simp)) (positive first (by simp)) firstInside
    have remainingRates (leg : ℝ × ℝ) (member : leg ∈ rest) :
        (travelFor next (inputAt leg.2)).positionRate next.stage = rate leg.2 :=
      sampled leg (List.mem_cons_of_mem first member)
    have remainingInside (n : ℕ) (hn : n < rest.length) :
        Interior next (next.position + ((rest.take (n + 1)).map (legProgress rate)).sum) := by
      have safe := inside (n + 1) (by simpa using Nat.succ_lt_succ hn)
      simpa [Interior, next, atPosition, add_assoc] using safe
    have remaining := ih next active rfl remainingRates
      (fun leg member => positive leg (List.mem_cons_of_mem first member)) remainingInside
    simp only [List.foldl_cons, List.map_cons, List.sum_cons, firstStep, remaining]
    simp [next, atPosition, add_assoc, stageOutput]

/-- The actual sequence of stage updates adds exactly the signed endpoint
sum while the stage remains active. -/
theorem Grid.render_eq_progress {h a b : ℝ} (grid : Grid h a b) (inputAt : ℝ → Input ℝ)
    (rate : ℝ → ℝ) (forward : Bool) (s : Memory ℝ)
    (active : activeStage s) (raw : s.rawOutput = stageOutput s)
    (sampled : ∀ q ∈ Set.Icc a b, (travelFor s (inputAt q)).positionRate s.stage = rate q)
    (positive : ∀ q ∈ Set.Icc a b, 0 < rate q) (inside : grid.StaysInStage rate forward s) :
    grid.render inputAt forward s = atPosition s
      (s.position + if forward then grid.progress rate true else -grid.progress rate false) := by
  unfold Grid.render
  rw [render_eq inputAt rate _ s active raw
    (fun _ member => sampled _ (grid.arrival_mem forward member))
    (fun _ member => positive _ (grid.arrival_mem forward member)) inside, grid.legs_progress]

/-- Exact integration in the same stage, using the same starting position. -/
def Grid.analog {h a b : ℝ} (_ : Grid h a b) (rate : ℝ → ℝ) (forward : Bool)
    (s : Memory ℝ) : Memory ℝ :=
  atPosition s (s.position + if forward then (∫ q in a..b, rate q) else -(∫ q in a..b, rate q))

private theorem level_error_le {s : Memory ℝ} (active : activeStage s) (x y : ℝ) :
    |(atPosition s x).rawOutput - (atPosition s y).rawOutput| ≤ |x - y| := by
  rcases active with attacking | holding | decaying
  · simp [atPosition, stageOutput, isStage, attacking]
  · simp [atPosition, stageOutput, isStage, holding]
  · simp only [atPosition, stageOutput, isStage, decaying, decay, attack, hold]
    change |1 - x - (1 - y)| ≤ |x - y|
    rw [show 1 - x - (1 - y) = y - x by ring, abs_sub_comm]

/-- The raw-level error of the shared AHD integrator is bounded by the
quadrature error for the stage it stays in. Either travel direction uses
the rate sampled at the arriving phase. -/
theorem Grid.render_error_le_quadrature {h a b : ℝ} (grid : Grid h a b) (inputAt : ℝ → Input ℝ)
    (rate : ℝ → ℝ) (forward : Bool) (s : Memory ℝ)
    (active : activeStage s) (raw : s.rawOutput = stageOutput s)
    (sampled : ∀ q ∈ Set.Icc a b, (travelFor s (inputAt q)).positionRate s.stage = rate q)
    (positive : ∀ q ∈ Set.Icc a b, 0 < rate q) (inside : grid.StaysInStage rate forward s) :
    |(grid.render inputAt forward s).rawOutput - (grid.analog rate forward s).rawOutput| ≤
      |grid.progress rate forward - ∫ q in a..b, rate q| := by
  rw [grid.render_eq_progress inputAt rate forward s active raw sampled positive inside, Grid.analog]
  apply (level_error_le active _ _).trans
  cases forward <;> simp only [Bool.false_eq_true, if_false, if_true]
  · rw [show s.position + -grid.progress rate false - (s.position + -(∫ q in a..b, rate q)) =
      -(grid.progress rate false - ∫ q in a..b, rate q) by ring, abs_neg]
  · rw [show s.position + grid.progress rate true - (s.position + ∫ q in a..b, rate q) =
      grid.progress rate true - ∫ q in a..b, rate q by ring]

/-- Within one monotone stage, the implementation's level differs from the
continuous phase integral by at most half the slope bound times the maximum
sample step times the phase distance. -/
theorem Grid.render_error_lipschitz {h a b : ℝ} (grid : Grid h a b) (inputAt : ℝ → Input ℝ)
    {rate : ℝ → ℝ} {L : NNReal} (lip : LipschitzOnWith L rate (Set.Icc a b))
    (forward : Bool) (s : Memory ℝ) (active : activeStage s) (raw : s.rawOutput = stageOutput s)
    (sampled : ∀ q ∈ Set.Icc a b, (travelFor s (inputAt q)).positionRate s.stage = rate q)
    (positive : ∀ q ∈ Set.Icc a b, 0 < rate q) (inside : grid.StaysInStage rate forward s) :
    |(grid.render inputAt forward s).rawOutput - (grid.analog rate forward s).rawOutput| ≤
      (L : ℝ) * h * (b - a) / 2 :=
  (grid.render_error_le_quadrature inputAt rate forward s active raw sampled positive inside).trans
    (grid.error_lipschitz lip forward)

theorem Grid.render_error_sobolev {h a b : ℝ} (grid : Grid h a b) (inputAt : ℝ → Input ℝ)
    {rate derivative : ℝ → ℝ} (mesh : 0 ≤ h) (continuous : ContinuousOn rate (Set.Icc a b))
    (derivativeInt : IntervalIntegrable derivative volume a b)
    (squareInt : IntervalIntegrable (fun t => derivative t ^ 2) volume a b)
    (primitive : HasIntegralDerivative rate derivative a b)
    (forward : Bool) (s : Memory ℝ) (active : activeStage s) (raw : s.rawOutput = stageOutput s)
    (sampled : ∀ q ∈ Set.Icc a b, (travelFor s (inputAt q)).positionRate s.stage = rate q)
    (positive : ∀ q ∈ Set.Icc a b, 0 < rate q) (inside : grid.StaysInStage rate forward s) :
    |(grid.render inputAt forward s).rawOutput - (grid.analog rate forward s).rawOutput| ≤
      h * Real.sqrt (b - a) * Real.sqrt (∫ q in a..b, derivative q ^ 2) :=
  (grid.render_error_le_quadrature inputAt rate forward s active raw sampled positive inside).trans
    (grid.error_sobolev mesh continuous derivativeInt squareInt primitive forward)

theorem Grid.render_error_modulus {h a b : ℝ} (grid : Grid h a b) (inputAt : ℝ → Input ℝ)
    {rate modulus : ℝ → ℝ} (continuous : ContinuousOn rate (Set.Icc a b))
    (monotone : MonotoneOn modulus (Set.Ici 0)) (oscillation : HasModulus rate modulus a b)
    (forward : Bool) (s : Memory ℝ) (active : activeStage s) (raw : s.rawOutput = stageOutput s)
    (sampled : ∀ q ∈ Set.Icc a b, (travelFor s (inputAt q)).positionRate s.stage = rate q)
    (positive : ∀ q ∈ Set.Icc a b, 0 < rate q) (inside : grid.StaysInStage rate forward s) :
    |(grid.render inputAt forward s).rawOutput - (grid.analog rate forward s).rawOutput| ≤
      (b - a) * modulus h :=
  (grid.render_error_le_quadrature inputAt rate forward s active raw sampled positive inside).trans
    (grid.error_modulus continuous monotone oscillation forward)

end
end DSP.AHD.SegmentError
