import PhaseTime.InverseIndexProofs
import PhaseTime.Concurrency

namespace PhaseTime.InverseRuntime

open DSP

set_option linter.unusedSimpArgs false

@[reducible] local instance {n : Nat} : Access Float n (State Float Float32 n) := modelAccess

namespace AtomicPayload

variable {capacity : Nat}

/-- One field corresponds to one sequentially consistent scalar access. The
    sequence counter has its own position in the concurrency model. -/
inductive Field (capacity : Nat) where
  | base (i : Fin capacity)
  | fallback (i : Fin capacity)
  | cut (i : Fin capacity)
  | startDelta (i : Fin capacity)
  | endDelta (i : Fin capacity)
  | seedPhase
  | seedIndex
  | frontierPhase
  | frontierTime

def Field.Value : Field capacity → Type
  | .base _ | .fallback _ | .cut _ | .seedPhase | .frontierPhase | .frontierTime => Float
  | .startDelta _ | .endDelta _ => Float32
  | .seedIndex => Int

abbrev Fields (capacity : Nat) := (field : Field capacity) → field.Value

def fields (s : AtomicPayload capacity) : Fields capacity
  | .base i => s.base.values.get i
  | .fallback i => s.fallback.values.get i
  | .cut i => s.cut.values.get i
  | .startDelta i => s.startDelta.values.get i
  | .endDelta i => s.endDelta.values.get i
  | .seedPhase => s.seedPhase.value
  | .seedIndex => s.seedIndex.value
  | .frontierPhase => s.frontierPhase.value
  | .frontierTime => s.frontierTime.value

def withFields (s : AtomicPayload capacity) (values : Fields capacity) : AtomicPayload capacity :=
  { s with
    base := ⟨Vector.ofFn fun i => values (.base i)⟩
    fallback := ⟨Vector.ofFn fun i => values (.fallback i)⟩
    cut := ⟨Vector.ofFn fun i => values (.cut i)⟩
    startDelta := ⟨Vector.ofFn fun i => values (.startDelta i)⟩
    endDelta := ⟨Vector.ofFn fun i => values (.endDelta i)⟩
    seedPhase := ⟨values .seedPhase⟩
    seedIndex := ⟨values .seedIndex⟩
    frontierPhase := ⟨values .frontierPhase⟩
    frontierTime := ⟨values .frontierTime⟩ }

@[simp] theorem withFields_fields (s : AtomicPayload capacity) : s.withFields s.fields = s := by
  have columnEta {A : Type} (column : Atomic.Buffer A capacity) :
      (⟨Vector.ofFn fun i => column.values.get i⟩ : Atomic.Buffer A capacity) = column := by
    cases column with
    | mk values =>
      congr 1
      apply Vector.ext
      intro i hi
      simp [Vector.get]
  cases s
  simp [withFields, fields, columnEta]

/-- Only the field selected by a load is observed. The dependent product
    packages differently typed fields for the existing homogeneous trace. -/
abbrev TraceState (capacity : Nat) :=
  Concurrency.State (Field capacity) (Fields capacity)

def observedFields (observed : Field capacity → TraceState capacity) : Fields capacity :=
  fun field => (observed field).payload field field

def models (s : AtomicPayload capacity) (trace : TraceState capacity) : Prop :=
  s.fields = fun field => trace.payload field field

theorem observedFields_coherent (s : AtomicPayload capacity) (before after : TraceState capacity)
    (observed : Field capacity → TraceState capacity)
    (ordered : ∀ field, Concurrency.Steps before (observed field) ∧ Concurrency.Steps (observed field) after)
    (even : before.revision % 2 = 0) (same : before.revision = after.revision)
    (model : s.models before) : s.withFields (observedFields observed) = s := by
  have stable := Concurrency.accepted_fields_coherent before after observed ordered even same
  have identical : observedFields observed = s.fields := by
    funext field
    exact congrArg (fun f : Field capacity → Fields capacity => f field field) stable |>.trans
      (congrFun model field).symm
  rw [identical, withFields_fields]

