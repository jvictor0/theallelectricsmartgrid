import PhaseTime.InverseIndexProofs

namespace PhaseTime.InverseRuntime

noncomputable section
attribute [local instance] exactArithmetic

@[reducible] local instance {n : Nat} : Access ℝ n (State ℝ ℝ n) := modelAccess

/-- The synthetic observation obtained by stopping a forward sample at a
    grid line. Its timestamp is the one computed by the scatter body. -/
def prefixObservation (previous next : Point ℝ) (res : ℝ) (last : Int) : Point ℝ :=
  ⟨(last : ℝ) / res, (edgeAt (Rise.left previous res) (Rise.right next res) last).time⟩

structure PrefixObservationFacts (F : ℝ → ℝ) (res : ℝ) (previous next : Point ℝ)
    (last : Int) : Prop where
  forward : previous.phase < (prefixObservation previous next res last).phase
  time_le : (prefixObservation previous next res last).time ≤ next.time
  scaled : Rise.right (prefixObservation previous next res last) res =
    edgeAt (Rise.left previous res) (Rise.right next res) last
  onTrajectory : F (prefixObservation previous next res last).time =
    (prefixObservation previous next res last).phase * res
  segment : SampleSegment F res previous (prefixObservation previous next res last)

-- @cpp write_batch: each yielded step publishes one batch through commitBatchUsingM.
/-- A revision boundary reached by executing the actual bounded scatter step
    in its exact arithmetic interpretation. Only yielded steps publish cells. -/
inductive BatchPublication {n : Nat} (left right : Point ℝ) (first last : GridIndex) :
    State ℝ ℝ n → GridCursor first last → State ℝ ℝ n → GridCursor first last → Prop
  | start (s cursor) : BatchPublication left right first last s cursor s cursor
  | batch {s immediate after : State ℝ ℝ n} {start next cursor : GridCursor first last}
      (yielded : (boundedScatterStepM left right first last start).run s =
        (.yield next, immediate))
      (laterBatches : BatchPublication left right first last immediate next after cursor) :
      BatchPublication left right first last s start after cursor

private theorem yielded_batch {n : Nat} {left right : Point ℝ} {first last : GridIndex}
    {s after : State ℝ ℝ n} {start next : GridCursor first last}
    (yielded : (boundedScatterStepM left right first last start).run s = (.yield next, after)) :
    let count := min batchCapacity (last.val - start.val + 1).toNat
    start.val ≤ last.val ∧ next.val = start.val + (count : Int) ∧
      after.payload = commitBatch s.payload left right start.val (count - 1) := by
  by_cases active : start.val ≤ last.val
  · have step := (boundedStep_run s left right first last start active).symm.trans yielded
    cases step
    exact ⟨active, rfl, rfl⟩
  · have finished : ¬ 0 < gridRemaining first last start := by
      change ¬ 0 < last.val - start.val + 1
      omega
    have done : (boundedScatterStepM left right first last start).run s = (.done start, s) := by
      simp only [boundedScatterStepM, dif_neg finished]
      rfl
    rw [done] at yielded
    cases yielded

/-- Stopping after a yielded step uses the same batch partition as scattering
    the consumed prefix in isolation, including a short final batch. -/
