import DSP.Codegen.Index
import DSP.Filters.OnePoleZOHLowPass
import DSP.Filters.OnePoleZOHLowPass.Response
import DSP.Filters.Coupled
import DSP.IfLess
import DSP.Codegen.Control

namespace DSP.Tests

structure SwapState where
  left : Float
  right : Float

structure SwapInput where
  value : Float
  reset : Bool

structure SwapOutput where
  oldLeft : Float
  sum : Float

def swapProcessor (state : SwapState) (input : SwapInput) : SwapState × SwapOutput :=
  if input.reset then
    ({ left := input.value, right := state.left },
      { oldLeft := state.left, sum := (state.left + state.right) + 0.1 })
  else
    ({ left := state.right, right := state.left },
      { oldLeft := state.left, sum := (state.left + input.value) * state.right })

structure GainState where
  gain : Float32

structure GainInput where
  x : Float32

structure GainOutput where
  y : Float32
  same : Bool

def gainProcessor (state : GainState) (input : GainInput) : GainState × GainOutput :=
  let divisor := if input.x < state.gain then 0.1 else 2.0
  (state, { y := -(input.x / divisor) + state.gain, same := input.x == state.gain })

structure UnsupportedState where
  label : String

def unsupportedField (state : UnsupportedState) (input : GainInput) : UnsupportedState × GainOutput :=
  (state, { y := input.x, same := false })

def unsupportedExtern (state : DSP.OnePoleZOHLowPass Float) (input : DSP.Sample Float) :
    DSP.OnePoleZOHLowPass Float :=
  { state with y := input.x.sin }

unsafe def unsupportedUnsafe (state : GainState) (input : GainInput) : GainState × GainOutput :=
  (state, { y := input.x, same := true })

def wrongState (state : GainState) (input : GainInput) : GainInput × GainOutput :=
  (input, { y := state.gain, same := false })

def wrongStateOnly (_state : GainState) (input : GainInput) : GainInput := input

def replacementOne : Nat := 2

@[implemented_by replacementOne] def declaredOne : Nat := 1

def unsupportedLiteral (state : DSP.OnePoleZOHLowPass Float) (_input : DSP.Sample Float) :
    DSP.OnePoleZOHLowPass Float :=
  { state with y := Float.ofNat declaredOne }

def nativeDecision (b : Bool) : Decidable (b = true) := Bool.decEq b true

@[implemented_by nativeDecision] def alternativeDecision (b : Bool) : Decidable (b = true) :=
  Bool.decEq b true

def unsupportedDecision (state : SwapState) (input : SwapInput) : SwapState × SwapOutput :=
  @ite (SwapState × SwapOutput) (input.reset = true) (alternativeDecision input.reset)
    (state, { oldLeft := state.left, sum := input.value })
    (state, { oldLeft := state.right, sum := input.value })

def unsupportedStaticCount (state : GainState) (input : GainInput) : GainState × GainOutput :=
  (state, { y := StateSpace.orderedSum declaredOne (fun _ => input.x), same := false })

structure LargeTableState where
  values : Fin 537 → Float

def largeTableFill (_state : LargeTableState) (input : DSP.Sample Float) :
    LargeTableState := { values := fun _ => input.x }

structure LargeTableRead where
  table : LargeTableState
  index : Fin 537

def largeTableRead (state : GainState) (input : LargeTableRead) : GainState × DSP.Sample Float :=
  (state, ⟨input.table.values input.index⟩)

structure IndexedInput where
  values : Vector Float 257

/-- The fold carries a result and a separate state. Each iteration needs the
two old state fields before replacing either of them. -/
def indexedStateFold (state : SwapState) (input : IndexedInput) : SwapState × Sample Float :=
  let action : StateM SwapState Float := Fin.foldlM 257 (fun sum bin => do
    let old ← get
    set (SwapState.mk old.right (old.left + input.values.get bin))
    pure (sum + old.left)) 0
  let result := action.run state
  (result.2, ⟨result.1⟩)

structure BoundedEditInput where
  count : Fin 258
  delta : Float
  enabled : Bool

def boundedEdit (state : IndexedInput) (input : BoundedEditInput) : IndexedInput :=
  let delta := match (if input.enabled then some input.delta else none) with
    | some value => value
    | none => 0
  ⟨Fin.foldl input.count.val (fun values i =>
    let bin : Fin 257 := ⟨i.val, by have := i.isLt; have := input.count.isLt; omega⟩
    values.set bin.val (values.get bin + delta)) state.values⟩