@[simp] theorem advanceRevision_run (s : AtomicPayload capacity) :
    AtomicState.advanceRevision.run s =
      (⟨⟩, { s with writerRevision := s.writerRevision + 1, revision := ⟨s.writerRevision + 1⟩ }) := rfl

theorem advanceRevision_matches_step (s : AtomicPayload capacity) (before : TraceState capacity)
    (hclock : s.writerRevision = UInt64.ofNat before.revision) :
    let after := (AtomicState.advanceRevision.run s).2
    after.revision.value = UInt64.ofNat (before.revision + 1) ∧
    after.writerRevision = after.revision.value ∧ after.fields = s.fields ∧
    Concurrency.Step before { before with revision := before.revision + 1 } := by
  simp only [advanceRevision_run]
  refine ⟨?_, trivial, ?_, ?_⟩
  · rw [hclock]
    simp [UInt64.ofNat_add]
  · funext field
    cases field <;> rfl
  · by_cases even : before.revision % 2 = 0
    · exact .beginWrite before even
    · exact .endWrite before (by omega)

/-- The cut is the presence tag for both delta columns. The inactive delta
    slots have no effect on the logical cell. -/
def decodeCell (s : AtomicPayload capacity) (i : Fin capacity) : Cell Float Float32 :=
  ⟨AtomicState.finite (s.base.values.get i),
   AtomicState.finite (s.fallback.values.get i),
   (AtomicState.finite (s.cut.values.get i)).map fun cut =>
     ⟨cut, s.startDelta.values.get i, AtomicState.finiteDelta (s.endDelta.values.get i)⟩⟩

def decode (s : AtomicPayload capacity) (positive : 0 < capacity) :
    Published Float Float32 (capacity - 1) where
  cells := Vector.ofFn fun i => s.decodeCell ⟨i.val, by omega⟩
  seed := AtomicState.finite s.seedPhase.value
  frontier := (AtomicState.finite s.frontierTime.value).map (⟨s.frontierPhase.value, ·⟩)

def SeedIndexMatches (s : AtomicPayload capacity) : Prop :=
  s.seedPhase.value.isFinite = true → s.seedIndex.value = Arithmetic.floor s.seedPhase.value

/-- The three emitted stores install the base and fallback and invalidate
    the replacement without touching either inactive delta. -/
theorem decode_putCell (s : AtomicPayload capacity) (i : Fin capacity)
    (time stop missing : Float) (closed : Bool) (timeFinite : time.isFinite = true)
    (stopFinite : closed = true → stop.isFinite = true) (absent : missing.isFinite = false) :
    ((AtomicState.putCell i time closed stop missing).run s).2.decodeCell i =
      ⟨some time, if closed then some stop else none, none⟩ := by
  have stores : (AtomicState.putCell i time closed stop missing).run s =
      (⟨⟩, {s with
        base := ⟨s.base.values.set i.val time⟩
        fallback := ⟨s.fallback.values.set i.val (if closed then stop else missing)⟩
        cut := ⟨s.cut.values.set i.val missing⟩}) := rfl
  rw [stores]
  cases closed <;> simp [decodeCell, AtomicState.finite, Vector.get, Vector.getElem_set_self,
    timeFinite, stopFinite, absent]

theorem decode_putReplacement (s : AtomicPayload capacity) (i : Fin capacity)
    (phase : Float) (start missing : Float32) (phaseFinite : phase.isFinite = true)
    (absent : missing.toFloat.isFinite = false) :
    ((AtomicState.putReplacement i phase start missing).run s).2.decodeCell i =
      {s.decodeCell i with replacement := some ⟨phase, start, none⟩} := by
  have stores : (AtomicState.putReplacement i phase start missing).run s =
      (⟨⟩, {s with
        cut := ⟨s.cut.values.set i.val phase⟩
        startDelta := ⟨s.startDelta.values.set i.val start⟩
        endDelta := ⟨s.endDelta.values.set i.val missing⟩}) := rfl
  rw [stores]
  simp [decodeCell, AtomicState.finite, AtomicState.finiteDelta, Vector.get,
    Vector.getElem_set_self, phaseFinite, absent]