theorem BatchPublication.normalized {n : Nat} {left right : Point ℝ} {first last : GridIndex}
    {s after : State ℝ ℝ n} {start cursor : GridCursor first last}
    (batches : BatchPublication left right first last s start after cursor) :
    start.val ≤ cursor.val ∧ after.payload =
      scatter s.payload left right start.val (cursor.val - start.val).toNat := by
  induction batches with
  | start s cursor => simp [scatter]
  | @batch s immediate after start next cursor yielded rest ih =>
    let remaining := (last.val - start.val + 1).toNat
    let count := min batchCapacity remaining
    let processed := (cursor.val - start.val).toNat
    obtain ⟨active, advanced, cells⟩ := yielded_batch yielded
    have ahead : next.val ≤ cursor.val := ih.1
    have cursorBound := cursor.property.2
    have countPos : 0 < count := by
      have : 0 < remaining := by dsimp [remaining]; omega
      simp [count, batchCapacity, this]
    have ordered : start.val ≤ cursor.val := by change next.val = start.val + (count : Int) at advanced; omega
    have used : processed = count + (cursor.val - next.val).toNat := by
      change next.val = start.val + (count : Int) at advanced
      dsimp only [processed]
      omega
    have processedPos : 0 < processed := by omega
    have partition : min batchCapacity processed = count := by
      by_cases full : batchCapacity ≤ remaining
      · have fullCount : count = batchCapacity := Nat.min_eq_left full
        exact (Nat.min_eq_left (by omega)).trans fullCount.symm
      · have finalCount : count = remaining := Nat.min_eq_right (by omega)
        have right : next.val = last.val + 1 := by
          change next.val = start.val + (count : Int) at advanced
          dsimp only [remaining] at finalCount
          omega
        have all : processed = remaining := by
          dsimp only [processed, remaining]
          omega
        rw [all]
    refine ⟨ordered, ?_⟩
    change after.payload = scatter s.payload left right start.val processed
    rw [scatter, dif_pos processedPos, partition]
    rw [ih.2, cells]
    change next.val = start.val + (count : Int) at advanced
    change scatter (commitBatch s.payload left right start.val (count - 1)) left right
        next.val (cursor.val - next.val).toNat =
      scatter (commitBatch s.payload left right start.val (count - 1)) left right
        (start.val + (count : Int)) (processed - count)
    have exitCount : processed - count = (cursor.val - next.val).toNat := by omega
    rw [← advanced, exitCount]

/-- With at most eight cells of forward travel in one sample, a grid batch
    has finished the scatter or left just the last edge. The latter occurs
    only when both ends lie on grid lines exactly eight cells apart. -/
theorem BatchPublication.eight_cell_span {n : Nat} {left right : Point ℝ}
    {first last : GridIndex} {s after : State ℝ ℝ n} {start cursor : GridCursor first last}
    (batches : BatchPublication left right first last s start after cursor)
    (atFirst : start.val = ⌈left.phase⌉) (atLast : last.val = ⌊right.phase⌋)
    (advanced : start.val < cursor.val) (travel : right.phase - left.phase ≤ 8) :
    cursor.val = last.val + 1 ∨
      (cursor.val = last.val ∧ left.phase = (start.val : ℝ) ∧
        right.phase = (last.val : ℝ) ∧ right.phase - left.phase = 8) := by
  have leftBound : left.phase ≤ (start.val : ℝ) := by rw [atFirst]; exact Int.le_ceil _
  have rightBound : (last.val : ℝ) ≤ right.phase := by rw [atLast]; exact Int.floor_le _
  have span : last.val ≤ start.val + 8 := by
    exact_mod_cast (show (last.val : ℝ) ≤ (start.val : ℝ) + 8 by linarith)
  by_cases finished : cursor.val = last.val + 1
  · exact Or.inl finished
  right
  have cursorBound := cursor.property.2
  cases batches with
  | start => omega
  | @batch _ _ _ start next cursor yielded rest =>
    obtain ⟨active, step, _⟩ := yielded_batch yielded
    have ordered := rest.normalized.1
    simp only [batchCapacity] at step
    have full : 8 < (last.val - start.val + 1).toNat := by
      by_contra! fits
      rw [Nat.min_eq_right fits] at step
      omega
    rw [Nat.min_eq_left full.le] at step
    have distance : last.val = start.val + 8 := by omega
    have realDistance : (last.val : ℝ) = (start.val : ℝ) + 8 := by exact_mod_cast distance
    exact ⟨by omega, by linarith, by linarith, by linarith⟩

private theorem commitTail_frontier {n : Nat} (s : Published ℝ ℝ n) (left right : Point ℝ)
    (first : Int) (count : Nat) :
    (commitTail s left right (edgeAt left right first) first count).frontier =
      some (edgeAt left right (first + (count : Int))) := by
  induction count generalizing s first with
  | zero => simp [commitTail]
  | succ count ih =>
    simp only [commitTail]
    rw [ih]
    congr 2
    omega

