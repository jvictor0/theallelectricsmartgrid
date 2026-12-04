import DSP.Channels.Gather
import DSP.Filters.StateResponse

namespace DSP.SourceMixer

structure Filter where
  state : TPTSVF.Runtime.State Float32

structure Filters where
  hpFilter : Filter
  lpFilter : Filter

structure State (_ : Type) where
  sources : Fin 4 → Filters

structure Snapshot (R : Type) where
  highPass : TPTSVF.Runtime.Snapshot R
  lowPass : TPTSVF.Runtime.Snapshot R

instance : HasSnapshot Filters (Snapshot Float32) :=
  ⟨fun s => ⟨HasSnapshot.snapshot s.hpFilter.state, HasSnapshot.snapshot s.lpFilter.state⟩⟩

private def gatherSections {R : Type} [GatherScalars 4 R Float32]
    (read : Fin 4 → TPTSVF.Runtime.Snapshot Float32) : TPTSVF.Runtime.Snapshot R :=
  ⟨GatherScalars.gather (fun i => (read i).k),
    GatherScalars.gather (fun i => (read i).a1),
    GatherScalars.gather (fun i => (read i).a2),
    GatherScalars.gather (fun i => (read i).a3)⟩

instance {R : Type} [GatherScalars 4 R Float32] : HasSnapshot (State R) (Snapshot R) :=
  ⟨fun s =>
    let read := fun i => HasSnapshot.snapshot (s.sources i)
    ⟨gatherSections (fun i => (read i).highPass), gatherSections (fun i => (read i).lowPass)⟩⟩

def capture {R : Type} [GatherScalars 4 R Float32] (_ : PUnit.{1}) :
    StateM (State R) (Snapshot R) := do
  let state ← get
  pure (HasSnapshot.snapshot state)

end DSP.SourceMixer