theorem storeSeed_matches (s : AtomicPayload capacity) (phase : Float) (index : Int)
    (floor : index = Arithmetic.floor phase) :
    ((AtomicState.storeSeed phase index).run s).2.SeedIndexMatches := by
  change phase.isFinite = true → index = Arithmetic.floor phase
  exact fun _ => floor

theorem slot_value (positive : 0 < capacity) (fits : capacity ≤ 2 ^ 52) (index : Int) :
    (AtomicState.slot positive fits index).val = (wrap (capacity - 1) index).val := by
  have length : ((capacity - 1 : Nat) : Int) + 1 = (capacity : Int) := by omega
  simp [AtomicState.slot, wrap, DSP.Codegen.Index.ofNat, DSP.Codegen.Index.floorMod,
    DSP.Codegen.Index.toNat, length]

theorem decode_get (s : AtomicPayload capacity) (positive : 0 < capacity)
    (fits : capacity ≤ 2 ^ 52) (index : Int) :
    (s.decode positive).cells.get (wrap (capacity - 1) index) =
      s.decodeCell (AtomicState.slot positive fits index) := by
  change (Vector.ofFn (fun i : Fin ((capacity - 1) + 1) =>
    s.decodeCell ⟨i.val, by omega⟩))[(wrap (capacity - 1) index).val] = _
  rw [Vector.getElem_ofFn]
  apply congrArg s.decodeCell
  apply Fin.ext
  exact (slot_value positive fits index).symm

end AtomicPayload

/-- A generated revision section realizes begin, payload stores, and end in
    the existing SC model. Its body can update payload and writer metadata,
    provided it leaves the revision clock to the surrounding section. -/
theorem atomic_section_matches_steps {capacity : Nat} (s : AtomicState capacity)
    (positive : 0 < capacity) (fits : capacity ≤ 2 ^ 52) (missing : Float)
    (body : StateM (AtomicState capacity) PUnit)
    (before : AtomicPayload.TraceState capacity) (even : before.revision % 2 = 0)
    (clock : s.payload.writerRevision = UInt64.ofNat before.revision)
    (preservesClock : ∀ t, (body.run t).2.payload.writerRevision = t.payload.writerRevision ∧
      (body.run t).2.payload.revision = t.payload.revision) :
    letI := AtomicState.access positive fits missing
    let finished := ((revisionSectionM (R := Float) body).run s).2
    ∃ after : AtomicPayload.TraceState capacity,
      Concurrency.Steps before after ∧
      after.revision = before.revision + 2 ∧
      finished.payload.revision.value = UInt64.ofNat after.revision ∧
      finished.payload.models after := by
  let opened := (AtomicState.payloadAction AtomicState.advanceRevision |>.run s).2
  let written := (body.run opened).2
  let finished := (AtomicState.payloadAction AtomicState.advanceRevision |>.run written).2
  let inProgress : AtomicPayload.TraceState capacity := { before with revision := before.revision + 1 }
  let updated : AtomicPayload.TraceState capacity := { inProgress with payload := fun _ => written.payload.fields }
  let after : AtomicPayload.TraceState capacity := { updated with revision := updated.revision + 1 }
  have openClock : opened.payload.writerRevision = UInt64.ofNat (before.revision + 1) := by
    change s.payload.writerRevision + 1 = _
    rw [clock]
    simp [UInt64.ofNat_add]
  have writtenClock : written.payload.writerRevision = UInt64.ofNat (before.revision + 1) :=
    (preservesClock opened).1.trans openClock
  have closedClock : finished.payload.revision.value = UInt64.ofNat after.revision := by
    change written.payload.writerRevision + 1 = UInt64.ofNat (before.revision + 1 + 1)
    rw [writtenClock]
    simp [UInt64.ofNat_add]
  have odd : inProgress.revision % 2 = 1 := by change (before.revision + 1) % 2 = 1; omega
  have steps : Concurrency.Steps before after :=
    .cons (.beginWrite before even) (.cons (.store inProgress odd updated.payload)
      (.cons (.endWrite updated odd) (.refl after)))
  have fields : finished.payload.models after := by
    funext field
    cases field <;> rfl
  exact ⟨after, steps, rfl, closedClock, fields⟩

