import PhaseTime.InverseAtomicProofs
import PhaseTime.InverseTimestampBounds

namespace PhaseTime.InverseRuntime

open DSP

/-- The numeric contracts used by the native writer. The bounds are in real
    arithmetic. The interpretation includes the finite-value and rounding
    contracts of the scalar operations used by the export. -/
structure WriterNumbers where
  value64 : Float → EReal
  value32 : Float32 → EReal
  finite64 : ∀ v (x : ℝ), value64 v = (x : EReal) → v.isFinite = true
  finite32 : ∀ v (x : ℝ), value32 v = (x : EReal) → v.toFloat.isFinite = true
  round64 : TimestampRounding InverseResolution.Binary64
  decode : ∀ base delta (x y : ℝ), value64 base = (x : EReal) → value32 delta = (y : EReal) →
    value64 (decodeTimestamp base delta) = round64.round (x + y)
  encodeBound : ∀ base time : Float, (∃ x : ℝ, value64 base = (x : EReal) ∧ |x| ≤ (2 : ℝ) ^ 66) →
    (∃ x : ℝ, value64 time = (x : EReal) ∧ |x| ≤ (2 : ℝ) ^ 66) →
    ∃ x : ℝ, value32 (Arithmetic.encode base time) = (x : EReal) ∧ |x| ≤ (2 : ℝ) ^ 67
  phaseFinite : ∀ phase, PhaseInGrid phase → phase.isFinite = true
  scatterBound : ∀ (left right : Point Float) (index : Int)
    (lo : PhaseInGrid left.phase) (hi : PhaseInGrid right.phase),
    0 < right.phase - left.phase →
    (gridCeil left.phase lo).val ≤ index → index ≤ (gridFloor right.phase hi).val →
    (∃ x : ℝ, value64 left.time = (x : EReal) ∧ |x| ≤ (2 : ℝ) ^ 64) →
    (∃ x : ℝ, value64 right.time = (x : EReal) ∧ |x| ≤ (2 : ℝ) ^ 64) →
    ∃ x : ℝ, value64 (edgeAt left right index).time = (x : EReal) ∧ |x| ≤ (2 : ℝ) ^ 66

namespace WriterNumbers

def Observed (numbers : WriterNumbers) (time : Float) : Prop :=
  ∃ x : ℝ, numbers.value64 time = (x : EReal) ∧ |x| ≤ (2 : ℝ) ^ 64

def Time (numbers : WriterNumbers) (time : Float) : Prop :=
  ∃ x : ℝ, numbers.value64 time = (x : EReal) ∧ |x| ≤ (2 : ℝ) ^ 66

def Delta (numbers : WriterNumbers) (delta : Float32) : Prop :=
  ∃ x : ℝ, numbers.value32 delta = (x : EReal) ∧ |x| ≤ (2 : ℝ) ^ 67

theorem Observed.time {numbers : WriterNumbers} {time : Float} (h : numbers.Observed time) :
    numbers.Time time := by
  obtain ⟨x, hx, bound⟩ := h
  exact ⟨x, hx, bound.trans (by norm_num)⟩

theorem Time.finite {numbers : WriterNumbers} {time : Float} (h : numbers.Time time) :
    time.isFinite = true := by
  obtain ⟨x, hx, _⟩ := h
  exact numbers.finite64 _ x hx

theorem Delta.finite {numbers : WriterNumbers} {delta : Float32} (h : numbers.Delta delta) :
    delta.toFloat.isFinite = true := by
  obtain ⟨x, hx, _⟩ := h
  exact numbers.finite32 _ x hx

def CellInRange (numbers : WriterNumbers) (cell : Cell Float Float32) : Prop :=
  (∀ time ∈ cell.base, numbers.Time time) ∧
  (∀ time ∈ cell.fallbackEnd, numbers.Time time) ∧
  (∀ branch ∈ cell.replacement, numbers.Delta branch.start ∧
    ∀ delta ∈ branch.stop, numbers.Delta delta)

def InRange (numbers : WriterNumbers) {n : Nat} (payload : Published Float Float32 n) : Prop :=
  (∀ slot : Fin (n + 1), numbers.CellInRange (payload.cells.get slot)) ∧
  (∀ frontier ∈ payload.frontier, numbers.Time frontier.time)