def boundedExit (state : Sample Float) (input : BoundedEditInput) : Sample Float :=
  foldUntil input.count.val (fun old =>
    let next : Sample Float := ⟨old.x + input.delta⟩
    if old.x < 5 then .yield next else .done next) state

abbrev MaskSlot := Fin 6

structure FiniteTableState where
  read : MaskSlot → Bool
  wide : Fin 65 → Bool
  empty : Fin 0 → Bool

structure FiniteTableInput where
  slot : MaskSlot
  wideSlot : Fin 65
  replacement : Bool
  values : MaskSlot → Float

structure FiniteTableOutput where
  oldRead : Bool
  oldWide : Bool
  selected : Float

def finiteTableStep (state : FiniteTableState) (input : FiniteTableInput) :
    FiniteTableState × FiniteTableOutput :=
  ({ read := fun slot => if slot.val = input.slot.val then input.replacement else state.read slot
     wide := fun slot => !state.wide slot
     empty := fun slot => !state.empty slot },
   ⟨state.read input.slot, state.wide input.wideSlot, input.values input.slot⟩)

structure OptionalState where
  slots : Fin 2 → Option (Sample Float)

structure OptionalInput where
  slot : Fin 2
  replacement : Option (Sample Float)

def optionalStep (state : OptionalState) (input : OptionalInput) :
    OptionalState × Option (Sample Float) :=
  let replacement := input.replacement.map fun sample => ⟨sample.x + 1⟩
  let slots := Vector.ofFn fun (slot : Fin 2) =>
    if slot.val = input.slot.val then replacement else state.slots slot
  (⟨fun slot => slots.get slot⟩, state.slots input.slot)