/-- The final frontier publication is an instance of the section theorem.
    Updating the writer's retention metadata on either side of the section
    leaves the reader-visible image unchanged. -/
theorem atomic_publishForward_matches_steps {capacity : Nat} (s : AtomicState capacity)
    (positive : 0 < capacity) (fits : capacity ≤ 2 ^ 52) (missing : Float)
    (right : Point Float) (highest : Int) (oldest : Float)
    (before : AtomicPayload.TraceState capacity) (even : before.revision % 2 = 0)
    (clock : s.payload.writerRevision = UInt64.ofNat before.revision) :
    letI := AtomicState.access positive fits missing
    let finished := ((publishForwardM right highest oldest).run s).2
    ∃ after : AtomicPayload.TraceState capacity,
      Concurrency.Steps before after ∧ after.revision = before.revision + 2 ∧
      finished.payload.revision.value = UInt64.ofNat after.revision ∧
      finished.payload.models after := by
  let queued := {s with writer := {s.writer with window := some ⟨highest, oldest⟩}}
  let body : StateM (AtomicState capacity) PUnit :=
    AtomicState.payloadAction (AtomicState.storeFrontier right.phase right.time)
  obtain ⟨after, steps, number, published, fields⟩ :=
    atomic_section_matches_steps queued positive fits missing body before even clock
      (fun _ => ⟨rfl, rfl⟩)
  exact ⟨after, steps, number, published, fields⟩

def AtomicState.decode {capacity : Nat} (s : AtomicState capacity) (positive : 0 < capacity) :
    State Float Float32 (capacity - 1) :=
  { payload := s.payload.decode positive, writer := s.writer }

section ReaderRefinement

variable {capacity : Nat} (positive : 0 < capacity) (fits : capacity ≤ 2 ^ 52)
variable (s : AtomicState capacity) (missing : Float)

local notation "raw" => AtomicState.access positive fits missing
local notation "logical" => AtomicState.decode s positive

private theorem runBind {S A B : Type} (x : StateM S A) (f : A → StateM S B) (s : S) :
    (x >>= f).run s = (f (x.run s).1).run (x.run s).2 := rfl

private theorem runPure {S A : Type} (x : A) (s : S) :
    (pure x : StateM S A).run s = (x, s) := rfl

private theorem runMap {S A B : Type} (f : A → B) (x : StateM S A) (s : S) :
    (f <$> x).run s = (f (x.run s).1, (x.run s).2) := rfl

private theorem runIf {S A : Type} (p : Prop) [Decidable p] (x y : StateM S A) (s : S) :
    (if p then x else y).run s = if p then x.run s else y.run s := by split <;> rfl

private theorem idPure {A : Type} (x : A) : (pure x : Id A) = x := rfl
private theorem idMap {A B : Type} (f : A → B) (x : Id A) : f <$> x = f x := rfl