private theorem commitBatch_frontier {n : Nat} (s : Published ℝ ℝ n) (left right : Point ℝ)
    (first : Int) (count : Nat) :
    (commitBatch s left right first count).frontier = some (edgeAt left right (first + (count : Int))) := by
  unfold commitBatch
  exact commitTail_frontier _ _ _ _ _

theorem scatter_frontier {n : Nat} (s : Published ℝ ℝ n) (left right : Point ℝ)
    (first : Int) (count : Nat) (positive : 0 < count) :
    (scatter s left right first count).frontier = some (edgeAt left right (first + (count : Int) - 1)) := by
  induction count using Nat.strong_induction_on generalizing s first with
  | h count ih =>
    let batch := min batchCapacity count
    have batchPos : 0 < batch := by simp [batch, batchCapacity, positive]
    have batchLe : batch ≤ count := Nat.min_le_right _ _
    rw [scatter, dif_pos positive]
    change (scatter (commitBatch s left right first (batch - 1)) left right
      (first + (batch : Int)) (count - batch)).frontier = _
    by_cases rest : count - batch = 0
    · rw [rest, scatter, dif_neg (by omega : ¬ 0 < (0 : Nat)), commitBatch_frontier]
      congr 2
      omega
    · rw [ih (count - batch) (by omega) _ _ (by omega)]
      congr 2
      omega

private theorem commitTail_same_edges {n : Nat} (s : Published ℝ ℝ n) (left right short edge : Point ℝ)
    (index : Int) (count : Nat)
    (same : ∀ i, edgeAt left short i = edgeAt left right i) :
    commitTail s left short edge index count = commitTail s left right edge index count := by
  induction count generalizing s edge index with
  | zero => rfl
  | succ count ih =>
    simp only [commitTail, same]
    exact ih _ _ _

private theorem commitBatch_same_edges {n : Nat} (s : Published ℝ ℝ n) (left right short : Point ℝ)
    (index : Int) (count : Nat)
    (same : ∀ i, edgeAt left short i = edgeAt left right i) :
    commitBatch s left short index count = commitBatch s left right index count := by
  unfold commitBatch
  simp only [same]
  exact commitTail_same_edges _ _ _ _ _ _ _ same

private theorem scatter_same_edges {n : Nat} (s : Published ℝ ℝ n) (left right short : Point ℝ)
    (index : Int) (count : Nat)
    (same : ∀ i, edgeAt left short i = edgeAt left right i) :
    scatter s left short index count = scatter s left right index count := by
  induction count using Nat.strong_induction_on generalizing s index with
  | h count ih =>
    by_cases active : 0 < count
    · have batchPositive : 0 < min batchCapacity count := by simp [batchCapacity, active]
      let batch := min batchCapacity count
      have step (stop : Point ℝ) :
          scatter s left stop index count =
            scatter (commitBatch s left stop index (batch - 1)) left stop
              (index + (batch : Int)) (count - batch) := by
        rw [scatter, dif_pos active]
        rfl
      rw [step short, step right, commitBatch_same_edges _ _ _ _ _ _ same]
      exact ih _ (by omega) _ _
    · have stop (endPoint : Point ℝ) : scatter s left endPoint index count = s := by
        rw [scatter, dif_neg active]
      rw [stop short, stop right]

private theorem edgeAt_shorter {left right : Point ℝ} (last : Int) (index : Int)
    (forward : left.phase < right.phase) (above : left.phase < (last : ℝ)) :
    edgeAt left (edgeAt left right last) index = edgeAt left right index := by
  have width : right.phase - left.phase ≠ 0 := (sub_pos.mpr forward).ne'
  have shortened : (last : ℝ) - left.phase ≠ 0 := (sub_pos.mpr above).ne'
  suffices timeEq : interpolate left ⟨(last : ℝ), interpolate left right (last : ℝ)⟩ (index : ℝ) =
      interpolate left right (index : ℝ) by
    exact congrArg (fun time => (⟨(index : ℝ), time⟩ : Point ℝ)) timeEq
  unfold interpolate interpolateUsing
  dsimp
  field_simp
  ring

