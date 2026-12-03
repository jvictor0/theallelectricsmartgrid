import PhaseTime.InverseAtomicWriter

namespace PhaseTime.InverseRuntime

theorem AtomicPayload.decode_clearCell {capacity : Nat} (s : AtomicPayload capacity) (i j : Fin capacity)
    (missing : Float) (absent : missing.isFinite = false) :
    ((AtomicState.clearCell i missing).run s).2.decodeCell j = if i = j then {} else s.decodeCell j := by
  change ({ s with
    base := ⟨s.base.values.set i.val missing⟩
    fallback := ⟨s.fallback.values.set i.val missing⟩
    cut := ⟨s.cut.values.set i.val missing⟩
    startDelta := ⟨s.startDelta.values.set i.val 0⟩
    endDelta := ⟨s.endDelta.values.set i.val missing.toFloat32⟩ }).decodeCell j =
      if i = j then {} else s.decodeCell j
  by_cases hit : i = j
  · subst j
    simp [AtomicPayload.decodeCell, AtomicState.finite, Vector.get, absent]
  · have different : i.val ≠ j.val := fun h => hit (Fin.ext h)
    simp [AtomicPayload.decodeCell, Vector.get, different, hit]

namespace AtomicWriter

variable {capacity : Nat} {numbers : WriterNumbers} {positive : 0 < capacity}

private theorem cellUpdate (fits : capacity ≤ 2 ^ 52) (index : Int)
    (s next : AtomicState capacity) (cell : Cell Float Float32)
    (atSlot : next.payload.decodeCell (AtomicState.slot positive fits index) = cell)
    (away : ∀ j : Fin capacity, (AtomicState.slot positive fits index).val ≠ j.val →
      next.payload.decodeCell j = s.payload.decodeCell j)
    (writer : next.writer = s.writer)
    (seed : (next.payload.decode positive).seed = (s.payload.decode positive).seed)
    (frontier : (next.payload.decode positive).frontier = (s.payload.decode positive).frontier)
    (valid : numbers.InRange (s.decode positive).payload) (cellValid : numbers.CellInRange cell) :
    next.decode positive =
      { s.decode positive with payload.cells :=
          (s.payload.decode positive).cells.set (wrap (capacity - 1) index).val cell } ∧
    numbers.InRange (next.decode positive).payload := by
  let slot := wrap (capacity - 1) index
  have cells : (next.payload.decode positive).cells = (s.payload.decode positive).cells.set slot.val cell := by
    apply Vector.ext
    intro j hj
    by_cases hit : slot.val = j
    · subst j
      rw [Vector.getElem_set_self]
      exact (next.payload.decode_get positive fits index).trans atSlot
    · rw [Vector.getElem_set_ne _ _ hit]
      simp only [AtomicPayload.decode, Vector.getElem_ofFn]
      exact away ⟨j, by omega⟩ ((AtomicPayload.slot_value positive fits index).trans_ne hit)
  refine ⟨?_, ?_⟩
  · unfold AtomicState.decode
    rw [writer]
    cases hn : next.payload.decode positive
    cases hs : s.payload.decode positive
    simp only [hn, hs] at cells seed frontier
    cases cells
    cases seed
    cases frontier
    rfl
  · refine ⟨?_, ?_⟩
    · intro j
      change numbers.CellInRange ((next.payload.decode positive).cells.get j)
      rw [cells]
      change numbers.CellInRange (((s.payload.decode positive).cells.set slot.val cell)[j.val])
      by_cases hit : slot.val = j.val
      · obtain rfl : slot = j := Fin.ext hit
        rw [Vector.getElem_set_self]
        exact cellValid
      · rw [Vector.getElem_set_ne _ _ hit]
        exact valid.1 j
    · change ∀ p ∈ (next.payload.decode positive).frontier, numbers.Time p.time
      rw [frontier]
      exact valid.2

