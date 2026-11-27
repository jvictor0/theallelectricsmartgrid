import Nonagon.HarmonicSheaf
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

def AccumulatorInterval.ratio : AccumulatorInterval → Rat
  | .off => 1
  | .octave => 2
  | .perfectFifth => 3 / 2
  | .majorThird => 5 / 4
  | .perfectFourth => 4 / 3
  | .minorThird => 6 / 5
  | .wholeStep => 9 / 8
  | .halfStep => 16 / 15
  | .seventhHarmonic => 7 / 4
  | .eleventhHarmonic => 11 / 8
  | .thirteenthHarmonic => 13 / 8
  | .thirtyFirstHarmonic => 31 / 16

noncomputable def AccumulatorInterval.volts (interval : AccumulatorInterval) : ℝ :=
  Real.log (interval.ratio : ℝ) / Real.log 2

/-- The accepted LameJuis settings that determine a harmonic sheaf. -/
structure LogicMatrixConfig where
  operations : Fin 6 → LogicOperation
  intervals : Fin 3 → AccumulatorInterval
  laneChooser : Trio → VoiceChooser

private def countSix (predicate : Fin 6 → Bool) : Fin 7 :=
  ⟨(List.finRange 6).countP predicate, Nat.lt_succ_of_le (by
    simpa using (List.countP_le_length (p := predicate) (l := List.finRange 6)))⟩

def LogicOperation.highCount (op : LogicOperation) (slice : TimeSlice) : Fin 7 :=
  countSix fun bit =>
    match op.inputs bit with
    | .inverted => !slice.getLsb bit
    | .muted => false
    | .normal => slice.getLsb bit

/-- Each active row contributes one total and its Boolean result to its target. -/
def LogicOperation.evaluate (op : LogicOperation) (slice : TimeSlice) : Option (Fin 3 × Bool) :=
  if (List.finRange 6).any (fun bit => op.inputs bit != .muted) then
    some (op.target, op.rhs (op.highCount slice))
  else none

def evaluate (config : LogicMatrixConfig) (slice : TimeSlice) : Section :=
  let rows := Vector.ofFn fun row => (config.operations row).evaluate slice
  let high := Vector.ofFn fun axis =>
    UInt8.ofNat (countSix (fun row => rows[row] == some (axis, true))).val
  let total := Vector.ofFn fun axis =>
    UInt8.ofNat (countSix (fun row => (rows[row].map Prod.fst) == some axis)).val
  ⟨high.get, total.get⟩

/-- Use the same sections and lane choosers with a supplied interval tuning. -/
def evaluateSheafWith {R : Type} (volts : AccumulatorInterval → R)
    (config : LogicMatrixConfig) : HarmonicSheaf R :=
  let sections := Vector.ofFn fun i => evaluate config ⟨i⟩
  let coefficients := Vector.ofFn fun axis => volts (config.intervals axis)
  ⟨sections.get, coefficients.get, fun voice => config.laneChooser (trioOf voice)⟩

noncomputable def evaluateSheaf (config : LogicMatrixConfig) : HarmonicSheaf ℝ :=
  evaluateSheafWith AccumulatorInterval.volts config

@[simp] theorem evaluateSheaf_section (config : LogicMatrixConfig) (slice : TimeSlice) :
    (evaluateSheaf config).sections slice.toFin = evaluate config slice := by
  change (Vector.ofFn (fun i : Fin 64 => evaluate config ⟨i⟩)).get slice.toFin = _
  exact Vector.getElem_ofFn slice.toFin.isLt

private def acceptOperation (accepted requested : LogicOperation) (ticked : Loop → Bool) : LogicOperation :=
  if (List.finRange 6).any (fun loop => ticked loop &&
      (accepted.inputs loop != .muted || requested.inputs loop != .muted)) then
    let inputs := Vector.ofFn fun loop =>
      if ticked loop then requested.inputs loop else accepted.inputs loop
    { requested with inputs := inputs.get }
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
  before.target != after.target ||
    (List.finRange 6).any (fun loop => before.inputs loop != after.inputs loop) ||
    (List.finRange 7).any (fun count => before.rhs count != after.rhs count)

/-- Initialize the cached sheaf with `evaluateSheafWith volts` on the accepted config. -/
def updateConfigWith {R : Type} (volts : AccumulatorInterval → R) (requested : LogicMatrixConfig)
    (running : Bool) (ticked : Loop → Bool) : StateM (LogicMatrixConfig × HarmonicSheaf R) Unit :=
  modify fun (accepted, cached) =>
    let next := acceptConfig accepted requested running ticked
    let operationsChanged := (List.finRange 6).any fun row =>
      operationChanged (accepted.operations row) (next.operations row)
    let intervalsChanged := (List.finRange 3).any fun axis => accepted.intervals axis != next.intervals axis
    let sheaf := if operationsChanged || intervalsChanged then evaluateSheafWith volts next
      else { cached with chooser := fun voice => next.laneChooser (trioOf voice) }
    (next, sheaf)

noncomputable def updateConfig (requested : LogicMatrixConfig) (running : Bool)
    (ticked : Loop → Bool) : StateM (LogicMatrixConfig × HarmonicSheaf ℝ) Unit :=
  updateConfigWith AccumulatorInterval.volts requested running ticked

end Nonagon