theorem opened_same {n : Nat} (s : State ℝ ℝ n) (previous next other : Point ℝ) (res : ℝ) :
    Rise.opened s previous next res = Rise.opened s previous other res := by
  unfold Rise.opened
  split
  · simp [beginBranch, State.observe, State.highest]
    repeat first | rfl | split
  · rfl

theorem prefixObservation_facts {F : ℝ → ℝ} {res : ℝ} {previous next : Point ℝ}
    (segment : SampleSegment F res previous next) (positive : 0 < res)
    (forward : previous.phase < next.phase) (last : Int)
    (above : previous.phase * res < (last : ℝ)) (below : (last : ℝ) ≤ next.phase * res) :
    PrefixObservationFacts F res previous next last := by
  let short := prefixObservation previous next res last
  let width := next.phase * res - previous.phase * res
  let alpha := ((last : ℝ) - previous.phase * res) / width
  have width_pos : 0 < width := sub_pos.mpr (mul_lt_mul_of_pos_right forward positive)
  have alpha_pos : 0 < alpha := div_pos (sub_pos.mpr above) width_pos
  have alpha_le : alpha ≤ 1 := by
    apply (div_le_iff₀ width_pos).2
    rw [one_mul]
    exact sub_le_sub_right below _
  have phase : short.phase * res = (last : ℝ) :=
    div_mul_cancel₀ _ positive.ne'
  have time : short.time = previous.time + alpha * (next.time - previous.time) := rfl
  have alpha_width : alpha * width = (last : ℝ) - previous.phase * res :=
    div_mul_cancel₀ _ width_pos.ne'
  have duration_pos : 0 < next.time - previous.time := sub_pos.mpr segment.1
  refine ⟨?_, ?_, ?_, ?_, ?_⟩
  · change previous.phase < (last : ℝ) / res
    exact (lt_div_iff₀ positive).2 above
  · change short.time ≤ next.time
    rw [time]
    calc
      previous.time + alpha * (next.time - previous.time) ≤
          previous.time + 1 * (next.time - previous.time) :=
        add_le_add_right (mul_le_mul_of_nonneg_right alpha_le duration_pos.le) _
      _ = next.time := by ring
  · change Point.mk (short.phase * res) short.time = Point.mk (last : ℝ) short.time
    rw [phase]
  · change F short.time = short.phase * res
    rw [time, phase, segment.2 alpha alpha_pos.le alpha_le]
    change previous.phase * res + alpha * width = (last : ℝ)
    rw [alpha_width]
    ring
  · change SampleSegment F res previous short
    constructor
    · rw [time]
      exact lt_add_of_pos_right _ (mul_pos alpha_pos duration_pos)
    · intro beta beta_nonneg beta_le
      have beta_alpha_le : beta * alpha ≤ 1 := by
        calc
          beta * alpha ≤ 1 * alpha := mul_le_mul_of_nonneg_right beta_le alpha_pos.le
          _ = alpha := one_mul _
          _ ≤ 1 := alpha_le
      have time_arg : previous.time + beta * (short.time - previous.time) =
          previous.time + (beta * alpha) * (next.time - previous.time) := by
        rw [time]
        ring
      rw [time_arg, segment.2 (beta * alpha) (mul_nonneg beta_nonneg alpha_pos.le) beta_alpha_le, phase]
      change previous.phase * res + (beta * alpha) * width =
        previous.phase * res + beta * ((last : ℝ) - previous.phase * res)
      rw [mul_assoc, alpha_width]

/-- The reader-visible payload after a positive prefix is the same as after a
    completed write ending at the last published grid edge. The private writer
    fields can still describe the full observation while the batches run. -/