theorem atomic_seed_run (correct : s.payload.SeedIndexMatches) :
    ((raw).seed.run s) = ((Access.seed (R := Float)).run logical |>.1, s) := by
  have phaseRead :
      (DSP.focus AtomicPayload.seedPhase (fun t seedPhase => { t with seedPhase }) Atomic.load).run s.payload =
        (s.payload.seedPhase.value, s.payload) := rfl
  have indexRead :
      (DSP.focus AtomicPayload.seedIndex (fun t seedIndex => { t with seedIndex }) Atomic.load).run s.payload =
        (s.payload.seedIndex.value, s.payload) := rfl
  change ((AtomicState.readSeed.run s.payload).1, { s with payload := (AtomicState.readSeed.run s.payload).2 }) =
    ((AtomicState.finite s.payload.seedPhase.value).map (fun p => ⟨p, Arithmetic.floor p⟩), s)
  unfold AtomicState.readSeed
  simp only [runBind, phaseRead, runIf, runMap, indexRead, runPure, Prod.fst, Prod.snd]
  by_cases found : s.payload.seedPhase.value.isFinite = true
  · simp [AtomicState.finite, found, correct found]
  · simp [AtomicState.finite, found]

private theorem rawInterval (index : Int) (origin query : Float)
    (decoder : Float → Float32 → Option Float) (correct : s.payload.SeedIndexMatches) :
    (letI := raw; (loadIntervalM index origin query decoder).run s) =
      ((loadIntervalM index origin query decoder).run logical |>.1, s) := by
  let i := AtomicState.slot positive fits index
  have decoded := AtomicPayload.decode_get s.payload positive fits index
  have seedRead := atomic_seed_run positive fits s missing correct
  let entry : Option (SeedEntry Float) :=
    (AtomicState.finite s.payload.seedPhase.value).map (fun phase => ⟨phase, Arithmetic.floor phase⟩)
  have stableSeed : (Access.seed (R := Float)).run logical =
      (entry, logical) := rfl
  have rawCut : ((raw).cut index).run s = (AtomicState.finite (s.payload.cut.values.get i), s) := rfl
  have rawStart : ((raw).startDelta index).run s = (some (s.payload.startDelta.values.get i), s) := rfl
  have rawEnd : ((raw).endDelta index).run s =
      (AtomicState.finiteDelta (s.payload.endDelta.values.get i), s) := rfl
  have rawFallback : ((raw).fallback index).run s =
      (AtomicState.finite (s.payload.fallback.values.get i), s) := rfl
  let cut := AtomicState.finite (s.payload.cut.values.get i)
  change ((raw).cut index).run s = (cut, s) at rawCut
  have modelCut : (Access.cut (R := Float) index).run logical = (cut, logical) := by
    change ((s.payload.decode positive).cells.get (wrap (capacity - 1) index) |>.replacement.map (·.cut),
      logical) = _
    rw [decoded]
    change ((cut.map fun phase => (⟨phase, s.payload.startDelta.values.get i,
      AtomicState.finiteDelta (s.payload.endDelta.values.get i)⟩ : Replacement Float Float32)).map (·.cut),
      logical) = _
    cases cut <;> rfl
  have modelStart : (Access.startDelta (R := Float) index).run logical =
      (cut.map (fun _ => s.payload.startDelta.values.get i), logical) := by
    change ((s.payload.decode positive).cells.get (wrap (capacity - 1) index) |>.replacement.map (·.start),
      logical) = _
    rw [decoded]
    change ((cut.map fun phase => (⟨phase, s.payload.startDelta.values.get i,
      AtomicState.finiteDelta (s.payload.endDelta.values.get i)⟩ : Replacement Float Float32)).map (·.start),
      logical) = _
    cases cut <;> rfl
  have modelEnd : (Access.endDelta (R := Float) index).run logical =
      (cut.bind (fun _ => AtomicState.finiteDelta (s.payload.endDelta.values.get i)), logical) := by
    change ((s.payload.decode positive).cells.get (wrap (capacity - 1) index) |>.replacement.bind (·.stop),
      logical) = _
    rw [decoded]
    change ((cut.map fun phase => (⟨phase, s.payload.startDelta.values.get i,
      AtomicState.finiteDelta (s.payload.endDelta.values.get i)⟩ : Replacement Float Float32)).bind (·.stop),
      logical) = _
    cases cut <;> rfl
  have modelFallback : (Access.fallback (R := Float) index).run logical =
      (AtomicState.finite (s.payload.fallback.values.get i), logical) := by
    change ((s.payload.decode positive).cells.get (wrap (capacity - 1) index) |>.fallbackEnd, logical) = _
    rw [decoded]
    rfl
  unfold loadIntervalM
  simp only [runBind, runIf, rawCut, modelCut, Prod.fst, Prod.snd]
  cases hc : cut <;> simp [hc, runBind, runIf, runPure, rawStart, rawEnd, rawFallback,
    seedRead, stableSeed, modelStart, modelEnd, modelFallback, idPure]
  split <;> rfl

