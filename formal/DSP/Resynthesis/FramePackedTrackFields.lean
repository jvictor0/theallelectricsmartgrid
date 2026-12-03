import DSP.Resynthesis.FrameRuntimeProof
import DSP.Resynthesis.FrameGraphColumnsProof
import DSP.Resynthesis.FrameQueueProof

namespace DSP.Resynthesis.FrameRuntime

open SpectrumStorage (Lane Bin)
open PVDR.Storage (Traversal)

noncomputable section

set_option maxRecDepth 2048

def restoreGraphLane {P : Type} (lane : Lane) (base graph : Graph P) : Graph P where
  size := graph.size.set lane (base.size.get lane)
  gates := graph.gates.set lane (base.gates.get lane)
  lookup := graph.lookup.set lane (base.lookup.get lane)
  bins := graph.bins.set lane (base.bins.get lane)
  roots := graph.roots.set lane (base.roots.get lane)
  deltas := graph.deltas.set lane (base.deltas.get lane)
  small := graph.small.set lane (base.small.get lane)

def trackContext (base : ExactFrame) (lane : Lane) (state : ExactFrame) : ExactFrame :=
  { state with
    graph := restoreGraphLane lane base.graph state.graph
    rng := state.rng.set lane (base.rng.get lane)
    queue := base.queue }

theorem GraphMatches.of_restored_lane {P : Type} {lane other : Lane} {base graph : Graph P}
    {reference : PVDRGraph P 4096} (different : lane.val ≠ other.val)
    (related : GraphMatches (restoreGraphLane lane base graph) other reference) :
    GraphMatches graph other reference := by
  constructor
  · simpa [restoreGraphLane, Vector.get, different] using related.size
  · intro slot bin read
    simpa [restoreGraphLane, readLink, Vector.get, different] using related.slots slot bin read
  · have same : graphIndex (restoreGraphLane lane base graph) other = graphIndex graph other := by
      funext bin
      simp [graphIndex, restoreGraphLane, Vector.get, different]
    rw [← same]
    exact related.indices

private theorem trackContext_self (base : ExactFrame) (lane : Lane) : trackContext base lane base = base := by
  simp [trackContext, restoreGraphLane, Vector.get]

private theorem put_preserves (base : ExactFrame) (lane : Lane) (bin : Bin) (value : PhaseLink ℝ 4096) :
    Preserves (trackContext base lane) (put lane bin value) := by
  intro state
  by_cases room : (state.graph.size.get lane).val < 2047
  · rw [put_run lane bin value state room]
    simp [trackContext, restoreGraphLane, appendGraph, Vector.set_set]
  · have full : (put lane bin value).run state = (⟨⟩, state) := by
      change (let (result, graph) :=
          (if h : (state.graph.size.get lane).val < 2047 then
            fun graph => (PUnit.unit, appendGraph graph lane bin value (state.graph.size.get lane) h)
          else fun graph => (PUnit.unit, graph)) state.graph
        (result, { state with graph })) = _
      rw [dif_neg room]
    rw [full]

private theorem push_preserves (base : ExactFrame) (lane : Lane) (entry : PVDR.Entry ℝ 4096) :
    Preserves (trackContext base lane) (push entry : StateM ExactFrame PUnit) := by
  intro state
  change trackContext base lane { state with queue := _ } = _
  rfl

private theorem pop_preserves (base : ExactFrame) (lane : Lane) :
    Preserves (trackContext base lane) (pop : StateM ExactFrame (Option (PVDR.Entry ℝ 4096))) := by
  intro state
  have unaffected (queue : PriorityQueueStorage.View ℝ (Fin 4094) 4096) :
      trackContext base lane { state with queue } = trackContext base lane state := rfl
  exact (congrArg (fun result => trackContext base lane result.2) (pop_run state)).trans
    (unaffected _)

variable (draw : StateM Nat ℝ)

local notation "runtime" => traversal draw.run (R := ℝ) (P := ℝ) (W := ℝ)

private theorem gate_preserves (base : ExactFrame) (lane : Lane) (bin : Bin) (gate : GateState) :
    Preserves (trackContext base lane) ((runtime).setGate lane bin gate) := by
  intro state
  let gates := state.graph.gates.set lane ((state.graph.gates.get lane).set bin.coefficient gate)
  change trackContext base lane { state with graph.gates := gates } = _
  simp [trackContext, restoreGraphLane, gates, Vector.set_set]

private theorem rng_preserves (base : ExactFrame) (lane : Lane) :
    Preserves (trackContext base lane) ((runtime).nextPhase lane) := by
  intro state
  let next := state.rng.set lane (draw.run (state.rng.get lane)).2
  change trackContext base lane { state with rng := next } = _
  simp [trackContext, next, Vector.set_set]