theorem InRange.decodable {numbers : WriterNumbers} {n : Nat} {payload : Published Float Float32 n}
    (valid : numbers.InRange payload) : DecodablePayload payload :=
  decodablePayload_of_bounded_atoms payload numbers.value64 numbers.value32 numbers.round64
    numbers.decode numbers.finite64 (fun slot => (valid.1 slot).1) (by
      intro slot branch present delta origin
      obtain ⟨start, stop⟩ := (valid.1 slot).2.2 branch present
      rcases origin with rfl | final
      · exact start
      · exact stop delta final)

end WriterNumbers

namespace AtomicWriter

variable {capacity : Nat}
abbrev Logical (capacity : Nat) := State Float Float32 (capacity - 1)
abbrev Trace (capacity : Nat) := AtomicPayload.TraceState capacity

/-- Both native clocks agree with the trace, and every reader-visible scalar
    is represented by its corresponding trace field. -/
structure At (s : AtomicState capacity) (trace : Trace capacity) (openSection : Bool) : Prop where
  parity : trace.revision % 2 = openSection.toNat
  writerClock : s.payload.writerRevision = UInt64.ofNat trace.revision
  readerClock : s.payload.revision.value = UInt64.ofNat trace.revision
  fields : s.payload.models trace

/-- At a write boundary the atomic writer simulates the same logical action,
    preserves the storage contracts, and takes the indicated SC steps. -/
structure Sim (numbers : WriterNumbers) (positive : 0 < capacity) (before after : Bool)
    {A : Type} (atom : StateM (AtomicState capacity) A) (logical : StateM (Logical capacity) A) : Prop where
  run : ∀ s trace, At s trace before → s.payload.SeedIndexMatches →
    numbers.InRange (s.decode positive).payload →
    let result := atom.run s
    result.1 = (logical.run (s.decode positive)).1 ∧
    result.2.decode positive = (logical.run (s.decode positive)).2 ∧
    result.2.payload.SeedIndexMatches ∧ numbers.InRange (result.2.decode positive).payload ∧
    ∃ final, Concurrency.Steps trace final ∧ At result.2 final after

variable {numbers : WriterNumbers} {positive : 0 < capacity} {a b c : Bool}

theorem Sim.pure {A : Type} (v : A) :
    Sim numbers positive a a (pure v) (pure v) :=
  ⟨fun _ trace atStart seed valid => ⟨rfl, rfl, seed, valid, trace, .refl _, atStart⟩⟩

private theorem stepsTrans {x y z : Trace capacity} (left : Concurrency.Steps x y)
    (right : Concurrency.Steps y z) : Concurrency.Steps x z := by
  induction left with
  | refl => exact right
  | cons head _ ih => exact .cons head (ih right)