/-- The actual payload reader decodes the same ring cells, seed, and frontier
    as the bounded sequential reader when operating on a single snapshot. -/
theorem atomic_payload_read_refines (input : ReadInput) (range : PhaseInGrid input.phase)
    (correct : s.payload.SeedIndexMatches) :
    ((readAtomicPayloadM input range positive fits).run s) =
      (((·.getD input.missing) <$> readBoundedM input range
        (fun base delta => some (decodeTimestamp base delta))).run logical |>.1, s) := by
  let index := DSP.Codegen.Index.fromFloat input.phase.floor range.floorFits
  have stableFront : (Access.frontier (R := Float)).run logical =
      ((logical).payload.frontier, logical) := rfl
  have hFront : ((AtomicState.access positive fits input.missing).frontier.run s) =
      ((logical).payload.frontier, s) := rfl
  have stableBase : (Access.base (R := Float) index).run logical =
      ((((logical).payload.cells.get (wrap (capacity - 1) index)).base), logical) := rfl
  have hBase : (((AtomicState.access positive fits input.missing).base index).run s) =
      ((((logical).payload.cells.get (wrap (capacity - 1) index)).base), s) := by
    change (_, s) = (((s.payload.decode positive).cells.get (wrap (capacity - 1) index)).base, s)
    rw [AtomicPayload.decode_get _ positive fits]
    rfl
  have hInterval (origin : Float) :=
    rawInterval positive fits s input.missing index origin input.phase
      (fun base delta => some (decodeTimestamp base delta)) correct
  unfold readAtomicPayloadM readAtomicFloorPayloadM readBoundedM readFloorM readPayloadUsingM
  simp only [runMap, runBind, runIf, hFront, stableFront, Prod.fst, Prod.snd]
  split
  · rfl
  · simp only [show DSP.Codegen.Index.fromFloat input.phase.floor range.floorFits = index from rfl, runBind, hBase, stableBase,
      Prod.fst, Prod.snd]
    cases h : ((logical).payload.cells.get (wrap (capacity - 1) index)).base <;>
      simp [h, runPure, runBind, runMap, idPure, idMap, hInterval]

end ReaderRefinement

theorem atomic_payload_read_model {capacity : Nat} (s : AtomicState capacity) (input : ReadInput)
    (range : PhaseInGrid input.phase) (positive : 0 < capacity) (fits : capacity ≤ 2 ^ 52)
    (seed : s.payload.SeedIndexMatches) (decodable : DecodablePayload (s.payload.decode positive)) :
    ((readAtomicPayloadM input range positive fits).run s).1 =
      (read (s.payload.decode positive) input.phase input.cutoff).getD input.missing := by
  let logical := s.decode positive
  have decoding :
      (readBoundedM input range (fun base delta => some (decodeTimestamp base delta))).run logical =
        (readBoundedM input range Arithmetic.decode).run logical :=
    readBoundedM_decodePresent logical input range decodable
  have sequential : (readBoundedM input range Arithmetic.decode).run logical =
      (read logical.payload input.phase input.cutoff, logical) :=
    readPayloadM_run logical input.phase input.cutoff
  calc
    _ = ((readBoundedM input range (fun base delta => some (decodeTimestamp base delta))).run
        logical).1.getD input.missing :=
      congrArg Prod.fst (atomic_payload_read_refines positive fits s input range seed)
    _ = _ := congrArg (fun result => result.1.getD input.missing) (decoding.trans sequential)

