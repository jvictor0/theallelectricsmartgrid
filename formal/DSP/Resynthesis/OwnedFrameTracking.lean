import DSP.Resynthesis.OwnedFrameProjection

namespace DSP.Resynthesis.FrameRuntime

open SpectrumStorage (Lane Bin)

noncomputable section

section Traversal

variable {S T : Type} [left : PVDR.Storage.Traversal S ℝ ℝ 4096]
  [right : PVDR.Storage.Traversal T ℝ ℝ 4096]
  (related : S → T → Prop)

/-- The storage operations used by a phase graph traversal commute with the
projection to the column layout. -/
structure TraversalAgreement : Prop where
  magnitude : ∀ lane bin, RelatedRun related (left.magnitude lane bin) (right.magnitude lane bin)
  previousMagnitude : ∀ lane bin, RelatedRun related (left.previousMagnitude lane bin) (right.previousMagnitude lane bin)
  phase : ∀ lane bin, RelatedRun related (left.phase lane bin) (right.phase lane bin)
  omega : ∀ lane bin, RelatedRun related (left.omega lane bin) (right.omega lane bin)
  gate : ∀ lane bin, RelatedRun related (left.gate lane bin) (right.gate lane bin)
  setGate : ∀ lane bin value, RelatedRun related (left.setGate lane bin value) (right.setGate lane bin value)
  computed : ∀ lane bin, RelatedRun related (left.computed lane bin) (right.computed lane bin)
  link : ∀ lane bin, RelatedRun related (left.link lane bin) (right.link lane bin)
  put : ∀ lane bin value, RelatedRun related (left.put lane bin value) (right.put lane bin value)
  push : ∀ lane entry, RelatedRun related (left.push lane entry) (right.push lane entry)
  pop : ∀ lane, RelatedRun related (left.pop lane) (right.pop lane)
  nextPhase : ∀ lane, RelatedRun related (left.nextPhase lane) (right.nextPhase lane)

variable {related} (h : TraversalAgreement related)
include h

private theorem attach_projects (lane : Lane) (parent : Bin) (neighbor : Option Bin) :
    RelatedRun related (PVDR.Storage.attach lane id parent neighbor) (PVDR.Storage.attach lane id parent neighbor) := by
  cases neighbor with
  | none => exact RelatedRun.pure _
  | some bin =>
    unfold PVDR.Storage.attach
    apply RelatedRun.bind (h.computed lane bin)
    intro computed
    split
    · exact RelatedRun.pure _
    · apply RelatedRun.bind (h.link lane parent)
      intro root
      apply RelatedRun.bind (h.phase lane bin)
      intro _
      apply RelatedRun.bind (h.phase lane parent)
      intro _
      apply RelatedRun.bind (h.put lane bin _)
      intro _
      apply RelatedRun.bind (h.magnitude lane bin)
      intro _
      exact h.push lane _

private theorem visit_projects (lane : Lane) (hop : ℝ) (entry : PVDR.Entry ℝ 4096) :
    RelatedRun related (PVDR.Storage.visit lane id hop entry) (PVDR.Storage.visit lane id hop entry) := by
  unfold PVDR.Storage.visit
  split
  · apply RelatedRun.bind (h.computed lane entry.bin)
    intro computed
    split
    · exact RelatedRun.pure _
    · apply RelatedRun.bind (h.omega lane entry.bin)
      intro _
      apply RelatedRun.bind (h.put lane entry.bin _)
      intro _
      apply RelatedRun.bind (h.magnitude lane entry.bin)
      intro _
      exact h.push lane _
  · exact RelatedRun.bind (attach_projects h lane entry.bin entry.bin.above)
      (fun _ => attach_projects h lane entry.bin entry.bin.below)

private theorem seed_projects (lane : Lane) (classify : ℝ → ℝ → ℝ → GateState → GateState)
    (lo hi : ℝ) (bin : Bin) :
    RelatedRun related (PVDR.Storage.initializeBinWith classify lane id lo hi bin)
      (PVDR.Storage.initializeBinWith classify lane id lo hi bin) := by
  unfold PVDR.Storage.initializeBinWith
  apply RelatedRun.bind (h.magnitude lane bin)
  intro current
  apply RelatedRun.bind (h.gate lane bin)
  intro old
  unfold PVDR.Storage.finishSeed
  apply RelatedRun.bind (h.setGate lane bin _)
  intro _
  cases classify lo hi current old
  · apply RelatedRun.bind (h.nextPhase lane)
    intro _
    exact h.put lane bin _
  · exact RelatedRun.bind (h.previousMagnitude lane bin) (fun _ => h.push lane _)
  · exact RelatedRun.bind (h.previousMagnitude lane bin) (fun _ => h.push lane _)

