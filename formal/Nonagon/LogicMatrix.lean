import Nonagon.HarmonicSheaf
import DSP.StateFocus
import Mathlib.Analysis.SpecialFunctions.Log.Basic

namespace Nonagon

inductive MatrixSwitch where
  | inverted | muted | normal
  deriving DecidableEq

structure LogicOperation where
  inputs : Loop → MatrixSwitch
  rhs : Fin 7 → Bool
  /-- The decoded accumulator index. Up, Middle, and Down select 0, 1, and 2. -/
  target : Fin 3

inductive AccumulatorInterval where
  | off | octave | perfectFifth | majorThird | perfectFourth | minorThird
  | wholeStep | halfStep | seventhHarmonic | eleventhHarmonic | thirteenthHarmonic
  | thirtyFirstHarmonic
  deriving DecidableEq

/-- Each normalized fraction is paired with its rounded binary64 log₂. -/
private def AccumulatorInterval.constants : AccumulatorInterval → PitchProduct Float 1
  | .off => ⟨PitchFraction.mk 1 1 (by decide) (by decide) (by decide) (by decide), 0, 0⟩
  | .octave => ⟨PitchFraction.mk 1 1 (by decide) (by decide) (by decide) (by decide), 1, 0⟩
  | .perfectFifth => ⟨PitchFraction.mk 3 2 (by decide) (by decide) (by decide) (by decide), 0, 0.5849625007211562⟩
  | .majorThird => ⟨PitchFraction.mk 5 4 (by decide) (by decide) (by decide) (by decide), 0, 0.32192809488736235⟩
  | .perfectFourth => ⟨PitchFraction.mk 4 3 (by decide) (by decide) (by decide) (by decide), 0, 0.4150374992788438⟩
  | .minorThird => ⟨PitchFraction.mk 6 5 (by decide) (by decide) (by decide) (by decide), 0, 0.26303440583379384⟩
  | .wholeStep => ⟨PitchFraction.mk 9 8 (by decide) (by decide) (by decide) (by decide), 0, 0.16992500144231237⟩
  | .halfStep => ⟨PitchFraction.mk 16 15 (by decide) (by decide) (by decide) (by decide), 0, 0.09310940439148147⟩
  | .seventhHarmonic => ⟨PitchFraction.mk 7 4 (by decide) (by decide) (by decide) (by decide), 0, 0.8073549220576041⟩
  | .eleventhHarmonic => ⟨PitchFraction.mk 11 8 (by decide) (by decide) (by decide) (by decide), 0, 0.45943161863729726⟩
  | .thirteenthHarmonic => ⟨PitchFraction.mk 13 8 (by decide) (by decide) (by decide) (by decide), 0, 0.7004397181410922⟩
  | .thirtyFirstHarmonic => ⟨PitchFraction.mk 31 16 (by decide) (by decide) (by decide) (by decide), 0, 0.9541963103868752⟩

def AccumulatorInterval.pitch {R : Type} [IntervalLog R] (interval : AccumulatorInterval) : PitchProduct R 1 :=
  let constant := interval.constants
  ⟨constant.fraction, constant.octave, IntervalLog.ofConstant constant.fraction constant.fractionOctaves⟩

theorem AccumulatorInterval.pitch_logCorrect (interval : AccumulatorInterval) :
    (interval.pitch (R := ℝ)).logCorrect := rfl

def AccumulatorInterval.ratio (interval : AccumulatorInterval) : Rat :=
  interval.constants.ratio

noncomputable def AccumulatorInterval.volts (interval : AccumulatorInterval) : ℝ :=
  Real.log (interval.ratio : ℝ) / Real.log 2

/-- The accepted LameJuis settings that determine a harmonic sheaf. -/
structure LogicMatrixConfig where
  operations : Fin 6 → LogicOperation
  intervals : Fin 3 → AccumulatorInterval
  laneChooser : Trio → VoiceChooser

private theorem countFold_le {A : Type} (predicate : A → Bool) (slots : List A) (start : Nat) :
    slots.foldl (fun count slot => if predicate slot then count + 1 else count) start ≤
      start + slots.length := by
  induction slots generalizing start with
  | nil => simp
  | cons slot slots ih =>
    simp only [List.foldl_cons, List.length_cons]
    let next := if predicate slot then start + 1 else start
    have step : next ≤ start + 1 := by
      dsimp [next]
      split <;> omega
    exact (ih next).trans (by omega)

