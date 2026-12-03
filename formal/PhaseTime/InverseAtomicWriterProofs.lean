import PhaseTime.InverseAtomicWriterCells
import PhaseTime.InverseAtomicWriterLaws
import PhaseTime.InverseAtomicWriterRounding

namespace PhaseTime.InverseRuntime.AtomicWriter

variable {capacity : Nat}

/-- The actual `writeFloat` export simulates its logical writer over one
    observation, with an SC trace through all intervening publications. The
    returned seed and timestamp invariants suffice for the reader refinement. -/
theorem writeFloat_refines (rounding : WriterRounding) (s : AtomicState capacity) (input : NativeWriteInput)
    (range : input.observation.ObservationBounds s.writer.previous input.resolution)
    (highest : GridBound (s.writer.highest.getD 0)) (extra : GridBound input.capacityMinusOne)
    (nonnegative : 0 ≤ input.capacityMinusOne) (positive : 0 < capacity)
    (fits : capacity ≤ 2 ^ 52) (capacityMatches : input.capacityMinusOne = (capacity : Int) - 1)
    (missing64 : input.missing.isFinite = false) (missing32 : input.missing.toFloat32.toFloat.isFinite = false)
    (now : rounding.numbers.Observed input.time)
    (prior : ∀ p ∈ s.writer.previous, rounding.numbers.Observed p.time)
    (trace : Trace capacity) (atStart : At s trace false) (seed : s.payload.SeedIndexMatches)
    (valid : rounding.numbers.InRange (s.decode positive).payload) :
    let native := (writeFloat input s range highest extra nonnegative positive fits capacityMatches).2
    let logical := (writeBoundedUsingM input.observation input.resolution ⟨input.capacityMinusOne, extra⟩
      (s.decode positive) range highest nonnegative).2
    native.decode positive = logical ∧ native.payload.SeedIndexMatches ∧
      rounding.numbers.InRange logical.payload ∧ DecodablePayload logical.payload ∧
      ∃ final, Concurrency.Steps trace final ∧ At native final false := by
  have cells := atomic_cellStores rounding.numbers positive fits input.missing missing64 missing32
  have laws := atomic_access_refines_of_cells fits input.missing missing64 cells
  exact writeFloat_refines_of_access fits input.missing laws s input rfl range highest extra nonnegative
    capacityMatches now prior trace atStart seed valid

/-- The bounded scatter step publishes precisely the next logical batch,
    including when ring indices alias. The logical step is the one used by
    `boundedStep_run` to identify the scalar traversal prefix. -/
theorem publishedScatterStep_refines (rounding : WriterRounding) (positive : 0 < capacity)
    (fits : capacity ≤ 2 ^ 52) (missing : Float) (missing64 : missing.isFinite = false)
    (missing32 : missing.toFloat32.toFloat.isFinite = false) (left right : Point Float)
    (lo : PhaseInGrid left.phase) (hi : PhaseInGrid right.phase) (width : 0 < right.phase - left.phase)
    (timeLeft : rounding.numbers.Observed left.time) (timeRight : rounding.numbers.Observed right.time)
    (extra : GridIndex) (nonnegative : 0 ≤ extra.val) (capacityMatches : extra.val = (capacity : Int) - 1)
    (cursor : GridCursor (gridCeil left.phase lo) (gridFloor right.phase hi)) :
    let first := gridCeil left.phase lo
    let last := gridFloor right.phase hi
    Sim rounding.numbers positive false false
      (@boundedScatterStepM Float _ _ _ (AtomicState.access positive fits missing) left right first last cursor
        (gridSlot extra nonnegative))
      (@boundedScatterStepM Float _ _ _ modelAccess left right first last cursor
        (fun i => (wrap (capacity - 1) i).val)) := by
  have cast : ((capacity - 1 : Nat) : Int) = (capacity : Int) - 1 := by omega
  have ring : extra.val = Int.ofNat (capacity - 1) := capacityMatches.trans cast.symm
  dsimp only
  rw [gridSlot_eq_wrap extra nonnegative ring]
  have cells := atomic_cellStores rounding.numbers positive fits missing missing64 missing32
  have laws := atomic_access_refines_of_cells fits missing missing64 cells
  exact scatterStep laws left right _ _ cursor _ fun i afterFirst beforeLast =>
    rounding.numbers.scatterBound left right i lo hi width afterFirst beforeLast timeLeft timeRight

private theorem clearCell_decode (s : AtomicState capacity) (i j : Fin capacity) (missing : Float)
    (absent : missing.isFinite = false) :
    ((clearAtomicCell ⟨i, missing⟩).run s).2.payload.decodeCell j =
      if i = j then {} else s.payload.decodeCell j := by
  exact s.payload.decode_clearCell i j missing absent

private theorem initializeFold_decode {count : Nat} (slot : Fin count → Fin capacity)
    (s : AtomicState capacity) (j : Fin capacity) (missing : Float) (absent : missing.isFinite = false) :
    ((Fin.foldlM count (fun () i => clearAtomicCell ⟨slot i, missing⟩) ()).run s).2.payload.decodeCell j =
      if ∃ i, slot i = j then {} else s.payload.decodeCell j := by
  classical
  induction count generalizing s with
  | zero => simp [Fin.foldlM_zero, StateT.run, Pure.pure, StateT.pure]
  | succ count ih =>
    rw [Fin.foldlM_succ]
    change ((Fin.foldlM count (fun () i => clearAtomicCell ⟨slot i.succ, missing⟩) ()).run
      ((clearAtomicCell ⟨slot 0, missing⟩).run s).2).2.payload.decodeCell j = _
    rw [ih, clearCell_decode _ _ _ _ absent]
    by_cases later : ∃ i : Fin count, slot i.succ = j
    · obtain ⟨i, hi⟩ := later
      rw [if_pos ⟨i, hi⟩, if_pos ⟨i.succ, hi⟩]
    · rw [if_neg later]
      have covered : (∃ i : Fin (count + 1), slot i = j) ↔ slot 0 = j := by
        constructor
        · rintro ⟨i, hit⟩
          refine Fin.cases ?_ (fun k h => (later ⟨k, h⟩).elim) i hit
          exact id
        · exact fun h => ⟨0, h⟩
      simp [covered]

/-- The generated constructor action leaves every cell logically empty,
    independent of the initial contents of the atomic buffers. -/
theorem initializeAtomic_decodes_empty (s : AtomicState capacity) (j : Fin capacity)
    (missing : Float) (absent : missing.isFinite = false) :
    ((initializeAtomic missing).run s).2.payload.decodeCell j = {} :=
  (initializeFold_decode id s j missing absent).trans (if_pos ⟨j, rfl⟩)

end PhaseTime.InverseRuntime.AtomicWriter