structure ClockInput where
  tick : Int
  divisor : {value : Int // 0 < value}
  period : {value : Nat // 0 < value ∧ value < 2 ^ 63}
  reset : Nat

structure ClockOutput where
  cell : Int
  offset : Int
  startupCell : Int
  resetCycles : Nat
  resetRemainder : Nat
  grid : Nat

def clockArithmetic (input : ClockInput) : ClockOutput :=
  let period := Codegen.Index.ofNat input.period.val (by
    have bound := input.period.property.2
    change Codegen.Index.Fits (input.period.val : Int)
    unfold Codegen.Index.Fits
    omega)
  have periodPositive : 0 < period := by
    have positive := input.period.property.1
    change 0 < (input.period.val : Int)
    omega
  ⟨Codegen.Index.floorDiv input.tick input.divisor.val input.divisor.property,
    Codegen.Index.floorMod input.tick input.divisor.val input.divisor.property,
    Codegen.Index.floorDiv (-1 : Int) period periodPositive,
    Codegen.Index.divNat input.reset input.period.val input.period.property.1,
    Codegen.Index.modNat input.reset input.period.val input.period.property.1,
    Codegen.Index.gcdNat input.reset input.period.val (by
      have h := Nat.gcd_le_right input.reset input.period.property.1
      have upper := input.period.property.2
      omega)⟩

def rawSignedSum (input : ClockInput) : Int := input.tick + input.divisor.val
def rawSignedDifference (input : ClockInput) : Int := input.tick - input.divisor.val
def rawSignedProduct (input : ClockInput) : Int := input.tick * input.divisor.val
def rawSignedQuotient (input : ClockInput) : Int := input.tick / input.divisor.val
def rawSignedRemainder (input : ClockInput) : Int := input.tick % input.divisor.val
def rawSignedNegation (input : ClockInput) : Int := -input.tick
def rawSignedCast (input : ClockInput) : Int := Int.ofNat input.reset

def rawNaturalSum (input : ClockInput) : Nat := input.reset + input.period.val
def rawNaturalDifference (input : ClockInput) : Nat := input.reset - input.period.val
def rawNaturalProduct (input : ClockInput) : Nat := input.reset * input.period.val
def rawNaturalQuotient (input : ClockInput) : Nat := input.reset / input.period.val
def rawNaturalRemainder (input : ClockInput) : Nat := input.reset % input.period.val
def rawNaturalSuccessor (input : ClockInput) : Nat := input.reset.succ
def rawNaturalGcd (input : ClockInput) : Nat := Nat.gcd input.reset input.period.val
def rawNaturalCast (input : ClockInput) : Nat := input.tick.toNat

structure BitInput where
  slice : BitVec 6
  lens : BitVec 6
  slot : Fin 6
  shift : Nat
  wide : BitVec 64

structure BitOutput where
  mask : BitVec 6
  converted : BitVec 6
  available : Option (BitVec 6)
  sliceIndex : Fin 64
  selected : Bool
  shifted : BitVec 64
  tested : Bool
  shiftedRight : BitVec 64
  wrapped : BitVec 6

def bitArithmetic (input : BitInput) : BitOutput :=
  let mask := ((input.slice &&& input.lens) ^^^ (~~~input.lens)) ||| ((1 : BitVec 6) <<< input.shift)
  let available := if input.shift < 6 then some mask else none
  ⟨mask, BitVec.ofNat 6 input.shift, available, mask.toFin, mask.getLsb input.slot,
    input.wide <<< input.shift, input.wide.getLsbD input.shift, input.wide >>> input.shift,
    (input.slice + input.lens) * input.lens⟩

structure ArithmeticState (R : Type) where
  left : R
  right : R

def scalarPreparationResult {R : Type} (input : R) : R := input

def arrayPreparation {R : Type} (input : Fin 2 → R) : Sample R := ⟨input 0⟩

/-- A standalone FMA keeps its three operands independent in rounding tests. -/
def fmaProcessor {R : Type} [FMA R] (state : ArithmeticState R) (input : Sample R) :
    ArithmeticState R × Sample R :=
  (state, ⟨FMA.fma state.left input.x state.right⟩)

def fmaProcessorFloat := fmaProcessor (R := Float)
def fmaProcessorFloat32 := fmaProcessor (R := Float32)

/-- Exercise simultaneous assignments, old-state output, per-channel selection,
negation, division and a decimal just above a Float32 rounding midpoint. -/
def arithmeticProcessor {R : Type} [Add R] [Div R] [Neg R] [OfScientific R] [IfLess R]
    (state : ArithmeticState R) (input : Sample R) : ArithmeticState R × Sample R :=
  ({ left := state.right, right := state.left },
    ⟨IfLess.ifLess input.x state.left (-(state.left / 0.1))
      (state.right + 1.0000000596046447753906250000000000000000000001)⟩)

def unsupportedGenericOrder {R : Type} [LT R] [DecidableLT R]
    (state : ArithmeticState R) (input : Sample R) : ArithmeticState R :=
  if input.x < state.left then { state with left := input.x } else state

def unsupportedGenericLiteral {R : Type} [OfScientific R]
    (state : ArithmeticState R) (_input : Sample R) : ArithmeticState R :=
  { state with left := OfScientific.ofScientific declaredOne true 1 }

def wrongGenericState {R : Type} (_state : ArithmeticState R) (input : Sample R) : Sample R :=
  input

def zohStepFloat32 := OnePoleZOHLowPass.step (R := Float32)
def zohMagnitudeSquaredFloat32 := OnePoleZOHLowPass.Snapshot.magnitudeSquared (R := Float32)

/-- An unrelated kernel uses every frequency field and the same shared input
type. Distinct expressions exercise record-field access during generation. -/
def frequencyProbe {R : Type} [Add R] [Mul R] (s : ArithmeticState R)
    (frequency : ResponseFrequency R) : R :=
  (s.left * frequency.cyclesPerSample + s.right * frequency.sinHalf) +
    (frequency.cosHalf + frequency.zInverse.real * frequency.zInverse.imag)

def frequencyProbeFloat := frequencyProbe (R := Float)
def frequencyProbeFloat32 := frequencyProbe (R := Float32)

def functionMixedNumbers (s : Sample Float) (_frequency : ResponseFrequency Float32) : Float := s.x

structure UnsupportedRecord (R : Type) where
  value : R
  label : String

/-- Compile both unused arguments, with no arithmetic temporaries to return. -/
def constantFunction {R : Type} [OfNat R 1] (_snapshot : ArithmeticState R) (_input : R) : R := 1

structure FunctionSnapshot (R : Type) where
  input : R

/-- A member containing `input` must not hide the unused numeric argument. -/
def snapshotFunction {R : Type} (s : FunctionSnapshot R) (_input : R) : R := s.input

def functionWithoutSnapshot (a b : Float) : Float := a + b

def functionRecordInput (snapshot : GainState) (input : GainInput) : Float32 :=
  snapshot.gain + input.x

def functionRecordResult (snapshot : GainState) (_input : Float32) : GainState := snapshot

def functionExtern (_snapshot : GainState) (input : Float32) : Float32 := input.sin

def functionWrongArity (input : Float) : Float := input

def functionNoArguments : Float := 1

end DSP.Tests
