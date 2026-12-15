import PhaseTime.InverseAtomicWriter

namespace PhaseTime.InverseRuntime.AtomicWriter

open DSP

variable {capacity : Nat} {numbers : WriterNumbers} {positive : 0 < capacity}

theorem At.writerParity {s : AtomicState capacity} {trace : Trace capacity} {stage : Bool}
    (atState : At s trace stage) :
    s.payload.writerRevision &&& 1 = UInt64.ofNat stage.toNat := by
  apply UInt64.toNat_inj.mp
  rw [atState.writerClock]
  cases stage <;> simpa [UInt64.toNat_and, Nat.and_one_is_mod,
    Nat.mod_mod_of_dvd trace.revision (show 2 ∣ 2 ^ 64 by decide)] using atState.parity

/-- A completed writer section supplies the revision required by a borrowed audio-thread reader. -/
theorem At.closedRevision {s : AtomicState capacity} {trace : Trace capacity} (closed : At s trace false) :
    s.payload.revision.value &&& 1 = 0 := by
  rw [closed.readerClock, ← closed.writerClock]
  exact closed.writerParity

private theorem advanceRevision (stage : Bool) :
    Sim numbers positive stage (!stage) (AtomicState.payloadAction AtomicState.advanceRevision) (pure ()) := by
  constructor
  intro s trace atStart seed valid
  obtain ⟨reader, writer, fields, step⟩ :=
    AtomicPayload.advanceRevision_matches_step s.payload trace atStart.writerClock
  let final : Trace capacity := { trace with revision := trace.revision + 1 }
  have parity : final.revision % 2 = (!stage).toNat := by
    change (trace.revision + 1) % 2 = (!stage).toNat
    have h := atStart.parity
    cases stage <;> simp at h ⊢ <;> omega
  exact ⟨rfl, rfl, seed, valid, final, .cons step (.refl _),
    ⟨parity, writer.trans reader, reader, fields.trans atStart.fields⟩⟩

variable (fits : capacity ≤ 2 ^ 52) (missing : Float)

local notation "raw" => AtomicState.access positive fits missing

private theorem readBase_run (i : Int) (s : AtomicState capacity) :
    ((raw).base i).run s = ((Storage.base i).run (s.decode positive) |>.1, s) := by
  change ((s.payload.decodeCell (AtomicState.slot positive fits i)).base, s) =
    (((s.payload.decode positive).cells.get (wrap (capacity - 1) i)).base, s)
  rw [s.payload.decode_get positive fits i]

private theorem readFallback_run (i : Int) (s : AtomicState capacity) :
    ((raw).fallback i).run s = ((Storage.fallback i).run (s.decode positive) |>.1, s) := by
  change ((s.payload.decodeCell (AtomicState.slot positive fits i)).fallbackEnd, s) =
    (((s.payload.decode positive).cells.get (wrap (capacity - 1) i)).fallbackEnd, s)
  rw [s.payload.decode_get positive fits i]

private theorem readCut_run (i : Int) (s : AtomicState capacity) :
    ((raw).cut i).run s = ((Storage.cut i).run (s.decode positive) |>.1, s) := by
  change (AtomicState.finite (s.payload.cut.values.get (AtomicState.slot positive fits i)), s) =
    (((s.payload.decode positive).cells.get (wrap (capacity - 1) i)).replacement.map (·.cut), s)
  rw [s.payload.decode_get positive fits i]
  simp [AtomicPayload.decodeCell, Option.map_map, Function.comp_def]

private theorem clearSeed (absent : missing.isFinite = false) :
    Sim numbers positive true true (raw).clearSeed Storage.clearSeed := by
  apply Sim.store
  intro s seed valid
  have missingOption : AtomicState.finite missing = none := by simp [AtomicState.finite, absent]
  refine ⟨?_, ?_, valid, rfl, rfl⟩
  · change ({ s.decode positive with payload.seed := AtomicState.finite missing } : Logical capacity) =
      { s.decode positive with payload.seed := none }
    rw [missingOption]
  · intro present
    change missing.isFinite = true at present
    simp [absent] at present

private theorem storeSeed (phase : Float) (i : {i : Int // i = Arithmetic.floor phase})
    (phaseFinite : phase.isFinite = true) :
    Sim numbers positive true true ((raw).storeSeed phase i) (Storage.storeSeed phase i) := by
  apply Sim.store
  intro s seed valid
  refine ⟨?_, AtomicPayload.storeSeed_matches s.payload phase i.val i.property, valid, rfl, rfl⟩
  change ({ s.decode positive with payload.seed := AtomicState.finite phase } : Logical capacity) =
    { s.decode positive with payload.seed := some phase }
  simp [AtomicState.finite, phaseFinite]

private theorem storeFrontier (phase time : Float) (bounded : numbers.Time time) :
    Sim numbers positive true true ((raw).storeFrontier phase time) (Storage.storeFrontier phase time) := by
  apply Sim.store
  intro s seed valid
  have frontier : (AtomicState.finite time).map (⟨phase, ·⟩) = some (⟨phase, time⟩ : Point Float) := by
    simp [AtomicState.finite, bounded.finite]
  refine ⟨?_, seed, ?_, rfl, rfl⟩
  · change ({ s.decode positive with payload.frontier := (AtomicState.finite time).map (⟨phase, ·⟩) } :
      Logical capacity) = { s.decode positive with payload.frontier := some ⟨phase, time⟩ }
    rw [frontier]
  · refine ⟨valid.1, ?_⟩
    intro point present
    change point ∈ (AtomicState.finite time).map (⟨phase, ·⟩) at present
    rw [frontier, Option.mem_some_iff] at present
    exact present ▸ bounded

theorem atomic_access_refines_of_cells (missing64 : missing.isFinite = false)
    (cells : CellStores numbers positive raw modelAccess) :
    Refines numbers positive raw modelAccess where
  toCellStores := cells
  beginRevision := advanceRevision false
  endRevision := advanceRevision true
  base i := Sim.read (fun s _ => readBase_run fits missing i s) (fun _ => rfl)
  baseBounds i s valid := by
    rw [readBase_run fits missing i s]
    exact (valid.1 (wrap (capacity - 1) i)).1
  fallback i := Sim.read (fun s _ => readFallback_run fits missing i s) (fun _ => rfl)
  cut i := Sim.read (fun s _ => readCut_run fits missing i s) (fun _ => rfl)
  seed := Sim.read (fun s => atomic_seed_run positive fits s missing) (fun _ => rfl)
  frontier := Sim.read (fun _ _ => rfl) (fun _ => rfl)
  hasForward := Sim.writerAction _
  descending := Sim.writerAction _
  clearSeed := clearSeed fits missing missing64
  storeSeed phase i bound := storeSeed fits missing phase i (numbers.phaseFinite phase bound)
  storeFrontier := storeFrontier fits missing
  storeObservation _ _ := Sim.writerAction _
  storeWindow _ _ := Sim.writerAction _
  storeDirection _ _ := Sim.writerAction _
  markDescending := Sim.writerAction _
  incrementIslands := Sim.writerAction _

end PhaseTime.InverseRuntime.AtomicWriter