private def sampleRevision (first second : UInt64) : StateM Bool UInt64 :=
  fun seen => (if seen then second else first, true)

private theorem accepted_checkedRead {A : Type} (first second : UInt64) (value result : A)
    (accepted : ((checkedReadM (sampleRevision first second) (pure value)).run false).1 = some result) :
    first &&& 1 = 0 ∧ first = second ∧ value = result := by
  by_cases even : first &&& 1 = 0 <;> by_cases same : first = second <;>
    simp_all [checkedReadM, sampleRevision, StateT.run, Bind.bind, StateT.bind, Pure.pure, StateT.pure]

private theorem ofNat_even (revision : Nat) (even : UInt64.ofNat revision &&& 1 = 0) :
    revision % 2 = 0 := by
  have lowered := congrArg UInt64.toNat even
  simpa [UInt64.toNat_and, Nat.and_one_is_mod,
    Nat.mod_mod_of_dvd revision (show 2 ∣ 2 ^ 64 by decide)] using lowered

private theorem ofNat_same_revision (first second : Nat)
    (window : first / 2 ^ 64 = second / 2 ^ 64)
    (same : UInt64.ofNat first = UInt64.ofNat second) : first = second := by
  have low : first % 2 ^ 64 = second % 2 ^ 64 := by
    simpa using congrArg UInt64.toNat same
  calc
    first = first % 2 ^ 64 + 2 ^ 64 * (first / 2 ^ 64) := (Nat.mod_add_div _ _).symm
    _ = second % 2 ^ 64 + 2 ^ 64 * (second / 2 ^ 64) := by rw [low, window]
    _ = second := Nat.mod_add_div _ _

/-- The generated attempt uses the same check as this interpretation. An SC
    execution supplies the observed value of each load between its two revision
    loads. Every accepted result equals the very same generated payload reader
    run on the committed memory image. -/
theorem atomic_attempt_coherent {capacity : Nat} (s : AtomicState capacity) (input : ReadInput)
    (range : PhaseInGrid input.phase) (positive : 0 < capacity) (fits : capacity ≤ 2 ^ 52)
    (before after : AtomicPayload.TraceState capacity)
    (observed : AtomicPayload.Field capacity → AtomicPayload.TraceState capacity)
    (ordered : ∀ field, Concurrency.Steps before (observed field) ∧ Concurrency.Steps (observed field) after)
    (window : before.revision / 2 ^ 64 = after.revision / 2 ^ 64)
    (model : s.payload.models before) (result : Float)
    (accepted : ((checkedReadM
      (sampleRevision (UInt64.ofNat before.revision) (UInt64.ofNat after.revision))
      (pure ((readAtomicPayloadM input range positive fits).run
        {s with payload := s.payload.withFields (AtomicPayload.observedFields observed)}).1)).run false).1 =
        some result) :
    before.revision % 2 = 0 ∧ result = ((readAtomicPayloadM input range positive fits).run s).1 ∧
    (s.payload.SeedIndexMatches → DecodablePayload (s.payload.decode positive) →
      result = (read (s.payload.decode positive) input.phase input.cutoff).getD input.missing) := by
  obtain ⟨even, same, returned⟩ := accepted_checkedRead _ _ _ _ accepted
  have committed := ofNat_even before.revision even
  have unchanged := ofNat_same_revision _ _ window same
  have fields := AtomicPayload.observedFields_coherent s.payload before after observed
    ordered committed unchanged model
  rw [fields] at returned
  exact ⟨committed, returned.symm, fun seed decodable =>
    returned.symm.trans (atomic_payload_read_model s input range positive fits seed decodable)⟩

end PhaseTime.InverseRuntime