theorem traversal_projects (lane : Lane) (classify : ℝ → ℝ → ℝ → GateState → GateState)
    (hop : ℝ) (thresholds : ℝ → ℝ × ℝ) :
    RelatedRun related (PVDR.Storage.analyzeWith classify lane id hop thresholds)
      (PVDR.Storage.analyzeWith classify lane id hop thresholds) := by
  unfold PVDR.Storage.analyzeWith
  apply RelatedRun.bind
  · apply RelatedRun.finFold
    intro peak bin
    apply RelatedRun.bind (h.magnitude lane bin)
    intro _
    apply RelatedRun.bind (h.previousMagnitude lane bin)
    intro _
    exact RelatedRun.pure _
  intro peak
  apply RelatedRun.bind (RelatedRun.finFold (fun _ bin => seed_projects h lane classify _ _ bin) _)
  intro _
  unfold PVDR.Storage.drain
  apply RelatedRun.foldUntil
  intro acc
  apply RelatedRun.bind (h.pop lane)
  intro entry
  cases entry with
  | none => exact RelatedRun.pure _
  | some value => exact RelatedRun.bind (visit_projects h lane hop value) (fun _ => RelatedRun.pure _)

end Traversal

private theorem setMappedCurrent {A B : Type} {n : Nat} (f : A → B)
    (table : Vector A n) (index : Nat) (h : index < n) :
    (table.map f).set index (f table[index]) = table.map f := by
  ext i hi
  by_cases same : index = i
  · subst i
    rw [Vector.getElem_set_self, Vector.getElem_map]
  · exact Vector.getElem_set_ne h hi same

section Owned

variable {samples : Nat} [NeZero samples]

private abbrev ViewRelated (controls : Lanes (Controls ℝ))
    (owned : ExactOwnedFrame samples) (view : ExactFrame) : Prop :=
  spectralView controls owned = view

private theorem clearOrder_projects (controls : Lanes (Controls ℝ)) (lane : Lane) :
    RelatedRun (ViewRelated (samples := samples) controls) (clearOrder lane) (clearOrder lane) := by
  rintro state _ rfl
  let row := state.graph.get lane
  let after := state.graph.set lane {row with size := 0}
  have graph : graphColumns after = {graphColumns state.graph with size := (graphColumns state.graph).size.set lane 0} := by
    simp [after, graphColumns, Vector.get, row, setMappedCurrent]
  refine ⟨rfl, ?_⟩
  change spectralView controls {state with graph := after} =
    {spectralView controls state with graph := {graphColumns state.graph with size := (graphColumns state.graph).size.set lane 0}}
  rw [← graph]
  rfl