def countTimeBits (predicate : Fin 6 → Bool) : Fin 7 :=
  ⟨Fin.foldl 6 (fun count slot => if predicate slot then count + 1 else count) 0, by
    rw [Fin.foldl_eq_finRange_foldl]
    exact Nat.lt_succ_of_le (by simpa using countFold_le predicate (List.finRange 6) 0)⟩

def LogicOperation.highCount (op : LogicOperation) (slice : TimeSlice) : Fin 7 :=
  countTimeBits fun bit =>
    match op.inputs bit with
    | .inverted => !slice.getLsb bit
    | .muted => false
    | .normal => slice.getLsb bit

/-- Each active row contributes one total and its Boolean result to its target. -/
def LogicOperation.evaluate (op : LogicOperation) (slice : TimeSlice) : Option (Fin 3 × Bool) :=
  if (List.finRange 6).any (fun bit => op.inputs bit != .muted) then
    some (op.target, op.rhs (op.highCount slice))
  else none

private def evaluatedRows (config : LogicMatrixConfig) (slice : TimeSlice) :
    Vector (Option (Fin 3 × Bool)) 6 :=
  Vector.ofFn fun row => (config.operations row).evaluate slice

private def sectionOfRows (rows : Vector (Option (Fin 3 × Bool)) 6) : Section :=
  let high := Vector.ofFn fun axis =>
    UInt8.ofNat (countTimeBits (fun row => rows[row].any (fun result =>
      result.1.val == axis.val && result.2))).val
  let total := Vector.ofFn fun axis =>
    UInt8.ofNat (countTimeBits (fun row => rows[row].any (fun result => result.1.val == axis.val))).val
  ⟨fun axis => high.get axis, fun axis => total.get axis⟩

def evaluate (config : LogicMatrixConfig) (slice : TimeSlice) : Section :=
  sectionOfRows (evaluatedRows config slice)

private def intervalOfRow (config : LogicMatrixConfig) (row : Option (Fin 3 × Bool)) : AccumulatorInterval :=
  match row with
  | some (axis, high) => if high then config.intervals axis else .off
  | none => .off

private def pitchOfRows {R : Type} [SelectorMath R] [IntervalLog R]
    (config : LogicMatrixConfig) (rows : Vector (Option (Fin 3 × Bool)) 6) : PitchProduct R 6 :=
  let factor (row : Fin 6) := (intervalOfRow config (rows.get row)).pitch (R := R)
  let first := (factor 0).mul (factor 1) (by decide)
  let second := (factor 2).mul (factor 3) (by decide)
  let third := (factor 4).mul (factor 5) (by decide)
  (first.mul second (by decide)).mul third (by decide)

private theorem pitchOfRows_logCorrect (config : LogicMatrixConfig)
    (rows : Vector (Option (Fin 3 × Bool)) 6) : (pitchOfRows (R := ℝ) config rows).logCorrect := by
  have factor (row : Fin 6) := AccumulatorInterval.pitch_logCorrect (intervalOfRow config (rows.get row))
  have first := PitchProduct.mul_logCorrect _ _ (by decide) (factor 0) (factor 1)
  have second := PitchProduct.mul_logCorrect _ _ (by decide) (factor 2) (factor 3)
  have third := PitchProduct.mul_logCorrect _ _ (by decide) (factor 4) (factor 5)
  exact PitchProduct.mul_logCorrect _ _ (by decide)
    (PitchProduct.mul_logCorrect _ _ (by decide) first second) third

private def evaluateEntries {R : Type} [SelectorMath R] [IntervalLog R]
    (config : LogicMatrixConfig) : Vector (SectionPitch R) 64 :=
  Vector.ofFn fun i =>
    let rows := evaluatedRows config ⟨i⟩
    ⟨sectionOfRows rows, pitchOfRows config rows⟩

/-- Cache exact pitches, section counts, and stable pitch order on the accepted grid. -/
def evaluateSheaf {R : Type} [SelectorMath R] [IntervalLog R] (config : LogicMatrixConfig) :
    HarmonicSheaf (PitchProduct R 6) :=
  let entries := evaluateEntries config
  ⟨entries, (fun voice => config.laneChooser (trioOf voice)), pitchOrder entries⟩

