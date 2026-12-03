import DSP.Resynthesis.FrameRuntime
import DSP.Resynthesis.PVDRHeapProof

namespace DSP.Resynthesis.FrameRuntime

open SpectrumStorage (Bin Lane)

variable {R P W G : Type}

/-- The reverse index is meaningful wherever the reference graph lists a bin. -/
def graphIndex (graph : Graph P) (lane : Lane) (bin : Bin) : Nat :=
  ((graph.lookup.get lane).get bin.coefficient).val

/-- A lane holds the visit order and links in its initialized prefix. -/
structure GraphMatches (graph : Graph P) (lane : Lane) (reference : PVDRGraph P 4096) : Prop where
  size : (graph.size.get lane).val = reference.order.length
  slots : ∀ (slot : Fin 2048) (bin : Bin), reference.order[slot.val]? = some bin →
    (graph.bins.get lane).get slot = bin.coefficient ∧
      readLink graph lane slot = reference.link.get bin
  indices : PVDR.ResultIndices reference.order (graphIndex graph lane)

theorem activeBin_coefficient (bin : Bin) : activeBin bin.coefficient = bin := by
  apply Fin.ext
  simp [activeBin, ActiveBin.coefficient, Codegen.Index.addFin, Codegen.Index.subNat]

theorem graphSize_run (lane : Lane) (state : Frame R P W G) :
    (graphSize lane).run state = (state.graph.size.get lane, state) := rfl

theorem computed_run (lane : Lane) (bin : Bin) (state : Frame R P W G) :
    (computed lane bin).run state =
      ((graphIndex state.graph lane bin < (state.graph.size.get lane).val) &&
        (((state.graph.bins.get lane).get ((state.graph.lookup.get lane).get bin.coefficient)).val
          == bin.coefficient.val), state) := rfl

theorem link_run (lane : Lane) (bin : Bin) (state : Frame R P W G) :
    (link lane bin).run state =
      (readLink state.graph lane ((state.graph.lookup.get lane).get bin.coefficient), state) := rfl

theorem visitAt_run (lane : Lane) (index : Bin) (state : Frame R P W G) :
    (visitAt lane index).run state =
      let slot : Fin 2048 := ⟨index.val, by have := index.isLt; omega⟩
      (⟨activeBin ((state.graph.bins.get lane).get slot), readLink state.graph lane slot⟩, state) := rfl

theorem clearOrder_run (lane : Lane) (state : Frame R P W G) :
    (clearOrder lane).run state =
      (⟨⟩, { state with graph := { state.graph with size := state.graph.size.set lane 0 } }) := rfl

def appendGraph (graph : Graph P) (lane : Lane) (bin : Bin) (value : PhaseLink P 4096)
    (slot : Fin 2048) (room : slot.val < 2047) : Graph P :=
  { graph with
    size := graph.size.set lane ⟨slot.val + 1, by omega⟩
    lookup := graph.lookup.set lane ((graph.lookup.get lane).set bin.coefficient slot)
    bins := graph.bins.set lane ((graph.bins.get lane).set slot bin.coefficient)
    roots := graph.roots.set lane ((graph.roots.get lane).set slot value.root.coefficient)
    deltas := graph.deltas.set lane ((graph.deltas.get lane).set slot value.delta)
    small := graph.small.set lane ((graph.small.get lane).set slot value.small) }

theorem put_run (lane : Lane) (bin : Bin) (value : PhaseLink P 4096)
    (state : Frame R P W G) (room : (state.graph.size.get lane).val < 2047) :
    (put lane bin value).run state =
      (⟨⟩, { state with graph := appendGraph state.graph lane bin value (state.graph.size.get lane) room }) := by
  change (let (result, graph) :=
      (if h : (state.graph.size.get lane).val < 2047 then
        fun graph => (PUnit.unit, appendGraph graph lane bin value (state.graph.size.get lane) h)
      else fun graph => (PUnit.unit, graph)) state.graph
    (result, { state with graph })) = _
  rw [dif_pos room]

private theorem coefficient_injective : Function.Injective (ActiveBin.coefficient (n := 4096)) :=
  fun _ _ eq => by simpa only [activeBin_coefficient] using congrArg activeBin eq

theorem GraphMatches.graphSize {state : Frame R P W G} {lane reference}
    (related : GraphMatches state.graph lane reference) :
    ((FrameRuntime.graphSize lane).run state).1.val = reference.order.length := by
  rw [graphSize_run]
  exact related.size

theorem GraphMatches.computed {state : Frame R P W G} {lane reference}
    (related : GraphMatches state.graph lane reference) (bin : Bin) :
    ((FrameRuntime.computed lane bin).run state).1 = true ↔ bin ∈ reference.order := by
  rw [computed_run]
  let slot := (state.graph.lookup.get lane).get bin.coefficient
  change (decide (slot.val < (state.graph.size.get lane).val) &&
    ((state.graph.bins.get lane).get slot).val == bin.coefficient.val) = true ↔ _
  simp only [Bool.and_eq_true, decide_eq_true_eq, beq_iff_eq, related.size]
  rw [← PVDR.resultIndices_computed related.indices bin]
  change (_ ∧ _) ↔ slot.val < reference.order.length ∧ reference.order[slot.val]? = some bin
  constructor
  · rintro ⟨inside, atSlot⟩
    have read : reference.order[slot.val]? = some reference.order[slot.val] :=
      List.getElem?_eq_some_iff.mpr ⟨inside, rfl⟩
    have enc := (related.slots slot _ read).1
    have same := coefficient_injective (enc.symm.trans (Fin.ext atSlot))
    exact ⟨inside, same ▸ read⟩
  · rintro ⟨inside, read⟩
    exact ⟨inside, congrArg Fin.val (related.slots slot bin read).1⟩