theorem BatchPublication.replay {n : Nat} {F : ℝ → ℝ} {res : ℝ} {s initial after : State ℝ ℝ n}
    {previous next : Point ℝ} (rise : Rise F res s previous next)
    {first last : GridIndex} {start cursor : GridCursor first last}
    (batches : BatchPublication (Rise.left previous res) (Rise.right next res) first last
      initial start after cursor)
    (initialPayload : initial.payload = Rise.opened s previous next res)
    (atFirst : start.val = Rise.first previous res) (atLast : last.val = Rise.last next res)
    (advanced : start.val < cursor.val)
    (above : previous.phase * res < ((cursor.val - 1 : Int) : ℝ)) :
    let endpoint := cursor.val - 1
    let short := prefixObservation previous next res endpoint
    PrefixObservationFacts F res previous next endpoint ∧
      (write s res short).payload = after.payload ∧
      (write s res short).highest = some (max endpoint (s.highest.getD endpoint)) := by
  let endpoint := cursor.val - 1
  let short := prefixObservation previous next res endpoint
  let count := (cursor.val - start.val).toNat
  have countPositive : 0 < count := by dsimp [count]; omega
  have cursorBound := cursor.property.2
  have endIndex : endpoint = Rise.first previous res + (count : Int) - 1 := by
    dsimp [endpoint, count]
    omega
  have below : (endpoint : ℝ) ≤ next.phase * res := by
    have edgeBound : endpoint ≤ Rise.last next res := by dsimp [endpoint]; omega
    exact (by exact_mod_cast edgeBound : (endpoint : ℝ) ≤ (Rise.last next res : ℝ)).trans
      (Int.floor_le (next.phase * res))
  have facts := prefixObservation_facts rise.segment rise.positive rise.forward endpoint above below
  have shortRise : Rise F res s previous short :=
    ⟨rise.prior, facts.segment, rise.continuous, rise.positive, facts.forward⟩
  have lastEq : Rise.last short res = endpoint := by
    unfold Rise.last
    rw [show Rise.right short res = _ from facts.scaled]
    change ⌊(endpoint : ℝ)⌋ = endpoint
    simp
  have countEq : Rise.count previous short res = count := by
    unfold Rise.count
    rw [lastEq, endIndex]
    omega
  have snapshot := batches.normalized.2
  change after.payload = scatter initial.payload (Rise.left previous res) (Rise.right next res) start.val count
    at snapshot
  rw [initialPayload, atFirst] at snapshot
  have frontier : after.payload.frontier = some (edgeAt (Rise.left previous res)
      (Rise.right next res) endpoint) := by
    rw [snapshot, scatter_frontier _ _ _ _ _ countPositive, ← endIndex]
  have sameSweep :
      scatter (Rise.opened s previous next res) (Rise.left previous res) (Rise.right short res)
          (Rise.first previous res) count =
        scatter (Rise.opened s previous next res) (Rise.left previous res) (Rise.right next res)
          (Rise.first previous res) count := by
    apply scatter_same_edges
    intro index
    rw [show Rise.right short res = _ from facts.scaled]
    exact edgeAt_shorter endpoint index rise.gridOrder above
  refine ⟨facts, ?_, ?_⟩
  · rw [shortRise.payload]
    unfold Rise.out
    rw [countEq, opened_same s previous short next res, sameSweep, ← snapshot, facts.scaled, ← frontier]
  · rw [shortRise.highest]
    unfold Rise.high
    rw [lastEq]

private theorem openVisit_payload {n : Nat} (s : State ℝ ℝ n) (previous next : Point ℝ)
    (res : ℝ) : ((openVisitM (Rise.left previous res)).run (s.observe next)).2.payload =
      Rise.opened s previous next res := by
  rw [openVisitM_run _ _ (fun x => by change decide (x < x) = false; simp)]
  rfl

/-- A successful retained read at a published edge strictly past the left
    observation has an exact preimage by the time of that edge. -/
