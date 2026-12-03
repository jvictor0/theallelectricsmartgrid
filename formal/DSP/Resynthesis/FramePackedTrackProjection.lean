import DSP.Resynthesis.FramePackedAnalysisProof
import DSP.Resynthesis.FramePackedTraversalProof
import DSP.Resynthesis.FramePackedTrackFields

namespace DSP.Resynthesis.FrameRuntime

open SpectrumStorage (Lane Bin)
open FrameStorage (FrameIndex FrameAccess)

noncomputable section

set_option maxHeartbeats 60000

attribute [local irreducible] PVDR.Storage.analyzeWith

theorem packedTrack_projects [FourierStorage.Transform (Lanes ℝ) 4096 16384]
    (draw : StateM Nat ℝ) (graphs : Lane → PVDRGraph ℝ 4096)
    (inverse : (Lane → DFT ℝ 4096) → Lane → FrameIndex → ℝ)
    (state : ExactFrame) (lane : Lane) (schmitt : Bool) (floor : ℝ)
    (empty : state.queue.size.val = 0)
    (otherGraphs : ∀ other, other ≠ lane → GraphMatches state.graph other (graphs other)) :
    letI := exactFrameAccess
    letI := traversal draw.run (R := ℝ) (P := ℝ) (W := ℝ)
    let before := packedScene draw graphs inverse false state
    let action := FrameStorage.trackLane id id (1024 : ℝ) schmitt floor lane
    let packed := (action.run state).2
    let model := ((FrameStorage.trackLane id id (1024 : ℝ) schmitt floor lane).run before).2
    { packedScene draw model.spectrum.graph inverse false packed with traversal := model.traversal } = model ∧
    (∀ other, GraphMatches packed.graph other (model.spectrum.graph other)) ∧ packed.queue.size.val = 0 := by
  letI := exactFrameAccess
  letI := traversal draw.run (R := ℝ) (P := ℝ) (W := ℝ)
  let before := packedScene draw graphs inverse false state
  let packed := ((FrameStorage.trackLane id id (1024 : ℝ) schmitt floor lane : StateM ExactFrame PUnit).run state).2
  let modelBefore := FrameStorage.startTraversal before lane
  let limits := FrameStorage.graphThresholds (R := ℝ) (P := ℝ) id id schmitt floor
  let classify := PVDR.Storage.classify (R := ℝ) schmitt
  let modelAction := PVDR.Storage.analyzeWith
    (S := PVDR.Storage ℝ ℝ (FrameStorage.GraphHeap ℝ) Nat 4096)
    classify 0 (id : ℝ → ℝ) (1024 : ℝ) limits
  let modelAfter := (modelAction.run modelBefore).2
  let model := FrameStorage.installTraversal before before.spectrum lane modelAfter
  have modelEq :
      ((FrameStorage.trackLane id id (1024 : ℝ) schmitt floor lane).run before).2 = model :=
    FrameStorage.trackLane_storage before lane id id 1024 schmitt floor
  have relation := traversalMatches_empty state lane modelBefore.work.links empty
  have fresh (bin : Bin) : (BinTable.ofFn (fun _ : Bin => false)).get bin = false :=
    Vector.getElem_ofFn bin.isLt
  have reached := relation.analyzeWith_empty draw.run classify id (1024 : ℝ) limits rfl rfl fresh
  have related : TraversalMatches packed lane modelBefore.input modelAfter.work modelAfter.rng := reached.1
  have kept := packedTrack_preserves draw state lane 1024 schmitt floor
  change trackContext state lane packed = state at kept
  have gates : (packedSpectrum packed model.spectrum.graph).gates =
      Function.update before.spectrum.gates lane modelAfter.work.gates := by
    funext other
    by_cases selected : other = lane
    · subst other
      rw [Function.update_self]
      apply packedBinTable_ext
      intro bin
      exact (Vector.getElem_ofFn bin.isLt).trans (related.gates bin)
    · rw [Function.update_of_ne selected]
      have same := congrArg (fun frame : ExactFrame => frame.graph.gates.get other) kept
      have diff : lane.val ≠ other.val := fun h => selected (Fin.ext h.symm)
      have row : packed.graph.gates.get other = state.graph.gates.get other := by
        simpa [trackContext, restoreGraphLane, Vector.get, diff] using same
      apply packedBinTable_ext
      intro bin
      calc
        _ = (packed.graph.gates.get other).get bin.coefficient := Vector.getElem_ofFn bin.isLt
        _ = (state.graph.gates.get other).get bin.coefficient :=
          congrArg (fun values => values.get bin.coefficient) row
        _ = _ := (packedGates_get state graphs other bin).symm
  have rng : packed.rng = before.rng.set lane modelAfter.rng := by
    ext i hi
    let other : Lane := ⟨i, hi⟩
    by_cases selected : other = lane
    · have same := related.rng_eq
      change packed.rng.get other = (state.rng.set lane modelAfter.rng).get other
      rw [selected, same]
      exact (Vector.getElem_set_self lane.isLt).symm
    · have same := congrArg (fun frame : ExactFrame => frame.rng.get other) kept
      have diff : lane.val ≠ other.val := fun h => selected (Fin.ext h.symm)
      change packed.rng.get other = (state.rng.set lane modelAfter.rng).get other
      simpa [trackContext, Vector.get, diff] using same
  change _ ∧ _ ∧ packed.queue.size.val = 0
  rw [modelEq]
  refine ⟨?_, ?_, reached.2⟩
  · calc
      { packedScene draw model.spectrum.graph inverse false packed with traversal := model.traversal } =
          { packedScene draw model.spectrum.graph inverse false (trackContext state lane packed) with
              spectrum.gates := (packedSpectrum packed model.spectrum.graph).gates,
              rng := packed.rng, traversal := model.traversal } := rfl
      _ = model := by rw [kept, gates, rng]; rfl
  · intro other
    by_cases selected : other = lane
    · subst other
      change GraphMatches packed.graph lane
        (Function.update before.spectrum.graph lane (traversalGraph modelAfter.work) lane)
      rw [Function.update_self]
      exact related.graph
    · change GraphMatches packed.graph other
        (Function.update before.spectrum.graph lane (traversalGraph modelAfter.work) other)
      rw [Function.update_of_ne selected]
      apply GraphMatches.of_restored_lane (base := state.graph)
        (fun equal => selected (Fin.ext equal.symm))
      change GraphMatches (trackContext state lane packed).graph other (graphs other)
      rw [kept]
      exact otherGraphs other selected

end
end DSP.Resynthesis.FrameRuntime