theorem GraphMatches.link {state : Frame R P W G} {lane reference}
    (related : GraphMatches state.graph lane reference) {bin : Bin} (member : bin ∈ reference.order) :
    ((FrameRuntime.link lane bin).run state).1 = reference.link.get bin := by
  rw [link_run]
  obtain ⟨_, read⟩ := (PVDR.resultIndices_computed related.indices bin).mpr member
  exact (related.slots _ bin read).2

theorem GraphMatches.visitAt {state : Frame R P W G} {lane reference}
    (related : GraphMatches state.graph lane reference) {index bin : Bin}
    (read : reference.order[index.val]? = some bin) :
    ((FrameRuntime.visitAt lane index).run state).1 = ⟨bin, reference.link.get bin⟩ := by
  rw [visitAt_run]
  let slot : Fin 2048 := ⟨index.val, by have := index.isLt; omega⟩
  change (⟨activeBin ((state.graph.bins.get lane).get slot), readLink state.graph lane slot⟩ :
    SpectrumStorage.Visit P) = _
  rw [(related.slots slot bin read).1, (related.slots slot bin read).2, activeBin_coefficient]

theorem clearOrder_matches (lane : Lane) (state : Frame R P W G) (links : BinTable (PhaseLink P 4096) 4096) :
    GraphMatches ((clearOrder lane).run state).2.graph lane ⟨[], links⟩ := by
  rw [clearOrder_run]
  refine ⟨?_, ?_, PVDR.resultIndices_clear _⟩
  · simp [Vector.get]
  · simp

private theorem get_set_self {A : Type} {n : Nat} (v : Vector A n) (i : Fin n) (value : A) :
    (v.set i value).get i = value :=
  Vector.getElem_set_self i.isLt

private theorem get_set_other {A : Type} {n : Nat} (v : Vector A n) (i j : Fin n) (value : A)
    (other : i.val ≠ j.val) : (v.set i value).get j = v.get j :=
  Vector.getElem_set_ne i.isLt j.isLt other

theorem GraphMatches.put {state : Frame R P W G} {lane reference}
    (related : GraphMatches state.graph lane reference) {bin : Bin}
    (fresh : bin ∉ reference.order) (room : reference.order.length < 2047) (value : PhaseLink P 4096) :
    GraphMatches ((FrameRuntime.put lane bin value).run state).2.graph lane
      ⟨reference.order ++ [bin], reference.link.set bin value⟩ := by
  have packedRoom : (state.graph.size.get lane).val < 2047 := by rwa [related.size]
  rw [put_run lane bin value state packedRoom]
  constructor
  · simpa [appendGraph, Vector.get] using related.size
  · intro slot found read
    let next := state.graph.size.get lane
    by_cases inside : slot.val < reference.order.length
    · rw [List.getElem?_append_left inside] at read
      have slotOther : next.val ≠ slot.val := by
        have size := related.size
        omega
      have binOther : bin.val ≠ found.val := by
        intro same
        have eq : bin = found := Fin.ext same
        exact fresh (eq ▸ List.mem_iff_getElem?.mpr ⟨slot.val, read⟩)
      have linkOther : (reference.link.set bin value).get found = reference.link.get found :=
        Vector.getElem_set_ne bin.isLt found.isLt binOther
      have untouched {A : Type} (column : GraphColumn A) (replacement : A) :
          ((column.get lane).set (state.graph.size.get lane) replacement).get slot =
            (column.get lane).get slot :=
        get_set_other _ _ _ _ slotOther
      simpa only [appendGraph, readLink, get_set_self, untouched, linkOther]
        using related.slots slot found read
    · rw [List.getElem?_append_right (Nat.le_of_not_gt inside)] at read
      have bound := (List.getElem?_eq_some_iff.mp read).1
      have atEnd : slot.val = reference.order.length := by
        simp only [List.length_singleton] at bound
        omega
      simp only [atEnd, Nat.sub_self, List.getElem?_cons_zero, Option.some.injEq] at read
      subst found
      have same : slot = next := Fin.ext (atEnd.trans related.size.symm)
      subst slot
      cases value
      simp [appendGraph, next, readLink, activeBin_coefficient, BinTable.get, BinTable.set,
        Vector.get]
  · have update : graphIndex (appendGraph state.graph lane bin value (state.graph.size.get lane) packedRoom) lane =
        Function.update (graphIndex state.graph lane) bin reference.order.length := by
      funext found
      by_cases same : found = bin
      · subst found
        simpa [appendGraph, graphIndex, Vector.get] using related.size
      · have enc : found.coefficient.val ≠ bin.coefficient.val :=
          fun eq => same (coefficient_injective (Fin.ext eq))
        simp [appendGraph, graphIndex, Vector.get, Function.update_of_ne same, Ne.symm enc]
    rw [update]
    exact PVDR.resultIndices_put related.indices fresh

end DSP.Resynthesis.FrameRuntime