private theorem batch_read_sound_of_strict {n : Nat} {F : ℝ → ℝ} {res : ℝ}
    {s after : State ℝ ℝ n} {previous next : Point ℝ}
    (history : SampledWrites F res n s) (rise : Rise F res s previous next)
    {first last : GridIndex} {start cursor : GridCursor first last}
    (batches : BatchPublication (Rise.left previous res) (Rise.right next res) first last
      ((openVisitM (Rise.left previous res)).run (s.observe next)).2 start after cursor)
    (atFirst : start.val = Rise.first previous res) (atLast : last.val = Rise.last next res)
    (advanced : start.val < cursor.val)
    (above : previous.phase * res < ((cursor.val - 1 : Int) : ℝ))
    {query cutoff time : ℝ}
    (retained : let high := max (cursor.val - 1) (s.highest.getD (cursor.val - 1))
      high - (n : Int) ≤ ⌊query⌋ ∧ ⌊query⌋ ≤ high ∧ query ≤ ((cursor.val - 1 : Int) : ℝ))
    (found : ((readPayloadM query cutoff).run after).1 = some time) :
    time ≤ (prefixObservation previous next res (cursor.val - 1)).time ∧
      time ≤ cutoff ∧ |F time - query| ≤ 1 ∧
      ∃ exactTime ≤ (prefixObservation previous next res (cursor.val - 1)).time, F exactTime = query := by
  obtain ⟨facts, payload, highest⟩ := batches.replay rise (openVisit_payload _ _ _ _) atFirst atLast advanced above
  let short := prefixObservation previous next res (cursor.val - 1)
  have shortHistory : SampledWrites F res n (write s res short) := by
    apply history.observe short facts.onTrajectory
    intro other member
    rw [rise.prior, Option.mem_some_iff] at member
    subst other
    exact facts.segment
  have phase : short.phase * res = ((cursor.val - 1 : Int) : ℝ) :=
    congrArg Point.phase facts.scaled
  have inWindow : RetainedQuery (write s res short) res query := by
    refine ⟨_, short, highest, write_previous _ _ _, retained.1, retained.2.1, ?_⟩
    rw [phase]
    exact retained.2.2
  rw [readPayloadM_run, ← payload] at found
  exact reachable_read_soundness rise.positive rise.continuous shortHistory
    (write_previous _ _ _) inWindow found

private theorem BatchPublication.single_edge {n : Nat} {left right : Point ℝ}
    {first last : GridIndex} {s after : State ℝ ℝ n} {start cursor : GridCursor first last}
    (batches : BatchPublication left right first last s start after cursor)
    (oneStep : cursor.val = start.val + 1) : last.val = start.val := by
  cases batches with
  | start => omega
  | batch yielded later =>
    obtain ⟨active, step, _⟩ := yielded_batch yielded
    have ordered := later.normalized.1
    have size : min batchCapacity (last.val - start.val + 1).toNat ≤ 1 := by omega
    simp only [batchCapacity] at size
    omega

private theorem BatchPublication.frontier {n : Nat} {left right : Point ℝ}
    {first last : GridIndex} {s after : State ℝ ℝ n} {start cursor : GridCursor first last}
    (batches : BatchPublication left right first last s start after cursor)
    (advanced : start.val < cursor.val) :
    after.payload.frontier = some (edgeAt left right (cursor.val - 1)) := by
  have countPositive : 0 < (cursor.val - start.val).toNat := by omega
  rw [batches.normalized.2, scatter_frontier _ _ _ _ _ countPositive]
  congr 2
  omega

/-- Every grid batch published by the executable writer is sound in exact
    arithmetic, including a single edge at the left observation. Retention
    is measured at the published edge. -/