private theorem attach_preserves (base : ExactFrame) (lane : Lane)
    (parent : Bin) (neighbor : Option Bin) :
    letI := runtime
    Preserves (trackContext base lane) (PVDR.Storage.attach lane id parent neighbor) := by
  letI := runtime
  cases neighbor with
  | none => exact Preserves.pure _
  | some bin =>
    unfold PVDR.Storage.attach
    apply Preserves.bind (fun _ => rfl)
    intro computed
    split
    · exact Preserves.pure _
    · apply Preserves.bind (fun _ => rfl)
      intro root
      apply Preserves.bind (fun _ => rfl)
      intro phase
      apply Preserves.bind (fun _ => rfl)
      intro old
      apply Preserves.bind (put_preserves base lane bin _)
      intro _
      apply Preserves.bind (fun _ => rfl)
      intro priority
      exact push_preserves base lane ⟨bin, false, priority⟩

private theorem visit_preserves (base : ExactFrame) (lane : Lane) (hop : ℝ)
    (entry : PVDR.Entry ℝ 4096) :
    letI := runtime
    Preserves (trackContext base lane) (PVDR.Storage.visit lane id hop entry) := by
  letI := runtime
  unfold PVDR.Storage.visit
  split
  · apply Preserves.bind (fun _ => rfl)
    intro computed
    split
    · exact Preserves.pure _
    · apply Preserves.bind (fun _ => rfl)
      intro frequency
      apply Preserves.bind (put_preserves base lane entry.bin _)
      intro _
      apply Preserves.bind (fun _ => rfl)
      intro priority
      exact push_preserves base lane ⟨entry.bin, false, priority⟩
  · exact Preserves.bind (attach_preserves draw base lane entry.bin entry.bin.above)
      (fun _ => attach_preserves draw base lane entry.bin entry.bin.below)

private theorem seed_preserves (base : ExactFrame) (lane : Lane)
    (classify : ℝ → ℝ → ℝ → GateState → GateState) (low trigger : ℝ) (bin : Bin) :
    letI := runtime
    Preserves (trackContext base lane) (PVDR.Storage.initializeBinWith classify lane id low trigger bin) := by
  letI := runtime
  unfold PVDR.Storage.initializeBinWith PVDR.Storage.finishSeed
  apply Preserves.bind (fun _ => rfl)
  intro current
  apply Preserves.bind (fun _ => rfl)
  intro old
  apply Preserves.bind (gate_preserves draw base lane bin _)
  intro _
  cases classify low trigger current old
  · exact Preserves.bind (rng_preserves draw base lane) (fun phase => put_preserves base lane bin ⟨bin, phase, true⟩)
  · exact Preserves.bind (fun _ => rfl) (fun priority => push_preserves base lane ⟨bin, true, priority⟩)
  · exact Preserves.bind (fun _ => rfl) (fun priority => push_preserves base lane ⟨bin, true, priority⟩)

theorem packedTrack_preserves [FourierStorage.Transform (Lanes ℝ) 4096 16384]
    (state : ExactFrame) (lane : Lane) (hop : ℝ) (schmitt : Bool) (floor : ℝ) :
    letI := exactFrameAccess
    letI := runtime
    let after := ((FrameStorage.trackLane id id hop schmitt floor lane : StateM ExactFrame PUnit).run state).2
    trackContext state lane after = state := by
  letI := exactFrameAccess
  letI := runtime
  have preserved : Preserves (trackContext state lane)
      (FrameStorage.trackLane id id hop schmitt floor lane : StateM ExactFrame PUnit) := by
    unfold FrameStorage.trackLane
    apply Preserves.bind
    · intro current
      change trackContext state lane ((clearOrder lane).run current).2 = _
      rw [clearOrder_run]
      simp [trackContext, restoreGraphLane, Vector.set_set]
    intro _
    unfold PVDR.Storage.analyzeWith
    apply Preserves.bind
    · apply Preserves.finFold
      intro acc bin
      exact Preserves.bind (fun _ => rfl) fun current =>
        Preserves.bind (fun _ => rfl) fun previous => Preserves.pure (max (max acc current) previous)
    intro peak
    apply Preserves.bind
    · apply Preserves.finFold
      intro _ bin
      exact seed_preserves draw state lane _ _ _ bin
    intro _
    unfold PVDR.Storage.drain
    apply Preserves.foldUntil
    intro acc
    apply Preserves.bind (pop_preserves state lane)
    intro entry
    cases entry with
    | none => exact Preserves.pure _
    | some item =>
      exact Preserves.bind (visit_preserves draw state lane hop item) (fun _ => Preserves.pure _)
  exact (preserved state).trans (trackContext_self state lane)

end
end DSP.Resynthesis.FrameRuntime