theorem evaluateSheaf_logCorrect (config : LogicMatrixConfig) (i : Fin 64) :
    ((evaluateSheaf (R := ℝ) config).entries.get i).value.logCorrect := by
  let entry (slot : Fin 64) : SectionPitch ℝ :=
    let rows := evaluatedRows config ⟨slot⟩
    ⟨sectionOfRows rows, pitchOfRows config rows⟩
  have entryCorrect (slot : Fin 64) : (entry slot).value.logCorrect := by
    dsimp only [entry]
    exact pitchOfRows_logCorrect config (evaluatedRows config ⟨slot⟩)
  have read : (Vector.ofFn entry).get i = entry i := Vector.getElem_ofFn i.isLt
  change ((Vector.ofFn entry).get i).value.logCorrect
  exact read.symm ▸ entryCorrect i

@[simp] theorem evaluateSheaf_section {R : Type} [SelectorMath R] [IntervalLog R]
    (config : LogicMatrixConfig) (slice : TimeSlice) :
    ((evaluateSheaf (R := R) config).entries.get slice.toFin).selectedSection = evaluate config slice := by
  let entry (i : Fin 64) : SectionPitch R :=
    let rows := evaluatedRows config ⟨i⟩
    ⟨sectionOfRows rows, pitchOfRows config rows⟩
  change ((Vector.ofFn entry).get slice.toFin).selectedSection = (entry slice.toFin).selectedSection
  exact congrArg SectionWithValue.selectedSection (Vector.getElem_ofFn slice.toFin.isLt)

private def acceptOperation (accepted requested : LogicOperation) (ticked : Loop → Bool) : LogicOperation :=
  if (List.finRange 6).any (fun loop => ticked loop &&
      (accepted.inputs loop != .muted || requested.inputs loop != .muted)) then
    let inputs (loop : Loop) := if ticked loop then requested.inputs loop else accepted.inputs loop
    { requested with inputs }
  else accepted

/-- Accept each requested setting at the point where LameJuis applies it. -/
def acceptConfig (accepted requested : LogicMatrixConfig) (running : Bool)
    (ticked : Loop → Bool) : LogicMatrixConfig :=
  if !running then requested
  else
    let operations := Vector.ofFn fun row =>
      acceptOperation (accepted.operations row) (requested.operations row) ticked
    let mask := timeSliceOf ticked
    let choosers := Vector.ofFn fun lane =>
      let current := accepted.laneChooser lane
      let next := requested.laneChooser lane
      { next with lens := (current.lens &&& ~~~mask) ||| (next.lens &&& mask) }
    ⟨operations.get, requested.intervals, choosers.get⟩

private def operationChanged (before after : LogicOperation) : Bool :=
  before.target.val != after.target.val ||
    (List.finRange 6).any (fun loop => before.inputs loop != after.inputs loop) ||
    (List.finRange 7).any (fun count => before.rhs count != after.rhs count)

private def sheafChanged (accepted next : LogicMatrixConfig) : Bool :=
  let operationsChanged := (List.finRange 6).any fun row =>
    operationChanged (accepted.operations row) (next.operations row)
  let intervalsChanged := (List.finRange 3).any fun axis => accepted.intervals axis != next.intervals axis
  operationsChanged || intervalsChanged

private theorem finRange_any_eq_false_at {n : Nat} {p : Fin n → Bool}
    (h : (List.finRange n).any p = false) (i : Fin n) : p i = false := by
  apply Bool.eq_false_iff.mpr
  intro yes
  have found : (List.finRange n).any p = true :=
    List.any_eq_true.mpr ⟨i, List.mem_finRange i, yes⟩
  rw [h] at found
  contradiction

private theorem eq_of_unchanged {A : Type} [BEq A] [LawfulBEq A] {a b : A}
    (h : (a != b) = false) : a = b := by
  apply beq_iff_eq.mp
  cases eq : (a == b) <;> simp_all [bne]

private theorem operation_eq_of_unchanged (before after : LogicOperation)
    (h : operationChanged before after = false) : before = after := by
  simp only [operationChanged, Bool.or_eq_false_iff, and_assoc] at h
  have target : before.target = after.target := Fin.ext (eq_of_unchanged h.1)
  have inputs : before.inputs = after.inputs := funext fun loop =>
    eq_of_unchanged (finRange_any_eq_false_at h.2.1 loop)
  have rhs : before.rhs = after.rhs := funext fun slot =>
    eq_of_unchanged (finRange_any_eq_false_at h.2.2 slot)
  cases before
  cases after
  cases inputs
  cases rhs
  cases target
  rfl