private theorem put_projects (controls : Lanes (Controls ℝ)) (lane : Lane) (bin : Bin) (value : PhaseLink ℝ 4096) :
    RelatedRun (ViewRelated (samples := samples) controls) (put lane bin value) (put lane bin value) := by
  rintro state _ rfl
  let row := state.graph.get lane
  let before : ExactFrame := spectralView controls state
  let slot := row.size
  have sameSlot : before.graph.size.get lane = slot :=
    Vector.getElem_map GraphLane.size lane.isLt
  let visit : GraphVisit ℝ :=
    ⟨⟨bin.coefficient, by decide⟩, ⟨value.root.coefficient, by decide⟩, value.delta, value.small⟩
  let appendRows (rows : Lanes (GraphLane ℝ)) (room : slot.val < 2047) :=
    let current := rows.get lane
    rows.set lane
      { size := Codegen.Index.addFin slot.val 1 2048 (by omega)
        lookup := current.lookup.set bin.coefficient ⟨slot, by decide⟩
        visits := current.visits.set slot visit
        gates := current.gates }
  let append := appendRows state.graph
  have ownedStep : (put lane bin value).run state =
      if room : slot.val < 2047 then ((), {state with graph := append room}) else ((), state) := by
    by_cases room : slot.val < 2047
    · rw [dif_pos room]
      change (let (result, graph) :=
        (if h : slot.val < 2047 then fun graph => (PUnit.unit, appendRows graph h) else fun graph => (PUnit.unit, graph)) state.graph
        (result, {state with graph})) = _
      rw [dif_pos room]
    · rw [dif_neg room]
      change (let (result, graph) :=
        (if h : slot.val < 2047 then fun graph => (PUnit.unit, appendRows graph h) else fun graph => (PUnit.unit, graph)) state.graph
        (result, {state with graph})) = _
      rw [dif_neg room]
  have viewStep : (put lane bin value).run before =
      if room : slot.val < 2047 then ((), {before with graph := appendGraph before.graph lane bin value slot room})
      else ((), before) := by
    by_cases room : slot.val < 2047
    · rw [dif_pos room]
      have room' : (before.graph.size.get lane).val < 2047 := sameSlot.symm ▸ room
      rw [put_run lane bin value before room']
      simp only [appendGraph, sameSlot]
    · rw [dif_neg room]
      change (let (result, graph) :=
        (if room : (before.graph.size.get lane).val < 2047 then
          fun graph => (PUnit.unit, appendGraph graph lane bin value (before.graph.size.get lane) room)
        else fun graph => (PUnit.unit, graph)) before.graph
        (result, {before with graph})) = _
      rw [dif_neg (fun bounded => room (sameSlot ▸ bounded))]
  change _ = (StateT.run (put lane bin value) before).1 ∧ _
  rw [ownedStep, viewStep]
  split
  · rename_i room
    refine ⟨Subsingleton.elim _ _, ?_⟩
    have graph : graphColumns (append room) = appendGraph before.graph lane bin value slot room := by
      simp [append, appendRows, before, spectralView, spectralViewWith, graphColumns, appendGraph, slot, row, visit, Vector.get,
        setMappedCurrent, Codegen.Index.addFin]
    change spectralView controls {state with graph := append room} =
      {before with graph := appendGraph before.graph lane bin value slot room}
    rw [← graph]
    rfl
  · exact ⟨rfl, rfl⟩

theorem ownedTracking_projects (draw : StateM Nat ℝ) (controls : Lanes (Controls ℝ)) :
    letI := exactOwnedTransform samples
    ProjectsView controls (trackOwned (exactOwnedMath (samples := samples) draw)) (trackingView draw) := by
  letI := exactOwnedTransform samples
  letI lhs := traversal (samples := samples) (owned := true) (P := ℝ) (W := ℝ) draw.run
  letI rhs := exactTraversal draw.run
  have agreement : TraversalAgreement (ViewRelated (samples := samples) controls) := by
    refine ⟨?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_⟩
    · rintro lane bin state _ rfl; exact ⟨rfl, rfl⟩
    · rintro lane bin state _ rfl; exact ⟨rfl, rfl⟩
    · rintro lane bin state _ rfl; exact ⟨rfl, rfl⟩
    · rintro lane bin state _ rfl; exact ⟨rfl, rfl⟩
    · rintro lane bin state _ rfl
      refine ⟨?_, rfl⟩
      change ((state.graph.get lane).gates.get bin.coefficient).tag =
        ((graphColumns state.graph).gates.get lane).get bin.coefficient
      simp [graphColumns, Vector.get]
    · rintro lane bin gate state _ rfl
      let row := state.graph.get lane
      let revised := state.graph.set lane {row with gates := row.gates.set bin.coefficient ⟨gate⟩}
      let columns := graphColumns state.graph
      let gates := columns.gates.set lane ((columns.gates.get lane).set bin.coefficient gate)
      have same : graphColumns revised = {columns with gates} := by
        simp [revised, columns, row, gates, graphColumns, Vector.get, setMappedCurrent]
      refine ⟨rfl, ?_⟩
      change spectralView controls {state with graph := revised} =
        {spectralView controls state with graph := {columns with gates}}
      rw [← same]
      rfl
    · rintro lane bin state _ rfl
      refine ⟨?_, rfl⟩
      let row := state.graph.get lane
      let columns := graphColumns state.graph
      let ownSlot := (row.lookup.get bin.coefficient).index
      let viewSlot := (columns.lookup.get lane).get bin.coefficient
      change (ownSlot.val < row.size.val && (row.visits.get ownSlot).bin.index.val == bin.coefficient.val) =
        (viewSlot.val < (columns.size.get lane).val && ((columns.bins.get lane).get viewSlot).val == bin.coefficient.val)
      simp [ownSlot, viewSlot, columns, row, graphColumns, Vector.get]
    · rintro lane bin state _ rfl
      refine ⟨?_, rfl⟩
      let row := state.graph.get lane
      let columns := graphColumns state.graph
      let visit := row.visits.get (row.lookup.get bin.coefficient).index
      change (⟨activeBin visit.parent.index, visit.delta, visit.small⟩ : PhaseLink ℝ 4096) =
        readLink columns lane ((columns.lookup.get lane).get bin.coefficient)
      simp [visit, columns, row, graphColumns, readLink, Vector.get]
    · exact put_projects controls
    · rintro lane entry state _ rfl; exact ⟨rfl, rfl⟩
    · rintro lane state _ rfl
      let view := spectralView controls state
      change (pop.run state).1 = (pop.run view).1 ∧ spectralView controls (pop.run state).2 = (pop.run view).2
      rw [pop_run state, pop_run view]
      exact ⟨rfl, rfl⟩
    · rintro lane state _ rfl; exact ⟨rfl, rfl⟩
  have track : RelatedRun (ViewRelated (samples := samples) controls)
      (trackOwned (exactOwnedMath (samples := samples) draw)) (trackingView draw) := by
    unfold trackOwned trackingView SpectrumStorage.forLanes
    apply RelatedRun.finFold
    intro _ index
    let lane : Lane := ⟨index.val, index.isLt⟩
    unfold FrameStorage.trackLane
    exact RelatedRun.bind (clearOrder_projects controls lane) (fun _ =>
      traversal_projects agreement lane (PVDR.Storage.classify true) 1024 (FrameStorage.graphThresholds id id true 0))
  intro state
  exact (track state (spectralView controls state) rfl).2

end Owned

end
end DSP.Resynthesis.FrameRuntime