theorem batch_read_sound {n : Nat} {F : ℝ → ℝ} {res : ℝ}
    {s after : State ℝ ℝ n} {previous next : Point ℝ}
    (history : SampledWrites F res n s) (rise : Rise F res s previous next)
    {first last : GridIndex} {start cursor : GridCursor first last}
    (batches : BatchPublication (Rise.left previous res) (Rise.right next res) first last
      ((openVisitM (Rise.left previous res)).run (s.observe next)).2 start after cursor)
    (atFirst : start.val = Rise.first previous res) (atLast : last.val = Rise.last next res)
    (advanced : start.val < cursor.val) {query cutoff time : ℝ}
    (retained : let high := max (cursor.val - 1) (s.highest.getD (cursor.val - 1))
      high - (n : Int) ≤ ⌊query⌋ ∧ ⌊query⌋ ≤ high ∧ query ≤ ((cursor.val - 1 : Int) : ℝ))
    (found : ((readPayloadM query cutoff).run after).1 = some time) :
    time ≤ (prefixObservation previous next res (cursor.val - 1)).time ∧
      time ≤ cutoff ∧ |F time - query| ≤ 1 ∧
      ∃ exactTime ≤ (prefixObservation previous next res (cursor.val - 1)).time, F exactTime = query := by
  let endpoint := cursor.val - 1
  have below : (endpoint : ℝ) ≤ next.phase * res := by
    have bound := cursor.property.2
    exact (Int.cast_le.mpr (show endpoint ≤ Rise.last next res by dsimp [endpoint]; omega)).trans
      (Int.floor_le (next.phase * res))
  by_cases above : previous.phase * res < (endpoint : ℝ)
  · exact batch_read_sound_of_strict history rise batches atFirst atLast advanced above retained found
  have leftAt : previous.phase * res = (endpoint : ℝ) := by
    apply le_antisymm _ (le_of_not_gt above)
    exact (Int.le_ceil (previous.phase * res)).trans
      (Int.cast_le.mpr (show Rise.first previous res ≤ endpoint by dsimp [endpoint]; omega))
  have firstAt : start.val = endpoint := by
    rw [atFirst]
    simp [Rise.first, Rise.left, leftAt]
  have lastAt : Rise.last next res = endpoint := by
    rw [← atLast, batches.single_edge (by dsimp [endpoint] at firstAt; omega), firstAt]
  have edgeEq : edgeAt (Rise.left previous res) (Rise.right next res) endpoint = Rise.left previous res := by
    have indexExact : (Arithmetic.ofIndex endpoint : ℝ) = endpoint := rfl
    simp [edgeAt, interpolate, interpolateUsing, Rise.left, leftAt, indexExact]
  have publishedTime : (prefixObservation previous next res (cursor.val - 1)).time = previous.time := by
    change (edgeAt (Rise.left previous res) (Rise.right next res) endpoint).time = (Rise.left previous res).time
    rw [edgeEq]
  rw [publishedTime]
  have frontier := batches.frontier advanced
  rw [show cursor.val - 1 = endpoint from rfl, edgeEq] at frontier
  rw [readPayloadM_run] at found
  change readCell (after.payload.cells.get (wrap n ⌊query⌋)) after.payload.seed after.payload.frontier
    ⌊query⌋ query cutoff = some time at found
  rw [frontier] at found
  by_cases atEdge : query = (endpoint : ℝ)
  · have leftPhase : (Rise.left previous res).phase = query := leftAt.trans atEdge.symm
    have onTrajectory : F previous.time = query :=
      (history.previous_exact (by simp [rise.prior])).trans leftPhase
    simp only [readCell, leftPhase, beq_self_eq_true, if_true] at found
    have h : timeWithinCutoff previous.time cutoff = some time := found
    have leCut : Arithmetic.le previous.time cutoff = decide (previous.time ≤ cutoff) := rfl
    by_cases cut : previous.time ≤ cutoff
    · have eq : previous.time = time := by simpa [timeWithinCutoff, leCut, cut] using h
      subst time
      exact ⟨le_rfl, cut, by simp [onTrajectory], previous.time, le_rfl, onTrajectory⟩
    · simp [timeWithinCutoff, leCut, cut] at h
  have before : query < (endpoint : ℝ) := lt_of_le_of_ne retained.2.2 atEdge
  have floorBefore : ⌊query⌋ + 1 ≤ endpoint := by
    have := Int.floor_lt.mpr before
    omega
  have cellAbove : (⌊query⌋ : ℝ) + 1 ≤ (endpoint : ℝ) := by exact_mod_cast floorBefore
  have countEq : Rise.count previous next res = (cursor.val - start.val).toNat := by
    unfold Rise.count
    rw [lastAt, ← atFirst, ← firstAt]
    dsimp [endpoint] at firstAt
    omega
  have complete : (write s res next).payload = { after.payload with frontier := some (Rise.right next res) } := by
    rw [rise.payload]
    unfold Rise.out
    rw [batches.normalized.2, openVisit_payload, countEq, atFirst]
  have inWindow : RetainedQuery (write s res next) res query := by
    have highest := rise.highest
    simp only [Rise.high, lastAt] at highest
    exact ⟨_, next, highest, write_previous _ _ _, retained.1, retained.2.1, before.le.trans below⟩
  have different : (query == (Rise.left previous res).phase) = false := by
    apply beq_eq_false_iff_ne.mpr
    change query ≠ previous.phase * res
    exact before.ne.trans_eq leftAt.symm
  simp only [readCell, different, Bool.false_eq_true, if_false] at found
  cases selected : selectInterval (after.payload.cells.get (wrap n ⌊query⌋)) after.payload.seed
      (some (Rise.left previous res)) ⌊query⌋ query with
  | none => simp [selected] at found
  | some interval =>
    have lookup : readInterval interval.left interval.rightPhase interval.rightTime query cutoff = some time := by
      simpa only [selected, Option.bind] using found
    have completedSelected : let payload := (write s res next).payload
        selectInterval (payload.cells.get (wrap n ⌊query⌋)) payload.seed
          payload.frontier ⌊query⌋ query = some interval := by
      rw [complete]
      change selectInterval _ _ (some (Rise.right next res)) ⌊query⌋ query = some interval
      have leftAbove : (⌊query⌋ : ℝ) + 1 ≤ (Rise.left previous res).phase := cellAbove.trans leftAt.ge
      have rightAbove : (⌊query⌋ : ℝ) + 1 ≤ (Rise.right next res).phase := cellAbove.trans below
      rw [selectInterval_above_cell _ _ _ _ _ (by simpa using rightAbove)]
      rwa [selectInterval_above_cell _ _ _ _ _ (by simpa using leftAbove)] at selected
    have older : ⌊query⌋ < ⌈previous.phase * res⌉ - 1 ∨
        ⌊query⌋ = ⌈previous.phase * res⌉ - 1 ∧
          previous.phase * res = (⌈previous.phase * res⌉ : Int) := by
      rw [leftAt, Int.ceil_intCast]
      rcases lt_or_eq_of_le (show ⌊query⌋ ≤ endpoint - 1 by omega) with older | predecessor
      · exact Or.inl older
      · exact Or.inr ⟨predecessor, rfl⟩
    have certified := retainedCellsCertified_older history
      (history.retained_cells_certified rise.continuous rise.positive) rise.prior le_rfl
      rise.positive rise.forward inWindow older completedSelected
    simpa using read_interval_sound F (⌊query⌋ : Int) ((⌊query⌋ : ℝ) + 1) previous.time
      query cutoff time interval certified lookup

/-- The branch-opening revision uses the same storage actions as the
    generated writer and publishes the left observation as its frontier. -/
theorem openVisit_read_sound {n : Nat} {F : ℝ → ℝ} {res : ℝ}
    {s : State ℝ ℝ n} {previous next : Point ℝ}
    (history : SampledWrites F res n s) (rise : Rise F res s previous next)
    (opens : (!s.hasForward || s.descending) = true) (fractional : Rise.startsInside previous res)
    {query cutoff time : ℝ}
    (retained : let i := Rise.startIndex previous res
      max i (s.highest.getD i) - (n : Int) ≤ ⌊query⌋)
    (below : query ≤ (Rise.left previous res).phase)
    (found : ((readPayloadM query cutoff).run
      ((openVisitM (Rise.left previous res)).run (s.observe next)).2).1 = some time) :
    time ≤ previous.time ∧ time ≤ cutoff ∧ |F time - query| ≤ 1 ∧
      ∃ exactTime ≤ previous.time, F exactTime = query := by
  rw [readPayloadM_run, openVisit_payload] at found
  exact opened_branch_read_sound history rise opens fractional retained below found

end

end PhaseTime.InverseRuntime