theorem Sim.bindChecked {A B : Type} {Q : A → Prop} {atom : StateM (AtomicState capacity) A}
    {logical : StateM (Logical capacity) A} {f : A → StateM (AtomicState capacity) B}
    {g : A → StateM (Logical capacity) B} (h : Sim numbers positive a b atom logical)
    (checked : ∀ s, numbers.InRange (s.decode positive).payload → Q (atom.run s).1)
    (next : ∀ v, Q v → Sim numbers positive b c (f v) (g v)) :
    Sim numbers positive a c (atom >>= f) (logical >>= g) := by
  constructor
  intro s trace atStart seed valid
  obtain ⟨value, state, seed', valid', middle, steps, atMiddle⟩ := h.run s trace atStart seed valid
  obtain ⟨value', state', seed'', valid'', final, steps', atFinal⟩ :=
    (next (atom.run s).1 (checked s valid)).run (atom.run s).2 middle atMiddle seed' valid'
  change (f (atom.run s).1 |>.run (atom.run s).2).1 = _ ∧
    (f (atom.run s).1 |>.run (atom.run s).2).2.decode positive = _ ∧ _
  refine ⟨?_, ?_, seed'', valid'', final, stepsTrans steps steps', atFinal⟩
  · rw [value', value, state]
    rfl
  · rw [state', value, state]
    rfl

theorem Sim.bind {A B : Type} {atom : StateM (AtomicState capacity) A}
    {logical : StateM (Logical capacity) A} {f : A → StateM (AtomicState capacity) B}
    {g : A → StateM (Logical capacity) B} (h : Sim numbers positive a b atom logical)
    (next : ∀ v, Sim numbers positive b c (f v) (g v)) :
    Sim numbers positive a c (atom >>= f) (logical >>= g) :=
  h.bindChecked (Q := fun _ => True) (fun _ _ => trivial) (fun v _ => next v)

theorem Sim.foldlM {A : Type} {count : Nat} {atom : A → Fin count → StateM (AtomicState capacity) A}
    {logical : A → Fin count → StateM (Logical capacity) A}
    (step : ∀ v i, Sim numbers positive a a (atom v i) (logical v i)) (initial : A) :
    Sim numbers positive a a (Fin.foldlM count atom initial) (Fin.foldlM count logical initial) := by
  induction count generalizing initial with
  | zero => simpa only [Fin.foldlM_zero] using Sim.pure initial
  | succ n ih =>
    rw [Fin.foldlM_succ, Fin.foldlM_succ]
    exact (step initial 0).bind fun v => ih (fun x i => step x i.succ) v

theorem Sim.foldUntilM {A : Type} {atom : A → StateM (AtomicState capacity) (ForInStep A)}
    {logical : A → StateM (Logical capacity) (ForInStep A)}
    (step : ∀ v, Sim numbers positive a a (atom v) (logical v)) (fuel : Nat) (initial : A) :
    Sim numbers positive a a (DSP.foldUntilM fuel atom initial) (DSP.foldUntilM fuel logical initial) := by
  induction fuel generalizing initial with
  | zero => exact Sim.pure initial
  | succ fuel ih =>
    exact (step initial).bind fun
      | .done v => Sim.pure v
      | .yield v => ih v

theorem Sim.read {A : Type} {atom : StateM (AtomicState capacity) A}
    {logical : StateM (Logical capacity) A}
    (agree : ∀ s, s.payload.SeedIndexMatches →
      atom.run s = ((logical.run (s.decode positive)).1, s))
    (stable : ∀ s, (logical.run s).2 = s) :
    Sim numbers positive a a atom logical := by
  constructor
  intro s trace atStart seed valid
  rw [agree s seed, stable]
  exact ⟨rfl, rfl, seed, valid, trace, .refl _, atStart⟩

theorem Sim.writerAction {A : Type} (action : StateM (WriterState Float) A) :
    Sim numbers positive a a (AtomicState.writerAction action) (Storage.writerAction action) :=
  ⟨fun _ trace atStart seed valid => ⟨rfl, rfl, seed, valid, trace, .refl _,
    ⟨atStart.parity, atStart.writerClock, atStart.readerClock, atStart.fields⟩⟩⟩

theorem Sim.store {atom : StateM (AtomicState capacity) PUnit}
    {logical : StateM (Logical capacity) PUnit}
    (update : ∀ s, s.payload.SeedIndexMatches → numbers.InRange (s.decode positive).payload →
      let next := (atom.run s).2
      next.decode positive = (logical.run (s.decode positive)).2 ∧
      next.payload.SeedIndexMatches ∧ numbers.InRange (next.decode positive).payload ∧
      next.payload.writerRevision = s.payload.writerRevision ∧
      next.payload.revision = s.payload.revision) :
    Sim numbers positive true true atom logical := by
  constructor
  intro s trace atStart seed valid
  obtain ⟨agree, seed', range', writer, reader⟩ := update s seed valid
  let next := (atom.run s).2.payload
  let final : Trace capacity := { trace with payload := fun _ => next.fields }
  exact ⟨Subsingleton.elim _ _, agree, seed', range', final,
    .cons (.store trace atStart.parity final.payload) (.refl _),
    ⟨atStart.parity, writer.trans atStart.writerClock,
      (congrArg Atomic.Cell.value reader).trans atStart.readerClock, rfl⟩⟩

/-- Representation laws for cell-column updates while a revision is open. -/
structure CellStores (numbers : WriterNumbers) (positive : 0 < capacity)
    (raw : Access Float (capacity - 1) (AtomicState capacity))
    (model : Access Float (capacity - 1) (Logical capacity)) : Prop where
  clearCell : ∀ i, Sim numbers positive true true (raw.clearCell i) (model.clearCell i)
  putCell : ∀ i time closed stop, numbers.Time time → (closed = true → numbers.Time stop) →
    Sim numbers positive true true (raw.putCell i time closed stop) (model.putCell i time closed stop)
  putFallback : ∀ i time, numbers.Time time →
    Sim numbers positive true true (raw.putFallback i time) (model.putFallback i time)
  putReplacement : ∀ i phase start, PhaseInGrid phase → numbers.Delta start →
    Sim numbers positive true true (raw.putReplacement i phase start) (model.putReplacement i phase start)
  putEndDelta : ∀ i closed stop, (closed = true → numbers.Delta stop) →
    Sim numbers positive true true (raw.putEndDelta i closed stop) (model.putEndDelta i closed stop)

/-- Writer-only access laws. Reader accesses to the two tagged delta columns
    are covered separately by the reader refinement. -/
structure Refines (numbers : WriterNumbers) (positive : 0 < capacity)
    (raw : Access Float (capacity - 1) (AtomicState capacity))
    (model : Access Float (capacity - 1) (Logical capacity)) : Prop extends
    CellStores numbers positive raw model where
  beginRevision : Sim numbers positive false true raw.beginRevision model.beginRevision
  endRevision : Sim numbers positive true false raw.endRevision model.endRevision
  base : ∀ i, Sim numbers positive true true (raw.base i) (model.base i)
  baseBounds : ∀ i s, numbers.InRange (s.decode positive).payload →
    ∀ time ∈ (raw.base i |>.run s).1, numbers.Time time
  fallback : ∀ i, Sim numbers positive true true (raw.fallback i) (model.fallback i)
  cut : ∀ i, Sim numbers positive true true (raw.cut i) (model.cut i)
  seed : Sim numbers positive true true raw.seed model.seed
  frontier : Sim numbers positive true true raw.frontier model.frontier
  hasForward : Sim numbers positive false false raw.hasForward model.hasForward
  descending : Sim numbers positive false false raw.descending model.descending
  clearSeed : Sim numbers positive true true raw.clearSeed model.clearSeed
  storeSeed : ∀ phase (i : {i : Int // i = Arithmetic.floor phase}), PhaseInGrid phase →
    Sim numbers positive true true (raw.storeSeed phase i) (model.storeSeed phase i)
  storeFrontier : ∀ phase time, numbers.Time time →
    Sim numbers positive true true (raw.storeFrontier phase time) (model.storeFrontier phase time)
  storeObservation : ∀ observation prior, Sim numbers positive false false
    (raw.storeObservation observation prior) (model.storeObservation observation prior)
  storeWindow : ∀ high oldest, Sim numbers positive false false
    (raw.storeWindow high oldest) (model.storeWindow high oldest)
  storeDirection : ∀ forward descending, Sim numbers positive false false
    (raw.storeDirection forward descending) (model.storeDirection forward descending)
  markDescending : Sim numbers positive false false raw.markDescending model.markDescending
  incrementIslands : Sim numbers positive true true raw.incrementIslands model.incrementIslands

section Algorithm

variable {raw : Access Float (capacity - 1) (AtomicState capacity)}
variable {model : Access Float (capacity - 1) (Logical capacity)}
variable (laws : Refines numbers positive raw model)
include laws

theorem revisionSection (atom : StateM (AtomicState capacity) PUnit)
    (logical : StateM (Logical capacity) PUnit) (body : Sim numbers positive true true atom logical) :
    Sim numbers positive false false (@revisionSectionM Float _ _ _ raw atom)
      (@revisionSectionM Float _ _ _ model logical) :=
  laws.beginRevision.bind fun _ => body.bind fun _ => laws.endRevision

theorem assignCell (index : Int) (time : Float) (closed : Bool) (stop : Float)
    (slot : Int → Nat) (htime : numbers.Time time) (hstop : closed = true → numbers.Time stop) :
    Sim numbers positive true true (@assignCellM Float _ _ _ raw index time closed stop slot)
      (@assignCellM Float _ _ _ model index time closed stop slot) := by
  unfold assignCellM retireSeedM
  apply Sim.bind _ (fun _ => laws.putCell index time closed stop htime hstop)
  refine laws.seed.bind ?_
  intro entry
  cases entry with
  | none => exact Sim.pure ()
  | some entry =>
    by_cases h : (slot entry.index == slot index) = true
    · simpa [h] using laws.clearSeed
    · simpa [h] using (Sim.pure (numbers := numbers) (positive := positive) (a := true) ())

theorem seedCell (edge : Point Float) (index : Int) (hindex : index = Arithmetic.floor edge.phase)
    (slot : Int → Nat) (phase : PhaseInGrid edge.phase) (time : numbers.Time edge.time) :
    Sim numbers positive true true (@seedCellAtM Float _ _ _ raw edge index hindex slot)
      (@seedCellAtM Float _ _ _ model edge index hindex slot) := by
  unfold seedCellAtM clearSeedCellM
  refine (laws.seed.bind (c := true) ?_).bind ?_
  · intro entry
    cases entry with
    | none => exact Sim.pure ()
    | some entry => exact laws.clearCell entry.index
  · intro _
    exact (assignCell laws index edge.time false edge.time slot time (fun _ => time)).bind
      fun _ => laws.storeSeed edge.phase ⟨index, hindex⟩ phase

theorem finishCell (index : Int) (time : Float) (htime : numbers.Time time) :
    Sim numbers positive true true (@finishCellM Float _ _ _ raw index time)
      (@finishCellM Float _ _ _ model index time) := by
  unfold finishCellM
  refine (laws.fallback index).bind ?_
  intro fallback
  by_cases absent : fallback.isNone = true
  · simpa [absent] using laws.putFallback index time htime
  · simp only [if_neg absent]
    refine (laws.cut index).bind ?_
    intro cut
    by_cases present : cut.isSome = true
    · simp only [if_pos present]
      refine (laws.base index).bindChecked (Q := fun value => ∀ v ∈ value, numbers.Time v) (laws.baseBounds index) ?_
      intro base bound
      cases base with
      | none => exact laws.putEndDelta index false _ (by simp)
      | some base =>
        exact laws.putEndDelta index true _ (fun _ => numbers.encodeBound base time (bound base (by simp)) htime)
    · simpa [present] using (Sim.pure (numbers := numbers) (positive := positive) (a := true) ())

theorem prepareBranch (edge : Point Float) (index : Int) (hindex : index = Arithmetic.floor edge.phase)
    (retained : Bool) (rightPhase : Unit → Float) (slot : Int → Nat)
    (phase : PhaseInGrid edge.phase) (time : numbers.Time edge.time) :
    Sim numbers positive true true
      (@prepareBranchUsingM Float _ _ _ raw edge index hindex (pure retained) rightPhase slot)
      (@prepareBranchUsingM Float _ _ _ model edge index hindex (pure retained) rightPhase slot) := by
  unfold prepareBranchUsingM
  refine (Sim.pure retained).bind fun retained => (laws.base index).bindChecked (Q := fun value => ∀ v ∈ value, numbers.Time v) (laws.baseBounds index)
    fun origin bound => laws.seed.bind fun entry => ?_
  dsimp
  split
  · exact seedCell laws edge index hindex slot phase time
  · refine (laws.fallback index).bind fun fallback => ?_
    split
    · cases origin with
      | none => exact Sim.pure ()
      | some base =>
        refine (laws.cut index).bind fun oldCut => laws.frontier.bind fun last => ?_
        split
        · exact laws.putEndDelta index false _ (by simp)
        · have replacement := laws.putReplacement index edge.phase _ phase
            (numbers.encodeBound base edge.time (bound base (by simp)) time)
          split
          · exact laws.incrementIslands.bind fun _ => replacement
          · exact replacement
    · exact Sim.pure ()

theorem openBranch (edge : Point Float) (index : GridIndex) (hindex : index.val = Arithmetic.floor edge.phase)
    (highest extra : GridIndex) (nonnegative : 0 ≤ extra.val) (hasHighest : Bool)
    (phase : PhaseInGrid edge.phase) (time : numbers.Time edge.time) :
    Sim numbers positive false false
      (@openVisitUsingM Float _ _ _ raw (@beginGridBranchM _ _ raw edge index hindex highest extra nonnegative hasHighest))
      (@openVisitUsingM Float _ _ _ model (@beginGridBranchM _ _ model edge index hindex highest extra nonnegative hasHighest)) := by
  have branch : Sim numbers positive false false
      (@beginGridBranchM _ _ raw edge index hindex highest extra nonnegative hasHighest)
      (@beginGridBranchM _ _ model edge index hindex highest extra nonnegative hasHighest) := by
    unfold beginGridBranchM beginBranchUsingM
    dsimp only
    split
    · exact Sim.pure ()
    · apply revisionSection laws
      exact (prepareBranch laws edge index.val hindex _ _ _ phase time).bind
        fun _ => laws.storeFrontier edge.phase edge.time time
  unfold openVisitUsingM
  refine laws.hasForward.bind fun forward => ?_
  cases forward
  · exact (Sim.pure true).bind fun opening => by
      cases opening
      · exact Sim.pure ()
      · exact branch
  · exact laws.descending.bind fun opening => by
      cases opening
      · exact Sim.pure ()
      · exact branch

theorem publishForward (right : Point Float) (highest : Int) (oldest : Float)
    (time : numbers.Time right.time) :
    Sim numbers positive false false (@publishForwardM Float _ _ _ raw right highest oldest)
      (@publishForwardM Float _ _ _ model right highest oldest) :=
  (laws.storeWindow highest oldest).bind fun _ =>
    (revisionSection laws _ _ (laws.storeFrontier right.phase right.time time)).bind fun _ =>
      laws.storeDirection true false

theorem commitBatch (left right : Point Float) (first : Int) (extra : Nat)
    (bounded : extra < batchCapacity) (predecessor : Unit → Int)
    (indexAt : (offset : Nat) → offset ≤ extra → Int) (slot : Int → Nat)
    (timesSafe : ∀ i hi, numbers.Time (edgeAt left right (indexAt i hi)).time) :
    Sim numbers positive false false
      (@commitBatchUsingM Float _ _ _ raw left right first extra bounded predecessor indexAt slot)
      (@commitBatchUsingM Float _ _ _ model left right first extra bounded predecessor indexAt slot) := by
  unfold commitBatchUsingM
  apply revisionSection laws
  dsimp only
  have safe (i : Fin batchCapacity) (hi : i.val < extra + 1) :
      numbers.Time ((batchTimesUsing left right extra bounded indexAt).get i hi) :=
    timesSafe i.val (by omega)
  refine Sim.bind (b := true) ?_ fun _ => ?_
  · unfold finishPredecessorAtM
    split
    · exact finishCell laws _ _ (safe _ _)
    · exact Sim.pure ()
  · refine (Sim.foldlM (fun _ _ => assignCell laws _ _ true _ slot (safe _ _) (fun _ => safe _ _)) ()).bind ?_
    intro _
    exact (assignCell laws _ _ false _ slot (safe _ _) (fun _ => safe _ _)).bind
      fun _ => laws.storeFrontier _ _ (safe _ _)

theorem scatterStep (left right : Point Float) (first last : GridIndex) (cursor : GridCursor first last)
    (slot : Int → Nat) (timesSafe : ∀ i, first.val ≤ i → i ≤ last.val →
      numbers.Time (edgeAt left right i).time) :
    Sim numbers positive false false
      (@boundedScatterStepM Float _ _ _ raw left right first last cursor slot)
      (@boundedScatterStepM Float _ _ _ model left right first last cursor slot) := by
  unfold boundedScatterStepM
  dsimp only
  split
  · have cursorBounds := cursor.property
    apply Sim.bind _ (fun _ => Sim.pure _)
    apply commitBatch laws
    intro i hi
    apply timesSafe
    · change first.val ≤ cursor.val + (i : Int)
      omega
    · change cursor.val + (i : Int) ≤ last.val
      rename_i active
      change last.val - cursor.val + 1 > 0 at active
      have hi' : i ≤ ((if last.val - cursor.val + 1 ≤ (8 : Int) then
        last.val - cursor.val + 1 else 8) - 1).toNat := hi
      split at hi' <;> omega
  · exact Sim.pure _

theorem scatter (left right : Point Float) (first last : GridIndex) (slot : Int → Nat)
    (timesSafe : ∀ i, first.val ≤ i → i ≤ last.val → numbers.Time (edgeAt left right i).time) :
    Sim numbers positive false false (@boundedScatterM Float _ _ _ raw left right first last slot)
      (@boundedScatterM Float _ _ _ model left right first last slot) := by
  unfold boundedScatterM
  split
  · exact (Sim.foldUntilM (fun cursor => scatterStep laws left right first last cursor slot timesSafe) _ _).bind
      fun _ => Sim.pure ()
  · exact Sim.pure ()

theorem writeForward (left right : Point Float) (resolution : Float)
    (lo : PhaseInGrid left.phase) (hi : PhaseInGrid right.phase) (width : 0 < right.phase - left.phase)
    (highest extra : GridIndex) (nonnegative : 0 ≤ extra.val) (hasHighest : Bool)
    (timeLeft : numbers.Observed left.time) (timeRight : numbers.Observed right.time) :
    Sim numbers positive false false
      (@writeGridForwardM _ _ raw left right resolution lo hi width highest extra nonnegative hasHighest)
      (@writeGridForwardM _ _ model left right resolution lo hi width highest extra nonnegative hasHighest) :=
  (openBranch laws left (gridFloor left.phase lo) rfl highest extra nonnegative hasHighest lo timeLeft.time).bind
    fun _ => (scatter laws left right (gridCeil left.phase lo) (gridFloor right.phase hi)
      (gridSlot extra nonnegative)
      (fun i a b => numbers.scatterBound left right i lo hi width a b timeLeft timeRight)).bind
        fun _ => publishForward laws right _ _ timeRight.time

theorem writeObserved (observation old : Point Float) (hasPrior : Bool)
    (atom : Arithmetic.lt old.phase observation.phase = true → StateM (AtomicState capacity) PUnit)
    (logical : Arithmetic.lt old.phase observation.phase = true → StateM (Logical capacity) PUnit)
    (forward : ∀ advances, Sim numbers positive false false (atom advances) (logical advances)) :
    Sim numbers positive false false (@writeObservedM Float _ _ _ raw observation old hasPrior atom)
      (@writeObservedM Float _ _ _ model observation old hasPrior logical) := by
  unfold writeObservedM
  refine (laws.storeObservation observation (if hasPrior then old else observation)).bind fun _ => ?_
  cases hasPrior
  · exact Sim.pure ()
  · simp only [if_true]
    split
    · exact forward _
    · split
      · exact laws.markDescending
      · exact Sim.pure ()

end Algorithm

section Export

variable (fits : capacity ≤ 2 ^ 52) (missing : Float)
variable (laws : Refines numbers positive (AtomicState.access positive fits missing) modelAccess)
include laws

/-- The complete native export feeds the same inputs and previous observation
    to the logical writer. The SC trace can be composed across calls. -/
theorem writeFloat_refines_of_access (s : AtomicState capacity) (input : NativeWriteInput)
    (sentinel : input.missing = missing)
    (range : input.observation.ObservationBounds s.writer.previous input.resolution)
    (highest : GridBound (s.writer.highest.getD 0)) (extra : GridBound input.capacityMinusOne)
    (nonnegative : 0 ≤ input.capacityMinusOne) (capacityMatches : input.capacityMinusOne = (capacity : Int) - 1)
    (now : numbers.Observed input.time)
    (prior : ∀ p ∈ s.writer.previous, numbers.Observed p.time)
    (trace : Trace capacity) (atStart : At s trace false) (seed : s.payload.SeedIndexMatches)
    (valid : numbers.InRange (s.decode positive).payload) :
    let native := (writeFloat input s range highest extra nonnegative positive fits capacityMatches).2
    let logical := (writeBoundedUsingM input.observation input.resolution ⟨input.capacityMinusOne, extra⟩
      (s.decode positive) range highest nonnegative).2
    native.decode positive = logical ∧ native.payload.SeedIndexMatches ∧
      numbers.InRange logical.payload ∧ DecodablePayload logical.payload ∧
      ∃ final, Concurrency.Steps trace final ∧ At native final false := by
  let observation := input.observation.observation
  let previous := s.writer.previous
  let old := previous.getD observation
  let left : Point Float := ⟨old.phase * input.resolution, old.time⟩
  let right : Point Float := ⟨observation.phase * input.resolution, observation.time⟩
  have timeLeft : numbers.Observed left.time := by
    change numbers.Observed ((s.writer.previous.getD observation).time)
    cases h : s.writer.previous with
    | none => exact now
    | some p => exact prior p (by simp [h])
  have forward advances := writeForward laws left right input.resolution
    range.previous range.phase (range.forwardWidth advances) ⟨s.writer.highest.getD 0, highest⟩
    ⟨input.capacityMinusOne, extra⟩ nonnegative s.writer.highest.isSome timeLeft now
  obtain ⟨_, state, keepsSeed, bounds, final, steps, atFinal⟩ :=
    (writeObserved laws observation old previous.isSome _ _ forward).run s trace atStart seed valid
  cases input
  cases sentinel
  refine ⟨state, keepsSeed, ?_, ?_, final, steps, atFinal⟩
  · exact state ▸ bounds
  · exact state ▸ bounds.decodable

end Export

end AtomicWriter

end PhaseTime.InverseRuntime