/-- The retained entries depend on the operations and intervals. A chooser edit
can change the selected lens or strategy without invalidating the pitch order. -/
private theorem evaluateEntries_eq_of_unchanged {R : Type} [SelectorMath R] [IntervalLog R]
    (before after : LogicMatrixConfig) (h : sheafChanged before after = false) :
    evaluateEntries (R := R) before = evaluateEntries after := by
  simp only [sheafChanged, Bool.or_eq_false_iff] at h
  have operations : before.operations = after.operations := funext fun row =>
    operation_eq_of_unchanged _ _ (finRange_any_eq_false_at h.1 row)
  have intervals : before.intervals = after.intervals := funext fun axis =>
    eq_of_unchanged (finRange_any_eq_false_at h.2 axis)
  cases before
  cases after
  cases operations
  cases intervals
  rfl

private def rebuildCache {R : Type} [SelectorMath R] [IntervalLog R] (next : LogicMatrixConfig) :
    StateM (LogicMatrixConfig × HarmonicSheaf (PitchProduct R 6)) Unit :=
  DSP.focus Prod.snd (fun s sheaf => (s.1, sheaf)) do
    DSP.focus HarmonicSheaf.entries (fun s entries => { s with entries })
      (set (evaluateEntries (R := R) next))
    let entries ← DSP.focus HarmonicSheaf.entries (fun s entries => { s with entries }) get
    DSP.focus HarmonicSheaf.pitchOrder (fun s pitchOrder => { s with pitchOrder }) (set (pitchOrder entries))

/-- Initialize the cached sheaf with `evaluateSheaf` on the accepted config. -/
def updateConfig {R : Type} [SelectorMath R] [IntervalLog R]
    (requested : LogicMatrixConfig) (running : Bool) (ticked : Loop → Bool) :
    StateM (LogicMatrixConfig × HarmonicSheaf (PitchProduct R 6)) Unit := do
  let (next, rebuild) ← modifyGet fun (accepted, cached) =>
    let next := acceptConfig accepted requested running ticked
    ((next, sheafChanged accepted next),
      (next, { cached with chooser := fun voice => next.laneChooser (trioOf voice) }))
  if rebuild then rebuildCache next

/-- A cache initialized by `evaluateSheaf` stays equal to a fresh evaluation of
the accepted configuration, including the chooser and the stable pitch order. -/
theorem updateConfig_matches_evaluate {R : Type} [SelectorMath R] [IntervalLog R]
    (requested : LogicMatrixConfig) (running : Bool) (ticked : Loop → Bool)
    (accepted : LogicMatrixConfig) (cached : HarmonicSheaf (PitchProduct R 6))
    (correct : cached = evaluateSheaf accepted) :
    let next := acceptConfig accepted requested running ticked
    (updateConfig requested running ticked).run (accepted, cached) =
      ((), (next, evaluateSheaf next)) := by
  let next := acceptConfig accepted requested running ticked
  change (if sheafChanged accepted next then rebuildCache next else pure ()).run
    (next, { cached with chooser := fun voice => next.laneChooser (trioOf voice) }) = _
  by_cases rebuild : sheafChanged accepted next = true
  · rw [if_pos rebuild]
    rfl
  · rw [if_neg rebuild, correct]
    have entries : evaluateEntries (R := R) accepted = evaluateEntries next :=
      evaluateEntries_eq_of_unchanged accepted next (Bool.eq_false_iff.mpr rebuild)
    let assemble (values : Vector (SectionPitch R) 64) : HarmonicSheaf (PitchProduct R 6) :=
      ⟨values, fun voice => next.laneChooser (trioOf voice), pitchOrder values⟩
    change ((), (next, assemble (evaluateEntries accepted))) =
      ((), (next, assemble (evaluateEntries next)))
    rw [entries]

/-- A regular config update preserves the correspondence between entries and their proved order. -/
theorem updateConfig_order {R : Type} [SelectorMath R] [IntervalLog R]
    (requested : LogicMatrixConfig) (running : Bool) (ticked : Loop → Bool)
    (accepted : LogicMatrixConfig) (cached : HarmonicSheaf (PitchProduct R 6))
    (consistent : cached.pitchOrder = pitchOrder cached.entries) :
    let sheaf := ((updateConfig requested running ticked).run (accepted, cached)).2.2
    sheaf.pitchOrder = pitchOrder sheaf.entries := by
  let next := acceptConfig accepted requested running ticked
  let pending := (next, { cached with chooser := fun voice => next.laneChooser (trioOf voice) })
  have preserves (rebuild : Bool) :
      let sheaf := ((if rebuild then rebuildCache (R := R) next else pure ()).run pending).2.2
      sheaf.pitchOrder = pitchOrder sheaf.entries := by
    cases rebuild
    · exact consistent
    · rfl
  exact preserves (sheafChanged accepted next)

end Nonagon