theorem atomic_cellStores (numbers : WriterNumbers) (positive : 0 < capacity)
    (fits : capacity ≤ 2 ^ 52) (missing : Float) (missing64 : missing.isFinite = false)
    (missing32 : missing.toFloat32.toFloat.isFinite = false) :
    CellStores numbers positive (AtomicState.access positive fits missing) modelAccess := by
  constructor
  · intro i
    apply Sim.store
    intro s seed valid
    let next := ((AtomicState.access positive fits missing).clearCell i |>.run s).2
    let cell : Cell Float Float32 := {}
    have atSlot : next.payload.decodeCell (AtomicState.slot positive fits i) = cell :=
      (s.payload.decode_clearCell _ _ missing missing64).trans (if_pos rfl)
    have away (j : Fin capacity) (different : (AtomicState.slot positive fits i).val ≠ j.val) :
        next.payload.decodeCell j = s.payload.decodeCell j :=
      (s.payload.decode_clearCell _ j missing missing64).trans (if_neg (fun h => different (congrArg Fin.val h)))
    have cellValid : numbers.CellInRange cell := by simp [cell, WriterNumbers.CellInRange]
    have result := cellUpdate fits i s next cell atSlot away rfl rfl rfl valid cellValid
    exact ⟨result.1, seed, result.2, rfl, rfl⟩
  · intro i time closed stop htime hstop
    apply Sim.store
    intro s seed valid
    let next := ((AtomicState.access positive fits missing).putCell i time closed stop |>.run s).2
    let cell : Cell Float Float32 := ⟨some time, if closed then some stop else none, none⟩
    have atSlot : next.payload.decodeCell (AtomicState.slot positive fits i) = cell :=
      s.payload.decode_putCell _ time stop missing closed htime.finite
        (fun hc => (hstop hc).finite) missing64
    have away (j : Fin capacity) (different : (AtomicState.slot positive fits i).val ≠ j.val) :
        next.payload.decodeCell j = s.payload.decodeCell j := by
      change ({ s.payload with
        base := ⟨s.payload.base.values.set (AtomicState.slot positive fits i).val time⟩
        fallback := ⟨s.payload.fallback.values.set (AtomicState.slot positive fits i).val (if closed then stop else missing)⟩
        cut := ⟨s.payload.cut.values.set (AtomicState.slot positive fits i).val missing⟩ }).decodeCell j = s.payload.decodeCell j
      simp [AtomicPayload.decodeCell, Vector.get, different]
    have cellValid : numbers.CellInRange cell := by
      cases closed <;> simp [cell, WriterNumbers.CellInRange, htime, hstop]
    have result := cellUpdate fits i s next cell atSlot away rfl rfl rfl valid cellValid
    exact ⟨result.1, seed, result.2, rfl, rfl⟩
  · intro i time htime
    apply Sim.store
    intro s seed valid
    let next := ((AtomicState.access positive fits missing).putFallback i time |>.run s).2
    let old := (s.payload.decode positive).cells.get (wrap (capacity - 1) i)
    let cell := { old with fallbackEnd := some time }
    have atSlot : next.payload.decodeCell (AtomicState.slot positive fits i) = cell := by
      let slot := AtomicState.slot positive fits i
      change ({ s.payload with fallback := ⟨s.payload.fallback.values.set slot.val time⟩ }).decodeCell slot = cell
      dsimp only [cell, old]
      rw [s.payload.decode_get positive fits i]
      simp [slot, AtomicPayload.decodeCell, AtomicState.finite, Vector.get, htime.finite]
    have away (j : Fin capacity) (different : (AtomicState.slot positive fits i).val ≠ j.val) :
        next.payload.decodeCell j = s.payload.decodeCell j := by
      change ({ s.payload with
        fallback := ⟨s.payload.fallback.values.set (AtomicState.slot positive fits i).val time⟩ }).decodeCell j = s.payload.decodeCell j
      simp [AtomicPayload.decodeCell, Vector.get, different]
    have oldValid := valid.1 (wrap (capacity - 1) i)
    have cellValid : numbers.CellInRange cell :=
      ⟨oldValid.1, by simpa [cell] using htime, oldValid.2.2⟩
    have result := cellUpdate fits i s next cell atSlot away rfl rfl rfl valid cellValid
    exact ⟨result.1, seed, result.2, rfl, rfl⟩
  · intro i phase start hphase hstart
    apply Sim.store
    intro s seed valid
    let next := ((AtomicState.access positive fits missing).putReplacement i phase start |>.run s).2
    let old := (s.payload.decode positive).cells.get (wrap (capacity - 1) i)
    let cell := { old with replacement := some ⟨phase, start, none⟩ }
    have atSlot : next.payload.decodeCell (AtomicState.slot positive fits i) = cell := by
      dsimp only [cell, old]
      rw [s.payload.decode_get positive fits i]
      exact s.payload.decode_putReplacement _ phase start missing.toFloat32 (numbers.phaseFinite _ hphase) missing32
    have away (j : Fin capacity) (different : (AtomicState.slot positive fits i).val ≠ j.val) :
        next.payload.decodeCell j = s.payload.decodeCell j := by
      change ({ s.payload with
        cut := ⟨s.payload.cut.values.set (AtomicState.slot positive fits i).val phase⟩
        startDelta := ⟨s.payload.startDelta.values.set (AtomicState.slot positive fits i).val start⟩
        endDelta := ⟨s.payload.endDelta.values.set (AtomicState.slot positive fits i).val missing.toFloat32⟩ }).decodeCell j = s.payload.decodeCell j
      simp [AtomicPayload.decodeCell, Vector.get, different]
    have oldValid := valid.1 (wrap (capacity - 1) i)
    have cellValid : numbers.CellInRange cell :=
      ⟨oldValid.1, oldValid.2.1, by simp [cell, hstart]⟩
    have result := cellUpdate fits i s next cell atSlot away rfl rfl rfl valid cellValid
    exact ⟨result.1, seed, result.2, rfl, rfl⟩
  · intro i closed stop hstop
    apply Sim.store
    intro s seed valid
    let next := ((AtomicState.access positive fits missing).putEndDelta i closed stop |>.run s).2
    let old := (s.payload.decode positive).cells.get (wrap (capacity - 1) i)
    let cell := { old with replacement := old.replacement.map fun (branch : Replacement Float Float32) =>
      { branch with stop := if closed then some stop else none } }
    have atSlot : next.payload.decodeCell (AtomicState.slot positive fits i) = cell := by
      have stopFinite := fun hc => WriterNumbers.Delta.finite (hstop hc)
      let slot := AtomicState.slot positive fits i
      change ({ s.payload with endDelta := ⟨s.payload.endDelta.values.set slot.val
        (if closed then stop else missing.toFloat32)⟩ }).decodeCell slot = cell
      dsimp only [cell, old]
      rw [s.payload.decode_get positive fits i]
      cases closed
      · simp [slot, AtomicPayload.decodeCell, AtomicState.finiteDelta, Vector.get,
          missing32, Option.map_map, Function.comp_def]
      · simp [slot, AtomicPayload.decodeCell, AtomicState.finiteDelta, Vector.get,
          stopFinite, Option.map_map, Function.comp_def]
    have away (j : Fin capacity) (different : (AtomicState.slot positive fits i).val ≠ j.val) :
        next.payload.decodeCell j = s.payload.decodeCell j := by
      change ({ s.payload with
        endDelta := ⟨s.payload.endDelta.values.set (AtomicState.slot positive fits i).val (if closed then stop else missing.toFloat32)⟩ }).decodeCell j = s.payload.decodeCell j
      simp [AtomicPayload.decodeCell, Vector.get, different]
    have oldValid := valid.1 (wrap (capacity - 1) i)
    have cellValid : numbers.CellInRange cell := by
      refine ⟨oldValid.1, oldValid.2.1, ?_⟩
      intro branch present
      obtain ⟨prior, priorPresent, rfl⟩ := Option.map_eq_some_iff.mp present
      refine ⟨(oldValid.2.2 prior priorPresent).1, ?_⟩
      cases closed <;> simp [hstop]
    have result := cellUpdate fits i s next cell atSlot away rfl rfl rfl valid cellValid
    exact ⟨result.1, seed, result.2, rfl, rfl⟩

end AtomicWriter

end PhaseTime.InverseRuntime
