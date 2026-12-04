namespace DSP

universe u v

/-- Read an observation from a processor's current state without advancing it. -/
class HasSnapshot (State : Type u) (Snapshot : outParam (Type v)) where
  snapshot : State → Snapshot

end DSP
