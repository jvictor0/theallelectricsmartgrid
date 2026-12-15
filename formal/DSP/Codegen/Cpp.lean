import Lean
import DSP.StateFocus
import DSP.Codegen.Control
import DSP.Codegen.Index
import DSP.Codegen.Scratch
import DSP.Codegen.NativeBindings
import DSP.SmartGridOne.TuningArithmetic
import DSP.SmartGridOne.Envelope
import DSP.SmartGridOne.Reverb

/-! A deliberately small backend for pure processor functions.
It reads elaborated Lean definitions, resolves their arithmetic instances,
and emits native C++ records. Generic export interprets the arithmetic parameter
as MultiChannelNumber. It is tested, not a verified Lean-to-C++ compiler.
-/

namespace DSP.Codegen

open Lean Meta Elab Command

inductive Shape where
  | scalar (type : String)
  | record (fields : Array (String × Shape))
  | optional (payload : Shape)
  | vector (size : Nat) (element : Shape)
  | lanes (element : Shape)
  | indexed (type : String) (element : Shape)
  | storage (type header : String)
  deriving Inhabited

structure AggregatePlace where
  text : String
  packed : Bool := false
  version : Option Nat := none
  symbolic : Bool := false

def AggregatePlace.current (place : AggregatePlace) (version : Nat) : Bool :=
  place.version.all (· == version)

inductive Value where
  | scalar (type text : String)
  | record (fields : Array Value) (storage : Option AggregatePlace := none)
  | vector (elements : Array Value) (storage : Option AggregatePlace := none)
  | indexed (type : String) (element : Shape) (text : String)
  | indexedWrite (type : String) (element : Shape) (base index : String) (value : Value)
  | storage (type text : String)
  | scratch (elementType array : String)
  | optional (present : String) (payload : Value)
  | borrowed (text : String) (version : Nat)
  deriving Inhabited

structure StateExport extends RecordExport where
  borrowed : Bool := false
  scalarInputs : Bool := false
  packed : Bool := false
  forwardInput : Bool := false
  scopedInput : Bool := false
  localPacked : Bool := false
  staticCapacity : Bool := false
  scopedQueueFields : Array String := #[]
  interpretations : Nat := 0

structure ViewExport extends RecordExport where
  parameters : Array Expr

register_option dsp.codegen.requireDirectTabulation : Bool := {
  defValue := false
  descr := "Reject indexed state tabulations that would need a temporary destination array."
}

structure Emission where
  lines : Array String := #[]
  next : Nat := 0
  numberType : Option Expr := none
  laneCount : Option Expr := none
  arithmetic : Array FVarId := #[]
  transforms : Array Expr := #[]
  usesMath : Bool := false
  constants : Std.HashMap String (Float32 × Float) := {}
  packedJoins : Std.HashMap String (String × String) := {}
  packedGathers : Array (String × Array String) := #[]
  /-- Only the fixed-capacity storage backend binds bounded indices to size_t. -/
  boundedIndices : Bool := false
  usesWideIndices : Bool := false
  usesTuples : Bool := false
  usesViewCalls : Bool := false
  usesRational : Bool := false
  stateDialect : Bool := false
  stateVersion : Nat := 0
  recordState : Option Shape := none
  focusedReceiver : Option String := none
  packedReceiver : Bool := false
  scopedQueues : List (String × String) := []
  scopedQueueFields : Array String := #[]
  readOnlyReceivers : List String := []
  /-- Saved record leaves still denote their original fields until the next state update. -/
  stateSnapshots : Std.HashMap String (Nat × String) := {}
  /-- A direct tabulation can overwrite its destination before the next iteration reads. -/
  tabulationDestinations : List String := []
  stateCalls : Array (Name × StateExport) := #[]
  viewCalls : Array (Name × ViewExport) := #[]
  stateHeaders : Array String := #[]
  foldVectorConstants : Bool := false

abbrev GenM := StateT Emission MetaM
abbrev Locals := List (FVarId × Value)

private def isTransform (argument : Expr) : MetaM Bool := do
  return (← whnf (← inferType argument)).isAppOfArity ``DSP.FourierStorage.Transform 3

private def transformCount (source : Name) : MetaM Nat := do
  forallTelescopeReducing (← getConstInfo source).type fun parameters _ =>
    return (← parameters.filterM isTransform).size

private def requireTransform (argument : Expr) : GenM Unit := do
  unless ← (← get).transforms.anyM (fun parameter => isDefEq parameter argument) do
    throwError "C++ codegen: transform call must forward a Fourier interpretation from the export's parameters"

private def requireNativePriorityOrder (type ordering : Expr) : MetaM Unit := do
  let comparisons := #[(``Float32, ``Float32.lt), (``Float, ``Float.lt),
    (``Int8, ``Int8.lt), (``Int16, ``Int16.lt), (``Int32, ``Int32.lt), (``Int64, ``Int64.lt),
    (``UInt8, ``UInt8.lt), (``UInt16, ``UInt16.lt), (``UInt32, ``UInt32.lt), (``UInt64, ``UInt64.lt)]
  let some (_, comparison) := comparisons.find? (fun (name, _) => type.isConstOf name)
    | throwError "C++ codegen: priority queue expects a supported scalar priority"
  unless ← isDefEq (mkApp2 (mkConst ``LT.lt [0]) type ordering) (mkConst comparison) do
    throwError "C++ codegen: priority queue requires the built-in scalar ordering"

private def Emission.canBorrow (emission : Emission) (source : String) : Bool :=
  let within (field parent : String) :=
    field == parent || field.startsWith (parent ++ ".") || field.startsWith (parent ++ "[")
  !(emission.tabulationDestinations.any fun target => within source target || within target source)

private def Emission.liveSnapshot (emission : Emission) (saved : String) : Option String := do
  let (version, source) ← emission.stateSnapshots[saved]?
  if version == emission.stateVersion && emission.canBorrow source then some source else none

/-- Shared data records are exported before functions that use them. The
association is by Lean type, so kernels reuse one C++ type and header. -/
initialize recordExports : SimplePersistentEnvExtension (Name × RecordExport) (NameMap RecordExport) ←
  registerSimplePersistentEnvExtension {
    addEntryFn := fun state (name, target) => state.insert name target
    addImportedFn := fun imports => imports.foldl (init := ∅) fun state entries =>
      entries.foldl (init := state) fun state (name, target) => state.insert name target }

private def availableRecords (env : Environment) : NameMap RecordExport :=
  nativeRecords.toList.foldl (fun records (name, target) => records.insert name target)
    (recordExports.getState env)

structure SharedLayout extends RecordExport where
  type : Expr

initialize ownedRecords : SimplePersistentEnvExtension (Name × SharedLayout) (NameMap SharedLayout) ←
  registerSimplePersistentEnvExtension {
    addEntryFn := fun state (name, target) => state.insert name target
    addImportedFn := fun imports => imports.foldl (init := ∅) fun state entries =>
      entries.foldl (init := state) fun state (name, target) => state.insert name target }

initialize stateExports : SimplePersistentEnvExtension (Name × StateExport) (NameMap StateExport) ←
  registerSimplePersistentEnvExtension {
    addEntryFn := fun state (name, target) => state.insert name target
    addImportedFn := fun imports => imports.foldl (init := ∅) fun state entries =>
      entries.foldl (init := state) fun state (name, target) => state.insert name target }

initialize viewExports : SimplePersistentEnvExtension (Name × ViewExport) (NameMap ViewExport) ←
  registerSimplePersistentEnvExtension {
    addEntryFn := fun state (name, target) => state.insert name target
    addImportedFn := fun imports => imports.foldl (init := ∅) fun state entries =>
      entries.foldl (init := state) fun state (name, target) => state.insert name target }

initialize compiledActions : SimplePersistentEnvExtension Name NameSet ←
  registerSimplePersistentEnvExtension {
    addEntryFn := NameSet.insert
    addImportedFn := fun imports => imports.foldl (init := {}) fun state entries =>
      entries.foldl (init := state) NameSet.insert }

def emit (line : String) : GenM Unit := modify fun s => { s with lines := s.lines.push line }

def fresh : GenM String := do
  let s ← get
  set { s with next := s.next + 1 }
  return s!"v{s.next}"

def scalar (v : Value) : GenM (String × String) :=
  match v with
  | .scalar type text => pure (type, text)
  | _ => throwError "C++ codegen: expected a scalar expression"

def temporary (type text : String) : GenM Value := do
  let name ← fresh
  emit s!"const {type} {name} = {text};"
  return .scalar type name

/-- Exact hexadecimal literals preserve the bits selected by Lean's literal
conversion, including subnormals, without a second decimal conversion. -/
def hexLiteral (bits : Nat) (fractionBits exponentBits bias : Nat) (suffix : String) : MetaM String := do
  if bits == 0 then return "0.0" ++ suffix
  if bits == bias * 2 ^ fractionBits then return "1.0" ++ suffix
  let exponent := (bits >>> fractionBits) % (2 ^ exponentBits)
  let fraction := bits % (2 ^ fractionBits)
  if exponent == 2 ^ exponentBits - 1 then
    throwError "C++ codegen: non-finite literals are not supported"
  let mantissa := if exponent == 0 then fraction else 2 ^ fractionBits + fraction
  let power : Int := (if exponent == 0 then 1 else Int.ofNat exponent) - bias - fractionBits
  let sign := if bits >>> (fractionBits + exponentBits) == 0 then "" else "-"
  return s!"{sign}0x{String.ofList (Nat.toDigits 16 mantissa)}p{power}{suffix}"

def numberLiteral (single : Float32) (double : Float) : MetaM String := do
  let singleText ← hexLiteral single.toBits.toNat 23 8 127 "f"
  let doubleText ← hexLiteral double.toBits.toNat 52 11 1023 ""
  return s!"static_cast<Number>(std::is_same_v<Number, float> ? {singleText} : {doubleText})"

def vectorLiteral (single : Float32) (double : Float) : MetaM String := do
  return s!"Vector::Splat({← numberLiteral single double})"

/-- Track closed arithmetic separately at each target precision, both for
recognizing exact constant trig inputs and for storage backends that fold
coefficients before rendering the processing schedule. -/
def rememberConstant (value : Value) (single : Float32) (double : Float) : GenM Value := do
  let (type, text) ← scalar value
  if !single.isFinite || !double.isFinite then return value
  let text ← if type == "Vector" && (← get).foldVectorConstants then vectorLiteral single double
    else pure text
  modify fun s => {s with constants := s.constants.insert text (single, double)}
  return .scalar type text

def binaryTemporary (type op a b : String) : GenM Value := do
  let value ← temporary type s!"({a} {op} {b})"
  if let some (a32, a64) := (← get).constants[a]? then
    if let some (b32, b64) := (← get).constants[b]? then
      match op with
      | "+" => return ← rememberConstant value (a32 + b32) (a64 + b64)
      | "-" => return ← rememberConstant value (a32 - b32) (a64 - b64)
      | "*" => return ← rememberConstant value (a32 * b32) (a64 * b64)
      | "/" => return ← rememberConstant value (a32 / b32) (a64 / b64)
      | _ => pure ()
  return value

def negativeTemporary (type argument : String) : GenM Value := do
  let value ← temporary type s!"(-{argument})"
  if let some (single, double) := (← get).constants[argument]? then
    return ← rememberConstant value (-single) (-double)
  return value

/-- Expression temporaries and branch joins already hold a saved value. -/
def savedScalar (type text : String) : GenM Value := do
  if text.startsWith "v" && text.length > 1 && (text.drop 1).toString.toList.all Char.isDigit then
    return .scalar type text
  temporary type text

private def temporaryName (name : String) : Bool :=
  name.startsWith "v" && name.length > 1 && (name.drop 1).toString.toList.all Char.isDigit

private def temporaryDeclaration (line : String) : Option String := do
  let stripped := line.trimAscii.toString
  guard (stripped.endsWith ";" && !(stripped.contains '=') && !stripped.startsWith "return ")
  let name ← ((stripped.dropEnd 1).toString.splitOn " ").getLast?
  guard (temporaryName name)
  pure name

private def temporaryAssignment (line : String) : Option String := do
  let [left, _] := line.trimAscii.toString.splitOn " = " | none
  guard (temporaryName left)
  pure left

private def codeTokens (line : String) : List String :=
  (line.splitToList fun c => !(c.isAlphanum || c == '_')).filter (· != "")

private def constantTemporary (line : String) : Option String := do
  guard (line.trimAscii.toString.startsWith "const ")
  let [declaration, _] := line.splitOn " = " | none
  let name ← (declaration.splitOn " ").getLast?
  guard (temporaryName name)
  pure name

/-- Track expression and join temporaries back from their observable uses.
A join value may have definitions in more than one branch. -/
def pruneTemporaries (lines : Array String) (pruneJoins : Bool := false) : Array String := Id.run do
  let mut dependencies : Std.HashMap String (List String) := {}
  let mut work := []
  let owners := lines.map fun line =>
    if pruneJoins then
      (temporaryDeclaration line).orElse (fun _ =>
        (temporaryAssignment line).orElse (fun _ => constantTemporary line))
    else
      constantTemporary line
  for i in [:lines.size] do
    let tokens := (codeTokens lines[i]!).filter temporaryName
    match owners[i]! with
    | some name =>
      let previous := dependencies.getD name []
      dependencies := dependencies.insert name (tokens.filter (· != name) ++ previous)
    | none =>
      work := tokens ++ work
  let mut live : Std.HashSet String := {}
  while let some name := work.head? do
    work := work.tail
    if !live.contains name then
      live := live.insert name
      work := dependencies.getD name [] ++ work
  return (lines.zip owners).filterMap fun (line, owner) =>
    if owner.all live.contains then some line else none

private def annotateUnusedJoins (lines : Array String) : Array String := Id.run do
  let retained := (pruneTemporaries lines true).foldl (fun (names : Std.HashSet String) line =>
    match temporaryDeclaration line with
    | some name => names.insert name
    | none => names) {}
  return lines.map fun line =>
    match temporaryDeclaration line with
    | some name => if retained.contains name then line else
        (line.takeWhile (· == ' ')).toString ++ "[[maybe_unused]] " ++ line.trimAscii.toString
    | none => line

private def lineIndent (line : String) : String :=
  (line.takeWhile (· == ' ')).toString

/-- When a gather is the sole use of each packed branch result, store the
selected lanes in the gather's destination while those branches are live.
Keep the original result name const at its original use site. -/
private def placeGatherLanes (emission : Emission) : Array String := Id.run do
  if emission.packedGathers.isEmpty || emission.packedJoins.isEmpty then return emission.lines
  let lines := emission.lines
  let names := emission.packedGathers.foldl (fun (names : Std.HashSet String) (result, _) =>
    names.insert result) {}
  let mut sites : Std.HashMap String (Array Nat) := {}
  for i in [:lines.size] do
    for token in codeTokens lines[i]! do
      if names.contains token || emission.packedJoins.contains token then
        sites := sites.alter token fun current => some ((current.getD #[]).push i)
  let mut replacements : Std.HashMap Nat String := {}
  let mut declarations : Std.HashMap Nat (Array String) := {}
  for (result, sources) in emission.packedGathers do
    let some uses := sites[result]? | continue
    let some gather := uses[0]? | continue
    unless lines[gather]!.trimAscii.toString.startsWith s!"const Vector {result} = " do continue
    let indent := lineIndent lines[gather]!
    let destination := result ++ "_lanes"
    let some placements := (sources.mapIdxM (m := Option) fun lane source => do
      let (yes, no) ← emission.packedJoins[source]?
      let #[declaration, yesLine, noLine, consumer] ← sites[source]? | none
      guard (consumer == gather && lineIndent lines[declaration]! == indent)
      guard (lines[declaration]!.trimAscii.toString == s!"Vector {source};")
      guard (lines[yesLine]!.trimAscii.toString == s!"{source} = {yes};")
      guard (lines[noLine]!.trimAscii.toString == s!"{source} = {no};")
      let assign (line : Nat) (value : String) :=
        let isZero := (emission.constants[value]?).any
          fun (single, double) => single.toBits == 0 && double.toBits == 0
        if isZero then ""
        else s!"{lineIndent lines[line]!}{destination}[{lane}] = ({value})[{lane}];"
      pure (declaration, yesLine, noLine, assign yesLine yes, assign noLine no)) | continue
    let first := placements.foldl (fun index placement => min index placement.1) gather
    declarations := declarations.alter first (fun current =>
      some ((current.getD #[]).push (s!"{indent}Vector {destination}" ++ "{};")))
    for (declaration, yesLine, noLine, yes, no) in placements do
      replacements := (replacements.insert declaration "").insert yesLine yes |>.insert noLine no
    replacements := replacements.insert gather s!"{indent}const Vector {result} = {destination};"
  let mut placed := #[]
  for i in [:lines.size] do
    placed := placed ++ (declarations[i]?.getD #[])
    if let some replacement := replacements[i]? then
      unless replacement.isEmpty do placed := placed.push replacement
    else
      placed := placed.push lines[i]!
  return placed

/-- Commit a returned scalar after its last old-state read and last use of its
saved value. This shortens SIMD live ranges without reordering arithmetic.
Only the backend's final, independent scalar stores move; an entire conditional
is one scheduling boundary, including its else branch. -/
def scheduleStores (lines : Array String) : Array String := Id.run do
  let mut body := #[]
  let mut stores : Array (String × String × String) := #[]
  for line in lines do
    if #["m_state.", "m_output."].any (fun stem => line.startsWith stem) then
      match line.splitOn " = " with
      | [target, source] =>
        stores := stores.push (target, (source.dropEnd 1).toString, line)
      | _ => body := body.push line
    else body := body.push line
  let mut boundaries := #[true]
  let mut depth : Nat := 0
  for i in [:body.size] do
    let line := body[i]!.trimAscii.toString
    if line == "{" then depth := depth + 1
    if line.startsWith "}" then depth := depth - 1
    let next := (body.toList.drop (i+1)).find? (fun s => !s.trimAscii.isEmpty)
    let continues := next.any (fun s => #["else", "{"].contains s.trimAscii.toString)
    boundaries := boundaries.push (depth == 0 && !continues)
  let mut pending : Array (Array String) := Array.replicate (body.size + 1) #[]
  for (target, source, line) in stores do
    let mut position := 0
    for i in [:body.size] do
      let tokens := body[i]!.splitToList fun c => !(c.isAlphanum || c == '_')
      if (body[i]!.splitOn target).length > 1 || tokens.contains source then
        position := i + 1
    while position < body.size && !boundaries[position]! do position := position + 1
    pending := pending.modify position (·.push line)
  let mut result := pending[0]!
  for i in [:body.size] do
    result := result.push body[i]! ++ pending[i+1]!
  return result

def enumConstructors (name : Name) : MetaM (Option (Array Name)) := do
  if name == ``Bool then return none
  let .inductInfo info ← getConstInfo name | return none
  if info.numParams != 0 || info.numIndices != 0 || info.ctors.length < 2 then return none
  unless ← info.ctors.allM (fun ctor => return (← getConstInfoCtor ctor).numFields == 0) do
    return none
  return some info.ctors.toArray

private def word32VectorType := "MultiChannelNumber<std::uint32_t, Size>"

private def associatedNumber (type : Expr) (className fieldName : Name) : MetaM (Option Expr) := do
  let dictionary ← match type with
    | .proj name 0 dictionary => if name == className then pure (some dictionary) else pure none
    | _ => pure (if type.isAppOfArity fieldName 2 then type.getAppArgs[1]? else none)
  let some dictionary := dictionary | return none
  unless dictionary.isFVar do return none
  let instanceType ← whnf (← inferType dictionary)
  return if instanceType.isAppOfArity className 1 then instanceType.getAppArgs[0]? else none

private def genericCppType (type : Expr) (numberType : Option Expr) : MetaM (Option String) := do
  let some number := numberType | return none
  if type == number then return some "Vector"
  if let .forallE _ dom scalar _ ← whnf number then
    if dom.isAppOfArity ``Fin 1 && !scalar.hasLooseBVars &&
        !(type.isConstOf ``Float || type.isConstOf ``Float32) && (← isDefEq type scalar) then
      return some "Number"
  if type.isFVar then
    for decl in ← getLCtx do
      let family := decl.type.getAppFn.constName?
      if family == some ``GatherScalars || family == some ``ReadLane then
        let args := decl.type.getAppArgs
        if args[1]? == some number && args[2]? == some type then return some "Number"
  if let some base ← associatedNumber type ``DSP.Widening ``DSP.Widening.Wide then
    let base ← whnf base
    if base == number then return some "WideVector"
    if (← associatedNumber base ``DSP.LaneOps ``DSP.LaneOps.Scalar) == some number then return some "double"
  if (← associatedNumber type ``DSP.Word32Lanes ``DSP.Word32Lanes.Word) == some number then
    return some word32VectorType
  if let some lane ← associatedNumber type ``DSP.LaneOps ``DSP.LaneOps.Scalar then
    let lane ← whnf lane
    if lane == number then return some "Number"
    if (← associatedNumber lane ``DSP.Widening ``DSP.Widening.Wide) == some number then
      return some "double"
  return none

private def packedElementType (type : String) : Option String :=
  if type == "Vector" then some "Number"
  else if type == "WideVector" then some "double"
  else if type == word32VectorType then some "std::uint32_t"
  else none

private def storedIndexType (type : Expr) : MetaM (Option String) := do
  if type.isAppOfArity ``Index.StoredFin 2 then
    let signed ← whnf type.getAppArgs[1]!
    if signed.isConstOf ``Bool.true then return some "std::int16_t"
    if signed.isConstOf ``Bool.false then return some "std::uint16_t"
    throwError "C++ codegen: stored index signedness must be fixed"
  if type.isAppOfArity ``Index.StoredTag 1 then
    let tag ← whnf type.getAppArgs[0]!
    let .const name _ := tag | throwError "C++ codegen: a stored tag needs a closed enumeration"
    let some constructors ← enumConstructors name
      | throwError "C++ codegen: a stored tag needs a closed enumeration"
    unless constructors.size ≤ 256 do throwError "C++ codegen: a stored tag exceeds one byte"
    return some "std::uint8_t"
  return none

def scalarType (type : Expr) (numberType : Option Expr) : MetaM String := do
  let type ← whnf type
  if let some type ← genericCppType type numberType then return type
  if type.isAppOfArity ``Fin 1 then return "size_t"
  match type with
  | .const ``Float _ => return "double"
  | .const ``Float32 _ => return "float"
  | .const ``Bool _ => return "bool"
  | .const ``Nat _ => return "size_t"
  | .const ``Int _ => return "std::int64_t"
  | .const ``Rat _ => return rationalWord
  | .const ``UInt8 _ => return "std::uint8_t"
  | .const ``UInt64 _ => return "std::uint64_t"
  | .const name _ =>
    if (← enumConstructors name).isSome then return "unsigned"
    throwError "C++ codegen: unsupported field type {type}; expected Float, Float32 or Bool"
  | _ => throwError "C++ codegen: unsupported field type {type}; expected Float, Float32 or Bool"

def validIdentifier (s : String) : Bool :=
  !s.isEmpty && !s.contains "__" &&
    s.toList.head!.isAlpha && s.toList.all (fun c => c.toNat < 128 && (c.isAlphanum || c == '_'))

private inductive TableDomain where
  | fin (size : Nat)
  | enumeration (constructors : Array Name)

private def TableDomain.size : TableDomain → Nat
  | .fin size => size
  | .enumeration constructors => constructors.size

private def TableDomain.nativeIndex : TableDomain → String
  | .fin _ => "size_t"
  | .enumeration _ => "unsigned"

private def tableDomain (type : Expr) : MetaM TableDomain := do
  let type ← whnf type
  let domain ← if type.isAppOfArity ``Fin 1 then do
    let .lit (.natVal size) ← whnf type.getAppArgs[0]!
      | throwError "C++ codegen: vector dimension must be a literal"
    pure (TableDomain.fin size)
  else do
    let .const name _ := type | throwError "C++ codegen: expected Fin or an enum index, got {type}"
    let some constructors ← enumConstructors name
      | throwError "C++ codegen: expected Fin or an enum index, got {type}"
    pure (TableDomain.enumeration constructors)
  return domain

private def TableDomain.literal (domain : TableDomain) (type : Expr) (index : Nat) : MetaM Expr :=
  match domain with
  | .fin _ => mkAppOptM ``OfNat.ofNat #[some type, some (mkNatLit index), none]
  | .enumeration constructors => pure (mkConst constructors[index]!)

private def nativeTagEquality (proposition : Expr) : MetaM Bool := do
  unless proposition.isAppOfArity ``Eq 3 do return false
  let type ← whnf proposition.getAppArgs[0]!
  if type.isAppOfArity ``BitVec 1 || type.isConstOf ``UInt8 || type.isConstOf ``Rat then return true
  let .const name _ := type | return false
  return (← enumConstructors name).isSome

private def bitTableWordType (size : Nat) : String :=
  if size ≤ 8 then "unsigned char"
  else if size ≤ 16 then "unsigned short"
  else if size ≤ 32 then "unsigned int"
  else "unsigned long long"

private def bitVecWidth (width : Expr) : MetaM Nat := do
  let .lit (.natVal width) ← whnf width
    | throwError "C++ codegen: bit vector width must be a literal"
  unless width ≤ 64 do throwError "C++ codegen: bit vectors must fit in one native word"
  return width

private def bitTableShape (size : Nat) : Shape :=
  let word := bitTableWordType size
  if size ≤ 64 then .scalar word
  else .indexed s!"std::array<{word}, {(size + 63) / 64}>" (.scalar word)

private def optionPresent := "m_present"
private def optionPayload := "m_value"

private def optionFields (payload : Shape) : Array (String × Shape) :=
  #[(optionPresent, .scalar "bool"), (optionPayload, payload)]

private def recordFields : Shape → Option (Array (String × Shape))
  | .record fields => some fields
  | .optional payload => some (optionFields payload)
  | _ => none

/-- The carrier's associated width and an explicit kernel width both lower to Size. -/
private def carrierWidth (number : Expr) (arguments : Array Expr) : MetaM (Option Expr) := do
  let layoutType := mkApp (mkConst ``PackedLayout) number
  let some layout ← arguments.findM? (fun arg => do return (← inferType arg) == layoutType)
    | return none
  return some (← whnf (mkApp2 (mkConst ``PackedLayout.width) number layout))

private def packedWidth (width : Expr) (laneCount : Option Expr) : MetaM String := do
  let width ← whnf width
  if laneCount == some width then return "Size"
  if let .lit (.natVal n) := width then
    if 0 < n then return toString n
  throwError "C++ codegen: packed width must be positive or bound to Size"

private def packedIndexType (width : String) : String :=
  s!"MultiChannelNumber<std::uint32_t, {width}>"

private def isPackedIndexType (type : String) : Bool :=
  type.startsWith "MultiChannelNumber<std::uint32_t, "

partial def cppElementType (shape : Shape) (packed : Bool := false) : MetaM String := do
  match shape with
  | .scalar type | .indexed type _ | .storage type _ => return type
  | .vector n element => return s!"std::array<{← cppElementType element packed}, {n}>"
  | .optional payload => cppElementType (.record (optionFields payload)) packed
  | .lanes element => return s!"std::array<{← cppElementType element packed}, Size>"
  | .record fields =>
    unless packed do throwError "C++ codegen: an array element needs a nameable C++ type"
    let types ← fields.toList.mapM fun (_, field) => cppElementType field true
    return s!"std::tuple<{String.intercalate ", " types}>"

private def nativeStorageShape (type : Expr) (numberType capacity : Option Expr) : MetaM (Option Shape) := do
  let some binding := storageBindings.find? (type.getAppFn.isConstOf ·.source) | return none
  let args := type.getAppArgs
  unless binding.parameters.all (fun
    | .number i => numberType.isSome && args[i]? == numberType
    | .channels => numberType.isSome
    | _ => true) do return none
  let parameters ← binding.parameters.toList.mapM fun param =>
    match param with
    | .number _ => pure "Number"
    | .scalar i => do
      let some arg := args[i]? | throwError "C++ codegen: missing native scalar storage parameter"
      let type ← whnf arg
      unless #[``Float, ``Float32, ``Bool, ``Int, ``UInt64].any type.isConstOf do
        throwError "C++ codegen: unsupported atomic scalar type {type}"
      scalarType type none
    | .packed i => do
      let some arg := args[i]? | throwError "C++ codegen: missing Fourier arithmetic type"
      if numberType == some arg then return "Number, Size"
      let type ← whnf arg
      let (scalar, width) ← if type.isAppOfArity ``Vector 2 then do
          let scalar ← whnf type.getAppArgs[0]!
          let .lit (.natVal width) ← whnf type.getAppArgs[1]!
            | throwError "C++ codegen: Fourier storage needs a fixed packed width"
          pure (scalar, width)
        else pure (type, 1)
      unless width > 0 && (scalar.isConstOf ``Float || scalar.isConstOf ``Float32) do
        throwError "C++ codegen: Fourier storage needs binary32 or binary64 lanes"
      pure s!"{← scalarType scalar none}, {width}"
    | .channels => pure "Size"
    | .natural i => do
      let some arg := args[i]? | throwError "C++ codegen: missing native storage parameter"
      if capacity == some arg then return "State::x_capacity"
      let .lit (.natVal n) ← whnf arg
        | throwError "C++ codegen: native storage capacity must be static: {arg}"
      pure (toString n)
  let cppType := if parameters.isEmpty then binding.cppName
    else binding.cppName ++ "<" ++ String.intercalate ", " parameters ++ ">"
  return some (.storage cppType binding.header)

partial def fieldShape (type : Expr) (numberType : Option Expr)
    (numberName : String := "Vector") (nativeStorage : Bool := false)
    (laneCount : Option Expr := none) (capacity : Option Expr := none) : MetaM Shape := do
  if type.isAppOfArity ``PackedFloat32 1 then
    let width ← packedWidth type.getAppArgs[0]! laneCount
    return .scalar s!"MultiChannelNumber<float, {width}>"
  if type.isAppOfArity ``Packed 2 then
    let width ← packedWidth type.getAppArgs[0]! laneCount
    let scalar ← scalarType type.getAppArgs[1]! numberType
    if scalar == "Number" && width == "Size" then return .scalar "Vector"
    return .scalar s!"MultiChannelNumber<{scalar}, {width}>"
  let reduced ← whnf type
  if nativeStorage then
    if let some shape ← nativeStorageShape type numberType capacity then return shape
    if reduced != type then
      if let some shape ← nativeStorageShape reduced numberType capacity then return shape
  let type := reduced
  if let some word ← storedIndexType type then return .scalar word
  if let some type ← genericCppType type numberType then
    return .scalar (if type == "Vector" then numberName else type)
  if type.isConstOf ``PUnit then return .record #[]
  if type.isAppOfArity ``Option 1 then
    return .optional (← fieldShape type.getAppArgs[0]! numberType numberName nativeStorage laneCount capacity)
  if type.isAppOfArity ``BitVec 1 then
    return .scalar (bitTableWordType (← bitVecWidth type.getAppArgs[0]!))
  if type.isAppOfArity ``Subtype 2 then
    return ← fieldShape type.getAppArgs[0]! numberType numberName nativeStorage laneCount capacity
  if type.isAppOfArity ``PackedIndex 2 then
    let .lit (.natVal bound) ← whnf type.getAppArgs[1]!
      | throwError "C++ codegen: expected a literal packed index bound"
    unless 0 < bound && bound ≤ 4294967296 do
      throwError "C++ codegen: packed index does not fit an unsigned 32-bit lane"
    return .scalar (packedIndexType (← packedWidth type.getAppArgs[0]! laneCount))
  if type.isAppOfArity ``Scratch 3 then
    throwError "C++ codegen: scratch storage must stay local"
  if type.isAppOfArity ``Vector 2 then
    let args := type.getAppArgs
    let .lit (.natVal count) ← whnf args[1]!
      | throwError "C++ codegen: indexed array capacity must be a literal: {args[1]!}"
    let element ← fieldShape args[0]! numberType numberName nativeStorage laneCount capacity
    return .indexed s!"std::array<{← cppElementType element true}, {count}>" element
  if let .forallE _ domain body _ := type then
    let body ← if body.hasLooseBVars then do
      let element ← whnf body
      unless element.isAppOfArity ``Subtype 2 && !element.getAppArgs[0]!.hasLooseBVars do
        throwError "C++ codegen: dependent vector elements are unsupported"
      pure element.getAppArgs[0]!
    else pure body
    let domain ← whnf domain
    if domain.isAppOfArity ``Fin 1 && laneCount == some (← whnf domain.getAppArgs[0]!) then
      return .lanes (← fieldShape body numberType numberName nativeStorage laneCount capacity)
    let indices ← tableDomain domain
    let size := indices.size
    if (← whnf body).isConstOf ``Bool then return bitTableShape size
    let element ← fieldShape body numberType numberName nativeStorage laneCount capacity
    if size > 256 then
      if let .fin _ := indices then
        return .indexed s!"std::array<{← cppElementType element true}, {size}>" element
    return .vector size element
  if #[``Float, ``Float32, ``Bool, ``Nat, ``Int, ``Rat, ``UInt8, ``UInt64].any type.isConstOf ||
      type.isAppOfArity ``Fin 1 then
    return .scalar (← scalarType type numberType)
  let .const name _ := type.getAppFn
    | throwError "C++ codegen: unsupported field type {type}"
  if (← enumConstructors name).isSome then return .scalar "unsigned"
  let some info := getStructureInfo? (← getEnv) name
    | throwError "C++ codegen: unsupported field type {type}"
  if !info.parentInfo.isEmpty then
    throwError "C++ codegen: inherited records are not supported: {type}"
  withLocalDeclD `record type fun value => do
    let mut fields := #[]
    for i in [:info.fieldNames.size] do
      let raw := info.fieldNames[i]!.toString
      let member := if raw.startsWith "m_" then raw else "m_" ++ raw
      unless validIdentifier member do
        throwError "C++ codegen: invalid C++ field name {member}"
      if fields.any (fun f : String × Shape => f.1 == member) then
        throwError "C++ codegen: duplicate C++ field name {member}"
      let fieldType ← inferType (.proj name i value)
      fields := fields.push (member, ← fieldShape fieldType numberType numberName nativeStorage laneCount capacity)
    return .record fields

def memberPlace (base field : String) (index : Nat) (packed : Bool) : String :=
  if packed then s!"std::get<{index}>({base})" else s!"{base}.{field}"

private partial def shapeUsesRational : Shape → Bool
  | .scalar type => type == rationalWord
  | .record fields => fields.any (fun (_, field) => shapeUsesRational field)
  | .vector _ element | .lanes element | .indexed _ element | .optional element => shapeUsesRational element
  | .storage .. => false

private partial def shapeUsesTuples : Shape → Bool
  | .indexed _ element => (recordFields element).isSome || shapeUsesTuples element
  | .record fields => fields.any (fun (_, field) => shapeUsesTuples field)
  | .vector _ element | .lanes element | .optional element => shapeUsesTuples element
  | _ => false

private def rationalIncludes (emission : Emission) (shapes : Array Shape) : Array String :=
  if emission.usesRational || shapes.any shapeUsesRational then #["#include \"CodegenRational.hpp\""] else #[]

partial def readValue (shape : Shape) (base : String) (packed : Bool := false) : Value :=
  match shape with
  | .scalar type => .scalar type base
  | .record fields => .record (fields.mapIdx fun i (name, shape) =>
      readValue shape (memberPlace base name i packed) packed) (some {text := base, packed})
  | .optional payload => .optional (memberPlace base optionPresent 0 packed)
      (readValue payload (memberPlace base optionPayload 1 packed) packed)
  | .vector n shape => .vector
    ((List.range n).toArray.map fun i => readValue shape s!"{base}[{i}]" packed) (some {text := base, packed})
  | .lanes _ => .vector #[] (some {text := base, packed, symbolic := true})
  | .indexed type element => .indexed type element base
  | .storage type _ => .storage type base

partial def zeroValue : Shape → Value
  | .scalar type =>
    .scalar type (if type.startsWith "unsigned " then s!"static_cast<{type}>(0)" else type ++ "{}")
  | .record fields => .record (fields.map fun (_, shape) => zeroValue shape)
  | .optional payload => .optional "false" (zeroValue payload)
  | .vector n element => .vector (Array.replicate n (zeroValue element))
  | .lanes _ => .vector #[]
  | .indexed type element => .indexed type element (type ++ "{}")
  | .storage type _ => .storage type (type ++ "{}")

private def compilerPrimitive (name : Name) : Bool :=
  #[``Subtype.mk, ``BitVec.ofFin, ``Index.add, ``Index.sub, ``Index.mul, ``Index.neg, ``Index.ofNat, ``Index.toNat,
    ``Index.addNat, ``Index.addFin, ``Index.subNat, ``Index.mulNat, ``Index.divNat, ``Index.modNat,
    ``Index.fromFloat,
    ``Scratch.ofFn, ``Scratch.get, ``Index.hostOrdinal, ``Index.shiftLeftBounded,
    ``Vector.ofFn, ``Vector.get, ``Vector.set, ``Fin.foldl, ``Fin.foldlM, ``DSP.foldUntil, ``DSP.foldUntilM,
    ``DSP.anyFlag, ``DSP.setFlag, ``DSP.retryRead, `SmartGridOne.BorrowedInput.observe, ``PriorityQueueStorage.withEmpty,
    ``Scratch.withVector,
    ``Float.add, ``Float.sub, ``Float.mul, ``Float.div, ``Float.neg,
    ``Float32.add, ``Float32.sub, ``Float32.mul, ``Float32.div, ``Float32.neg,
    ``Float32.toFloat, ``Float.toFloat32,
    ``UInt64.ofNat, ``UInt64.add, ``UInt64.sub, ``UInt64.mul, ``UInt64.land, ``UInt64.xor, ``UInt64.shiftRight,
    ``UInt64.toFloat,
    ``UInt64.decEq, ``Int.ofNat, ``Int.negSucc, ``Int.toNat, ``Nat.succ,
    ``Float.toInt64, ``Int64.toInt, ``Int64.ofInt, ``Int64.toFloat,
    ``Rat.add, ``Rat.sub, ``Rat.mul, ``Rat.div, ``Rat.neg,
    ``Int.add, ``Int.sub, ``Int.mul, ``Int.neg, ``Int.ediv, ``Int.emod,
    ``Int.lt, ``Int.le, ``Int.decLt, ``Int.decLe, ``Int.decEq,
    ``Float.ofNat, ``Float32.ofNat, ``Float.ofScientific, ``Float32.ofScientific,
    ``Float.lt, ``Float.le, ``Float32.lt, ``Float32.le,
    ``Bool.not, ``Bool.and, ``Bool.or, ``Option.isSome, ``Option.isNone,
    ``Float.beq, ``Float32.beq, ``ite, ``Bool.true, ``Bool.false, ``Eq,
    ``Bool.decEq, ``Float.decLt, ``Float.decLe, ``Float32.decLt, ``Float32.decLe,
    ``dite, ``cond, ``instDecidableOr, ``instDecidableAnd,
    ``Fin.mk, ``Fin.val, ``Nat.lt, ``Nat.le, ``Nat.decLt, ``Nat.decLe].contains name

private def literalInt (e : Expr) : Option Int := do
  let .lit (.natVal magnitude) ← e.getAppArgs[0]? | none
  if e.isAppOfArity ``Int.ofNat 1 then return Int.ofNat magnitude
  if e.isAppOfArity ``Int.negSucc 1 then return Int.negSucc magnitude
  none

private def intExpr : Int → Expr
  | .ofNat n => mkApp (mkConst ``Int.ofNat) (.lit (.natVal n))
  | .negSucc n => mkApp (mkConst ``Int.negSucc) (.lit (.natVal n))

/-- Unfold one pure definition at a time, so unknown external implementations
cannot silently be replaced with their logical bodies. Value bindings stay
shared, so each is emitted once; only function-typed bindings are inlined. -/
partial def expose (expression : Expr) (opaqueCalls : Array Name := #[]) : MetaM Expr := withIncRecDepth do
  let e := expression.consumeMData.headBeta.consumeMData
  if e.isHeadBetaTarget then return ← expose e opaqueCalls
  match e with
  | .letE _ type value body _ =>
    if (← whnf type).isForall then expose (body.instantiate1 value) opaqueCalls else return e
  | .proj name index value =>
    let value ← expose value opaqueCalls
    if let .letE binder type bound body nondep := value then
      return .letE binder type bound (.proj name index body) nondep
    if let .const ctor _ := value.getAppFn then
      if let .ctorInfo info ← getConstInfo ctor then
        let args := value.getAppArgs
        if info.induct == name && info.numParams + index < args.size then
          return ← expose args[info.numParams + index]! opaqueCalls
    return .proj name index value
  | _ =>
    match e.getAppFn with
    | .const name levels =>
      if opaqueCalls.contains name then return e
      if name == ``Fin.val && e.getAppArgs.size == 2 then
        let value ← expose e.getAppArgs[1]!
        if value.getAppFn.isConstOf ``Fin.mk then return ← expose value.getAppArgs[1]! opaqueCalls
      if name == ``Nat.zero then return .lit (.natVal 0)
      if name == ``Nat.succ && e.getAppArgs.size == 1 then
        if let .lit (.natVal n) ← expose e.getAppArgs[0]! then return .lit (.natVal (n + 1))
      if let some (_, op) := (#[(``Nat.add, Nat.add), (``Nat.sub, Nat.sub),
          (``Nat.mul, Nat.mul), (``Nat.mod, Nat.mod), (``Nat.div, Nat.div),
          (``Nat.gcd, Nat.gcd), (``Nat.pow, Nat.pow)]).find?
          (fun entry => entry.1 == name) then
        let args := e.getAppArgs
        if args.size < 2 then return e
        if args.size == 2 then
          let a ← expose args[0]! opaqueCalls
          let b ← expose args[1]! opaqueCalls
          if let (.lit (.natVal a), .lit (.natVal b)) := (a, b) then
            return .lit (.natVal (op a b))
        return e
      if (name == ``Int.ofNat || name == ``Int.negSucc) && e.getAppArgs.size == 1 then
        let argument ← expose e.getAppArgs[0]! opaqueCalls
        if argument.isLit then return mkApp e.getAppFn argument
        return e
      if name == ``Int.neg && e.getAppArgs.size == 1 then
        if let some value := literalInt (← expose e.getAppArgs[0]! opaqueCalls) then
          return intExpr (-value)
        return e
      if let some (_, op) := (#[ (``Int.add, Int.add), (``Int.sub, Int.sub), (``Int.mul, Int.mul),
          (``Int.ediv, Int.ediv), (``Int.emod, Int.emod)]).find? (fun entry => entry.1 == name) then
        let args := e.getAppArgs
        if args.size == 2 then
          let left ← expose args[0]! opaqueCalls
          let right ← expose args[1]! opaqueCalls
          if let (some a, some b) := (literalInt left, literalInt right) then return intExpr (op a b)
        return e
      -- Topology selection uses compile-time natural predicates.
      if name == ``ite && e.getAppArgs.size == 5 then
        let args := e.getAppArgs
        let proposition := args[1]!
        let predicate := proposition.getAppFn.constName?
        let operands := proposition.getAppArgs
        if predicate == some ``LT.lt && operands.size == 4 &&
            operands[0]!.isConstOf ``Nat && operands[1]!.isConstOf ``instLTNat &&
            args[2]!.getAppFn.isConstOf ``Nat.decLt then
          let left ← expose operands[2]! opaqueCalls
          let right ← expose operands[3]! opaqueCalls
          if let (.lit (.natVal left), .lit (.natVal right)) := (left, right) then
            let yes := left < right
            return ← expose args[if yes then 3 else 4]! opaqueCalls
      if name == ``Nat.decEq && e.getAppArgs.size == 2 then
        let a ← expose e.getAppArgs[0]!
        let b ← expose e.getAppArgs[1]!
        if a.isLit && b.isLit then return ← whnf (mkApp2 (mkConst ``Nat.decEq) a b)
        if !opaqueCalls.isEmpty then return e
        throwError "C++ codegen: natural equality must be statically known"
      if name == ``Nat.beq && e.getAppArgs.size == 2 then
        let a ← expose e.getAppArgs[0]!
        let b ← expose e.getAppArgs[1]!
        if let (.lit (.natVal a), .lit (.natVal b)) := (a,b) then
          return mkConst (if a == b then ``Bool.true else ``Bool.false)
        if !opaqueCalls.isEmpty then return e
        throwError "C++ codegen: natural equality must be statically known"
      if compilerPrimitive name || valueLowerings.contains name then return e
      let env ← getEnv
      if (getExternAttrData? env name).isSome || (Compiler.getImplementedBy? env name).isSome then
        throwError "C++ codegen: unsupported external implementation {name}"
      let args := e.getAppArgs
      if let some proj := env.getProjectionFnInfo? name then
        if args.size > proj.numParams then
          let ctor ← getConstInfoCtor proj.ctorName
          let field := Expr.proj ctor.induct proj.i args[proj.numParams]!
          return ← expose (mkAppN field (args.extract (proj.numParams + 1) args.size)) opaqueCalls
      match ← getConstInfo name with
      | .recInfo info =>
        unless args.size > info.getMajorIdx do return e
        if name == ``Eq.rec then
          if let some reduced ← reduceRecMatcher? e then return ← expose reduced opaqueCalls
          throwError "C++ codegen: proof transport did not reduce"
        let major ← expose args[info.getMajorIdx]! opaqueCalls
        unless major.isLit || (← isConstructorApp major) do
          if info.getMajorInduct == ``Prod then return e
          if info.getMajorInduct == ``Option then return e
          if (← enumConstructors info.getMajorInduct).isSome then return e
          throwError "C++ codegen: recursion requires a statically known constructor: {name}, {major}"
        let specialized := mkAppN (mkConst name levels) (args.set! info.getMajorIdx major)
        if let some reduced ← reduceRecMatcher? specialized then return ← expose reduced opaqueCalls
        throwError "C++ codegen: could not specialize recursor {name}"
      | .defnInfo info =>
        unless info.safety == .safe do
          throwError "C++ codegen: unsafe/partial definition {name} is not supported"
        let body := info.value.instantiateLevelParams info.levelParams levels
        return ← expose (mkAppN body args) opaqueCalls
      | _ => return e
    | .proj .. | .letE .. =>
      let fn ← expose e.getAppFn opaqueCalls
      if let .letE binder type bound body nondep := fn then
        let args := e.getAppArgs.map (·.liftLooseBVars 0 1)
        return .letE binder type bound (mkAppN body args) nondep
      let next := (mkAppN fn e.getAppArgs).headBeta
      if next == e then return e else expose next opaqueCalls
    | _ => return e

def natLiteral : Expr → Option Nat
  | .lit (.natVal n) => some n
  | _ => none

def floatLiteral (name : Name) (args : Array Expr) (genericType : String := "Vector") : GenM Value := do
  let arg ← expose args[0]!
  let some mantissa := natLiteral arg
    | throwError "C++ codegen: only literal numeric conversions are supported: {arg}"
  let scientific := #[``Float.ofScientific, ``Float32.ofScientific, ``OfScientific.ofScientific].contains name
  let mut negativeExponent := false
  let mut exponent := 0
  if scientific then
    match ← expose args[1]! with
    | .const ``Bool.true _ => negativeExponent := true
    | .const ``Bool.false _ => pure ()
    | _ => throwError "C++ codegen: expected a literal exponent sign"
    let some n := natLiteral (← expose args[2]!)
      | throwError "C++ codegen: expected a literal exponent"
    exponent := n
  if name == ``OfNat.ofNat || name == ``OfScientific.ofScientific then
    let single := if scientific then Float32.ofScientific mantissa negativeExponent exponent
      else Float32.ofNat mantissa
    let double := if scientific then Float.ofScientific mantissa negativeExponent exponent
      else Float.ofNat mantissa
    let text ← match genericType with
      | "Vector" => vectorLiteral single double
      | "WideVector" => do
        let text ← hexLiteral double.toBits.toNat 52 11 1023 ""
        pure s!"WideVector::Splat({text})"
      | "double" => hexLiteral double.toBits.toNat 52 11 1023 ""
      | "Number" => numberLiteral single double
      | _ => throwError "C++ codegen: invalid generic numeric literal for {genericType}"
    return ← rememberConstant (.scalar genericType text) single double
  else if name == ``Float.ofNat || name == ``Float.ofScientific then
    let value := if scientific then Float.ofScientific mantissa negativeExponent exponent
      else Float.ofNat mantissa
    return ← rememberConstant (.scalar "double" (← hexLiteral value.toBits.toNat 52 11 1023 "")) value.toFloat32 value
  else
    let value := if scientific then Float32.ofScientific mantissa negativeExponent exponent
      else Float32.ofNat mantissa
    return ← rememberConstant (.scalar "float" (← hexLiteral value.toBits.toNat 23 8 127 "f")) value value.toFloat

def withLocal {α : Type} (name : Name) (type : Expr) (k : Expr → GenM α) : GenM α :=
  fun state => withLocalDeclD name type fun value => k value state

def selectField (value : Value) (index : Nat) : GenM Value := do
  let .record fields _ := value | throwError "C++ codegen: field access on a scalar"
  let some field := fields[index]? | throwError "C++ codegen: invalid field index {index}"
  return field

partial def commitValue (shape : Shape) (value : Value) (target : String) (packed : Bool := false) : GenM Unit := do
  match shape, value with
  | .scalar type, .scalar type' text =>
    unless type == type' do throwError "C++ codegen: result field type mismatch at {target}: expected {type}, got {type'} ({text})"
    emit s!"{target} = {text};"
  | .record fields, .record values _ =>
    unless fields.size == values.size do throwError "C++ codegen: result shape mismatch"
    for i in [:fields.size] do
      commitValue fields[i]!.2 values[i]! (memberPlace target fields[i]!.1 i packed) packed
  | .optional shape, .optional present payload =>
    commitValue (.record (optionFields shape)) (.record #[.scalar "bool" present, payload]) target packed
  | .vector n element, .vector values _ =>
    unless n == values.size do throwError "C++ codegen: result vector size mismatch"
    for i in [:n] do commitValue element values[i]! s!"{target}[{i}]" packed
  | .indexed type _, .indexed type' _ text =>
    unless type == type' do throwError "C++ codegen: result array type mismatch"
    if target != text then emit s!"{target} = {text};"
  | .indexed type element, .indexedWrite type' _ base index value =>
    unless type == type' do throwError "C++ codegen: result array type mismatch"
    let copy ← fresh
    emit s!"{type} {copy} = {base};"
    commitValue element value s!"{copy}[{index}]" true
    emit s!"{target} = {copy};"
  | _, _ => throwError "C++ codegen: result shape mismatch"

private def isScalarField : Shape → Bool
  | .scalar _ => true
  | _ => false

private def viewArgument (cppName name : String) (shape : Shape) (value : Value) : GenM String := do
  if isScalarField shape then return (← scalar value).2
  let emission ← get
  let place := match value with
    | .record _ place | .vector _ place =>
      (place.filter fun source =>
        !source.packed && source.current emission.stateVersion && emission.canBorrow source.text).map (·.text)
    | .indexed _ _ text =>
      some ((emission.liveSnapshot text).getD text)
    | _ => none
  if let some text := place then return text
  let storage ← fresh
  emit s!"decltype({cppName}::Input::{name}) {storage};"
  commitValue shape value storage
  return storage

def materializeArray : Value → GenM Value
  | .indexedWrite type element base index value => do
    let copy ← fresh
    emit s!"{type} {copy} = {base};"
    commitValue element value s!"{copy}[{index}]" true
    return .indexed type element copy
  | value => pure value

def collectLines (action : GenM Unit) : GenM (Array String) := do
  let before := (← get).lines
  modify fun s => { s with lines := #[] }
  action
  let lines := (← get).lines
  modify fun s => { s with lines := before }
  return lines

partial def joinValues (yes no : Value) : GenM (Value × Array String × Array String) := do
  match yes, no with
  | .scalar ty a, .scalar ty' b =>
    unless ty == ty' do throwError "C++ codegen: branch type mismatch"
    if (← get).recordState.isSome && a == b then return (yes, #[], #[])
    let name ← fresh
    if ty == "Vector" then
      modify fun s => { s with packedJoins := s.packedJoins.insert name (a, b) }
    emit s!"{ty} {name};"
    return (.scalar ty name, #[s!"{name} = {a};"], #[s!"{name} = {b};"])
  | .record a _, .record b _ =>
    unless a.size == b.size do throwError "C++ codegen: branch record mismatch"
    let mut fields := #[]
    let mut yesLines := #[]
    let mut noLines := #[]
    for i in [:a.size] do
      let (field, ys, ns) ← joinValues a[i]! b[i]!
      fields := fields.push field
      yesLines := yesLines ++ ys
      noLines := noLines ++ ns
    return (.record fields, yesLines, noLines)
  | .vector a aView, .vector b bView =>
    if (aView.any (·.symbolic) || bView.any (·.symbolic)) then
      throwError "C++ codegen: branches cannot return borrowed lane arrays"
    let (result, ys, ns) ← joinValues (.record a) (.record b)
    let .record fields _ := result | throwError "C++ codegen: invalid vector join"
    return (.vector fields, ys, ns)
  | .indexed type element _, _ | .indexedWrite type element .., _ =>
    let name ← fresh
    emit s!"{type} {name};"
    let shape := Shape.indexed type element
    let ys ← collectLines (commitValue shape yes name)
    let ns ← collectLines (commitValue shape no name)
    return (.indexed type element name, ys, ns)
  | .optional a av, .optional b bv =>
    let (present, ys, ns) ← joinValues (.scalar "bool" a) (.scalar "bool" b)
    let (_, present) ← scalar present
    let (payload, yv, nv) ← joinValues av bv
    return (.optional present payload, ys ++ yv, ns ++ nv)
  | .borrowed a _, .borrowed b _ =>
    unless a == b do throwError "C++ codegen: branches must retain the same borrowed state"
    return (.borrowed a (← get).stateVersion, #[], #[])
  | _, _ => throwError "C++ codegen: branch shape mismatch"

private partial def checkBorrowedVersion (version : Nat) : Value → GenM Unit
  | .borrowed _ actual =>
    unless actual == version do throwError "C++ codegen: branch returned an old storage snapshot"
  | .record fields _ | .vector fields _ => fields.forM (checkBorrowedVersion version)
  | .optional _ payload | .indexedWrite _ _ _ _ payload => checkBorrowedVersion version payload
  | _ => pure ()

private def checkFocusedReceiver (receiver : String) : GenM Unit := do
  if let some active := (← get).focusedReceiver then
    unless receiver == active do
      throwError "C++ codegen: a focused action may only use its current child storage"

private partial def gatherDestination : Shape → GenM Value
  | .scalar type => do
    unless type == "Vector" || type == "WideVector" || isPackedIndexType type do
      throwError "C++ codegen: gather needs packed samples or packed indices"
    let name ← fresh
    emit (s!"{type} {name}" ++ "{};")
    return .scalar type name
  | .record fields => return .record (← fields.mapM fun (_, field) => gatherDestination field)
  | _ => throwError "C++ codegen: gather needs packed samples or a record of packed samples"

private partial def writeGatherLane (lane : String) (target source : Value)
    (scalarSource : Bool := false) : GenM Unit := do
  match target, source with
  | .scalar dstType target, .scalar srcType source =>
    if scalarSource && dstType == "Vector" && #["Number", "float", "double"].contains srcType then
      if srcType != "Number" then
        emit s!"static_assert(std::is_same_v<Number, {srcType}>, \"packed lanes must match the scalar precision\");"
      emit s!"{target}[{lane}] = {source};"
    else if scalarSource && dstType == "WideVector" && srcType == "double" then
      emit s!"{target}[{lane}] = {source};"
    else if scalarSource && isPackedIndexType dstType && srcType == "size_t" then
      emit s!"{target}[{lane}] = static_cast<std::uint32_t>({source});"
    else if !scalarSource && #["Vector", "WideVector"].contains dstType && srcType == dstType then
      emit s!"{target}[{lane}] = {source}[{lane}];"
    else throwError "C++ codegen: gather lane type mismatch"
  | .record targets, .record sources =>
    unless targets.size == sources.size do throwError "C++ codegen: gather shape mismatch"
    for i in [:targets.size] do writeGatherLane lane targets[i]! sources[i]! scalarSource
  | _, _ => throwError "C++ codegen: gather shape mismatch"

def emitBranch (condition : String) (yes no : GenM Value) : GenM Value := do
  let checked := fun (branch : GenM Value) => do
    let value ← branch
    checkBorrowedVersion (← get).stateVersion value
    return value
  if condition == "true" then return ← checked yes
  if condition == "false" then return ← checked no
  let before := (← get).lines
  let version := (← get).stateVersion
  modify fun s => { s with lines := #[] }
  let yesValue ← checked yes
  let yesLines := (← get).lines
  let yesVersion := (← get).stateVersion
  modify fun s => { s with lines := #[], stateVersion := version }
  let noValue ← checked no
  let noLines := (← get).lines
  modify fun s => { s with lines := before, stateVersion := max yesVersion s.stateVersion }
  let (result, yesAssign, noAssign) ← joinValues yesValue noValue
  emit s!"if ({condition})"
  emit "{"
  for line in yesLines ++ yesAssign do emit (if line.isEmpty then "" else "    " ++ line)
  emit "}"
  emit "else"
  emit "{"
  for line in noLines ++ noAssign do emit (if line.isEmpty then "" else "    " ++ line)
  emit "}"
  emit ""
  return result

def mathIncludes (used : Bool) : Array String :=
  if used then #["#include \"Math.hpp\"", "#include \"MultiChannelNumber.hpp\"", ""] else #[]

private def emissionIncludes (emission : Emission) (storage : Array String := #[]) : Array String :=
  let headers := (storage ++ emission.stateHeaders).toList.eraseDups.toArray
  mathIncludes emission.usesMath ++ headers.map (fun header => s!"#include \"{header}\"")

private def wideIndexAssertion (emission : Emission) : Array String :=
  if emission.usesWideIndices then
    #["    static_assert(std::numeric_limits<std::size_t>::digits >= 64);", ""]
  else #[]

/-- Only exact eighth-cycle phases have a constexpr Math4096 table entry.
Other constants and all runtime phases retain the ordinary lookup path. -/
def eighthCycle (x : Float) : Option Nat := do
  if !x.isFinite then none else
    let phase := x - x.floor
    let index := (phase * 8).toUInt64.toNat
    if index < 8 && phase == Float.ofNat index / 8 then some index else none

def constantEighth (type value : String) : GenM (Option Nat) := do
  let some (single, double) := (← get).constants[value]? | return none
  if type == "float" then return eighthCycle single.toFloat
  if type == "double" || type == "WideVector" then return eighthCycle double
  let a := eighthCycle single.toFloat
  let b := eighthCycle double
  return if a == b then a else none

/-- Scalar exports use the one-lane overload too, preserving target precision
and the same lookup/interpolation path as the multichannel export. -/
def emitTranscendental (operation type value : String) : GenM Value := do
  modify fun s => { s with usesMath := true }
  let packed := packedElementType type
  if operation == "Cos2pi" then
    if let some index ← constantEighth type value then
      return ← temporary type (if let some number := packed then
        s!"{type}::Splat(static_cast<{number}>(Math4096::CosEighth({index})))"
        else s!"static_cast<{type}>(Math4096::CosEighth({index}))")
  if operation == "ExpNegTwoPi" then
    let literal := if type == "Vector" then
        "Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xC90FDBp-21f : 0x1921FB54442D18p-50))"
      else if type == "float" then "0xC90FDBp-21f" else "0x1921FB54442D18p-50"
    let (_, argument) ← scalar (← temporary type s!"(-({literal} * {value}))")
    return ← temporary type (if packed.isSome then s!"{argument}.Exp()" else s!"MultiChannelNumber<{type}, 1>::Splat({argument}).Exp()[0]")
  return ← temporary type (if packed.isSome then s!"Math4096::{operation}({value})"
    else s!"Math4096::{operation}(MultiChannelNumber<{type}, 1>::Splat({value}))[0]")

private def emitBitVec (operation : BitVecLowering) (width : Nat) (values : Array String)
    (packed : Bool := false) : GenM Value := do
  let type := if packed then word32VectorType else bitTableWordType width
  let mask := s!"{2 ^ width - 1}ULL"
  let pack := fun value => if packed then temporary type s!"{type}::FromVector({value})"
    else temporary type s!"static_cast<{type}>(({value}) & {mask})"
  let wide := fun value => s!"static_cast<unsigned long long>({value})"
  match operation, values with
  | .fromNat, #[value] =>
    if packed then temporary type s!"{type}::Splat(static_cast<std::uint32_t>({value}))"
    else pack (wide value)
  | .laneIndices, #[] =>
    unless packed do throwError "C++ codegen: lane indices require packed words"
    temporary type s!"{type}::LaneIndices()"
  | .bitwise op, #[left, right] =>
    if packed then pack s!"{left}.Load() {op} {right}.Load()"
    else temporary type s!"({left} {op} {right})"
  | .wrapping op, #[left, right] =>
    if packed then binaryTemporary type op left right
    else pack s!"{wide left} {op} {wide right}"
  | .complement, #[value] => pack (if packed then s!"~{value}.Load()" else s!"~{wide value}")
  | .shift right, #[value, index] =>
    if width == 0 then return zeroValue (.scalar type)
    let op := if right then ">>" else "<<"
    if packed then
      temporary type s!"({index} < {width} ? {type}::FromVector({value}.Load() {op} {index}) : {type}())"
    else pack (s!"{index} < {width} ? {wide value} {op} {index} : 0ULL")
  | .testBit bounded, #[value, index] =>
    unless !packed do throwError "C++ codegen: bit tests require scalar words"
    if width == 0 then return .scalar "bool" "false"
    let bit := s!"(({wide value} >> {index}) & 1u) != 0"
    let test := if bounded then bit else s!"{index} < {width} && ({bit})"
    temporary "bool" (s!"({test})")
  | _, _ => throwError "C++ codegen: invalid bit vector application"

private def word32Operands (operation : BitVecLowering) : Array String :=
  match operation with
  | .fromNat => #["size_t"]
  | .laneIndices => #[]
  | .bitwise _ | .wrapping _ => #[word32VectorType, word32VectorType]
  | .complement => #[word32VectorType]
  | .shift _ | .testBit _ => #[word32VectorType, "size_t"]

private def emitNumeric (operation : NumericLowering) (type : String) (values : Array String)
    (resultType : String := type) : GenM Value := do
  let packed := packedElementType type
  let vector := packed.isSome
  let literal (single double : String) := if type == "Vector" then
    s!"Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? {single} : {double}))"
    else if type == "WideVector" then s!"WideVector::Splat({double})"
    else if type == "float" then single else double
  match operation, values with
  | .trig method, #[x] => emitTranscendental method type x
  | .expDecay, #[x] => emitTranscendental "ExpNegTwoPi" type x
  | .exp2, #[x] =>
    modify fun s => { s with usesMath := true }
    temporary type (if vector then s!"{x}.Exp2()" else s!"MultiChannelNumber<{type}, 1>::Splat({x}).Exp2()[0]")
  | .log2, #[x] =>
    modify fun s => { s with usesMath := true }
    temporary type (if vector then s!"{x}.Log2()" else s!"MultiChannelNumber<{type}, 1>::Splat({x}).Log2()[0]")
  | .floor, #[x] =>
    modify fun s => { s with usesMath := true }
    temporary type (if vector then s!"{x}.Floor()" else s!"std::floor({x})")
  | .phaseTurns wideDivision, #[y, x] =>
    modify fun s => { s with usesMath := true }
    let radians := s!"Math::ATan2({y}, {x})"
    if wideDivision then
      unless type == "float" do throwError "C++ codegen: wide phase division requires scalar Float32"
      temporary type s!"static_cast<float>(static_cast<double>({radians}) / 0x1921FB54442D18p-50)"
    else temporary type s!"({radians} / {literal "0xC90FDBp-21f" "0x1921FB54442D18p-50"})"
  | .decay, #[x] =>
    modify fun s => { s with usesMath := true }
    let ln1000f ← hexLiteral (6.907755278982137052053974364053 : Float32).toBits.toNat 23 8 127 "f"
    let ln1000 ← hexLiteral (6.907755278982137052053974364053 : Float).toBits.toNat 52 11 1023 ""
    let (_, arg) ← scalar (← temporary type s!"(-({literal ln1000f ln1000} * {x}))")
    temporary type (if vector then s!"{arg}.Exp()" else s!"MultiChannelNumber<{type}, 1>::Splat({arg}).Exp()[0]")
  | .sqrt, #[x] => temporary type (if vector then s!"{x}.Sqrt()" else s!"std::sqrt({x})")
  | .channelMean, #[x] => temporary type s!"{x}.MeanBroadcast()"
  | .tanh, #[x] =>
    -- Preserve the multiplication, FMA and ordered clamp of Tanh.rational.
    let (_, x2) ← scalar (← temporary type s!"({x} * {x})")
    let (_, numerator) ← scalar (← temporary type s!"({x} * ({x2} + {type}::Splat(27)))")
    let (_, denominator) ← scalar (← temporary type
      s!"{type}::FusedMultiplyAdd({x} * {type}::Splat(9), {x}, {type}::Splat(27))")
    let (_, y) ← scalar (← temporary type s!"({numerator} / {denominator})")
    temporary type s!"{type}::Min({type}::Splat(1), {type}::Max({type}::Splat(-1), {y}))"
  | .ifLess, #[a, b, yes, no] =>
    if vector then temporary type s!"{type}::IfLess({a}, {b}, {yes}, {no})"
    else temporary type s!"({a} < {b} ? {yes} : {no})"
  | .fma, #[a, b, c] =>
    let method := if vector then s!"{type}::FusedMultiplyAdd" else "std::fma"
    temporary type s!"{method}({a}, {b}, {c})"
  | .splat, #[x] =>
    unless vector do throwError "C++ codegen: broadcast expects a packed result"
    temporary type s!"{type}::Splat({x})"
  | .splatNat, #[x] =>
    if let some number := packed then
      temporary type s!"{type}::Splat(static_cast<{number}>({x}))"
    else temporary type s!"static_cast<{type}>({x})"
  | .convert, #[x] =>
    if (type == "Number" && resultType == "double") || (type == "double" && resultType == "Number") then
      return ← temporary resultType s!"static_cast<{resultType}>({x})"
    let some number := packedElementType resultType
      | throwError "C++ codegen: unsupported precision conversion from {type} to {resultType}"
    unless vector do throwError "C++ codegen: precision conversion expects a packed operand"
    temporary resultType s!"{x}.template Convert<{number}>()"
  | .anyDifferent, #[x, y] =>
    binaryTemporary "bool" "!=" x y
  | .abs, #[x] => temporary type (if vector then s!"{x}.Abs()" else s!"std::abs({x})")
  | .word32 operation, _ => emitBitVec operation 32 values (packed := true)
  | .libm method result, #[x] => temporary result s!"std::{method}({x})"
  | _, _ => throwError "C++ codegen: invalid native numeric application"

private partial def callArgument : Value → GenM String
  | .scalar _ text => pure text
  | .record fields _ => return "{" ++ String.intercalate ", " (← fields.toList.mapM callArgument) ++ "}"
  | .vector .. => throwError "C++ codegen: a bound call requires packed vectors"
  | .indexed _ _ text => pure text
  | .scratch .. => throwError "C++ codegen: scratch storage cannot be passed to a bound call"
  | value@(.indexedWrite ..) => do callArgument (← materializeArray value)
  | .optional present payload => callArgument (.record #[.scalar "bool" present, payload])
  | .borrowed .. => throwError "C++ codegen: a value binding cannot consume borrowed state"
  | .storage .. => throwError "C++ codegen: native storage is passed through a focused state action"

def emitIndexLoop (count : String) (body : String → GenM Unit) : GenM Unit := do
  if count == "0" then return
  let index ← fresh
  let lines ← collectLines (body index)
  emit s!"for (std::size_t {index} = 0; {index} < {count}; ++{index})"
  emit "{"
  for line in lines do emit (if line.isEmpty then "" else "    " ++ line)
  emit "}"
  emit ""

private def bitTablePlace (size : Nat) (base index : String) : String × String :=
  if size ≤ 64 then (base, index)
  else (s!"{base}[{index} / 64]", s!"({index} % 64)")

private def emitBitTable (size : Nat) (tabulate : (String → Value → GenM Unit) → GenM Unit) :
    GenM Value := do
  let shape := bitTableShape size
  let name ← fresh
  emit (s!"{← cppElementType shape} {name}" ++ "{};")
  tabulate fun index value => do
    let (type, text) ← scalar value
    unless type == "bool" do throwError "C++ codegen: a Boolean table needs Boolean elements"
    let (word, bit) := bitTablePlace size name index
    emit s!"{word} |= static_cast<{bitTableWordType size}>(static_cast<unsigned long long>({text}) << {bit});"
  return readValue shape name

private def readBitTable (size : Nat) (value : Value) (index : String) : GenM Value := do
  let value ← materializeArray value
  let base ← match bitTableShape size, value with
    | .scalar expected, .scalar actual text
    | .indexed expected _, .indexed actual _ text =>
      unless expected == actual do throwError "C++ codegen: Boolean table layout mismatch"
      pure text
    | _, _ => throwError "C++ codegen: expected a packed Boolean table"
  let (word, bit) := bitTablePlace size base index
  return .scalar "bool" s!"(((({word}) >> {bit}) & 1u) != 0)"

private def indexVector (element : Shape) (values : Array Value) (storage : Option AggregatePlace)
    (index : String) : GenM Value := do
  let emission ← get
  if let some place := storage.filter (fun place =>
      place.current emission.stateVersion && emission.canBorrow place.text) then
    return readValue element s!"{place.text}[{index}]" place.packed
  let type ← cppElementType element true
  if (recordFields element).isSome || shapeUsesTuples element then
    modify fun s => { s with usesTuples := true }
  let data ← fresh
  emit s!"std::array<{type}, {values.size}> {data};"
  for i in [:values.size] do
    commitValue element values[i]! s!"{data}[{i}]" true
  return readValue element s!"{data}[{index}]" true

def emitBreak (condition : String) : GenM Unit := do
  if condition == "false" then return
  if condition == "true" then emit "break;"
  else
    emit s!"if ({condition})"
    emit "{"
    emit "    break;"
    emit "}"

partial def renderField (name : String) (shape : Shape) (indent : String) : MetaM (Array String) := do
  let initializer := fun
    | Shape.optional _ => "{}"
    | _ => ""
  if let some fields := recordFields shape then
    let mut lines := #[indent ++ "struct", indent ++ "{"]
    for (name, shape) in fields do
      lines := lines ++ (← renderField name shape (indent ++ "    "))
    return lines ++ #[indent ++ "} " ++ name ++ initializer shape ++ ";", ""]
  let array := match shape with
    | .vector n element => some (toString n, element)
    | .lanes element => some ("Size", element)
    | _ => none
  if let some (n, element) := array then
    if let some fields := recordFields element then
      let elementName := name ++ "_Element"
      let mut lines := #[s!"{indent}struct {elementName}", indent ++ "{"]
      for (field, shape) in fields do
        lines := lines ++ (← renderField field shape (indent ++ "    "))
      return lines ++ #[indent ++ "};", "",
        s!"{indent}std::array<{elementName}, {n}> {name}{initializer element};"]
  return #[s!"{indent}{← cppElementType shape} {name};"]

def renderRecord (name : String) (shape : Shape) (indent : String := "    ") : MetaM (Array String) := do
  let some fields := recordFields shape | throwError "C++ codegen: expected a named State/Input/Output record"
  let mut lines := #[s!"{indent}struct {name}", indent ++ "{"]
  for (name, shape) in fields do
    lines := lines ++ (← renderField name shape (indent ++ "    "))
  return lines ++ #[indent ++ "};", ""]

private partial def erasedFieldType (type : Expr) : MetaM Expr := do
  let type ← whnf type
  if type.isAppOfArity ``Subtype 2 then return ← erasedFieldType type.getAppArgs[0]!
  return type

/-- Preserve the named layout of an exported, closed child without changing
the field shape used when compiling projections and focused actions. -/
private partial def renderOwnedField (name : String) (shape : Shape) (type : Expr)
    (indent path : String) (scopedQueues : Array String) : MetaM (Array String × Array String) := do
  if scopedQueues.contains path then return (#[], #[])
  let type ← erasedFieldType type
  if type.isConstOf ``PUnit then return (#[], #[])
  if let .vector count _ := shape then
    if let .forallE _ _ element _ := type then
      unless element.hasLooseBVars do
        let element ← whnf element
        if let .const record _ := element.getAppFn then
          if let some target := (ownedRecords.getState (← getEnv)).find? record then
            if ← isDefEq element target.type then
              return (#[s!"{indent}std::array<{target.cppName}, {count}> {name};"], #[target.header])
  let .record fields := shape | return (← renderField name shape indent, #[])
  let .const record _ := type.getAppFn | return (← renderField name shape indent, #[])
  if let some target := (ownedRecords.getState (← getEnv)).find? record then
    if ← isDefEq type target.type then
      return (#[s!"{indent}{target.cppName} {name};"], #[target.header])
  let some info := getStructureInfo? (← getEnv) record | return (← renderField name shape indent, #[])
  unless fields.size == info.fieldNames.size do return (← renderField name shape indent, #[])
  withLocalDeclD `owner type fun owner => do
    let mut lines := #[indent ++ "struct", indent ++ "{"]
    let mut headers := #[]
    for i in [:fields.size] do
      let (field, shape) := fields[i]!
      let fieldType ← inferType (.proj record i owner)
      let (members, includes) ← renderOwnedField field shape fieldType (indent ++ "    ")
        (path ++ "." ++ field) scopedQueues
      lines := lines ++ members
      headers := headers ++ includes
    return (lines ++ #[indent ++ "} " ++ name ++ ";", ""], headers)

private def renderOwnedState (shape : Shape) (type : Expr) (scopedQueues : Array String) :
    MetaM (Array String × Array String) := do
  let .record fields := shape | throwError "C++ codegen: an owned State needs record storage"
  let type ← whnf type
  let .const record _ := type.getAppFn | throwError "C++ codegen: an owned State needs a structure type"
  if let some target := (ownedRecords.getState (← getEnv)).find? record then
    if ← isDefEq type target.type then
      return (#[s!"    using State = {target.cppName};", ""], #[target.header])
  withLocalDeclD `owner type fun owner => do
    let mut lines := #["    struct State", "    {"]
    let mut headers := #[]
    for i in [:fields.size] do
      let (field, shape) := fields[i]!
      let fieldType ← inferType (.proj record i owner)
      let (members, includes) ← renderOwnedField field shape fieldType "        " ("state." ++ field) scopedQueues
      lines := lines ++ members
      headers := headers ++ includes
    return (lines ++ #["    };", ""], headers)

private partial def renderModuleInputField (name : String) (shape : Shape) (type : Expr)
    (indent : String) (parameters : Array String) : MetaM (Array String × Array String) := do
  let type ← erasedFieldType type
  if type.getAppFn.isConstOf `SmartGridOne.Encoders then
    return (#[s!"{indent}EncoderReader {name};"], parameters.push "EncoderReader")
  if type.getAppFn.isConstOf `SmartGridOne.BorrowedInput then
    let parameter := "Borrowed" ++ toString parameters.size
    let borrowed := Shape.record #[("m_value", .scalar s!"const {parameter}&")]
    return (← renderField name borrowed indent, parameters.push parameter)
  let .record fields := shape | return (← renderField name shape indent, parameters)
  let .const record _ := type.getAppFn | return (← renderField name shape indent, parameters)
  let some info := getStructureInfo? (← getEnv) record | return (← renderField name shape indent, parameters)
  unless fields.size == info.fieldNames.size do return (← renderField name shape indent, parameters)
  withLocalDeclD `input type fun input => do
    let mut lines := #[indent ++ "struct", indent ++ "{"]
    let mut parameters := parameters
    for i in [:fields.size] do
      let (field, fieldShape) := fields[i]!
      let fieldType ← inferType (.proj record i input)
      let (members, next) ← renderModuleInputField field fieldShape fieldType (indent ++ "    ") parameters
      lines := lines ++ members
      parameters := next
    return (lines ++ #[indent ++ "} " ++ name ++ ";", ""], parameters)

private def renderModuleInput (shape : Shape) (input : Expr) : MetaM (Array String × Array String) := do
  let .record fields := shape | throwError "C++ codegen: a module Input needs record storage"
  let .const record _ := (← whnf (← inferType input)).getAppFn
    | throwError "C++ codegen: a module Input needs a structure type"
  let mut lines := #["    struct Input", "    {"]
  let mut parameters := #[]
  for i in [:fields.size] do
    let (field, fieldShape) := fields[i]!
    let fieldType ← inferType (.proj record i input)
    let (members, next) ← renderModuleInputField field fieldShape fieldType "        " parameters
    lines := lines ++ members
    parameters := next
  return (lines ++ #["    };", ""], parameters)

/-- A callable's adapter gives each aggregate field a const reference.
The callee's structural input contract is shared with the owning Input. -/
private def renderViewAdapter (input : Shape) (output : String) : Array String := Id.run do
  let .record fields := input | return #[]
  if fields.all (isScalarField ·.2) then return #[]
  let mut types := #[]
  let mut members := #[]
  let mut parameters := #[]
  let mut arguments := #[]
  for i in [:fields.size] do
    let (name, shape) := fields[i]!
    let parameter := "field" ++ toString i
    let type := match shape with
      | .scalar type => type
      | _ => s!"const Field{i}&"
    unless isScalarField shape do types := types.push s!"Field{i}"
    members := members.push s!"        {type} {name};"
    parameters := parameters.push s!"{type} {parameter}"
    arguments := arguments.push parameter
  let templateDecl := "    template<" ++ String.intercalate ", " (types.toList.map ("typename " ++ ·)) ++ ">"
  let templateArgs := String.intercalate ", " types.toList
  let parameterList := String.intercalate ", " parameters.toList
  let argumentList := String.intercalate ", " arguments.toList
  return #[templateDecl, "    struct InputView", "    {"] ++ members ++ #["    };", "",
    templateDecl, s!"    static {output} EvaluateFields({parameterList})", "    {",
    "        return Evaluate(InputView<" ++ templateArgs ++ ">{" ++ argumentList ++ "});",
    "    }", ""]

private def sameStatePlace (text target : String) : GenM Bool := do
  let emission ← get
  return text == target || emission.liveSnapshot text == some target

/-- Collect changed leaves, capturing projected reads before committing them.
An identity projection is omitted, including unchanged process coefficients. -/
partial def changedAssignments (shape : Shape) (value : Value) (target : String)
    (owned : Bool := false) (packed : Bool := false) (source := target) : GenM (Array String) := do
  match shape, value with
  | .scalar type, .scalar type' text =>
    unless type == type' do throwError "C++ codegen: updated field type mismatch"
    if ← sameStatePlace text source then return #[]
    let (_, saved) ← scalar (← savedScalar type text)
    return #[s!"{target} = {saved};"]
  | .record fields, .record values _ =>
    unless fields.size == values.size do throwError "C++ codegen: updated record shape mismatch"
    let mut lines := #[]
    for i in [:fields.size] do
      lines := lines ++ (← changedAssignments fields[i]!.2 values[i]!
        (memberPlace target fields[i]!.1 i packed) owned packed (memberPlace source fields[i]!.1 i packed))
    return lines
  | .optional shape, .optional present payload =>
    changedAssignments (.record (optionFields shape)) (.record #[.scalar "bool" present, payload])
      target owned packed source
  | .vector n element, .vector values _ =>
    unless n == values.size do throwError "C++ codegen: updated vector shape mismatch"
    let mut lines := #[]
    for i in [:n] do
      lines := lines ++ (← changedAssignments element values[i]! s!"{target}[{i}]" owned packed s!"{source}[{i}]")
    return lines
  | .lanes _, .vector _ (some view) =>
    unless view.symbolic && view.text == source do
      throwError "C++ codegen: lane arrays are borrowed read-only"
    return #[]
  | .indexed type _, .indexed type' _ text =>
    unless type == type' do throwError "C++ codegen: updated array type mismatch"
    if ← sameStatePlace text source then return #[]
    let (_, saved) ← scalar (← savedScalar type text)
    return #[s!"{target} = {saved};"]
  | .storage type _, .storage type' text =>
    unless type == type' && text == source do
      throwError "C++ codegen: native storage must be updated through a focused action"
    return #[]
  | .indexed type element, .indexedWrite type' _ base index next =>
    unless type == type' do throwError "C++ codegen: updated array type mismatch"
    if owned && (← sameStatePlace base source) then
      -- Preserve the read path even if its write index needs a saved temporary.
      let (_, savedIndex) ← scalar (← savedScalar "size_t" index)
      return ← changedAssignments element next s!"{target}[{savedIndex}]" owned true s!"{source}[{index}]"
    changedAssignments shape (← materializeArray value) target owned packed source
  | _, _ => throwError "C++ codegen: updated result shape mismatch at {target}"

private def snapshotScalar (type text : String) (stateRead : Bool) : GenM Value := do
  if (← get).readOnlyReceivers.any (fun field =>
      text == field || text.startsWith (field ++ ".") || text.startsWith (field ++ "[")) then
    return .scalar type text
  let saved ← savedScalar type text
  if stateRead then
    let (_, name) ← scalar saved
    modify fun s => {s with stateSnapshots := s.stateSnapshots.insert name (s.stateVersion, text)}
  return saved

/-- Capture projected leaves while reusing existing saved expression values. -/
partial def snapshot (value : Value) (stateRead : Bool := false) : GenM Value := do
  let version := (← get).stateVersion
  let origin := fun (place : Option AggregatePlace) =>
    if stateRead then place.map (fun source => {source with version := some version}) else none
  match value with
  | .scalar type text => snapshotScalar type text stateRead
  | .record fields place => return .record (← fields.mapM (snapshot · stateRead)) (origin place)
  | .vector fields place =>
    if place.any (·.symbolic) && !stateRead then
      throwError "C++ codegen: lane arrays cannot be saved by value"
    return .vector (← fields.mapM (snapshot · stateRead)) (origin place)
  | .indexed type element text =>
    let (_, saved) ← scalar (← snapshotScalar type text stateRead)
    return .indexed type element saved
  | value@(.scratch ..) => return value
  | value@(.indexedWrite ..) => snapshot (← materializeArray value)
  | .optional present payload =>
    let (_, present) ← scalar (← snapshotScalar "bool" present stateRead)
    return .optional present (← snapshot payload stateRead)
  | .borrowed .. => throwError "C++ codegen: borrowed state cannot be saved by value"
  | .storage .. => throwError "C++ codegen: focus on a field to read state containing native storage"

def initializeLoopValue (shape : Shape) (initial : Value) : GenM String := do
  let name := "loop_" ++ (← fresh)
  let type ← match shape with
    | .record _ | .optional _ =>
      let type := name ++ "_Type"
      for line in ← renderRecord type shape "" do emit line
      pure type
    | _ => cppElementType shape
  emit s!"[[maybe_unused]] {type} {name};"
  commitValue shape initial name
  return name

inductive Destination where
  | value
  | state (shape : Shape) (receiver : String)
  | stateAndResult (shape : Shape) (receiver : String)
  | action (shape : Shape) (receiver : String)

private partial def hasIndexedField : Shape → Bool
  | .indexed .. => true
  | .record fields => fields.any (fun (_, field) => hasIndexedField field)
  | _ => false

private partial def binderUses (value : Expr) (index : Nat := 0) : Nat :=
  match value with
  | .bvar i => if i == index then 1 else 0
  | .app f x => binderUses f index + binderUses x index
  | .lam _ type body _ | .forallE _ type body _ => binderUses type index + binderUses body (index + 1)
  | .letE _ type item body _ =>
    binderUses type index + binderUses item index + binderUses body (index + 1)
  | .mdata _ inner | .proj _ _ inner => binderUses inner index
  | _ => 0

private def forwardsState (destination : Destination) : Bool :=
  match destination with
  | .state shape _ | .stateAndResult shape _ => hasIndexedField shape
  | _ => false

/-- Capture the inputs of a tabulation before writing any of its destinations.
In particular, a tabulation can read another slot of the array it replaces. -/
private def captureTabulation (body : Expr) (locals : Locals) : GenM (Option Locals) := do
  let before ← get
  try
    let values ← locals.mapM fun (id, value) => do
      if (body.find? (fun expr => expr.isFVar && expr.fvarId! == id)).isSome then
        return (id, ← snapshot value)
      return (id, value)
    return some values
  catch _ =>
    set before
    return none

private def writeState (shape : Shape) (receiver : String) (value : Value) : GenM Unit := do
  for assignment in ← changedAssignments shape value receiver true (← get).packedReceiver do
    emit assignment

private def finishAction (shape : Shape) (receiver : String) (result : Value) : GenM Value := do
  let value ← selectField result 0
  let value ← match value with
    | .borrowed source version =>
      checkBorrowedVersion (← get).stateVersion (.borrowed source version)
      snapshot (readValue shape source (← get).packedReceiver) true
    | _ => pure value
  let next ← selectField result 1
  if let .borrowed source version := next then
    unless source == receiver do throwError "C++ codegen: action changed its storage receiver"
    checkBorrowedVersion (← get).stateVersion next
    return .record #[value, .borrowed receiver version]
  let result ← snapshot value
  writeState shape receiver next
  let version := (← get).stateVersion + 1
  modify fun s => {s with stateVersion := version}
  return .record #[result, .borrowed receiver version]

private def focusedField (parentType getter setter : Expr) : MetaM Nat := do
  let parentType ← whnf parentType
  let .const name _ := parentType.getAppFn
    | throwError "C++ codegen: focus expects a structure parent"
  let some info := getStructureInfo? (← getEnv) name
    | throwError "C++ codegen: focus expects a structure parent"
  withLocalDeclD `parent parentType fun parent => do
    let childType ← inferType (mkApp getter parent)
    withLocalDeclD `child childType fun child => do
      let projection := mkApp getter parent
      let updated := mkApp2 setter parent child
      for index in [:info.fieldNames.size] do
        let field := Expr.proj name index parent
        unless ← isDefEq projection field do continue
        for other in [:info.fieldNames.size] do
          let expected := if other == index then child else .proj name other parent
          unless ← isDefEq (.proj name other updated) expected do
            throwError "C++ codegen: focus setter must replace only the selected field"
        return index
      throwError "C++ codegen: focus getter must select a direct field"

private partial def projectionPath (parent projection : Expr) : MetaM (List Nat) := do
  if ← isDefEq parent projection then return []
  let .proj _ index source ← whnf projection
    | throwError "C++ codegen: scoped storage getter must select a record field"
  return (← projectionPath parent source) ++ [index]

private def scopedVectorField (parentType childType getter setter : Expr) (shape : Shape)
    (receiver : String) : MetaM (String × Shape) :=
  withLocalDeclD `parent parentType fun parent =>
    withLocalDeclD `child childType fun child => do
      let path ← projectionPath parent (mkApp getter parent)
      if path.isEmpty then throwError "C++ codegen: scoped storage needs a field of its parent"
      let mut before := parent
      let mut after := mkApp2 setter parent child
      let mut shape := shape
      let mut receiver := receiver
      for index in path do
        let .const name _ := (← whnf (← inferType before)).getAppFn
          | throwError "C++ codegen: scoped storage needs a structure parent"
        let .record fields := shape | throwError "C++ codegen: scoped storage needs record storage"
        for other in [:fields.size] do
          if other != index then
            unless ← isDefEq (.proj name other after) (.proj name other before) do
              throwError "C++ codegen: scoped storage setter changed another field"
        before := .proj name index before
        after := .proj name index after
        let (field, childShape) := fields[index]!
        receiver := s!"{receiver}.{field}"
        shape := childShape
      unless ← isDefEq after child do
        throwError "C++ codegen: scoped storage setter did not install the selected field"
      return (receiver, shape)

partial def evaluate (expression : Expr) (locals : Locals)
    (destination : Destination := .value) : GenM Value := do
  let effects := if (← get).stateDialect then stateBindings else #[]
  let stateCalls := (← get).stateCalls
  let viewCalls := (← get).viewCalls
  let opaqueCalls := effects.map (·.source) ++ stateCalls.map (·.1) ++ viewCalls.map (·.1) ++
    (if (← get).stateDialect then #[``StateT.get] else #[]) ++
    (if (← get).recordState.isSome then
      #[``StateT.bind, ``StateT.set, ``StateT.modifyGet, ``DSP.focus, ``DSP.focusWith,
        ``DSP.focusWithRead, ``DSP.focusIndexed, ``DSP.focusElement, ``DSP.focusFunctionElement] else #[]) ++
    (if (← get).boundedIndices then #[``Nat.decEq, ``Nat.beq, ``Decidable.decide] else #[])
  let e ← expose expression opaqueCalls
  if (← get).laneCount == some e then return .scalar "size_t" "Size"
  -- A subtype has the storage of its value. Forward the destination before
  -- considering record constructors so its proof can never become a field.
  if e.isAppOfArity ``Subtype.mk 4 then
    return ← evaluate e.getAppArgs[2]! locals destination
  -- Tail branches of an update write into the record directly. This keeps
  -- writes that belong to one branch out of the common continuation.
  let inTail := match e with
    | .letE .. => true
    | _ => e.getAppFn.isConstOf ``ite || e.getAppFn.isConstOf ``dite ||
      (forwardsState destination &&
        #[``Prod.rec, ``Option.rec, ``cond].any e.getAppFn.isConstOf) ||
      (e.isAppOfArity ``Vector.ofFn 3 && (match destination with
        | .state (.indexed ..) _ => true
        | _ => false)) ||
      (e.getAppFn.isConstOf ``StateT.bind && (match destination with | .action .. => true | _ => false))
  unless inTail do
    match destination with
    | .value => pure ()
    | .action shape receiver => return ← finishAction shape receiver (← evaluate e locals)
    | .state shape receiver =>
      if let .record fields := shape then
        if let some selected := fields.findIdx? (hasIndexedField ·.2) then
          if let .const constructor _ := e.getAppFn then
            if let .ctorInfo info ← getConstInfo constructor then
              let args := e.getAppArgs
              if fields.size == info.numFields && args.size == info.numParams + fields.size then
                -- Save sibling values first. The selected field may write directly.
                let mut stores := #[]
                for i in [:fields.size] do
                  unless i == selected do
                    let (field, fieldShape) := fields[i]!
                    let value ← evaluate args[info.numParams + i]! locals
                    let packed := (← get).packedReceiver
                    stores := stores ++ (← changedAssignments fieldShape value (memberPlace receiver field i packed) true packed)
                let (field, fieldShape) := fields[selected]!
                let field := memberPlace receiver field selected (← get).packedReceiver
                let _ ← evaluate args[info.numParams + selected]! locals (.state fieldShape field)
                for store in stores do emit store
                return .record #[]
      writeState shape receiver (← evaluate e locals)
      return .record #[]
    | .stateAndResult shape receiver =>
      if e.isAppOfArity ``Prod.mk 4 then
        let args := e.getAppArgs
        let result ← snapshot (← evaluate args[2]! locals)
        let _ ← evaluate args[3]! locals (.state shape receiver)
        return result
      let pair ← evaluate e locals
      let result ← snapshot (← selectField pair 0)
      writeState shape receiver (← selectField pair 1)
      return result
  if let .proj name index (.fvar instanceId) := e.getAppFn then
    if (← get).arithmetic.contains instanceId then
      let args := e.getAppArgs
      let instanceType ← whnf (← inferType (.fvar instanceId))
      let type ← scalarType instanceType.getAppArgs[0]! (← get).numberType
      if name == ``OfNat then
        return ← floatLiteral ``OfNat.ofNat #[instanceType.getAppArgs[1]!] type
      if name == ``OfScientific then
        return ← floatLiteral ``OfScientific.ofScientific args type
      let operands ← args.mapM fun arg => do scalar (← evaluate arg locals)
      let values := operands.map Prod.snd
      if let some operation := (arithmeticLowerings.find? name).bind (·[index]?) then
        let resultType ← scalarType (← inferType e) (← get).numberType
        if let .word32 operation := operation then
          unless resultType == word32VectorType && operands.map Prod.fst == word32Operands operation do
            throwError "C++ codegen: packed word operation has incompatible types"
          return ← emitNumeric (.word32 operation) resultType values resultType
        let expected := match operation with
          | .splat => packedElementType type
          | .splatNat => some "size_t"
          | .ifLess => some resultType
          | .convert => if name == ``DSP.Widening && type == "Number" then
                if resultType == "double" then some "Number" else if resultType == "Number" then some "double" else none
              else if type != "Vector" then none
              else if resultType == "WideVector" then some "Vector"
              else if name == ``DSP.Word32Lanes && resultType == "Vector" then some word32VectorType
              else if resultType == "Vector" then some "WideVector" else none
          | _ => some type
        unless expected.isSome && operands.all (fun operand => some operand.1 == expected) do
          throwError "C++ codegen: generic operation {name} has incompatible operand types"
        let operandType := match operation with
          | .convert => operands[0]!.1
          | .ifLess => resultType
          | _ => type
        return ← emitNumeric operation operandType values resultType
      unless operands.all (fun operand => operand.1 == type) do
        throwError "C++ codegen: generic arithmetic operand type mismatch"
      if name == ``Neg && values.size == 1 then
        return ← negativeTemporary type values[0]!
      if let some (_, op) := #[(``Add, "+"), (``Sub, "-"), (``Mul, "*"), (``Div, "/")].find?
          (fun item => item.1 == name) then
        unless values.size == 2 do throwError "C++ codegen: invalid generic arithmetic application"
        return ← binaryTemporary type op values[0]! values[1]!
      throwError "C++ codegen: unsupported generic arithmetic {e}"
  match e with
  | .lit (.natVal n) =>
    unless (← get).boundedIndices do
      throwError "C++ codegen: runtime natural values require the bounded buffer backend"
    unless n < 2 ^ 64 do throwError "C++ codegen: natural literal exceeds native storage"
    if n ≥ 2 ^ 32 then modify fun s => {s with usesWideIndices := true}
    if n ≥ 2 ^ 63 then
      return .scalar "size_t" s!"{n}ULL"
    return .scalar "size_t" s!"{n}"
  | .fvar id =>
    let some (_, value) := locals.find? (fun item => item.1 == id)
      | throwError "C++ codegen: unbound variable {e}"
    return value
  | .lam _ domain _ _ =>
    let indices ← tableDomain domain
    let n := indices.size
    let .forallE _ _ codomain _ ← whnf (← inferType e)
      | throwError "C++ codegen: expected a function type"
    if (← whnf codomain).isConstOf ``Bool then
      return ← emitBitTable n fun store => do
        if (← get).boundedIndices then
          emitIndexLoop (toString n) fun index =>
            withLocal `index domain fun var => do
              let text := if indices.nativeIndex == "unsigned" then s!"static_cast<unsigned>({index})" else index
              store index (← evaluate (mkApp e var) ((var.fvarId!, .scalar indices.nativeIndex text) :: locals))
        else
          for i in [:n] do
            let index ← indices.literal domain i
            store (toString i) (← evaluate (mkApp e index) locals)
    if n > 256 then
      if let .fin _ := indices then
        let tabulated ← mkAppOptM ``Vector.ofFn #[some (mkNatLit n), some codomain, some e]
        return ← evaluate tabulated locals destination
    let mut values := #[]
    for i in [:n] do
      let index ← indices.literal domain i
      values := values.push (← evaluate (mkApp e index) locals)
    return .vector values
  | .letE name type value body _ =>
    if (← whnf type).isForall || (← isProp type) then
      return ← evaluate (body.instantiate1 value) locals destination
    if forwardsState destination && binderUses body == 1 then
      let bound ← expose value opaqueCalls
      let forward ← if bound.getAppFn.isConstOf ``ite || bound.getAppFn.isConstOf ``dite then
        try pure (hasIndexedField (← fieldShape type (← get).numberType)) catch _ => pure false
      else pure (bound.isAppOfArity ``Vector.ofFn 3)
      if forward then
        return ← evaluate (body.instantiate1 bound) locals destination
    let value ← evaluate value locals
    withLocal name type fun bound =>
      evaluate (body.instantiate1 bound) ((bound.fvarId!, value) :: locals) destination
  | .proj record index value =>
    let value ← evaluate value locals
    if record == ``Subtype && index == 0 then return value
    if (record == ``Index.StoredFin || record == ``Index.StoredTag) && index == 0 then
      let (type, text) ← scalar value
      let result := if record == ``Index.StoredFin then "size_t" else "unsigned"
      unless type == "std::int16_t" || type == "std::uint16_t" || type == "std::uint8_t" do
        throwError "C++ codegen: expected stored index or tag"
      return ← temporary result s!"static_cast<{result}>({text})"
    if record == ``Rat && index < 2 then
      let (type, text) ← scalar value
      unless type == rationalWord do throwError "C++ codegen: expected a rational value"
      modify fun s => {s with usesRational := true}
      if index == 0 then return ← temporary "std::int64_t" s!"{text}.m_numerator"
      return ← temporary "size_t" s!"static_cast<size_t>({text}.m_denominator)"
    if record == ``BitVec && index == 0 then
      let (type, text) ← scalar value
      if type == "unsigned long long" then
        emit "static_assert(std::numeric_limits<std::size_t>::digits >= 64);"
      return ← temporary "size_t" s!"static_cast<size_t>({text})"
    if record == ``PackedIndex && index == 0 then
      let (type, text) ← scalar value
      unless isPackedIndexType type do throwError "C++ codegen: expected packed indices"
      return .vector #[] (some {text, symbolic := true})
    if record == ``Fin && index == 0 then
      let (type, _) ← scalar value
      unless type == "size_t" do throwError "C++ codegen: expected a bounded index"
      return value
    if let .borrowed receiver version := value then
      checkFocusedReceiver receiver
      checkBorrowedVersion (← get).stateVersion (.borrowed receiver version)
      let some (.record fields) := (← get).recordState
        | throwError "C++ codegen: a borrowed field read needs its focused record layout"
      let some (field, .scalar type) := fields[index]?
        | throwError "C++ codegen: focus before reading borrowed projection {record}.{index} of {receiver}"
      return ← snapshot (.scalar type (memberPlace receiver field index (← get).packedReceiver)) true
    let .record .. := value | throwError "C++ codegen: cannot project field {index} of {record} in {e}"
    selectField value index
  | _ =>
    if !e.getAppFn.isConst && e.isApp then
      let mut value ← evaluate e.getAppFn locals
      let mut fnType ← inferType e.getAppFn
      for arg in e.getAppArgs do
        let .forallE _ domain body _ ← whnf fnType
          | throwError "C++ codegen: expected a finite function type"
        let domain ← whnf domain
        if let .scalar type packed := value then
          let element := if type.startsWith "MultiChannelNumber<float, " then some "float" else packedElementType type
          if let some laneType := element.filter (fun _ => domain.isAppOfArity ``Fin 1) then
            fnType := body.instantiate1 arg
            let ("size_t", index) ← scalar (← evaluate arg locals)
              | throwError "C++ codegen: expected a bounded packed lane index"
            value ← temporary laneType s!"{packed}[{index}]"
            continue
        if let .vector _ (some place) := value then
          if place.symbolic then
            fnType := body.instantiate1 arg
            let emission ← get
            unless emission.boundedIndices && place.current emission.stateVersion &&
                emission.canBorrow place.text do
              throwError "C++ codegen: lane array is not available for bounded indexing"
            let ("size_t", index) ← scalar (← evaluate arg locals)
              | throwError "C++ codegen: expected a bounded lane index"
            let element ← fieldShape fnType emission.numberType (laneCount := emission.laneCount)
            let selected := readValue element s!"{place.text}[{index}]" place.packed
            value ← if place.version.isSome then snapshot selected true else pure selected
            continue
        let indices ← tableDomain domain
        let size := indices.size
        fnType := body.instantiate1 arg
        let literal ← match indices with
          | .fin _ => pure (natLiteral (← expose (← mkAppM ``Fin.val #[arg]) opaqueCalls))
          | .enumeration constructors => do
            let indexExpr ← expose arg opaqueCalls
            pure (indexExpr.constName?.bind constructors.idxOf?)
        let isBool := (← whnf fnType).isConstOf ``Bool
        if let (false, .vector elements _, some i) := (isBool, value, literal) then
          let some element := elements[i]? | throwError "C++ codegen: vector index out of bounds"
          value := element
        else
          let indexText ← match literal with
            | some i => pure (toString i)
            | none => do
              let (type, text) ← scalar (← evaluate arg locals)
              unless type == indices.nativeIndex do throwError "C++ codegen: expected a bounded table index"
              pure text
          if isBool then
            value ← readBitTable size value indexText
          else if let .indexed _ element array := value then
            let emission ← get
            value ← if let some source := emission.liveSnapshot array then
              snapshot (readValue element s!"{source}[{indexText}]" true) true
            else pure (readValue element s!"{array}[{indexText}]" true)
          else
            let .vector elements storage := value | throwError "C++ codegen: expected a fixed vector"
            let element ← fieldShape fnType (← get).numberType (laneCount := (← get).laneCount)
            let version := (← get).stateVersion
            let storage := storage.filter (·.current version)
            let selected ← indexVector element elements storage indexText
            value ← if storage.any (·.version.isSome) then snapshot selected true else pure selected
      return value
    let .const name _ := e.getAppFn
      | throwError "C++ codegen: unsupported expression {e}"
    let args := e.getAppArgs
    if name == ``Index.StoredFin.mk || name == ``Index.StoredTag.mk then
      let some type ← storedIndexType (← whnf (← inferType e))
        | throwError "C++ codegen: expected stored index or tag"
      let index := if name == ``Index.StoredFin.mk then 2 else 1
      let (_, value) ← scalar (← evaluate args[index]! locals)
      return ← temporary type s!"static_cast<{type}>({value})"
    if name == ``Index.hostOrdinal && args.size == 2 then
      let (type, value) ← scalar (← evaluate args[1]! locals)
      unless type == "unsigned" || type == "size_t" do
        throwError "C++ codegen: a host ordinal needs an enum or bounded index"
      return ← temporary type s!"static_cast<{type}>({value})"
    if name == ``Index.shiftLeftBounded && args.size == 3 then
      let width ← bitVecWidth args[0]!
      let type := bitTableWordType width
      let (source, value) ← scalar (← evaluate args[1]! locals)
      let (count, index) ← scalar (← evaluate args[2]! locals)
      unless 0 < width && width ≤ 64 && source == type && count == "size_t" do
        throwError "C++ codegen: a bounded shift needs a native word and a bounded index"
      return ← temporary type
        s!"static_cast<{type}>((static_cast<unsigned long long>({value}) << {index}) & {2 ^ width - 1}ULL)"
    if name == ``DSP.anyFlag && args.size == 3 then
      let .lit (.natVal width) ← whnf args[0]!
        | throwError "C++ codegen: a packed flag test needs a literal width"
      let (type, flags) ← scalar (← evaluate args[1]! locals)
      unless width ≤ 64 && type == bitTableWordType width do
        throwError "C++ codegen: a packed flag test needs one native flag word"
      return ← temporary "bool" s!"({flags} != 0)"
    if name == ``DSP.setFlag && args.size == 5 then
      let .lit (.natVal width) ← whnf args[0]!
        | throwError "C++ codegen: packed flag update needs a literal width"
      let (type, flags) ← scalar (← evaluate args[1]! locals)
      let (indexType, index) ← scalar (← evaluate args[2]! locals)
      let (valueType, value) ← scalar (← evaluate args[3]! locals)
      unless width ≤ 64 && type == bitTableWordType width && indexType == "size_t" && valueType == "bool" do
        throwError "C++ codegen: packed flag update needs a native word, bounded index, and flag"
      let (_, mask) ← scalar (← temporary type s!"static_cast<{type}>(1ULL << {index})")
      return ← temporary type s!"static_cast<{type}>({value} ? {flags} | {mask} : {flags} & ~{mask})"
    if name == `SmartGridOne.BorrowedInput.observe && args.size == 5 then
      let .record _ (some input) ← evaluate args[2]! locals
        | throwError "C++ codegen: a read-only action needs a borrowed input field"
      let owner := input.text ++ ".m_value"
      let outer ← get
      let shape ← fieldShape args[0]! outer.numberType (nativeStorage := true) (laneCount := outer.laneCount)
      let receiver ← fresh
      emit s!"const auto& {receiver} = {owner};"
      modify fun s => {s with recordState := some shape, focusedReceiver := some receiver}
      let result ← withLocal `readOnly args[0]! fun source => do
        let same ← mkEq source (mkApp2 (mkConst `SmartGridOne.BorrowedInput.value) args[0]! args[2]!)
        withLocal `same same fun proof =>
          evaluate (mkApp2 args[3]! source proof)
            ((source.fvarId!, .borrowed receiver outer.stateVersion) :: locals) (.action shape receiver)
      let .borrowed updated version ← selectField result 1
        | throwError "C++ codegen: a read-only action must return the borrowed input"
      unless updated == receiver && version == (← get).stateVersion do
        throwError "C++ codegen: a read-only action returned an old snapshot"
      modify fun s => {s with
        recordState := outer.recordState
        focusedReceiver := outer.focusedReceiver
        stateVersion := outer.stateVersion}
      return ← selectField result 0
    if name == ``DSP.retryRead && args.size == 5 then
      let .borrowed receiver version ← evaluate args[3]! locals
        | throwError "C++ codegen: a retrying read needs borrowed state"
      checkBorrowedVersion (← get).stateVersion (.borrowed receiver version)
      let some storage := (← get).recordState
        | throwError "C++ codegen: a retrying read needs record storage"
      let .scalar resultType ← fieldShape args[1]! (← get).numberType (laneCount := (← get).laneCount)
        | throwError "C++ codegen: a retrying read needs a scalar payload"
      let output ← fresh
      emit s!"{resultType} {output};"
      let body ← collectLines <| withLocal `state args[0]! fun state => do
        let result ← evaluate (mkApp args[2]! state)
          ((state.fvarId!, .borrowed receiver version) :: locals) (.action storage receiver)
        let .optional accepted payload ← selectField result 0
          | throwError "C++ codegen: a retrying read needs an optional result"
        let (_, payload) ← scalar payload
        let .borrowed updated current ← selectField result 1
          | throwError "C++ codegen: a retrying read must return its storage"
        unless updated == receiver && current == (← get).stateVersion do
          throwError "C++ codegen: a retrying read returned an old storage snapshot"
        emit s!"if ({accepted})"
        emit "{"
        emit s!"    {output} = {payload};"
        emit "    break;"
        emit "}"
      emit "for (;;)"
      emit "{"
      for line in body do emit (if line.isEmpty then "" else "    " ++ line)
      emit "}"
      return .record #[.scalar resultType output, .borrowed receiver (← get).stateVersion]
    if ((name == ``Fin.foldl || name == ``DSP.foldUntil) && args.size == 4) ||
        ((name == ``Fin.foldlM || name == ``DSP.foldUntilM) && args.size == 7) then
      let monadic := name == ``Fin.foldlM || name == ``DSP.foldUntilM
      let earlyExit := name == ``DSP.foldUntilM
      let offset := if monadic then 3 else 1
      let countExpr := args[offset]!
      let count ← if let .lit (.natVal count) ← expose countExpr then
        unless count < 2 ^ 64 do throwError "C++ codegen: finite fold count exceeds native storage"
        if count ≥ 2 ^ 32 then modify fun s => {s with usesWideIndices := true}
        pure (if count ≥ 2 ^ 63 then s!"{count}ULL" else toString count)
      else do
        let (type, count) ← scalar (← evaluate countExpr locals)
        unless type == "size_t" do throwError "C++ codegen: finite fold requires a bounded count"
        let (_, saved) ← scalar (← savedScalar type count)
        pure saved
      let accType := args[if monadic then 1 else 0]!
      let shape ← fieldShape accType (← get).numberType (laneCount := (← get).laneCount)
      let initial ← evaluate args[offset + 2]! locals
      let acc ← initializeLoopValue shape initial
      let accValue := readValue shape acc
      if name == ``DSP.foldUntil then
        emitIndexLoop count fun _ => withLocal `acc accType fun accVar => do
          let .optional done next ← evaluate (mkApp args[2]! accVar) ((accVar.fvarId!, accValue) :: locals)
            | throwError "C++ codegen: bounded traversal expects a ForInStep result"
          for line in ← changedAssignments shape next acc true do emit line
          emitBreak done
        return accValue
      let indexType ← mkAppM ``Fin #[countExpr]
      let state ← if monadic then do
        let stateType ← inferType args[6]!
        let monad ← mkAppM ``StateM #[stateType]
        unless ← isDefEq args[0]! monad do
          throwError "C++ codegen: monadic finite folds require StateM"
        let standard ← synthInstance (← mkAppM ``Monad #[monad])
        unless ← isDefEq args[2]! standard do
          throwError "C++ codegen: finite fold requires the standard StateM instance"
        let initial ← evaluate args[6]! locals
        checkBorrowedVersion (← get).stateVersion initial
        let owned ← match initial with
          | .borrowed .. => pure none
          | _ =>
            let shape ← fieldShape stateType (← get).numberType (laneCount := (← get).laneCount)
            let target ← initializeLoopValue shape initial
            pure (some (shape, target))
        let value ← match initial, owned with
          | .borrowed receiver version, _ => do
            if count == "0" then return initial
            -- Only the loop-carried handle denotes the state of this iteration.
            let version := version + 1
            modify fun s => {s with stateVersion := version}
            pure (.borrowed receiver version)
          | _, some (shape, target) => pure (readValue shape target)
          | _, none => throwError "C++ codegen: missing owned loop storage"
        pure (some (stateType, value, owned))
      else pure none
      emitIndexLoop count fun index =>
        withLocal `acc accType fun accVar =>
          withLocal `index indexType fun indexVar => do
            let locals := (accVar.fvarId!, accValue) :: (indexVar.fvarId!, .scalar "size_t" index) :: locals
            let step := if earlyExit then mkApp args[offset + 1]! accVar
              else mkApp2 args[offset + 1]! accVar indexVar
            if let some (stateType, stateValue, owned) := state then
              withLocal `state stateType fun stateVar => do
                let target := match stateValue, (← get).recordState with
                  | .borrowed receiver _, some stateShape => Destination.action stateShape receiver
                  | _, _ => .value
                let result ← evaluate (mkApp step stateVar)
                  ((stateVar.fvarId!, stateValue) :: locals) target
                let stepValue ← selectField result 0
                let (done, nextAcc) ← if earlyExit then do
                  let .optional done next ← pure stepValue
                    | throwError "C++ codegen: bounded traversal expects a ForInStep result"
                  pure (done, next)
                else pure ("false", stepValue)
                let accStores ← changedAssignments shape nextAcc acc true
                let next ← selectField result 1
                let stateStores ← if let some (stateShape, target) := owned then
                  changedAssignments stateShape next target true
                else do
                  let (.borrowed previous _, .borrowed next version) := (stateValue, next)
                    | throwError "C++ codegen: expected borrowed loop state"
                  unless previous == next && version == (← get).stateVersion do
                    throwError "C++ codegen: effect did not return its current storage handle"
                  pure #[]
                for line in accStores ++ stateStores do emit line
                emitBreak done
            else
              for line in ← changedAssignments shape (← evaluate step locals) acc true do emit line
      if let some (_, stateValue, _) := state then
        let stateValue ← match stateValue with
          | .borrowed text _ => pure (.borrowed text (← get).stateVersion)
          | _ => pure stateValue
        return .record #[accValue, stateValue]
      return accValue
    if name == ``Scratch.ofFn && args.size == 5 then
      unless (← get).boundedIndices do
        throwError "C++ codegen: scratch storage requires the bounded buffer backend"
      let some capacity := natLiteral (← expose args[1]! opaqueCalls)
        | throwError "C++ codegen: scratch capacity must be a natural literal"
      let element ← fieldShape args[0]! (← get).numberType (laneCount := (← get).laneCount)
      let .scalar type := element
        | throwError "C++ codegen: scratch elements must be native scalars"
      unless #["double", "float", "bool", "std::int64_t", "std::uint64_t", "size_t", "unsigned"].contains type do
        throwError "C++ codegen: scratch elements must be native scalars"
      let (countType, count) ← scalar (← evaluate args[2]! locals)
      unless countType == "size_t" do throwError "C++ codegen: scratch requires a bounded count"
      let (_, count) ← scalar (← savedScalar countType count)
      let array ← fresh
      emit s!"std::array<{type}, {capacity}> {array};"
      let indexType ← mkAppM ``Fin #[args[2]!]
      let version := (← get).stateVersion
      emitIndexLoop count fun index =>
        withLocal `index indexType fun var => do
          let value ← evaluate (mkApp args[4]! var) ((var.fvarId!, .scalar "size_t" index) :: locals)
          unless version == (← get).stateVersion do
            throwError "C++ codegen: scratch element generation must be pure"
          commitValue element value s!"{array}[{index}]"
      return .scratch type array
    if name == ``Scratch.get && args.size == 6 then
      let .scratch type array ← evaluate args[3]! locals
        | throwError "C++ codegen: expected local scratch storage"
      let (indexType, index) ← scalar (← evaluate (← mkAppM ``Fin.val #[args[4]!]) locals)
      unless indexType == "size_t" do throwError "C++ codegen: expected a bounded scratch index"
      return .scalar type s!"{array}[{index}]"
    if name == ``Vector.ofFn && args.size == 3 then
      let .lit (.natVal count) ← whnf args[0]!
        | throwError "C++ codegen: indexed array capacity must be a literal: {args[0]!}"
      let shape ← fieldShape (← inferType e) (← get).numberType (laneCount := (← get).laneCount)
      let .indexed type element := shape
        | throwError "C++ codegen: expected an indexed array"
      if shapeUsesTuples shape then modify fun s => { s with usesTuples := true }
      let target ← match destination with
        | .state (.indexed expected _) target => do
          unless type == expected do throwError "C++ codegen: tabulation destination type mismatch"
          pure (some target)
        | _ => pure none
      let captured ← if target.isSome then captureTabulation args[2]! locals else pure none
      let array ← match target, captured with
        | some target, some _ => pure target
        | _, _ => do
          if target.isSome && dsp.codegen.requireDirectTabulation.get (← getOptions) then
            throwError "C++ codegen: cannot tabulate {target.getD ""} directly into state"
          let array ← fresh
          emit s!"{type} {array};"
          pure array
      let locals := captured.getD locals
      let indexType ← mkAppM ``Fin #[args[0]!]
      let destinations := (← get).tabulationDestinations
      if target.isSome && captured.isSome then
        modify fun s => { s with tabulationDestinations := array :: destinations }
      emitIndexLoop (toString count) fun index =>
        withLocal `index indexType fun var => do
          let value ← evaluate (mkApp args[2]! var) ((var.fvarId!, .scalar "size_t" index) :: locals)
          commitValue element value s!"{array}[{index}]" true
      modify fun s => { s with tabulationDestinations := destinations }
      let value := Value.indexed type element array
      if let some target := target then
        if captured.isNone then writeState shape target value
        return .record #[]
      return value
    if name == ``Vector.get && args.size == 3 then
      let .lit (.natVal count) ← whnf args[1]!
        | throwError "C++ codegen: a finite view needs a literal capacity"
      let .indexed _ element array ← materializeArray (← evaluate args[2]! locals)
        | throwError "C++ codegen: expected an indexed array"
      if (← whnf args[0]!).isConstOf ``Bool then
        return ← emitBitTable count fun store =>
          emitIndexLoop (toString count) fun index =>
            store index (readValue element s!"{array}[{index}]" true)
      let values := (List.range count).toArray.map fun i =>
        readValue element s!"{array}[{i}]" true
      return .vector values (some {text := array, packed := true})
    if (name == ``Vector.get && args.size == 4) || (name == ``Vector.set && args.size == 6) then
      let .indexed type element array ← materializeArray (← evaluate args[2]! locals)
        | throwError "C++ codegen: expected an indexed array"
      let indexExpr := args[3]!
      let indexValue ← if name == ``Vector.get then mkAppM ``Fin.val #[indexExpr] else pure indexExpr
      let index ← if let .lit (.natVal index) ← expose indexValue then
        pure (toString index)
      else do
        let (type, index) ← scalar (← evaluate indexExpr locals)
        unless type == "size_t" do throwError "C++ codegen: expected a bounded array index"
        pure index
      if name == ``Vector.get then
        let emission ← get
        if let some source := emission.liveSnapshot array then
          return ← snapshot (readValue element s!"{source}[{index}]" true) true
        return readValue element s!"{array}[{index}]" true
      let value ← evaluate args[4]! locals
      return .indexedWrite type element array index value
    if let some shape := (← get).recordState then
      if name == ``Scratch.withVector && args.size == 9 then
        let .borrowed receiver version ← evaluate args[8]! locals
          | throwError "C++ codegen: a scoped vector needs borrowed state"
        checkFocusedReceiver receiver
        checkBorrowedVersion (← get).stateVersion (.borrowed receiver version)
        let vectorType ← inferType (mkApp args[4]! args[8]!)
        let (field, .indexed type (.scalar element)) ←
          scopedVectorField args[0]! vectorType args[4]! args[5]! shape receiver
          | throwError "C++ codegen: a scoped vector needs fixed scalar storage"
        let .lit (.natVal capacity) ← whnf args[3]!
          | throwError "C++ codegen: a scoped vector needs a fixed capacity"
        let storage ← fresh
        emit s!"{type} {storage};"
        let indexType ← mkAppM ``Fin #[args[3]!]
        emitIndexLoop (toString capacity) fun index =>
          withLocal `index indexType fun var => do
            let cell ← evaluate (mkApp args[6]! var) ((var.fvarId!, .scalar "size_t" index) :: locals)
            unless version == (← get).stateVersion do
              throwError "C++ codegen: scoped vector initialization must be pure"
            commitValue (.scalar element) cell s!"{storage}[{index}]"
        let previous := (← get).scopedQueues
        modify fun s => {s with
          scopedQueues := (field, storage) :: previous
          scopedQueueFields := s.scopedQueueFields.push field}
        let result ← evaluate (mkApp args[7]! args[8]!) locals (.action shape receiver)
        modify fun s => {s with scopedQueues := previous}
        return result
      if name == ``PriorityQueueStorage.withEmpty && args.size == 10 then
        let .record fields := shape | throwError "C++ codegen: a scoped queue needs record storage"
        let .borrowed receiver version ← evaluate args[9]! locals
          | throwError "C++ codegen: a scoped queue needs borrowed state"
        checkFocusedReceiver receiver
        checkBorrowedVersion (← get).stateVersion (.borrowed receiver version)
        let index ← focusedField args[0]! args[5]! args[6]!
        let .lit (.natVal capacity) ← whnf args[4]!
          | throwError "C++ codegen: a scoped queue needs a fixed capacity"
        let payload ← whnf args[2]!
        let width ← if payload.isAppOfArity ``Fin 1 then whnf payload.getAppArgs[0]! else pure payload
        let .lit (.natVal bound) := width
          | throwError "C++ codegen: a scoped queue needs bounded payload indices"
        unless bound ≤ 65536 do throwError "C++ codegen: scoped queue payload exceeds uint16_t"
        let priority ← scalarType args[1]! none
        let queue ← fresh
        emit (s!"PriorityQueueStorage<{priority}, std::uint16_t, {capacity}> {queue}" ++ "{};")
        let previous := (← get).scopedQueues
        let field := s!"{receiver}.{fields[index]!.1}"
        let queueBindings := (field, queue) :: previous
        modify fun s => {s with
          scopedQueues := queueBindings
          scopedQueueFields := s.scopedQueueFields.push field
          stateHeaders := s.stateHeaders.push "PriorityQueue.hpp"}
        let result ← evaluate (mkApp args[8]! args[9]!) locals (.action shape receiver)
        modify fun s => {s with scopedQueues := previous}
        return result
      if (name == ``DSP.focusElement || name == ``DSP.focusFunctionElement) && args.size == 6 then
        let (element, packed) ← match shape with
          | .indexed _ element => pure (element, true)
          | .vector _ element => pure (element, false)
          | .scalar type =>
            let some lane := if type.startsWith "MultiChannelNumber<float, " then some "float"
              else packedElementType type
              | throwError "C++ codegen: focusElement needs indexed storage"
            pure (.scalar lane, false)
          | _ => throwError "C++ codegen: focusElement needs indexed storage"
        let .borrowed receiver version ← evaluate args[5]! locals
          | throwError "C++ codegen: focusElement needs the current borrowed vector"
        checkFocusedReceiver receiver
        checkBorrowedVersion (← get).stateVersion (.borrowed receiver version)
        let ("size_t", index) ← scalar (← evaluate args[3]! locals)
          | throwError "C++ codegen: focusElement needs a bounded index"
        let child := s!"{receiver}[{index}]"
        let outer ← get
        modify fun s => {s with recordState := some element, focusedReceiver := some child, packedReceiver := packed}
        let result ← withLocal `child args[0]! fun value =>
          evaluate (mkApp args[4]! value) ((value.fvarId!, .borrowed child version) :: locals)
            (.action element child)
        modify fun s => {s with
          recordState := some shape
          focusedReceiver := outer.focusedReceiver
          packedReceiver := outer.packedReceiver}
        return .record #[(← selectField result 0), .borrowed receiver (← get).stateVersion]
      if name == ``DSP.focus || name == ``DSP.focusWith || name == ``DSP.focusWithRead || name == ``DSP.focusIndexed then
        let .record fields := shape | throwError "C++ codegen: focus expects record storage"
        let withProof := name == ``DSP.focusWith
        let indexed := name == ``DSP.focusIndexed
        let withRead := indexed || name == ``DSP.focusWithRead
        let getter := if indexed then 5 else if withProof then 4 else 3
        let actionIndex := if withRead && !indexed then getter + 3 else getter + 2
        let .borrowed receiver version ← evaluate args[actionIndex + 1]! locals
          | throwError "C++ codegen: focus needs the current parent storage"
        checkFocusedReceiver receiver
        checkBorrowedVersion (← get).stateVersion (.borrowed receiver version)
        let index ← focusedField args[0]! args[getter]! args[getter + 1]!
        let (field, childShape) := fields[index]!
        let fieldPath := memberPlace receiver field index (← get).packedReceiver
        let child := (((← get).scopedQueues.find? fun entry => entry.1 == fieldPath).map Prod.snd).getD fieldPath
        let outer ← get
        let reading ← if withRead then do
          let path ← withLocalDeclD `parent args[0]! fun parent =>
            projectionPath parent (mkApp args[if indexed then 4 else getter + 2]! parent)
          let [sibling] := path | throwError "C++ codegen: focusWithRead needs a direct sibling field"
          unless sibling != index do throwError "C++ codegen: focusWithRead cannot read the field it updates"
          let (readField, readShape) := fields[sibling]!
          pure (some (memberPlace receiver readField sibling outer.packedReceiver, readShape))
        else pure none
        modify fun s => {s with recordState := some childShape, focusedReceiver := some child}
        let destination := Destination.action childShape child
        let result ← if let some (readField, readShape) := reading then do
          modify fun s => {s with readOnlyReceivers := readField :: s.readOnlyReceivers}
          withLocal `sibling args[if indexed then 1 else 2]! fun sibling => do
            let childType := if indexed then mkApp args[3]! sibling else args[1]!
            withLocal `child childType fun childVar =>
              evaluate (mkApp2 args[actionIndex]! sibling childVar)
                ((childVar.fvarId!, Value.borrowed child version) ::
                 (sibling.fvarId!, readValue readShape readField outer.packedReceiver) :: locals) destination
        else
          withLocal `child args[1]! fun childVar => do
            let action := mkApp args[actionIndex]! childVar
            let locals := (childVar.fvarId!, Value.borrowed child version) :: locals
            if withProof then
              withLocal `proof (mkApp args[3]! childVar) fun proof =>
                evaluate (mkApp action proof) locals destination
            else evaluate action locals destination
        modify fun s => {s with
          recordState := some shape
          focusedReceiver := outer.focusedReceiver
          readOnlyReceivers := outer.readOnlyReceivers}
        let value ← selectField result 0
        return .record #[value, .borrowed receiver (← get).stateVersion]
      if name == ``StateT.bind then
        let action := args[args.size - 3]!
        let continuation := args[args.size - 2]!
        let state := args.back!
        let resultType ← whnf (← inferType (mkApp action state))
        let stateType ← inferType state
        let current ← evaluate state locals
        let actionDestination := match current with
          | .borrowed receiver _ => Destination.action shape receiver
          | _ => .value
        let result ← withLocal `current stateType fun currentVar =>
          evaluate (mkApp action currentVar) ((currentVar.fvarId!, current) :: locals) actionDestination
        let value ← selectField result 0
        let next ← selectField result 1
        return ← withLocal `result resultType.getAppArgs[0]! fun resultVar =>
          withLocal `state stateType fun stateVar =>
            evaluate (mkApp2 continuation resultVar stateVar)
              ((resultVar.fvarId!, value) :: (stateVar.fvarId!, next) :: locals) destination
      if #[``StateT.get, ``StateT.set, ``StateT.modifyGet].contains name then
        let .borrowed receiver version ← evaluate args.back! locals
          | throwError "C++ codegen: record state operation needs the current storage"
        checkFocusedReceiver receiver
        checkBorrowedVersion (← get).stateVersion (.borrowed receiver version)
        if name == ``StateT.get then
          let value ← snapshot (readValue shape receiver (← get).packedReceiver) true
          return .record #[value, .borrowed receiver version]
        let argument := args[args.size - 2]!
        let packed := (← get).packedReceiver
        let result ← if name == ``StateT.set then
          evaluate argument locals (.state shape receiver)
        else
          withLocal `current (← inferType args.back!) fun current =>
            evaluate (mkApp argument current) ((current.fvarId!, readValue shape receiver packed) :: locals)
              (.stateAndResult shape receiver)
        checkBorrowedVersion (← get).stateVersion (.borrowed receiver version)
        modify fun s => {s with stateVersion := version + 1}
        return .record #[result, .borrowed receiver (version + 1)]
    if let some (_, call) := viewCalls.find? (·.1 == name) then
      unless args.size == call.parameters.size + 1 do
        throwError "C++ codegen: a generated view call needs a complete record input"
      for i in [:call.parameters.size] do
        unless ← isDefEq args[i]! call.parameters[i]! do
          throwError "C++ codegen: generated view call does not match its exported specialization"
      let input := args.back!
      let shape ← fieldShape (← inferType input) none
      let output ← fieldShape (← inferType e) none
      let value ← evaluate input locals
      let .record fields := shape | throwError "C++ codegen: expected a view input record"
      let .record values _ := value | throwError "C++ codegen: expected a view input value"
      unless fields.size == values.size do throwError "C++ codegen: view input size mismatch"
      let invocation ← if fields.all (isScalarField ·.2) then do
        let storage ← fresh
        emit s!"{call.cppName}::Input {storage};"
        commitValue shape value storage
        pure s!"{call.cppName}::Evaluate({storage})"
      else do
        let arguments ← (fields.zip values).toList.mapM fun ((name, field), value) =>
          viewArgument call.cppName name field value
        pure s!"{call.cppName}::EvaluateFields({String.intercalate ", " arguments})"
      let result ← fresh
      emit s!"[[maybe_unused]] const auto {result} = {invocation};"
      modify fun s => { s with usesViewCalls := true, stateHeaders :=
        if s.stateHeaders.contains call.header then s.stateHeaders else s.stateHeaders.push call.header }
      return readValue output result
    if let some (_, call) := stateCalls.find? (·.1 == name) then
      let emission ← get
      let calleeHasWidth ← if call.packed then do
        let type ← inferType args[1]!
        pure (type.isConstOf ``Nat)
      else pure false
      let calleeWidth ← if calleeHasWidth then pure (some (← whnf args[1]!))
        else if call.packed then carrierWidth args[0]! (args.extract 1 (args.size - 2))
        else pure none
      let arithmeticBegin := if calleeHasWidth then 2 else 1
      let fixed := call.localPacked && emission.numberType != args[0]?
      let numberType := if fixed then args[0]? else if call.packed then emission.numberType else none
      -- Keep fixed-size logical arrays distinct from the callee's arithmetic
      -- lanes, even when the array length and the selected width are equal.
      let laneCount := if call.packed && !fixed then emission.laneCount else none
      let callee ← if call.packed then do
        if fixed then
          let .lit (.natVal lanes) ← whnf args[1]!
            | throwError "C++ codegen: a local packed call needs a fixed lane count"
          let .forallE _ domain scalar _ ← whnf args[0]!
            | throwError "C++ codegen: a local packed call needs finite arithmetic lanes"
          unless ← isDefEq domain (mkApp (mkConst ``Fin) (mkNatLit lanes)) do
            throwError "C++ codegen: a local packed call must match its arithmetic width"
          let scalarCpp ← scalarType scalar emission.numberType
          unless #["float", "double", "Number"].contains scalarCpp do
            throwError "C++ codegen: a local packed call needs a floating-point lane"
          let runtimeArgs ← args.filterM fun arg => return !(← isProp (← inferType arg))
          for arg in runtimeArgs.extract 2 (runtimeArgs.size - 2) do
            let type ← inferType arg
            if type.isSort then
              unless ← isDefEq arg scalar do
                throwError "C++ codegen: a local packed call must use the scalar of its vector"
            else unless ← isDefEq arg (← synthInstance type) do
              throwError "C++ codegen: a local packed call needs the standard lane arithmetic for {type}"
          pure s!"{call.cppName}<{scalarCpp}, {lanes}>"
        else
          unless emission.numberType == args[0]? && emission.laneCount == calleeWidth &&
              (args.extract arithmeticBegin (args.size - 2)).all (fun arg =>
                arg.isFVar && emission.arithmetic.contains arg.fvarId!) do
            throwError "C++ codegen: packed state call to {name} must share the caller's type, width, and arithmetic"
          pure (call.cppName ++ "<Number, Size>")
      else do
        let parameters ← args.filterM fun arg => return !(← isProp (← inferType arg))
        unless parameters.size == call.interpretations + 2 do
          throwError "C++ codegen: generated state call does not match its exported specialization"
        for argument in parameters.extract 0 call.interpretations do
          requireTransform argument
        pure call.cppName
      let values ← args.filterM fun arg => return !(← isProp (← inferType arg))
      let values := values.extract (values.size - 2) values.size
      unless values.size == 2 do throwError "C++ codegen: generated state call expects input and state"
      let storage ← evaluate values[1]! locals
      let version := (← get).stateVersion
      let (receiver, localStorage) ← match storage with
        | .borrowed receiver current => do
          checkFocusedReceiver receiver
          checkBorrowedVersion version (.borrowed receiver current)
          pure (receiver, none)
        | initial => do
          unless fixed do throwError "C++ codegen: generated state call needs the current storage"
          let shape ← fieldShape (← inferType values[1]!) numberType (laneCount := laneCount)
          pure (← initializeLoopValue shape initial, some shape)
      checkBorrowedVersion (← get).stateVersion (.borrowed receiver version)
      let inputType ← whnf (← inferType values[0]!)
      let value ← evaluate values[0]! locals
      let outputType ← whnf (← inferType e)
      unless outputType.isAppOfArity ``Prod 2 do
        throwError "C++ codegen: invalid generated state call result"
      let output ← whnf outputType.getAppArgs[0]!
      let recordInput : Unit → GenM String := fun () => do
        let shape ← fieldShape inputType numberType (laneCount := laneCount)
        let input ← fresh
        let typename := if call.packed then "typename " else ""
        emit s!"{typename}{callee}::Input {input};"
        commitValue shape value input
        pure input
      let arguments ← if inputType.isConstOf ``PUnit then pure receiver
        else if call.scopedInput then pure receiver
        else if call.forwardInput then do
          let .record _ (some place) := value
            | throwError "C++ codegen: forwarded state-call input must be an existing record"
          let emission ← get
          unless !place.packed && place.current emission.stateVersion && emission.canBorrow place.text do
            throwError "C++ codegen: forwarded state-call input must be available by reference"
          pure s!"{receiver}, {place.text}"
        else if call.scalarInputs then do
          let .record fields _ := value
            | throwError "C++ codegen: scalar state call requires a record input"
          let fields ← fields.mapM fun field => return (← scalar field).2
          pure (String.intercalate ", " (receiver :: fields.toList))
        else pure s!"{receiver}, {← recordInput ()}"
      checkBorrowedVersion (← get).stateVersion (.borrowed receiver version)
      let invocation := s!"{callee}::Process({arguments})"
      let result ← if output.isConstOf ``PUnit then do
        if call.scopedInput then throwError "C++ codegen: scoped input requires a returned record"
        emit (invocation ++ ";")
        pure (.record #[])
      else do
        let shape ← fieldShape output numberType (laneCount := laneCount)
        let result ← fresh
        if call.scopedInput then
          unless (recordFields shape).isSome && !inputType.isConstOf ``PUnit && !call.packed do
            throwError "C++ codegen: scoped input needs a specialized record call"
          -- Keep each borrowed carrier live only until its child call returns.
          emit s!"{callee}::Output {result};"
          let block ← collectLines do
            let input ← recordInput ()
            emit s!"{result} = {callee}::Process({receiver}, {input});"
          emit "{"
          for line in block do emit (if line.isEmpty then "" else "    " ++ line)
          emit "}"
        else emit s!"[[maybe_unused]] const auto {result} = {invocation};"
        pure (readValue shape result)
      let nextVersion := if localStorage.isSome then version else version + 1
      let childQueueFields := call.scopedQueueFields.map fun field => receiver ++ (field.drop 5).toString
      modify fun s => {s with
        stateVersion := nextVersion
        scopedQueueFields := s.scopedQueueFields ++ childQueueFields
        stateHeaders := if s.stateHeaders.contains call.header then s.stateHeaders else s.stateHeaders.push call.header}
      return .record #[result, localStorage.elim (.borrowed receiver nextVersion) (fun shape => readValue shape receiver)]
    if let some effect := effects.find? (·.source == name) then
      match effect.interpretation with
      | some .fourier | some (.ownedFourier _) =>
        let instanceIndex := if name == ``FourierStorage.forward then 2 else 3
        requireTransform args[instanceIndex]!
      | some (.fourierField _) => pure ()
      | some .priority => requireNativePriorityOrder (← whnf args[0]!) args[3]!
      | none => pure ()
      unless effect.generated.isEmpty do
        let exported := compiledActions.getState (← getEnv)
        let state := stateExports.getState (← getEnv)
        unless effect.generated.all (fun source => exported.contains source || state.contains source) do
          throwError "C++ codegen: generated procedures for {name} must be exported first"
      let values ← args.filterM fun arg => return !(← isProp (← inferType arg))
      unless effect.arguments + 1 ≤ values.size do
        throwError "C++ codegen: a state operation must be applied to its current state"
      let state ← evaluate values.back! locals
      let .borrowed receiver version := state
        | throwError "C++ codegen: a state binding needs borrowed storage"
      checkFocusedReceiver receiver
      unless version == (← get).stateVersion do throwError "C++ codegen: effect used an old state snapshot"
      let arguments ← (values.extract (values.size - effect.arguments - 1) (values.size - 1)).mapM fun arg => do
        let value ← evaluate arg locals
        if let .vector elements _ := value then
          let shape ← fieldShape (← inferType arg) (← get).numberType (laneCount := (← get).laneCount)
          let type ← cppElementType shape true
          let elements ← elements.toList.mapM callArgument
          pure (type ++ "{{" ++ String.intercalate ", " elements ++ "}}")
        else callArgument value
      unless version == (← get).stateVersion do
        throwError "C++ codegen: a storage argument invalidated the current state"
      let (callReceiver, arguments) ← if effect.indexed then do
        let some index := arguments[0]? | throwError "C++ codegen: indexed storage needs a slot"
        pure (s!"{receiver}[{index}]", arguments.extract 1 arguments.size)
      else pure (receiver, arguments)
      if let some (.fourierField .packedRow) := effect.interpretation then
        let emission ← get
        unless emission.numberType == args[0]? && args[3]!.isFVar &&
            emission.arithmetic.contains args[3]!.fvarId! do
          throwError "C++ codegen: packed Fourier read must match the caller's arithmetic and lane count"
        if emission.laneCount != args[2]? then
          let .lit (.natVal width) ← whnf args[2]!
            | throwError "C++ codegen: packed Fourier read needs a fixed lane width"
          emit s!"static_assert(Size == {width});"
        emit "static_assert(std::is_same_v<Number, float>);"
      let wholePackedRow := (← get).numberType == args[0]?
      let call := match effect.interpretation with
        | some (.ownedFourier .previous) =>
          s!"{receiver}.m_analysis.Transform({receiver}.m_previous, {receiver}.m_workspace)"
        | some (.ownedFourier .current) =>
          s!"{receiver}.m_analysis.Transform({receiver}.m_current, {receiver}.m_workspace)"
        | some (.ownedFourier .forward) =>
          s!"{receiver}.m_analysis.Transform({receiver}.m_input, {receiver}.m_workspace)"
        | some (.ownedFourier .inverse) =>
          s!"{receiver}.m_synthesis.InverseTransform({receiver}.m_output, " ++
            s!"decltype({receiver}.m_synthesis)::x_maxComponents - 1, {receiver}.m_workspace)"
        | some (.fourierField (.putRow field)) =>
          let target := field.place receiver arguments[0]!
          let suffix := if wholePackedRow then "" else "[0]"
          s!"{target}{suffix} = {arguments[1]!}"
        | some (.fourierField field) =>
          let index := arguments[0]!
          let row := s!"{receiver}.m_table[{index}]"
          let bin := s!"{receiver}.m_components[{index}]"
          match field with
          | .packedRow => row
          | .sampleRow =>
            s!"{row} = std::remove_extent_t<decltype({receiver}.m_table)>({arguments[1]!}.data())"
          | .clearBin => bin ++ " = {}"
          | _ =>
            let base := match field with
              | .real => bin ++ ".m_real"
              | .imag => bin ++ ".m_imag"
              | _ => row
            let lane := s!"{base}[{arguments[1]!}]"
            if let some value := arguments[2]? then s!"{lane} = {value}" else lane
        | _ => s!"{callReceiver}.{effect.method}({String.intercalate ", " arguments.toList})"
      let result ← whnf (← inferType e)
      unless result.isAppOfArity ``Prod 2 do throwError "C++ codegen: invalid state operation result"
      let output ← whnf result.getAppArgs[0]!
      let value ← if output.isConstOf ``PUnit then do
        emit (call ++ ";")
        pure (.record #[])
      else do
        let shape ← fieldShape output (← get).numberType (laneCount := (← get).laneCount)
        let name ← fresh
        emit s!"[[maybe_unused]] const auto {name} = {call};"
        pure (readValue shape name)
      modify fun s => { s with stateVersion := s.stateVersion + 1 }
      return .record #[value, .borrowed receiver (← get).stateVersion]
    if name == ``Option.none && args.size == 1 then
      return .optional "false" (zeroValue (← fieldShape args[0]! (← get).numberType (laneCount := (← get).laneCount)))
    if name == ``Option.some && args.size == 2 then
      return .optional "true" (← evaluate args[1]! locals)
    if (name == ``Option.isSome || name == ``Option.isNone) && args.size == 2 then
      let .optional present _ ← evaluate args[1]! locals
        | throwError "C++ codegen: expected an option"
      if name == ``Option.isSome then return .scalar "bool" present
      if present == "true" then return .scalar "bool" "false"
      if present == "false" then return .scalar "bool" "true"
      return ← temporary "bool" s!"!{present}"
    if (name == ``ForInStep.done || name == ``ForInStep.yield) && args.size == 2 then
      return .optional (if name == ``ForInStep.done then "true" else "false") (← evaluate args[1]! locals)
    if name == ``Decidable.decide && args.size == 2 then
      let test ← mkAppOptM ``ite #[some (mkConst ``Bool), some args[0]!, some args[1]!,
        some (mkConst ``Bool.true), some (mkConst ``Bool.false)]
      return ← evaluate test locals destination
    if name == ``cond && args.size ≥ 4 then
      let (_, condition) ← scalar (← evaluate args[1]! locals)
      let rest := args.extract 4 args.size
      return ← emitBranch condition
        (evaluate (mkAppN args[2]! rest) locals destination)
        (evaluate (mkAppN args[3]! rest) locals destination)
    if (name == ``ite || name == ``dite) && args.size ≥ 5 then
      let rest := args.extract 5 args.size
      let yes := if name == ``dite then
          withLocal `proof args[1]! fun proof => evaluate (mkAppN (mkApp args[3]! proof) rest) locals destination
        else evaluate (mkAppN args[3]! rest) locals destination
      let no := if name == ``dite then
          withLocal `proof (mkApp (mkConst ``Not) args[1]!) fun proof =>
            evaluate (mkAppN (mkApp args[4]! proof) rest) locals destination
        else evaluate (mkAppN args[4]! rest) locals destination
      let proposition := args[1]!
      if ← nativeTagEquality proposition then
        let (_, condition) ← scalar (← evaluate proposition locals)
        return ← emitBranch condition yes no
      if proposition.isAppOfArity ``LT.lt 4 then
        let operands := proposition.getAppArgs
        let emission ← get
        let carrier ← whnf operands[0]!
        if operands[1]!.isFVar && emission.arithmetic.contains operands[1]!.fvarId! &&
            (← genericCppType carrier emission.numberType) == some "Number" then
          let ("Number", left) ← scalar (← evaluate operands[2]! locals)
            | throwError "C++ codegen: scalar comparison requires a scalar left operand"
          let ("Number", right) ← scalar (← evaluate operands[3]! locals)
            | throwError "C++ codegen: scalar comparison requires a scalar right operand"
          let (_, condition) ← scalar (← binaryTemporary "bool" "<" left right)
          return ← emitBranch condition yes no
      if (proposition.isAppOfArity ``LT.lt 4 || proposition.isAppOfArity ``LE.le 4) &&
          (← whnf proposition.getAppArgs[0]!).isConstOf ``Rat then
        let a := proposition.getAppArgs[2]!
        let b := proposition.getAppArgs[3]!
        let less := proposition.getAppFn.isConstOf ``LT.lt
        let comparison := if less then mkApp2 (mkConst ``Rat.blt) a b else mkApp2 (mkConst ``Rat.blt) b a
        let standard := mkApp3 (mkConst ``Eq [1]) (mkConst ``Bool) comparison (toExpr less)
        if ← isDefEq proposition standard then
          let predicate := if less then comparison else mkApp (mkConst ``Bool.not) comparison
          let (_, condition) ← scalar (← evaluate predicate locals)
          return ← emitBranch condition yes no
      let decision ← expose args[2]! opaqueCalls
      let .const decisionName _ := decision.getAppFn
        | throwError "C++ codegen: unsupported conditional decision {decision}"
      let decisionArgs := decision.getAppArgs
      if decisionName == ``Decidable.isTrue then return ← yes
      if decisionName == ``Decidable.isFalse then return ← no
      if name == ``dite && decisionName == ``instDecidableAnd && decisionArgs.size == 4 then
        let test := fun i => mkAppOptM ``ite #[some (mkConst ``Bool), some decisionArgs[i]!,
          some decisionArgs[i + 2]!, some (mkConst ``Bool.true), some (mkConst ``Bool.false)]
        let (_, left) ← scalar (← evaluate (← test 0) locals)
        return ← emitBranch left (do
          let (_, right) ← scalar (← evaluate (← test 1) locals)
          emitBranch right yes no) no
      if name == ``ite && decisionName == ``instDecidableOr && decisionArgs.size == 4 then
        let inner ← mkAppOptM ``ite #[some args[0]!, some decisionArgs[1]!, some decisionArgs[3]!,
          some args[3]!, some args[4]!]
        let outer ← mkAppOptM ``ite #[some args[0]!, some decisionArgs[0]!, some decisionArgs[2]!,
          some args[3]!, some inner]
        return ← evaluate (mkAppN outer rest) locals destination
      if name == ``ite && decisionName == ``instDecidableAnd && decisionArgs.size == 4 then
        let inner ← mkAppOptM ``ite #[some args[0]!, some decisionArgs[1]!, some decisionArgs[3]!,
          some args[3]!, some args[4]!]
        let outer ← mkAppOptM ``ite #[some args[0]!, some decisionArgs[0]!, some decisionArgs[2]!,
          some inner, some args[4]!]
        return ← evaluate (mkAppN outer rest) locals destination
      if #[``Nat.decLt, ``Nat.decLe, ``Nat.decEq, ``Int.decLt, ``Int.decLe, ``Int.decEq].contains decisionName &&
          !(← get).boundedIndices then
        throwError "C++ codegen: unsupported external implementation {decisionName}"
      unless decisionArgs.size == 2 do
        throwError "C++ codegen: unsupported conditional decision {decision}"
      let conditionExpr ← if decisionName == ``Bool.decEq then
          pure (mkApp3 (mkConst ``Eq [1]) (mkConst ``Bool) decisionArgs[0]! decisionArgs[1]!)
        else if let some (_, predicate) := #[(``Float.decLt, ``Float.lt),
            (``Float.decLe, ``Float.le), (``Float32.decLt, ``Float32.lt),
            (``Float32.decLe, ``Float32.le), (``Nat.decLt, ``Nat.lt),
            (``Nat.decLe, ``Nat.le), (``Nat.decEq, ``Nat.beq), (``Int.decLt, ``Int.lt),
            (``Int.decLe, ``Int.le)].find? (fun entry => entry.1 == decisionName) then
          pure (mkAppN (mkConst predicate) decisionArgs)
        else if decisionName == ``Int.decEq || decisionName == ``UInt64.decEq then
          let type := if decisionName == ``Int.decEq then ``Int else ``UInt64
          pure (mkApp3 (mkConst ``Eq [1]) (mkConst type) decisionArgs[0]! decisionArgs[1]!)
        else throwError "C++ codegen: unsupported conditional decision {decision}"
      let (_, condition) ← scalar (← evaluate conditionExpr locals)
      return ← emitBranch condition yes no
    if name == ``Eq && args.size == 3 && (args[0]!.isConstOf ``Bool || args[0]!.isConstOf ``UInt64 ||
        (args[0]!.isConstOf ``Int && (← get).boundedIndices) || (← nativeTagEquality e)) then
      let (_, a) ← scalar (← evaluate args[1]! locals)
      let (_, b) ← scalar (← evaluate args[2]! locals)
      if (a == "true" || a == "false") && (b == "true" || b == "false") then
        return .scalar "bool" (if a == b then "true" else "false")
      return ← temporary "bool" s!"({a} == {b})"
    if name == ``Bool.true then return .scalar "bool" "true"
    if name == ``Bool.false then return .scalar "bool" "false"
    if name == ``PUnit.unit then return .record #[]
    if name == ``BitVec.ofFin && args.size == 2 then
      let type := bitTableWordType (← bitVecWidth args[0]!)
      let (_, value) ← scalar (← evaluate args[1]! locals)
      return ← temporary type s!"static_cast<{type}>({value})"
    if #[``Rat.add, ``Rat.sub, ``Rat.mul, ``Rat.div, ``Rat.neg].contains name then
      throwError "C++ codegen: rational arithmetic requires a range proof via Codegen.Rational"
    if let some literal := literalInt e then
      unless (← get).boundedIndices do
        throwError "C++ codegen: signed literals require bounded storage"
      unless -(2 ^ 63 : Int) ≤ literal && literal < 2 ^ 63 do
        throwError "C++ codegen: signed literal exceeds native storage"
      if literal == -(2 ^ 63 : Int) then
        return .scalar "std::int64_t" "std::numeric_limits<std::int64_t>::min()"
      return .scalar "std::int64_t" s!"static_cast<std::int64_t>({literal}LL)"
    if #[``Int.add, ``Int.sub, ``Int.mul, ``Int.ediv, ``Int.emod, ``Int.neg,
        ``Int.ofNat, ``Int.negSucc, ``Int.toNat, ``Nat.succ, ``Nat.add, ``Nat.sub, ``Nat.mul,
        ``Nat.div, ``Nat.mod, ``Nat.gcd].contains name then
      throwError "C++ codegen: runtime integer operation {name} requires a range proof via Codegen.Index"
    if #[``Index.add, ``Index.sub, ``Index.mul, ``Index.neg, ``Index.ofNat, ``Index.toNat,
        ``Index.addNat, ``Index.addFin, ``Index.subNat, ``Index.mulNat, ``Index.divNat, ``Index.modNat,
        ``Index.fromFloat].contains name then
      unless (← get).boundedIndices do
        throwError "C++ codegen: proved index operations require bounded storage"
      if name == ``Index.addFin then
        let some bound := natLiteral (← expose args[2]! opaqueCalls)
          | throwError "C++ codegen: proved Fin addition needs a static index bound"
        unless bound ≤ 2 ^ 64 do
          throwError "C++ codegen: proved Fin addition bound exceeds native storage"
      let natural := #[``Index.addNat, ``Index.addFin, ``Index.subNat, ``Index.mulNat,
        ``Index.divNat, ``Index.modNat].contains name
      if natural || name == ``Index.toNat then
        modify fun s => {s with usesWideIndices := true}
      let (_, left) ← scalar (← evaluate args[0]! locals)
      if name == ``Index.fromFloat || name == ``Index.ofNat then
        return ← temporary "std::int64_t" s!"static_cast<std::int64_t>({left})"
      if name == ``Index.toNat then return ← temporary "size_t" s!"static_cast<size_t>({left})"
      if name == ``Index.neg then return ← temporary "std::int64_t" s!"(-static_cast<std::int64_t>({left}))"
      let (_, right) ← scalar (← evaluate args[1]! locals)
      if natural then
        let op := if name == ``Index.addNat || name == ``Index.addFin then "+"
          else if name == ``Index.subNat then "-"
          else if name == ``Index.mulNat then "*" else if name == ``Index.divNat then "/" else "%"
        return ← temporary "size_t" s!"(static_cast<size_t>({left}) {op} static_cast<size_t>({right}))"
      let op := if name == ``Index.mul then "*" else if name == ``Index.sub then "-" else "+"
      return ← temporary "std::int64_t"
        s!"(static_cast<std::int64_t>({left}) {op} static_cast<std::int64_t>({right}))"
    if name == ``Fin.mk || name == ``Fin.val then
      let value ← evaluate args[1]! locals
      let (type, _) ← scalar value
      unless type == "size_t" do throwError "C++ codegen: expected a bounded index"
      return value
    if (name == ``Float32.toFloat || name == ``Float.toFloat32) && args.size == 1 then
      let (_, value) ← scalar (← evaluate args[0]! locals)
      let type := if name == ``Float32.toFloat then "double" else "float"
      return ← temporary type s!"static_cast<{type}>({value})"
    if #[``Float.toInt64, ``Int64.toInt, ``Int64.ofInt, ``Int64.toFloat].contains name then
      unless (← get).boundedIndices && args.size == 1 do
        throwError "C++ codegen: signed conversions require bounded storage"
      let value ← evaluate args[0]! locals
      let (_, a) ← scalar value
      if name == ``Float.toInt64 then
        return ← temporary "std::int64_t" s!"CodegenInteger::SaturatingFromFloat({a})"
      if name == ``Int64.toFloat then return ← temporary "double" s!"static_cast<double>({a})"
      return value
    if name == ``Bool.not && args.size == 1 then
      let (_, value) ← scalar (← evaluate args[0]! locals)
      if value == "true" then return .scalar "bool" "false"
      if value == "false" then return .scalar "bool" "true"
      return ← temporary "bool" s!"!{value}"
    if (name == ``Bool.and || name == ``Bool.or) && args.size == 2 then
      let (_, left) ← scalar (← evaluate args[0]! locals)
      let right := evaluate args[1]! locals
      if name == ``Bool.and then return ← emitBranch left right (pure (.scalar "bool" "false"))
      return ← emitBranch left (pure (.scalar "bool" "true")) right
    if name == ``UInt64.ofNat then
      let some number := natLiteral (← expose args[0]!)
        | throwError "C++ codegen: UInt64 conversion needs a natural literal"
      return .scalar "std::uint64_t" s!"static_cast<std::uint64_t>({number % UInt64.size}ULL)"
    if name == ``UInt64.toFloat then
      let (_, value) ← scalar (← evaluate args[0]! locals)
      return ← temporary "double" s!"static_cast<double>({value})"
    match valueLowerings.find? name with
    | some .waveTableBank =>
      let emission ← get
      unless emission.boundedIndices && emission.numberType == some args[0]! do
        throwError "C++ codegen: wavetable slot read requires the packed number type"
      let .storage _ slot ← evaluate args.back! locals
        | throwError "C++ codegen: expected an installed wavetable slot"
      let bank ← fresh
      emit s!"const auto* {bank} = {slot}.m_bank ? {slot}.m_bank : &x_silenceAdaptiveWaveTableBank<Number, Size>;"
      let shape ← fieldShape (← inferType e) emission.numberType (laneCount := emission.laneCount)
      return readValue shape s!"(*{bank})"
    | some (.fourierRead field) =>
      unless (← get).boundedIndices do throwError "C++ codegen: Fourier row reads need bounded storage"
      let .storage _ receiver ← evaluate args[2]! locals
        | throwError "C++ codegen: Fourier row read needs native storage"
      let ("size_t", index) ← scalar (← evaluate args[3]! locals)
        | throwError "C++ codegen: Fourier row read needs a bounded index"
      let numberType := (← get).numberType
      let type ← scalarType (← inferType e) numberType
      let suffix := if numberType == some args[0]! then "" else "[0]"
      return ← temporary type (field.place receiver index ++ suffix)
    | some .constantLog2 =>
      let (type, operand) ← scalar (← evaluate args.back! locals)
      let some (a, b) := (← get).constants[operand]?
        | throwError "C++ codegen: a fixed logarithm requires a constant coefficient"
      let single := Float32.log2 a
      let double := Float.log2 b
      let literal ← match type with
        | "Number" => numberLiteral single double
        | "Vector" => vectorLiteral single double
        | "float" => hexLiteral single.toBits.toNat 23 8 127 "f"
        | "double" => hexLiteral double.toBits.toNat 52 11 1023 ""
        | _ => throwError "C++ codegen: unsupported fixed logarithm representation {type}"
      return ← rememberConstant (.scalar type literal) single double
    | some (.numeric operation) =>
      let pairs ← args.mapM fun arg => do scalar (← evaluate arg locals)
      let some (type, _) := pairs[0]? | throwError "C++ codegen: native numeric operation needs operands"
      return ← emitNumeric operation type (pairs.map Prod.snd)
    | some (.integer method type operands) =>
      let args ← args.filterM fun arg => return !(← isProp (← inferType arg))
      unless (← get).boundedIndices && args.size == operands do
        throwError "C++ codegen: native integer arithmetic requires bounded storage"
      let values ← args.mapM fun arg => do
        let (found, text) ← scalar (← evaluate arg locals)
        unless found == type do throwError "C++ codegen: native integer operand type mismatch"
        pure text
      return ← temporary type s!"{method}({String.intercalate ", " values.toList})"
    | some (.integerCast source target) =>
      unless (← get).boundedIndices && args.size == 1 do
        throwError "C++ codegen: native integer conversion requires bounded storage"
      let (type, text) ← scalar (← evaluate args[0]! locals)
      unless type == source do throwError "C++ codegen: native integer operand type mismatch"
      return ← temporary target s!"static_cast<{target}>({text})"
    | some (.wordCall method result operands) =>
      let args ← args.filterM fun arg => return !(← isProp (← inferType arg))
      unless (← get).boundedIndices && args.size == operands.size do
        throwError "C++ codegen: native word operations require bounded storage"
      let values ← args.mapIdxM fun i arg => do
        let (type, text) ← scalar (← evaluate arg locals)
        unless type == operands[i]! do throwError "C++ codegen: native word operand type mismatch"
        pure text
      if result == rationalWord || operands.contains rationalWord then
        modify fun s => {s with usesRational := true}
      return ← temporary result s!"{method}({String.intercalate ", " values.toList})"
    | some (.bitVec operation) =>
      let width ← bitVecWidth args[0]!
      if name == ``BitVec.ofNat then
        if let some n := natLiteral (← expose args[1]! opaqueCalls) then
          let type := bitTableWordType width
          return .scalar type s!"static_cast<{type}>({n % 2 ^ width}ULL)"
      let values ← (args.extract 1 args.size).mapM fun arg => return (← scalar (← evaluate arg locals)).2
      return ← emitBitVec operation width values
    | some (.packedStorage (.sampleWord fromWord)) =>
      let (type, value) ← scalar (← evaluate args.back! locals)
      unless (← get).numberType == some args[0]! && (← get).boundedIndices do
        throwError "C++ codegen: packed sample index requires the vector number type"
      if fromWord then
        unless type == "std::uint64_t" do throwError "C++ codegen: expected an unsigned sample word"
        return ← temporary "Vector" s!"Vector::Splat(static_cast<Number>({value}))"
      unless type == "Vector" do throwError "C++ codegen: expected a packed sample index"
      return ← temporary "std::uint64_t" s!"CodegenInteger::SaturatingToWord({value}[0])"
    | some (.packedStorage .sampleAges) =>
      let (type, value) ← scalar (← evaluate args.back! locals)
      unless type == "Vector" && (← get).numberType == some args[1]! do
        throwError "C++ codegen: packed age conversion expects packed sample positions"
      let width ← packedWidth args[0]! (← get).laneCount
      if width != "Size" then emit s!"static_assert(Size == {width});"
      return ← temporary (packedIndexType width) s!"{value}.template Convert<std::uint32_t>()"
    | some (.packedStorage .indexValues) =>
      let width ← packedWidth args[0]! (← get).laneCount
      let (type, value) ← scalar (← evaluate args.back! locals)
      unless type == packedIndexType width && (← get).numberType == some args[1]! do
        throwError "C++ codegen: index conversion expects matching packed indices"
      if width != "Size" then emit s!"static_assert(Size == {width});"
      return ← temporary "Vector" s!"{value}.template Convert<Number>()"
    | some (.packedStorage .readLane) =>
      let ("Vector", sample) ← scalar (← evaluate args[4]! locals)
        | throwError "C++ codegen: scalar lane read expects a packed sample"
      let ("size_t", lane) ← scalar (← evaluate args[5]! locals)
        | throwError "C++ codegen: scalar lane read expects a bounded lane"
      let width ← packedWidth args[0]! (← get).laneCount
      let emission ← get
      unless emission.numberType == some args[1]! do
        throwError "C++ codegen: scalar lane read expects the packed number type"
      let sample := (emission.liveSnapshot sample).getD sample
      if width != "Size" then emit s!"static_assert(Size == {width});"
      let resultType ← scalarType (← inferType e) emission.numberType
      let value := s!"{sample}[{lane}]"
      return ← temporary resultType (if resultType == "Number" then value else s!"static_cast<{resultType}>({value})")
    | some (.packedStorage .broadcastLane) =>
      let ("Vector", sample) ← scalar (← evaluate args[3]! locals)
        | throwError "C++ codegen: lane projection expects a packed sample"
      let width ← packedWidth args[0]! (← get).laneCount
      let index ← expose (← mkAppM ``Fin.val #[args[4]!]) opaqueCalls
      let index ← if let .lit (.natVal i) := index then pure (toString i)
        else do
          let ("size_t", i) ← scalar (← evaluate args[4]! locals)
            | throwError "C++ codegen: lane projection requires a bounded index"
          pure i
      unless (← get).numberType == some args[1]! do
        throwError "C++ codegen: lane projection expects the packed number type"
      if width != "Size" then emit s!"static_assert(Size == {width});"
      return ← temporary "Vector" s!"Vector::Splat({sample}[{index}])"
    | some (.packedStorage .gather) | some (.packedStorage .gatherScalars) =>
      let scalarSource := name == ``GatherScalars.gather
      let width ← packedWidth args[0]! (← get).laneCount
      -- A direct packed source already contains the requested lanes.
      if scalarSource && (← get).numberType == some args[1]! then
        let readType ← inferType args.back!
        if readType.isAppOfArity ``PackedFloat32 1 || readType.isAppOfArity ``Packed 2 then
          let sourceWidth ← packedWidth readType.getAppArgs[0]! (← get).laneCount
          if sourceWidth == width then
            let .scalar sourceType ← fieldShape readType (← get).numberType (laneCount := (← get).laneCount)
              | throwError "C++ codegen: a packed gather requires numeric lane storage"
            let (actualType, packed) ← scalar (← evaluate args.back! locals)
            unless actualType == sourceType do
              throwError "C++ codegen: the packed gather source must retain its lane representation"
            if sourceType != "Vector" then emit s!"static_assert(std::is_same_v<Vector, {sourceType}>);"
            return .scalar "Vector" packed
      if scalarSource || width == "Size" || (← get).numberType != some args[1]! then
        if width != "Size" then emit s!"static_assert(Size == {width});"
        let shape ← fieldShape args[1]! (← get).numberType (laneCount := (← get).laneCount)
        let result ← gatherDestination shape
        let indexType ← mkAppM ``Fin #[args[0]!]
        let version := (← get).stateVersion
        emitIndexLoop width fun lane => withLocal `lane indexType fun index => do
          let source ← evaluate (mkApp args.back! index) ((index.fvarId!, .scalar "size_t" lane) :: locals)
          unless version == (← get).stateVersion do throwError "C++ codegen: gather must be pure"
          writeGatherLane lane result source scalarSource
        return result
      let .vector reads _ ← evaluate args.back! locals
        | throwError "C++ codegen: gather expects one packed source per lane"
      unless toString reads.size == width do
        throwError "C++ codegen: gather width must match its sources"
      let names ← reads.mapM fun read => do
        let ("Vector", name) ← scalar read | throwError "C++ codegen: gather expects packed samples"
        pure name
      emit s!"static_assert(Size == {width});"
      let values := names.mapIdx fun i name => s!"{name}[{i}]"
      let elements := String.intercalate ", " values.toList
      let result ← temporary "Vector" ("Vector::FromVector(typename Vector::Vector{" ++ elements ++ "})")
      let (_, name) ← scalar result
      modify fun s => { s with packedGathers := s.packedGathers.push (name, names) }
      return result
    | none => pure ()
    if let some (_, operation) := #[(``UInt64.add, "+"), (``UInt64.sub, "-"), (``UInt64.mul, "*"),
        (``UInt64.land, "&"), (``UInt64.xor, "^"), (``UInt64.shiftRight, ">>")].find? (fun entry => entry.1 == name) then
      let (_, left) ← scalar (← evaluate args[0]! locals)
      let (_, right) ← scalar (← evaluate args[1]! locals)
      let right := if operation == ">>" then s!"({right} & 63ULL)" else right
      return ← temporary "std::uint64_t" s!"({left} {operation} {right})"
    if let some (_, op) := #[ (``Nat.lt, "<"), (``Nat.le, "<="), (``Nat.beq, "=="),
        (``Int.lt, "<"), (``Int.le, "<=")].find? (fun entry => entry.1 == name) then
      unless (← get).boundedIndices do
        throwError "C++ codegen: integer comparisons require bounded storage"
      let (_, a) ← scalar (← evaluate args[0]! locals)
      let (_, b) ← scalar (← evaluate args[1]! locals)
      return ← temporary "bool" s!"({a} {op} {b})"
    if (name == ``Float.ofNat || name == ``Float32.ofNat) && args.size == 1 && (← get).boundedIndices then
      let arg ← expose args[0]! opaqueCalls
      if (natLiteral arg).isNone then
        let (source, a) ← scalar (← evaluate arg locals)
        unless source == "size_t" do throwError "C++ codegen: expected a bounded natural conversion"
        let type := if name == ``Float.ofNat then "double" else "float"
        return ← temporary type s!"static_cast<{type}>({a})"
    if #[``Float.ofNat, ``Float32.ofNat, ``Float.ofScientific, ``Float32.ofScientific].contains name then
      return ← floatLiteral name args
    if let some op := (#[(``Float.add, "+"), (``Float.sub, "-"), (``Float.mul, "*"),
        (``Float.div, "/"), (``Float32.add, "+"), (``Float32.sub, "-"),
        (``Float32.mul, "*"), (``Float32.div, "/"), (``Float.lt, "<"), (``Float.le, "<="),
        (``Float32.lt, "<"), (``Float32.le, "<="), (``Float.beq, "=="), (``Float32.beq, "==")]).find?
        (fun entry => entry.1 == name) then
      unless args.size == 2 do throwError "C++ codegen: invalid primitive application {e}"
      let (_, a) ← scalar (← evaluate args[0]! locals)
      let (_, b) ← scalar (← evaluate args[1]! locals)
      let type ← inferType e
      let cppType ← if ← isProp e then pure "bool" else scalarType type (← get).numberType
      return ← binaryTemporary cppType op.2 a b
    if name == ``Float.neg || name == ``Float32.neg then
      let (type, value) ← scalar (← evaluate args[0]! locals)
      return ← negativeTemporary type value
    match ← getConstInfo name with
    | .ctorInfo info =>
      if args.isEmpty && (← enumConstructors info.induct).isSome then
        return .scalar "unsigned" s!"{info.cidx}u"
      unless isStructure (← getEnv) info.induct && args.size == info.numParams + info.numFields do
        throwError "C++ codegen: unsupported constructor {name}"
      return .record (← (args.extract info.numParams args.size).mapM (evaluate · locals))
    | .recInfo info =>
      if info.getMajorInduct == ``Prod then
        let major := info.getMajorIdx
        unless major < args.size do throwError "C++ codegen: missing argument for {name}"
        let .record #[first, second] _ ← evaluate args[major]! locals
          | throwError "C++ codegen: expected a pair for {name}"
        let arm := args[info.getFirstMinorIdx]!
        let rest := args.extract (major + 1) args.size
        return ← withLocal `first args[0]! fun a => withLocal `second args[1]! fun b =>
          evaluate (mkAppN (mkApp2 arm a b) rest)
            ((a.fvarId!, first) :: (b.fvarId!, second) :: locals) destination
      if info.getMajorInduct == ``Option then
        let major := info.getMajorIdx
        unless major < args.size do throwError "C++ codegen: missing argument for {name}"
        let .optional present payload ← evaluate args[major]! locals
          | throwError "C++ codegen: expected an option for {name}"
        let minors := info.getFirstMinorIdx
        let rest := args.extract (major + 1) args.size
        let yes := withLocal `payload args[0]! fun value =>
          evaluate (mkAppN (mkApp args[minors + 1]! value) rest) ((value.fvarId!, payload) :: locals) destination
        let no := evaluate (mkAppN args[minors]! rest) locals destination
        return ← emitBranch present yes no
      if let some ctors ← enumConstructors info.getMajorInduct then
        let major := info.getMajorIdx
        unless major < args.size do throwError "C++ codegen: missing argument for {name}"
        let ("unsigned", tag) ← scalar (← evaluate args[major]! locals)
          | throwError "C++ codegen: expected a constructor tag for {name}"
        let arm := fun ctor => evaluate (mkAppN e.getAppFn (args.set! major (mkConst ctor))) locals
        let last := ctors.size - 1
        let mut branches := arm ctors[last]!
        for i in (List.range last).reverse do
          branches := emitBranch s!"{tag} == {i}u" (arm ctors[i]!) branches
        return ← branches
    | _ => pure ()
    throwError "C++ codegen: unsupported expression {e}"

/-- A reusable data template, independent of the processor's channel wrapper.
`Number` may be a scalar or MultiChannelNumber; no arithmetic is generated. -/
def generateRecord (record : Name) (cppName : String) : MetaM String := do
  unless validIdentifier cppName && cppName.toList.head!.isUpper && cppName != "Number" do
    throwError "C++ codegen: record name must be an uppercase C++ identifier other than Number"
  let info ← getConstInfo record
  unless info.levelParams.isEmpty && isStructure (← getEnv) record do
    throwError "C++ codegen: record export expects a structure with one number type parameter"
  forallTelescopeReducing info.type fun parameters _ => do
    unless parameters.size == 1 do
      throwError "C++ codegen: record export expects one number type parameter"
    unless (← inferType parameters[0]!) == mkSort (.succ .zero) do
      throwError "C++ codegen: record export expects one number type parameter"
    let fields ← fieldShape (mkAppN (mkConst record) parameters) (some parameters[0]!) "Number"
    let includes := #["#include <array>", "#include <cstdint>", "#include <stddef.h>"]
    let header := #["#pragma once", "", s!"// Generated from {record}. Do not edit.", "//", ""] ++
      includes ++ #["", "template<typename Number>"]
    return String.intercalate "\n" (header ++ (← renderRecord cppName fields "")).toList

def renderHeader (function : Name) (cppName : String) (generic : Bool)
    (includes : Array String := #[]) (wideNumber : Bool := false) : Array String :=
  let templateHeader := if generic then
      #["#include \"MultiChannelNumber.hpp\"", "#include <type_traits>", "",
        "template<typename Number, size_t Size>", s!"struct {cppName}", "{",
        "    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);",
        "    using Vector = MultiChannelNumber<Number, Size>;"] ++
        (if wideNumber then #["    using WideVector = MultiChannelNumber<double, Size>;"] else #[]) ++ #[""]
    else #[s!"struct {cppName}", "{"]
  #["#pragma once", "", s!"// Generated from {function}. Do not edit.",
    "// This backend is validated by tests; it is not a verified compiler.", "//",
    "// Compile with strict floating-point arithmetic and implicit contraction disabled.", "//", "",
    "#include <limits>", "#include <array>", "#include <cmath>", ""] ++ includes.filter (fun line => !generic || line != "#include \"MultiChannelNumber.hpp\"") ++ templateHeader ++ #[
    "    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);",
    "    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);", ""]

/-- Export a read-only snapshot and numeric or shared-record input to a numeric or record result. This uses
the same evaluator as processors, but returns the value without committing state. -/
def renderFunction (function : Name) (method : String) (parameters runtime : Array Expr)
    (resultType : Expr) (numberType : Option Expr) (arithmetic : Array FVarId) (inputName : String)
    (declareRecords recordResult : Bool) (snapshotName : String := "Snapshot") :
    MetaM (Array String × Array String) := do
  let snapshotFields ← fieldShape (← inferType runtime[0]!) numberType
  let .record _ := snapshotFields
    | throwError "C++ codegen: function export expects a Snapshot record as its first argument"
  let inputType ← whnf (← inferType runtime[1]!)
  let exports := availableRecords (← getEnv)
  let inputRecord := inputType.getAppFn.constName?.bind fun name =>
    exports.find? name
  let numericInput := (numberType == some inputType) ||
    (numberType.isNone && (inputType.isConstOf ``Float || inputType.isConstOf ``Float32))
  unless numericInput || inputRecord.isSome do
    throwError "C++ codegen: second argument must be numeric or an exported record"
  let inputNumber ← if numericInput then pure inputType else do
    unless inputType.getAppArgs.size == 1 do throwError "C++ codegen: record input expects one number type"
    pure inputType.getAppArgs[0]!
  unless (numberType == some inputNumber) ||
      (numberType.isNone && (inputNumber.isConstOf ``Float || inputNumber.isConstOf ``Float32)) do
    throwError "C++ codegen: record input must use the exported number type"
  let cppType ← scalarType inputNumber numberType
  let resultShape ← if recordResult then do
    let shape ← fieldShape resultType numberType
    let .record _ := shape | throwError "C++ codegen: expected a record result"
    pure shape
  else do
    unless (← isDefEq inputNumber resultType) || (numberType.isNone && inputRecord.isNone &&
        (resultType.isConstOf ``Float || resultType.isConstOf ``Float32)) do
      throwError "C++ codegen: function result must have the input's numeric type"
    pure (.scalar (← scalarType resultType numberType))
  let (resultCppType, outputDeclaration) ← match resultShape with
    | .record _ => pure ("Output", ← renderRecord "Output" resultShape)
    | .scalar type => pure (type, #[])
    | _ => throwError "C++ codegen: unsupported function result shape"
  let inputFields ← fieldShape inputType numberType
  let (includes, aliases, inputCppType) := match inputRecord with
    | none => (#[], #[], cppType)
    | some record => (#[s!"#include \"{record.header}\"", ""],
        #[s!"    using {inputName} = ::{record.cppName}<{cppType}>;", ""], inputName)
  let locals := [(runtime[0]!.fvarId!, readValue snapshotFields "snapshot"),
    (runtime[1]!.fvarId!, readValue inputFields "input")]
  let (_, emission) ← (do
    let result ← evaluate (mkAppN (mkConst function) parameters) locals
    match resultShape with
    | .record _ =>
      emit "Output output;"
      commitValue resultShape result "output"
      emit "return output;"
    | _ =>
      let (type, text) ← scalar result
      unless type == resultCppType do throwError "C++ codegen: function result type mismatch"
      emit s!"return {text};").run { numberType, arithmetic }
  let mut body := pruneTemporaries (placeGatherLanes emission)
  for name in #["snapshot", "input"] do
    unless body.any (fun line =>
        (line.splitToList fun c => !(c.isAlphanum || c == '_')).contains name) do
      body := #[s!"static_cast<void>({name});"] ++ body
  let record ← renderRecord snapshotName snapshotFields
  let declarations := if declareRecords then aliases ++ record ++ outputDeclaration else #[]
  let includes := includes ++ emissionIncludes emission
  return (includes, declarations ++
    #[s!"    static {resultCppType} {method}(const {snapshotName}& snapshot, const {inputCppType}& input)", "    {"] ++
    body.map (fun line => if line.isEmpty then "" else "        " ++ line) ++ #["    }", ""])

/-- Close a record's arithmetic parameter before comparing signatures from
separate telescopes. A certified input can also mention the arithmetic
instances its predicate uses. Static parameters such as a topology remain significant. -/
def recordSignature (type : Expr) (numberType : Option Expr) (arithmetic : Array Expr := #[]) : MetaM Expr :=
  match numberType with
  | none => pure type
  | some number =>
    let used := arithmetic.filter fun parameter => parameter != number && (type.find? (· == parameter)).isSome
    mkForallFVars (#[number] ++ used) type

/-- Read a response record from the tuning specification or from processor state. -/
def renderSnapshot (function : Name) (parameters runtime : Array Expr)
    (resultType : Expr) (numberType : Option Expr) (arithmetic : Array FVarId)
    (expectedInput : Expr) (fromState declareRecords : Bool) : MetaM (Array String × Array String) := do
  let inputType ← inferType runtime[0]!
  let arithmeticParameters := if fromState then #[] else parameters.extract 0 (parameters.size - 1)
  unless ← isDefEq (← recordSignature inputType numberType arithmeticParameters) expectedInput do
    if fromState then
      throwError "C++ codegen: snapshot capture uses a different state record"
    else
      throwError "C++ codegen: snapshot capture uses a different logical specification"
  let inputFields ← fieldShape inputType numberType
  let outputFields ← fieldShape resultType numberType
  let .record _ := outputFields
    | throwError "C++ codegen: snapshot capture must return a record"
  let input := if fromState then "m_state" else "spec"
  let locals := [(runtime[0]!.fvarId!, readValue inputFields input)]
  let (_, emission) ← (do
    let result ← evaluate (mkAppN (mkConst function) parameters) locals
    emit "Snapshot result{};"
    commitValue outputFields result "result"
    emit "return result;").run { numberType, arithmetic }
  let placed := placeGatherLanes emission
  let body := if fromState || placed.any (fun line => (line.splitOn "spec.").length > 1)
    then placed else #["static_cast<void>(spec);"] ++ placed
  let method := if fromState then "    Snapshot MakeSnapshot() const" else
    "    static Snapshot MakeSnapshot(const LogicalSpec& spec)"
  let declarations ← if declareRecords then renderRecord "Snapshot" outputFields else pure #[]
  return (emissionIncludes emission,
    declarations ++ #[method, "    {"] ++
    (pruneTemporaries body).map (fun line => if line.isEmpty then "" else "        " ++ line) ++ #["    }", ""])

private def entryParameters (parameters : Array Expr) (contract : Bool) : MetaM (Array Expr) := do
  let runtime ← parameters.filterM fun parameter => return !(← isProp (← inferType parameter))
  let entryProof ← parameters.anyM fun parameter => do
    let type ← inferType parameter
    if !(← isProp type) then return false
    let name := type.getAppFn.constName?
    let isNumericLaw := name == some ``SmartGridOne.ParameterCurve.AffineLaws ||
      name == some ``SmartGridOne.ParameterCurve.IntervalLaws ||
      name == some ``SmartGridOne.ParameterCurve.MappingLaws ||
      name == some ``SmartGridOne.ParameterCurve.TuningArithmetic ||
      name == some ``SmartGridOne.Envelope.FixedProfiles ||
      name == some ``SmartGridOne.Reverb.Smoothing || name == some ``SmartGridOne.Reverb.StartupLaws ||
      name == some `DSP.GrainManager.TapeFloatLaws ||
      name == some `SmartGridOne.Delay.UnitReader
    return !(isNumericLaw && (← parameter.fvarId!.getDecl).binderInfo.isInstImplicit)
  unless contract == entryProof do
    throwError "C++ codegen: contract exports must explicitly declare their proof parameters with with_contract"
  return runtime

def generateParts (function : Name) (cppName : String) (generic : Bool)
    (method : Option String) (inputName : String) (declareRecords : Bool := true)
    (tuningState : Option Expr := none) (captureSpec : Option Expr := none)
    (captureSnapshot : Option Expr := none)
    (tuningMethod : String := "ComputeCoefficients")
    (resetState : Option Expr := none) (preparation : Bool := false)
    (declareCache : Bool := true) (copySpec : Bool := false)
    (resetOutput : Option Expr := none) (boundedIndices : Bool := false)
    (recordFunctionResult : Bool := false) (entryContract : Bool := false)
    (snapshotFromState : Bool := false) (uiPreparation : Bool := false)
    (snapshotName : String := "Snapshot") :
    MetaM (Array String × Array String) := do
  unless validIdentifier cppName && cppName.toList.head!.isUpper do
    throwError "C++ codegen: processor name must be a simple uppercase C++ identifier"
  if #["State", "Input", "Output"].contains cppName ||
      (generic && #["Number", "Size", "Vector"].contains cppName) then
    throwError "C++ codegen: processor name conflicts with a nested record"
  if (availableRecords (← getEnv)).toList.any (fun entry => entry.2.cppName == cppName) then
    throwError "C++ codegen: processor name conflicts with an exported record"
  if let some method := method then
    unless validIdentifier method && method.toList.head!.isUpper do
      throwError "C++ codegen: method name must be a simple uppercase C++ identifier"
    if cppName == "Snapshot" || method == cppName || (recordFunctionResult && method == "Output") ||
        #["Snapshot", "Input", "Frequency", "Number", "Size", "Vector"].contains method then
      throwError "C++ codegen: function name conflicts with an enclosing or nested name"
  let info ← getConstInfo function
  unless info.levelParams.isEmpty do
    throwError "C++ codegen: specialize the processor's number type before exporting"
  forallTelescopeReducing info.type fun parameters resultType => do
    let mut numberType := none
    let mut arithmetic := #[]
    let values ← entryParameters parameters entryContract
    let mut runtime := values
    let runtimeCount := if captureSpec.isSome || resetState.isSome || preparation then 1 else 2
    if generic then
      unless values.size ≥ runtimeCount + 1 do
        throwError "C++ codegen: generic export expects one arithmetic type parameter"
      unless (← inferType values[0]!) == mkSort (.succ .zero) do
        throwError "C++ codegen: generic export expects one arithmetic type parameter"
      let number := values[0]!
      numberType := some number
      for instanceParam in values.extract 1 (values.size - runtimeCount) do
        let type ← whnf (← inferType instanceParam)
        let name := type.getAppFn.constName?
        let args := type.getAppArgs
        unless args.size ≥ 1 && args[0]! == number &&
            (name.any (fun source =>
              #[``Add, ``Sub, ``Mul, ``Div, ``Neg, ``OfNat, ``OfScientific].contains source ||
                (source != ``DSP.Widening && arithmeticLowerings.contains source))) do
          throwError "C++ codegen: unsupported generic parameter {type}"
        if name == some ``OfNat then
          unless args.size == 2 && (natLiteral (← expose args[1]!)).isSome do
            throwError "C++ codegen: generic OfNat requires a literal numeral"
        arithmetic := arithmetic.push instanceParam.fvarId!
      runtime := values.extract (values.size - runtimeCount) values.size
    unless runtime.size == runtimeCount do
      throwError "C++ codegen: expected exactly {if runtimeCount == 2 then "two" else "one"} runtime arguments"
    if preparation then
      let inputType ← inferType runtime[0]!
      let inputShape ← fieldShape inputType numberType
      let outputShape ← fieldShape resultType numberType
      let .record _ := outputShape | throwError "C++ codegen: preparation must return a record"
      let (inputDeclaration, inputCppType) ← match inputShape with
        | .record _ =>
          if uiPreparation then pure (#[], "Snapshot")
          else do
            let declaration ← renderRecord "Input" inputShape
            pure (declaration, "Input")
        | .scalar ty => pure (#[],ty)
        | _ => throwError "C++ codegen: preparation input must be numeric or a record"
      let resultName := if uiPreparation then "PreparedResponse" else "Prepared"
      let methodName := if uiPreparation then "PrepareResponse" else "Prepare"
      let (_, emission) ← (do
        let output ← evaluate (mkAppN (mkConst function) parameters)
          [(runtime[0]!.fvarId!,readValue inputShape "input")]
        emit (resultName ++ " result{};")
        commitValue outputShape output "result"
        emit "return result;").run {numberType,arithmetic}
      return (emissionIncludes emission,
        inputDeclaration ++ (← renderRecord resultName outputShape) ++
        #[s!"    static {resultName} {methodName}(const {inputCppType}& input)", "    {"] ++
        (pruneTemporaries (placeGatherLanes emission)).map
          (fun line => if line.isEmpty then "" else "        " ++ line) ++ #["    }", ""])
    if let some expected := resetState then
      let stateType ← inferType runtime[0]!
      let resultType ← whnf resultType
      let paired := resultType.isAppOfArity ``Prod 2
      let stateResult := if paired then resultType.getAppArgs[0]! else resultType
      unless (← isDefEq (← recordSignature stateType numberType) expected) &&
          (← isDefEq stateType stateResult) do
        throwError "C++ codegen: reset must take and return the processor's State"
      let outputFields ← if paired then do
        let some expectedOutput := resetOutput
          | throwError "C++ codegen: reset returns Output for a state-only processor"
        let outputType := resultType.getAppArgs[1]!
        unless ← isDefEq (← recordSignature outputType numberType) expectedOutput do
          throwError "C++ codegen: reset output differs from the processor's Output"
        pure (some (← fieldShape outputType numberType))
        else pure none
      let fields ← fieldShape stateType numberType
      let (_, emission) ← (do
        let result ← evaluate (mkAppN (mkConst function) parameters)
          [(runtime[0]!.fvarId!, readValue fields "m_state")]
        let next ← if paired then selectField result 0 else pure result
        let output ← if paired then some <$> snapshot (← selectField result 1) else pure none
        let assignments ← changedAssignments fields next "m_state"
        for line in assignments do emit line
        if let some outputFields := outputFields then
          commitValue outputFields output.get! "m_output").run {numberType, arithmetic}
      return (emissionIncludes emission,
        #["    void Reset()", "    {"] ++ (pruneTemporaries (placeGatherLanes emission)).map ("        " ++ ·) ++ #["    }", ""])
    if let some expected := captureSpec then
      return ← renderSnapshot function parameters runtime resultType numberType arithmetic expected
        snapshotFromState declareRecords
    if let some method := method then
      return ← renderFunction function method parameters runtime resultType numberType arithmetic
        inputName declareRecords recordFunctionResult snapshotName
    if tuningState.isSome then runtime := #[runtime[1]!, runtime[0]!]
    let inputVariable := if tuningState.isSome then "spec" else "input"
    let stateType ← inferType runtime[0]!
    if let some expected := tuningState then
      unless ← isDefEq (← recordSignature stateType numberType) expected do
        throwError "C++ codegen: coefficient updater uses a different state record or different numeric type"
    let inputType ← inferType runtime[1]!
    if tuningState.isSome && !declareRecords then
      unless captureSnapshot.isSome &&
          (← isDefEq (← recordSignature inputType numberType) captureSnapshot.get!) do
        throwError "C++ codegen: prepared updater input must be the response Snapshot with matching numeric type and static parameters"
    let resultType ← whnf resultType
    let stateOnly ← isDefEq stateType resultType
    if tuningState.isSome && !stateOnly && captureSnapshot.isNone then
      throwError "C++ codegen: coefficient updater must return its State"
    unless stateOnly || resultType.isAppOfArity ``Prod 2 do
      throwError "C++ codegen: returned state type differs from input state"
    let resultArgs := resultType.getAppArgs
    unless stateOnly do
      unless ← isDefEq stateType resultArgs[0]! do
        throwError "C++ codegen: returned state type differs from input state"
    if let some expected := captureSnapshot then
      unless resultType.isAppOfArity ``Prod 2 do
        throwError "C++ codegen: prepared coefficients must return State and the response Snapshot"
      unless ← isDefEq (← recordSignature resultArgs[1]! numberType) expected do
        throwError "C++ codegen: prepared coefficients must return State and the response Snapshot with matching numeric type and static parameters"
    let stateFields ← fieldShape stateType numberType
    let inputFields ← fieldShape inputType numberType
    let outputFields ← if stateOnly then pure none else some <$> fieldShape resultArgs[1]! numberType
    let locals := [(runtime[0]!.fvarId!, readValue stateFields "m_state"),
      (runtime[1]!.fvarId!, readValue inputFields inputVariable)]
    let (_, emission) ← (do
      let result ← evaluate (mkAppN (mkConst function) parameters) locals
      match outputFields with
      | none =>
        let assignments ← changedAssignments stateFields result "m_state"
        for line in assignments do emit line
      | some outputFields =>
        if captureSnapshot.isSome then
          let next ← selectField result 0
          let output ← snapshot (← selectField result 1)
          let assignments ← changedAssignments stateFields next "m_state"
          for line in assignments do emit line
          commitValue outputFields output "m_responseSnapshot"
        else
          let output ← snapshot (← selectField result 1)
          let assignments ← changedAssignments stateFields (← selectField result 0) "m_state"
          for line in assignments do emit line
          commitValue outputFields output "m_output").run {
            numberType, arithmetic, boundedIndices}
    let placed := placeGatherLanes emission
    let body := if placed.any (fun line => (line.splitOn (inputVariable ++ ".")).length > 1)
      then placed else #[s!"static_cast<void>({inputVariable});"] ++ placed
    if tuningState.isSome then
      let cache := if captureSnapshot.isSome && declareRecords && declareCache then
        #["    Snapshot m_responseSnapshot{};", "",
          "    Snapshot MakeSnapshot() const", "    {", "        return m_responseSnapshot;", "    }", ""]
        else #[]
      let specRecord ← if declareRecords then renderRecord inputName inputFields else pure #[]
      let specArgument := if copySpec then s!"{inputName} spec" else s!"const {inputName}& spec"
      -- Prepared banks are short-lived value aggregates. Keep their installation
      -- in the caller so scalar replacement can remove the aggregate copy.
      let inlineAttribute := if copySpec then #["    [[gnu::always_inline]]"] else #[]
      let lines := cache ++ specRecord ++ inlineAttribute ++
        #[s!"    void {tuningMethod}({specArgument})", "    {"] ++
        (pruneTemporaries body).map (fun line => if line.isEmpty then "" else "        " ++ line) ++ #["    }", ""]
      return (emissionIncludes emission ++ rationalIncludes emission #[stateFields, inputFields], lines)
    let outputLines ← match outputFields with
      | none => pure #["    State m_state;", ""]
      | some outputFields => do
        let record ← renderRecord "Output" outputFields
        pure (record ++ #["    State m_state;", "    Output m_output;", ""])
    let lines := wideIndexAssertion emission ++
      (← renderRecord "State" stateFields) ++ (← renderRecord "Input" inputFields) ++
      outputLines ++ #["    void Process(Input& input)", "    {"] ++
      (scheduleStores (pruneTemporaries body)).map (fun line => if line.isEmpty then "" else "        " ++ line) ++
      #["    }", ""]
    let indexIncludes := if boundedIndices then #["#include \"CodegenInteger.hpp\""] else #[]
    let shapes := #[stateFields, inputFields] ++ outputFields.toArray
    return (indexIncludes ++ emissionIncludes emission ++ rationalIncludes emission shapes, lines)

private def generateResetParts (step reset : Name) (cppName : String) (generic : Bool) :
    MetaM (Array String × Array String) := do
  let (state, output) ← forallTelescopeReducing (← getConstInfo step).type fun parameters result => do
    let number := if generic then some parameters[0]! else none
    let state ← recordSignature (← inferType parameters[parameters.size - 2]!) number
    let result ← whnf result
    let output ← if result.isAppOfArity ``Prod 2 then
      some <$> recordSignature result.getAppArgs[1]! number
      else pure none
    return (state, output)
  let (includes, body) ← generateParts reset cppName generic none "Input"
    (resetState := some state) (resetOutput := output)
  return (includes, #[s!"    // Reset generated from {reset}.", "    //", ""] ++ body)

def generateWithTarget (function : Name) (cppName : String) (generic : Bool)
    (method : Option String) (reset : Option Name := none) (recordResult : Bool := false)
    (entryContract : Bool := false) : MetaM String := do
  let (includes, body) ← generateParts function cppName generic method "Input"
    (recordFunctionResult := recordResult) (entryContract := entryContract)
  let (resetIncludes, resetBody) ← match reset with
    | none => pure (#[], #[])
    | some name => generateResetParts function name cppName generic
  return String.intercalate "\n" (renderHeader function cppName generic (includes ++ resetIncludes) ++
    body ++ resetBody ++ #["};", ""]).toList

/-- Export a read-only computation over any compatible storage view. A view
provides the record members and indexing interface derived from the Lean type. -/
def generateView (function : Name) (cppName : String) (into : Bool := false) (callable : Bool := false)
    (alwaysInline : Bool := false) (moduleEntry : Bool := false) : MetaM String := do
  unless validIdentifier cppName do throwError "C++ codegen: invalid view export name"
  if moduleEntry && (into || callable) then
    throwError "C++ codegen: a stateless module entry needs one named input and a returned value"
  let info ← getConstInfo function
  unless info.levelParams.isEmpty do throwError "C++ codegen: view export needs a specialized function"
  forallTelescopeReducing info.type fun parameters resultType => do
    unless parameters.size == 1 do throwError "C++ codegen: view export expects one record input"
    let input := parameters[0]!
    let shape ← fieldShape (← inferType input) none
    let .record _ := shape | throwError "C++ codegen: view export expects one record input"
    let outputShape ← fieldShape resultType none
    if into then
      unless (recordFields outputShape).isSome do
        throwError "C++ codegen: a result view needs a record output"
    let result ← match outputShape with
      | .scalar type => pure type
      | .record _ | .optional _ => pure "Output"
      | _ => cppElementType outputShape
    let declarations ← match outputShape with
      | .record _ | .optional _ => if into then pure #[] else renderRecord result outputShape
      | _ => pure #[]
    let viewCalls := (viewExports.getState (← getEnv)).toList.toArray
    let (_, emission) ← (do
      let value ← evaluate (mkApp (mkConst function) input) [(input.fvarId!, readValue shape "input")]
      match outputShape with
      | .scalar type =>
        let (found, text) ← scalar value
        unless type == found do throwError "C++ codegen: view result type mismatch"
        emit s!"return {text};"
      | _ =>
        unless into do emit s!"{result} output;"
        let value ← if into then snapshot value else pure value
        commitValue outputShape value "output"
        unless into do emit "return output;").run {boundedIndices := true, viewCalls}
    let body := (pruneTemporaries (placeGatherLanes emission) true).map fun line =>
      if line.isEmpty then "" else "        " ++ line
    let inlineAttribute := if alwaysInline then "[[gnu::always_inline]] " else ""
    let (moduleInput, moduleParameters) ← if moduleEntry then renderModuleInput shape input else pure (#[], #[])
    let moduleArguments := if moduleParameters.isEmpty then ""
      else "<" ++ String.intercalate ", " moduleParameters.toList ++ ">"
    let template := if moduleParameters.isEmpty then #[]
      else #[s!"    template<{String.intercalate ", " (moduleParameters.toList.map ("typename " ++ ·))}>"]
    let signature := if moduleEntry then
      template ++ #[s!"    {inlineAttribute}static {result} Process([[maybe_unused]] const Input{moduleArguments}& input)"]
    else if into then
      #["    template<typename Input, typename Output>",
        s!"    {inlineAttribute}static void Evaluate([[maybe_unused]] const Input& input, Output& output)"]
      else #["    template<typename Input>",
        s!"    {inlineAttribute}static {result} Evaluate([[maybe_unused]] const Input& input)"]
    let inputDeclaration ← if callable then renderRecord "Input" shape else pure (template ++ moduleInput)
    let adapter := if callable then renderViewAdapter shape result else #[]
    let shapes := #[shape, outputShape]
    let tupleHeaders := if emission.usesTuples || shapes.any shapeUsesTuples
      then #["#include <tuple>"] else #[]
    let includes :=
      #["#include \"CodegenInteger.hpp\""] ++ tupleHeaders ++ emissionIncludes emission ++
        rationalIncludes emission shapes
    return String.intercalate "\n" (renderHeader function cppName false includes ++
      wideIndexAssertion emission ++ inputDeclaration ++ declarations ++
      signature ++ #["    {"] ++ body ++ #["    }", ""] ++ adapter ++ #["};", ""]).toList

private partial def storageHeaders : Shape → Array String
  | .storage _ header => #[header]
  | .record fields => fields.flatMap (fun (_, field) => storageHeaders field)
  | .vector _ element | .lanes element | .indexed _ element | .optional element => storageHeaders element
  | .scalar _ => #[]

/-- Export a StateM action over exclusive storage. A record view also supports
ordinary StateM reads and updates derived from its generated field layout.
The action returns its Lean result, with `PUnit` emitted as `void`. -/
def generateEffect (function : Name) (cppName : String) (ownRecord : Bool := false)
    (outlined : Bool := false) (generic : Bool := false) (declareState : Bool := false)
    (entryContract : Bool := false)
    (scalarInputs : Bool := false) (callable : Bool := false) (borrowInput : Bool := false)
    (staticCapacity : Bool := false) (alwaysInline : Bool := false)
    (moduleEntry : Bool := false) (namedRecordInput : Bool := false) : MetaM (String × Array String) := do
  unless validIdentifier cppName do throwError "C++ codegen: invalid state view export name"
  if moduleEntry && (!declareState || scalarInputs) then
    throwError "C++ codegen: a module entry needs declared State and record Input"
  let info ← getConstInfo function
  unless info.levelParams.isEmpty do throwError "C++ codegen: state export needs a specialized action"
  forallTelescopeReducing info.type fun parameters resultType => do
    let values ← entryParameters parameters entryContract
    let capacity ← if staticCapacity then do
      unless values.size == 3 && (← inferType values[0]!).isConstOf ``Nat do
        throwError "C++ codegen: expected a static capacity before input and state"
      pure (some values[0]!)
    else pure none
    let values := if staticCapacity then values.extract 1 values.size else values
    -- A concrete storage interpretation may be used by an allowlisted action.
    -- Its dictionary is never part of the native function signature.
    let values ← if generic then pure values else do
      let interpretations := values.extract 0 (values.size - 2)
      unless ← interpretations.allM (fun value => do
        return (← value.fvarId!.getDecl).binderInfo.isInstImplicit && (← isTransform value)) do
        throwError "C++ codegen: only storage interpretations may precede the input and state"
      pure (values.extract interpretations.size values.size)
    unless (if generic then values.size ≥ 3 else values.size == 2) do
      throwError "C++ codegen: state export expects one input and one state"
    let numberType ← if generic then do
      let number := values[0]!
      unless (← inferType number) == mkSort (.succ .zero) do
        throwError "C++ codegen: generic state export expects a number type"
      pure (some number)
    else pure none
    let explicitWidth ← if generic && values.size > 3 && (← inferType values[1]!).isConstOf ``Nat then
      pure (some values[1]!) else pure none
    let arithmetic := if generic then
      (values.extract (if explicitWidth.isSome then 2 else 1) (values.size - 2)).map Expr.fvarId! else #[]
    let laneCount ← match explicitWidth, numberType with
      | none, some number => carrierWidth number (arithmetic.map Expr.fvar)
      | _, _ => pure explicitWidth
    let wideNumber ← arithmetic.anyM fun id => do
      return (← whnf (← inferType (.fvar id))).isAppOfArity ``DSP.Widening 1
    let input := values[values.size - 2]!
    let state := values.back!
    let inputType ← whnf (← inferType input)
    let shape ← fieldShape inputType numberType (laneCount := laneCount)
    let noInput := (ownRecord || callable) && inputType.isConstOf ``PUnit
    let namedInput := moduleEntry || namedRecordInput
    let (moduleInput, moduleParameters) ← if namedInput && !noInput then
      renderModuleInput shape input
    else pure (#[], #[])
    let moduleTemplate := if moduleParameters.isEmpty then #[]
      else #[s!"    template<{String.intercalate ", " (moduleParameters.toList.map ("typename " ++ ·))}>"]
    let viewInput := !namedInput && (ownRecord && (generic || borrowInput) || callable) &&
      !noInput && !scalarInputs
    let (inputValue, inputParameters) ← if scalarInputs then do
      let .record fields := shape
        | throwError "C++ codegen: scalar_inputs requires a record"
      let values ← fields.mapM fun (name, field) => do
        let .scalar type := field
          | throwError "C++ codegen: scalar_inputs requires scalar fields"
        let parameter := "input_" ++ name
        pure (Value.scalar type parameter, s!", {type} {parameter}")
      pure (Value.record (values.map Prod.fst), String.join (values.map Prod.snd).toList)
    else
      let inputParameterType := if !moduleParameters.isEmpty then
          s!"Input<{String.intercalate ", " moduleParameters.toList}>"
        else if viewInput then "InputView" else "Input"
      pure (readValue shape "input", if noInput then "" else s!", [[maybe_unused]] const {inputParameterType}& input")
    let recordState ← if ownRecord then do
      let storage ← fieldShape (← inferType state) numberType (nativeStorage := true)
        (laneCount := laneCount) (capacity := capacity)
      let .record _ := storage | throwError "C++ codegen: state export expects record storage"
      pure (some storage)
    else do
      let .record _ := shape | throwError "C++ codegen: state export expects a record input"
      pure none
    let resultType ← whnf resultType
    unless resultType.isAppOfArity ``Prod 2 &&
        (← isDefEq resultType.getAppArgs[1]! (← inferType state)) do
      throwError "C++ codegen: state export expects a StateM action"
    let result ← whnf resultType.getAppArgs[0]!
    let noResult := result.isConstOf ``PUnit
    let outputShape ← fieldShape result numberType (laneCount := laneCount)
    let returnType ← if noResult then pure "void" else
      match outputShape with
      | .record _ | .optional _ => pure "Output"
      | _ => cppElementType outputShape
    let env ← getEnv
    let stateCalls := (stateExports.getState env).toList.toArray.filter fun (source, target) =>
      source != function && !target.staticCapacity && target.borrowed == !ownRecord &&
        (!target.packed || generic || target.localPacked)
    let viewCalls := (viewExports.getState env).toList.toArray
    let transforms ← parameters.filterM isTransform
    let (_, emission) ← (do
      let destination := recordState.elim Destination.value (Destination.action · "state")
      let locals := [(input.fvarId!, inputValue), (state.fvarId!, .borrowed "state" 0)]
      let locals := explicitWidth.elim locals fun width => (width.fvarId!, .scalar "size_t" "Size") :: locals
      let locals := capacity.elim locals fun size =>
        (size.fvarId!, .scalar "size_t" "State::x_capacity") :: locals
      let result ← evaluate (mkAppN (mkConst function) parameters)
        locals destination
      let .record fields _ := result | throwError "C++ codegen: state action did not return a value and state"
      let .borrowed "state" version := fields[1]!
        | throwError "C++ codegen: action replaced its borrowed storage"
      unless version == (← get).stateVersion do
        throwError "C++ codegen: action returned an old state snapshot"
      unless noResult do
        let value ← selectField result 0
        match outputShape with
        | .scalar _ =>
          let (_, text) ← scalar value
          emit s!"return {text};"
        | _ =>
          emit s!"{returnType} output;"
          commitValue outputShape value "output"
          emit "return output;").run {
          stateDialect := true, boundedIndices := true, recordState, stateCalls, viewCalls,
          numberType, laneCount, arithmetic, transforms, foldVectorConstants := generic && ownRecord}
    let pruneJoins := borrowInput || emission.usesViewCalls
    let lines := pruneTemporaries (placeGatherLanes emission) pruneJoins
    let lines := if pruneJoins then lines else annotateUnusedJoins lines
    let body := lines.map fun line =>
      if line.isEmpty then "" else "        " ++ line
    let inputDeclaration ← if !(ownRecord || callable) || noInput || scalarInputs then pure #[] else
      if namedInput then pure (moduleTemplate ++ moduleInput)
      else
        match shape with
        | .record _ | .optional _ => renderRecord "Input" shape
        | _ => pure #[s!"    using Input = {← cppElementType shape};", ""]
    let outputDeclaration ← match outputShape with
      | .record _ | .optional _ => if noResult then pure #[] else renderRecord "Output" outputShape
      | _ => pure #[]
    let parameters := "State& state" ++ inputParameters
    let templates := if moduleEntry then moduleTemplate
      else if namedRecordInput then
        let parameters := "State" :: moduleParameters.toList
        #[s!"    template<{String.intercalate ", " (parameters.map ("typename " ++ ·))}>"]
      else if viewInput then #["    template<typename State, typename InputView>"]
      else if ownRecord || callable || scalarInputs then #["    template<typename State>"]
      else #["    template<typename State, typename Input>"]
    let inlineAttribute := if outlined then "[[gnu::noinline]] "
      else if alwaysInline then "[[gnu::always_inline]] " else ""
    let reuseChildren := !(ownedRecords.getState (← getEnv)).isEmpty
    let (stateDeclaration, ownedHeaders) ← if declareState && (moduleEntry || reuseChildren) then
      renderOwnedState recordState.get! (← inferType state) emission.scopedQueueFields
    else if declareState then pure (← renderRecord "State" recordState.get!, #[])
    else pure (#[], #[])
    let includes :=
      #["#include \"CodegenInteger.hpp\"", "#include <tuple>"] ++
        emissionIncludes emission (recordState.elim #[] storageHeaders ++ ownedHeaders) ++
        rationalIncludes emission (#[shape, outputShape] ++ recordState.toArray)
    let code := String.intercalate "\n" (renderHeader function cppName generic includes wideNumber ++
      wideIndexAssertion emission ++ stateDeclaration ++ inputDeclaration ++ outputDeclaration ++
      templates ++ #[s!"    {inlineAttribute}static {returnType} Process({parameters})", "    {"] ++
      body ++ #["    }", "", "};", ""]).toList
    return (code, emission.scopedQueueFields.filter (·.startsWith "state."))

/-- Assemble processing and response definitions in one enclosing filter.
They share the same scalar/vector target; each retains its own Lean source. -/
private partial def firstScalarField : Shape → String
  | .record fields => fields[0]!.1 ++ (match fields[0]!.2 with
      | .scalar _ => ""
      | rest => "." ++ firstScalarField rest)
  | _ => ""

def generateFilterResponses (step : Name) (responses : Array (Name × String))
    (cppName : String) (generic : Bool) (tuning : Option Name := none)
    (capture : Bool := false) (preparedTuning : Option Name := none)
    (reset : Option Name := none) (preparedBank : Option Name := none)
    (preparation : Option Name := none) (externalResponse : Bool := false)
    (stateCapture : Option Name := none) (uiResponse : Option (Name × Name) := none) : MetaM String := do
  if preparedBank.isSome && !(generic && capture && tuning.isSome) then
    throwError "C++ codegen: prepared bank requires a generic sampled filter"
  if preparation.isSome && preparedBank.isNone then
    throwError "C++ codegen: preparation requires a prepared bank installer"
  if preparedTuning.isSome && !(capture && tuning.isSome) then
    throwError "C++ codegen: prepared updater requires a sampled filter"
  if #["Snapshot", "Frequency", "LogicalSpec", "PreparedSpec", "Preparation"].contains cppName then
    throwError "C++ codegen: filter name conflicts with a response member"
  if responses.isEmpty && !externalResponse then throwError "C++ codegen: filter needs at least one response"
  let (stepIncludes, stepBody) ← generateParts step cppName generic none "Input"
  let mut includes := stepIncludes
  let mut body := stepBody
  let mut methods := #["Process", "Reset", "State", "Output", "LogicalSpec", "ComputeCoefficients",
    "ComputeCoefficientsFromSnapshot", "ComputeCoefficientsFromPrepared", "PreparedCoefficients",
    "MakeSnapshot", "UIState", "PreparedSpec", "InstallPrepared", "Preparation"]
  let mut tuningMembers := #[]
  if let some tuning := tuning then
    let info ← getConstInfo step
    let expected ← forallTelescopeReducing info.type fun parameters _ => do
      let type ← inferType parameters[parameters.size - 2]!
      recordSignature type (if generic then some parameters[0]! else none)
    let snapshotSignature ← if externalResponse && stateCapture.isNone then do
      forallTelescopeReducing (← getConstInfo tuning).type fun parameters result => do
        let result ← whnf result
        unless result.isAppOfArity ``Prod 2 do
          throwError "C++ codegen: external response requires tuning to return State and Snapshot"
        return some (← recordSignature result.getAppArgs[1]! (if generic then some parameters[0]! else none))
    else if capture && !externalResponse then do
      let responseType := (← getConstInfo responses[0]!.1).type
      forallTelescopeReducing responseType fun parameters _ => do
        let type ← inferType parameters[parameters.size - 2]!
        return some (← recordSignature type (if generic then some parameters[0]! else none))
      else pure none
    let (extraIncludes, tuningBody) ← generateParts tuning cppName generic none "LogicalSpec" true
      (some expected) none (if stateCapture.isSome then none else snapshotSignature)
    includes := includes ++ extraIncludes
    if externalResponse && stateCapture.isNone then
      let fields ← forallTelescopeReducing (← getConstInfo tuning).type fun parameters result => do
        let result ← whnf result
        fieldShape result.getAppArgs[1]! (if generic then some parameters[0]! else none)
      tuningMembers ← renderRecord "Snapshot" fields
    tuningMembers := tuningMembers ++ #[s!"    // Coefficients generated from {tuning}.", "    //", ""] ++ tuningBody
    if let some snapshot := stateCapture then
      if let some expectedResult := snapshotSignature then
        let actual ← forallTelescopeReducing (← getConstInfo snapshot).type fun parameters result =>
          recordSignature result (if generic then some parameters[0]! else none)
        unless ← isDefEq actual expectedResult do
          throwError "C++ codegen: capture must return the response Snapshot"
      let (captureIncludes, captureBody) ← generateParts snapshot cppName generic none "State"
        externalResponse (captureSpec := some expected) (snapshotFromState := true)
      includes := includes ++ captureIncludes
      tuningMembers := tuningMembers ++ #[s!"    // Snapshot generated from {snapshot}.", "    //", ""] ++ captureBody
    if let some prepared := preparedTuning then
      let (extraIncludes, preparedBody) ← if stateCapture.isSome then
        generateParts prepared cppName generic none "PreparedCoefficients" true
          (some expected) none none "ComputeCoefficientsFromPrepared"
      else
        generateParts prepared cppName generic none "Snapshot" false
          (some expected) none snapshotSignature "ComputeCoefficientsFromSnapshot"
      includes := includes ++ extraIncludes
      tuningMembers := tuningMembers ++ #[s!"    // Prepared coefficients generated from {prepared}.", "    //", ""] ++ preparedBody
    if let some prepared := preparedBank then
      let (extraIncludes, preparedBody) ← generateParts prepared cppName generic none "PreparedSpec" true
        (some expected) none (if stateCapture.isSome then none else snapshotSignature)
        "InstallPrepared" (declareCache := false) (copySpec := true)
      includes := includes ++ extraIncludes
      tuningMembers := tuningMembers ++ preparedBody
  if let some prepare := preparation then
    let (extraIncludes, preparationBody) ← generateParts prepare cppName true none "Input" (preparation := true)
    for line in extraIncludes do
      unless includes.contains line do includes := includes.push line
    body := body ++ #["    template<size_t Width>", "    struct Preparation", "    {",
      "        using Vector = MultiChannelNumber<Number, Width>;", ""] ++
      preparationBody.map (fun line => if line.isEmpty then "" else "    " ++ line) ++ #["    };", ""]
  let mut signature : Option Expr := none
  for (response, method) in responses do
    if methods.contains method then throwError "C++ codegen: duplicate or reserved response method {method}"
    methods := methods.push method
    -- Compare the full Lean function types, including arithmetic parameters
    -- and snapshot identity. Equal layouts alone are insufficient.
    let type := (← getConstInfo response).type
    let declareRecords := signature.isNone
    match signature with
    | none => signature := some type
    | some expected =>
      unless ← isDefEq type expected do
        throwError "C++ codegen: response methods must have the same snapshot and frequency types"
    let (extraIncludes, responseBody) ← generateParts response cppName generic (some method) "Frequency" declareRecords
    for line in extraIncludes do
      unless includes.contains line do includes := includes.push line
    body := body ++ #[s!"    // Response generated from {response}.", "    //", ""] ++ responseBody
  if let some (prepare, evaluate) := uiResponse then
    unless capture && responses.size == 1 && responses[0]!.2 == "MagnitudeSquared" do
      throwError "C++ codegen: prepared UI response requires one sampled MagnitudeSquared method"
    let responseInputs ← forallTelescopeReducing (← getConstInfo responses[0]!.1).type fun args _ => do
      let number := if generic then some args[0]! else none
      return (← recordSignature (← inferType args[args.size - 2]!) number,
        ← recordSignature (← inferType args[args.size - 1]!) number)
    let preparedType ← forallTelescopeReducing (← getConstInfo prepare).type fun args result => do
      let number := if generic then some args[0]! else none
      unless ← isDefEq (← recordSignature (← inferType args.back!) number) responseInputs.1 do
        throwError "C++ codegen: UI preparation must take the response Snapshot"
      recordSignature result number
    forallTelescopeReducing (← getConstInfo evaluate).type fun args _ => do
      let number := if generic then some args[0]! else none
      unless (← isDefEq (← recordSignature (← inferType args[args.size - 2]!) number) preparedType) &&
          (← isDefEq (← recordSignature (← inferType args[args.size - 1]!) number) responseInputs.2) do
        throwError "C++ codegen: prepared UI response must take the prepared record and response Frequency"
    let (prepIncludes, prepBody) ← generateParts prepare cppName generic none "Snapshot"
      (preparation := true) (uiPreparation := true)
    let (evalIncludes, evalBody) ← generateParts evaluate cppName generic (some "MagnitudeSquaredPrepared")
      "Frequency" false (snapshotName := "PreparedResponse")
    for line in prepIncludes ++ evalIncludes do
      unless includes.contains line do includes := includes.push line
    body := body ++ prepBody ++ evalBody
  body := body ++ tuningMembers
  if let some reset := reset then
    let (resetIncludes, resetBody) ← generateResetParts step reset cppName generic
    includes := includes ++ resetIncludes
    body := body ++ resetBody
  if capture then
    unless tuning.isSome do throwError "C++ codegen: sampled filters require coefficient preparation"
    includes := includes.push "#include \"GeneratedFilterUI.hpp\""
    let self := if generic then s!"{cppName}<Number, Size>" else cppName
    let number ← if generic then pure "Number" else do
      let info ← getConstInfo step
      let field ← forallTelescopeReducing info.type fun parameters _ => do
        let shape ← fieldShape (← inferType parameters[parameters.size - 2]!) none
        pure (firstScalarField shape)
      pure ("decltype(State{}." ++ field ++ ")")
    body := body ++ #[s!"    using NumberType = {number};",
      s!"    static constexpr size_t x_numChannels = {if generic then "Size" else "1"};", ""]
    for (_, method) in responses do
      let label := if method == "MagnitudeSquared" then "" else (method.dropEnd "MagnitudeSquared".length).toString
      let adapter := s!"GeneratedResponseSnapshot<{self}, &{self}::{method}>"
      let aliasName := label ++ "UIState"
      body := body ++ #[s!"    using {aliasName} = TransferFunctionGeneric<{adapter}>;", ""]
      if label.isEmpty then
        body := body ++ #["    void PopulateUIStateSample(SampledSnapshotWriter<UIState>& writer) const",
          "    {", "        writer.PopulateUIStateSample([&]", "        {",
          "            return MakeSnapshot();", "        });", "    }", ""]
  return String.intercalate "\n" (renderHeader step cppName generic includes ++ body ++ #["};", ""]).toList

/-- A processor with coefficient preparation and a snapshot, without imposing
any scalar response method on a multi-output processor. -/
def generateTunedSnapshot (step tuning capture : Name) (cppName : String) : MetaM String := do
  if #["Snapshot", "LogicalSpec"].contains cppName then
    throwError "C++ codegen: processor name conflicts with a coefficient member"
  let (stepIncludes, stepBody) ← generateParts step cppName true none "Input"
  let expectedState ← forallTelescopeReducing (← getConstInfo step).type fun ps _ => do
    recordSignature (← inferType ps[ps.size-2]!) (some ps[0]!)
  let (tuneIncludes, tuneBody) ← generateParts tuning cppName true none "LogicalSpec" true (some expectedState)
  let expectedSpec ← forallTelescopeReducing (← getConstInfo tuning).type fun ps _ => do
    recordSignature (← inferType ps[ps.size-2]!) (some ps[0]!) (ps.extract 0 (ps.size - 2))
  let (captureIncludes, captureBody) ← generateParts capture cppName true none "LogicalSpec" true none (some expectedSpec)
  let includes := (stepIncludes ++ tuneIncludes ++ captureIncludes).toList.eraseDups.toArray
  let body := stepBody ++ #[s!"    // Coefficients generated from {tuning}.", "    //", ""] ++ tuneBody ++
    #[s!"    // Snapshot generated from {capture}.", "    //", ""] ++ captureBody
  return String.intercalate "\n" (renderHeader step cppName true includes ++ body ++ #["};", ""]).toList

def generateFilter (step response : Name) (cppName : String) (generic : Bool) : MetaM String :=
  generateFilterResponses step #[(response, "MagnitudeSquared")] cppName generic

def generate (function : Name) (cppName : String) : MetaM String :=
  generateWithTarget function cppName false none

def generateGeneric (function : Name) (cppName : String) (reset : Option Name := none) : MetaM String :=
  generateWithTarget function cppName true none reset

/-- Export the same pure preparation used by filter banks as a standalone API. -/
def generatePreparation (function : Name) (cppName : String) (generic : Bool) : MetaM String := do
  if #["Prepared", "Prepare"].contains cppName then
    throwError "C++ codegen: preparation name conflicts with a nested member"
  let (includes, body) ← generateParts function cppName generic none "Input" (preparation := true)
  return String.intercalate "\n" (renderHeader function cppName generic includes ++ body ++ #["};", ""]).toList

def generateFunction (function : Name) (cppName method : String) (generic : Bool)
    (recordResult : Bool := false) (entryContract : Bool := false) : MetaM String :=
  generateWithTarget function cppName generic (some method)
    (recordResult := recordResult) (entryContract := entryContract)

elab "#generate_cpp_filter " step:ident " response " response:ident " as " cppName:ident
    " to " path:str : command => do
  let code ← liftTermElabM <| generateFilter step.getId response.getId cppName.getId.toString false
  let output : System.FilePath := path.getString
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  logInfo m!"Generated {output} with processing and response members"

elab "#generate_cpp_filter_generic " step:ident " response " responseFunction:ident " as " cppName:ident
    " to " path:str : command => do
  let code ← liftTermElabM <| generateFilter step.getId responseFunction.getId cppName.getId.toString true
  let output : System.FilePath := path.getString
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  logInfo m!"Generated {output} with processing and response members using MultiChannelNumber arithmetic"

declare_syntax_cat cppResponse
syntax ident " as " ident : cppResponse

declare_syntax_cat cppPrepared
syntax "prepared " ident : cppPrepared

elab "#generate_cpp_filter_responses " step:ident
    "[" entries:cppResponse,* "]" " as " cppName:ident " to " path:str : command => do
  let pairs ← entries.getElems.mapM fun entry => do
    match entry with
    | `(cppResponse| $r:ident as $m:ident) => pure (r.getId, m.getId.toString)
    | _ => throwError "C++ codegen: invalid response entry"
  let code ← liftTermElabM <| generateFilterResponses step.getId pairs cppName.getId.toString false
  let output : System.FilePath := path.getString
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  logInfo m!"Generated {output} with named response members"

elab "#generate_cpp_filter_responses_generic " step:ident
    "[" entries:cppResponse,* "]" " as " cppName:ident " to " path:str : command => do
  let pairs ← entries.getElems.mapM fun entry => do
    match entry with
    | `(cppResponse| $r:ident as $m:ident) => pure (r.getId, m.getId.toString)
    | _ => throwError "C++ codegen: invalid response entry"
  let code ← liftTermElabM <| generateFilterResponses step.getId pairs cppName.getId.toString true
  let output : System.FilePath := path.getString
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  logInfo m!"Generated {output} with named response members"

elab "#generate_cpp_tuned_filter " step:ident tuning:ident
    "[" entries:cppResponse,* "]" " as " cppName:ident " to " path:str : command => do
  let pairs ← entries.getElems.mapM fun entry => do
    match entry with
    | `(cppResponse| $r:ident as $m:ident) => pure (r.getId, m.getId.toString)
    | _ => throwError "C++ codegen: invalid response entry"
  let code ← liftTermElabM <| generateFilterResponses step.getId pairs cppName.getId.toString false (some tuning.getId)
  let output : System.FilePath := path.getString
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  logInfo m!"Generated {output} with coefficient update and response members"

elab "#generate_cpp_tuned_filter_generic " step:ident tuning:ident
    "[" entries:cppResponse,* "]" " as " cppName:ident " to " path:str : command => do
  let pairs ← entries.getElems.mapM fun entry => do
    match entry with
    | `(cppResponse| $r:ident as $m:ident) => pure (r.getId, m.getId.toString)
    | _ => throwError "C++ codegen: invalid response entry"
  let code ← liftTermElabM <| generateFilterResponses step.getId pairs cppName.getId.toString true (some tuning.getId)
  let output : System.FilePath := path.getString
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  logInfo m!"Generated {output} with coefficient update and response members"

elab "#generate_cpp_tuned_snapshot_generic " step:ident tuning:ident capture:ident
    " as " cppName:ident " to " path:str : command => do
  let code ← liftTermElabM <| generateTunedSnapshot step.getId tuning.getId capture.getId cppName.getId.toString
  let output : System.FilePath := path.getString
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  logInfo m!"Generated {output} with coefficient update and snapshot capture"

elab "#generate_cpp_record " record:ident " as " cppName:ident " to " path:str : command => do
  let recordName := record.getId
  let targetName := cppName.getId.toString
  let output : System.FilePath := path.getString
  unless output.fileName == some (targetName ++ ".hpp") do
    throwError "C++ codegen: shared record header must be named {targetName}.hpp"
  let exports := availableRecords (← getEnv)
  if exports.contains recordName || exports.toList.any (fun entry => entry.2.cppName == targetName) then
    throwError "C++ codegen: shared record is already exported or its C++ name is in use"
  let code ← liftTermElabM <| generateRecord recordName targetName
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  modifyEnv fun env => recordExports.addEntry env (recordName, ⟨targetName, targetName ++ ".hpp"⟩)
  logInfo m!"Generated shared record {output} from {recordName}"

elab "#generate_cpp " function:ident " as " cppName:ident " to " path:str : command => do
  let code ← liftTermElabM <| generate function.getId cppName.getId.toString
  let output : System.FilePath := path.getString
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  logInfo m!"Generated {output} from {function.getId}"

syntax cppReset := "resetWith " ident

elab "#generate_cpp_generic " function:ident resetSyntax:(cppReset)?
    " as " cppName:ident " to " path:str : command => do
  let code ← liftTermElabM <| generateGeneric function.getId cppName.getId.toString
    (resetSyntax.map (fun p => p.raw[1].getId))
  let output : System.FilePath := path.getString
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  logInfo m!"Generated {output} from {function.getId} with MultiChannelNumber arithmetic"

syntax cppFunctionResult := "returning_record"

elab "#generate_cpp_function " function:ident contract:(&"with_contract")?
    " as " cppName:ident " method " methodName:ident result:(cppFunctionResult)?
    " to " path:str : command => do
  let code ← liftTermElabM <| generateFunction function.getId cppName.getId.toString
    methodName.getId.toString false (recordResult := result.isSome) (entryContract := contract.isSome)
  let output : System.FilePath := path.getString
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  logInfo m!"Generated {output} from {function.getId} as a pure function"

elab "#generate_cpp_bounded " function:ident " as " cppName:ident " to " path:str : command => do
  let source := function.getId
  let name := cppName.getId.toString
  let (includes, body) ← liftTermElabM <|
    generateParts source name false none "Input" (boundedIndices := true)
  let code := String.intercalate "\n" (renderHeader source name false includes ++ body ++ #["};", ""]).toList
  let output : System.FilePath := path.getString
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  logInfo m!"Generated {output} from {source} with bounded indices"

private def registerSharedLayout (source : Name) (cppName header : String) (sharing : MetaM Expr) :
    CommandElabM Unit := do
  let (name, type) ← liftTermElabM do
    let type ← whnf (← sharing)
    let .const name _ := type.getAppFn | throwError "C++ codegen: a shared layout needs a structure"
    unless !type.hasFVar && (getStructureInfo? (← getEnv) name).isSome do
      throwError "C++ codegen: a shared layout needs a closed structure"
    if (ownedRecords.getState (← getEnv)).contains name then
      throwError "C++ codegen: the layout from {source} is already shared"
    pure (name, type)
  modifyEnv fun env => ownedRecords.addEntry env (name, {cppName, header, type})

elab "#generate_cpp_view " function:ident alwaysInline:(&"always_inline")? moduleEntry:(&"module_entry")?
    sharedOutput:(&"shared_output")?
    " as " cppName:ident " to " path:str : command => do
  let code ← liftTermElabM <| generateView function.getId cppName.getId.toString
    (alwaysInline := alwaysInline.isSome) (moduleEntry := moduleEntry.isSome)
  let output : System.FilePath := path.getString
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  if sharedOutput.isSome then
    let header := cppName.getId.toString ++ ".hpp"
    unless output.fileName == some header do
      throwError "C++ codegen: shared output header must be named {header}"
    registerSharedLayout function.getId (cppName.getId.toString ++ "::Output") header do
      forallTelescopeReducing (← getConstInfo function.getId).type fun _ result => pure result
  logInfo m!"Generated {output} from {function.getId} as a read-only view"

/-- Export a closed specialization of a Lean function with one record input.
Subsequent exports call the same procedure through the common emitter. -/
elab "#generate_cpp_view_callable " function:ident " as " cppName:ident " to " path:str : command => do
  let wrapper := function.getId
  let target := cppName.getId.toString
  let output : System.FilePath := path.getString
  let header := target ++ ".hpp"
  unless output.fileName == some header do
    throwError "C++ codegen: view header must be named {header}"
  let (source, parameters) ← liftTermElabM do
    let info ← getConstInfo wrapper
    let some body := info.value? | throwError "C++ codegen: a callable view must be a definition"
    let .forallE _ domain _ _ ← whnf info.type
      | throwError "C++ codegen: a callable view needs one record argument"
    withLocalDeclD `input domain fun input => do
      let call := (mkApp body input).headBeta
      let .const source _ := call.getAppFn
        | throwError "C++ codegen: a callable view must specialize a named definition"
      let args := call.getAppArgs
      unless args.back? == some input do
        throwError "C++ codegen: a callable view must pass its record argument directly"
      let parameters := args.extract 0 (args.size - 1)
      unless parameters.all (!·.hasFVar) do
        throwError "C++ codegen: specialization arguments must be closed"
      pure (source, parameters)
  let exported := viewExports.getState (← getEnv)
  if exported.contains source || exported.toList.any (fun entry => entry.2.cppName == target) then
    throwError "C++ codegen: view is already exported or its C++ name is in use"
  let code ← liftTermElabM <| generateView wrapper target (callable := true)
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  modifyEnv fun env => viewExports.addEntry env (source, { cppName := target, header, parameters })
  logInfo m!"Generated {output} from {wrapper} as a callable view"

elab "#generate_cpp_view_into " function:ident " as " cppName:ident " to " path:str : command => do
  let code ← liftTermElabM <| generateView function.getId cppName.getId.toString (into := true)
  let output : System.FilePath := path.getString
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  modifyEnv fun env => compiledActions.addEntry env function.getId
  logInfo m!"Generated {output} from {function.getId} into a result view"

private def checkStateExport (source : Name) (cppName : String) (output : System.FilePath) :
    CommandElabM String := do
  let header := cppName ++ ".hpp"
  unless output.fileName == some header do
    throwError "C++ codegen: state header must be named {header}"
  let exports := stateExports.getState (← getEnv)
  if exports.contains source || exports.toList.any (fun entry => entry.2.cppName == cppName) then
    throwError "C++ codegen: state action is already exported or its C++ name is in use"
  return header

elab "#generate_cpp_effect " function:ident callable:(&"callable")? contract:(&"with_contract")?
    scalarInputs:(&"scalar_inputs")? " as " cppName:ident
    " to " path:str : command => do
  let source := function.getId
  let target := cppName.getId.toString
  let output : System.FilePath := path.getString
  let binding ← if callable.isSome then do
    let header ← checkStateExport source target output
    pure (some ({ cppName := target, header, borrowed := true, scalarInputs := scalarInputs.isSome } : StateExport))
  else pure none
  let (code, scopedQueueFields) ← liftTermElabM <| generateEffect function.getId cppName.getId.toString
    (entryContract := contract.isSome) (scalarInputs := scalarInputs.isSome) (callable := callable.isSome)
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  modifyEnv fun env => compiledActions.addEntry env function.getId
  if let some binding := binding then
    let interpretations ← liftTermElabM <| transformCount source
    modifyEnv fun env => stateExports.addEntry env (source, { binding with interpretations, scopedQueueFields })
  logInfo m!"Generated {output} from {function.getId} as a state action"

elab "#generate_cpp_effect_generic " function:ident " as " cppName:ident " to " path:str : command => do
  let (code, _) ← liftTermElabM <| generateEffect function.getId cppName.getId.toString (generic := true)
  let output : System.FilePath := path.getString
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  modifyEnv fun env => compiledActions.addEntry env function.getId
  logInfo m!"Generated {output} from {function.getId} as a packed state action"

private def exportStateAction (source : Name) (cppName path : String)
    (outlined : Bool) (declareState : Bool := false) (borrowInput : Bool := false)
    (entryContract : Bool := false) (scalarInputs : Bool := false)
    (staticCapacity : Bool := false) (sharedState : Bool := false) (moduleEntry : Bool := false)
    (sharedOutput : Bool := false) (sharedInput : List Name := [])
    (namedRecordInput : Bool := false) (forwardInput : Bool := false) (alwaysInline : Bool := false)
    (scopedInput : Bool := false) :
    CommandElabM Unit := do
  let output : System.FilePath := path
  let header ← checkStateExport source cppName output
  let (code, scopedQueueFields) ← liftTermElabM <| generateEffect source cppName
    (ownRecord := true) (outlined := outlined) (declareState := declareState) (borrowInput := borrowInput)
    (entryContract := entryContract) (scalarInputs := scalarInputs) (staticCapacity := staticCapacity)
    (moduleEntry := moduleEntry) (namedRecordInput := namedRecordInput) (alwaysInline := alwaysInline)
  if sharedState then
    registerSharedLayout source (cppName ++ "::State") header do
      let info ← getConstInfo source
      forallTelescopeReducing info.type fun arguments _ => do
        let values ← entryParameters arguments entryContract
        inferType values.back!
  if sharedOutput then
    registerSharedLayout source (cppName ++ "::Output") header do
      forallTelescopeReducing (← getConstInfo source).type fun _ result => do
        let result ← whnf result
        unless result.isAppOfArity ``Prod 2 do throwError "C++ codegen: expected state action output"
        pure result.getAppArgs[0]!
  for field in sharedInput do
    registerSharedLayout source s!"decltype({cppName}::Input::m_{field})" header do
      forallTelescopeReducing (← getConstInfo source).type fun arguments _ => do
        let values ← entryParameters arguments entryContract
        let input := values[values.size - 2]!
        let .const record _ := (← whnf (← inferType input)).getAppFn
          | throwError "C++ codegen: a shared input field needs a structure input"
        let some info := getStructureInfo? (← getEnv) record
          | throwError "C++ codegen: a shared input field needs a structure input"
        let some index := info.fieldNames.idxOf? field
          | throwError "C++ codegen: unknown shared input field {field}"
        inferType (.proj record index input)
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  let interpretations ← liftTermElabM <| transformCount source
  let binding : StateExport := {
    cppName, header, interpretations, scalarInputs, staticCapacity, scopedQueueFields, forwardInput, scopedInput
  }
  modifyEnv fun env => compiledActions.addEntry env source
  modifyEnv fun env => stateExports.addEntry env (source, binding)
  logInfo m!"Generated {output} from {source} as an in-place record state action"

elab "#generate_cpp_state " function:ident capacity:(&"static_capacity")?
    contract:(&"with_contract")? scalarInputs:(&"scalar_inputs")?
    " as " cppName:ident " to " path:str : command =>
  exportStateAction function.getId cppName.getId.toString path.getString false
    (entryContract := contract.isSome) (scalarInputs := scalarInputs.isSome)
    (staticCapacity := capacity.isSome)

elab "#generate_cpp_state " function:ident " shared_output " "shared_input " "[" fields:ident,* "]"
    " as " cppName:ident " to " path:str : command =>
  exportStateAction function.getId cppName.getId.toString path.getString false
    (sharedOutput := true) (sharedInput := fields.getElems.toList.map (·.getId))

elab "#generate_cpp_state " function:ident " outlined " "as " cppName:ident " to " path:str : command =>
  exportStateAction function.getId cppName.getId.toString path.getString true

elab "#generate_cpp_state " function:ident " outlined " "forward_input " "as " cppName:ident " to " path:str : command =>
  exportStateAction function.getId cppName.getId.toString path.getString true
    (borrowInput := true) (forwardInput := true)

elab "#generate_cpp_state " function:ident " owning " sharedState:(&"shared_state")?
    moduleEntry:(&"module_entry")? contract:(&"with_contract")?
    " as " cppName:ident " to " path:str : command =>
  exportStateAction function.getId cppName.getId.toString path.getString false true
    (entryContract := contract.isSome) (sharedState := sharedState.isSome) (moduleEntry := moduleEntry.isSome)

elab "#generate_cpp_state " function:ident " borrow_input " declareState:(&"owning")? sharedState:(&"shared_state")?
    contract:(&"with_contract")? scopedInput:(&"scoped_input")? alwaysInline:(&"always_inline")?
    " as " cppName:ident " to " path:str : command =>
  exportStateAction function.getId cppName.getId.toString path.getString false declareState.isSome true
    (entryContract := contract.isSome) (sharedState := sharedState.isSome) (scopedInput := scopedInput.isSome)
    (alwaysInline := alwaysInline.isSome)

elab "#generate_cpp_state " function:ident " named_input " alwaysInline:(&"always_inline")?
    " as " cppName:ident " to " path:str : command =>
  exportStateAction function.getId cppName.getId.toString path.getString false
    (namedRecordInput := true) (alwaysInline := alwaysInline.isSome)

private def exportPackedStateAction (function : Name) (cppName path : String)
    (declareState : Bool) (entryContract : Bool := false) (outOfLine : Bool := false)
    (scalarArguments : Bool := false) (alwaysInline : Bool := false)
    (borrowInput : Bool := false) (moduleEntry : Bool := false) (localPacked : Bool := false)
    (namedRecordInput : Bool := false) (forwardInput : Bool := false) : CommandElabM Unit := do
  let (code, scopedQueueFields) ← liftTermElabM <| generateEffect function cppName
    (ownRecord := true) (generic := true) (declareState := declareState) (entryContract := entryContract)
    («outlined» := outOfLine) (scalarInputs := scalarArguments) (alwaysInline := alwaysInline)
    (borrowInput := borrowInput) (moduleEntry := moduleEntry) (namedRecordInput := namedRecordInput)
  let output : System.FilePath := path
  let header ← if outOfLine || localPacked then some <$> checkStateExport function cppName output else pure none
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  if let some header := header then
    modifyEnv fun env => stateExports.addEntry env
      (function, {cppName, header, packed := true, localPacked, scalarInputs := scalarArguments, scopedQueueFields, forwardInput})
  logInfo m!"Generated {output} from {function} as an in-place packed record state action"

elab "#generate_cpp_state_generic " function:ident alwaysInline:(&"always_inline")?
    contract:(&"with_contract")? scalarArgs:(&"scalar_inputs")? borrowInput:(&"borrow_input")?
    namedInput:(&"named_input")?
    " as " cppName:ident " to " path:str : command =>
  exportPackedStateAction function.getId cppName.getId.toString path.getString false contract.isSome
    (scalarArguments := scalarArgs.isSome) (alwaysInline := alwaysInline.isSome) (borrowInput := borrowInput.isSome)
    (namedRecordInput := namedInput.isSome)

elab "#generate_cpp_state_generic " function:ident " local_packed " alwaysInline:(&"always_inline")?
    contract:(&"with_contract")?
    " as " cppName:ident " to " path:str : command =>
  exportPackedStateAction function.getId cppName.getId.toString path.getString false contract.isSome
    (alwaysInline := alwaysInline.isSome) (localPacked := true) (namedRecordInput := true)

elab "#generate_cpp_state_generic " function:ident " outlined " scalarArgs:(&"scalar_inputs")?
    "as " cppName:ident " to " path:str : command =>
  exportPackedStateAction function.getId cppName.getId.toString path.getString false
    (outOfLine := true) (scalarArguments := scalarArgs.isSome)

elab "#generate_cpp_state_generic " function:ident " outlined " "forward_input " "as " cppName:ident
    " to " path:str : command =>
  exportPackedStateAction function.getId cppName.getId.toString path.getString false
    (outOfLine := true) (forwardInput := true)

elab "#generate_cpp_state_generic " function:ident " owning " moduleEntry:(&"module_entry")? localPacked:(&"local_packed")?
    alwaysInline:(&"always_inline")? contract:(&"with_contract")? borrowInput:(&"borrow_input")?
    " as " cppName:ident " to " path:str : command =>
  exportPackedStateAction function.getId cppName.getId.toString path.getString true contract.isSome
    (alwaysInline := alwaysInline.isSome) (borrowInput := borrowInput.isSome) (moduleEntry := moduleEntry.isSome)
    (localPacked := localPacked.isSome)

private def exportPreparation (function : Name) (cppName path : String) (generic : Bool) :
    CommandElabM Unit := do
  let code ← liftTermElabM <| generatePreparation function cppName generic
  let output : System.FilePath := path
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  logInfo m!"Generated {output} from {function} as pure coefficient preparation"

elab "#generate_cpp_preparation " function:ident " as " cppName:ident
    " to " path:str : command =>
  exportPreparation function.getId cppName.getId.toString path.getString false

elab "#generate_cpp_preparation_generic " function:ident " as " cppName:ident
    " to " path:str : command =>
  exportPreparation function.getId cppName.getId.toString path.getString true

elab "#generate_cpp_function_generic " function:ident " as " cppName:ident " method " methodName:ident result:(cppFunctionResult)?
    " to " path:str : command => do
  let code ← liftTermElabM <| generateFunction function.getId cppName.getId.toString
    methodName.getId.toString true result.isSome
  let output : System.FilePath := path.getString
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  logInfo m!"Generated {output} from {function.getId} as a pure function with MultiChannelNumber arithmetic"

syntax cppBank := "preparedBank " ident " prepareWith " ident
syntax cppStateCapture := "snapshotWith " ident
syntax cppUIResponse := "prepareUIWith " ident " evaluateWith " ident

elab "#generate_cpp_sampled_filter " step:ident tuning:ident
    captureSyntax:(cppStateCapture)? preparedSyntax:(cppPrepared)? resetSyntax:(cppReset)?
    "[" entries:cppResponse,* "]" " as " cppName:ident " to " path:str : command => do
  let pairs ← entries.getElems.mapM fun entry => do
    match entry with
    | `(cppResponse| $r:ident as $m:ident) => pure (r.getId, m.getId.toString)
    | _ => throwError "C++ codegen: invalid response entry"
  let code ← liftTermElabM <| generateFilterResponses step.getId pairs cppName.getId.toString false (some tuning.getId) true
    (preparedSyntax.map (fun p => p.raw[1].getId))
    (resetSyntax.map (fun p => p.raw[1].getId))
    (stateCapture := captureSyntax.map (fun p => p.raw[1].getId))
  let output : System.FilePath := path.getString
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  logInfo m!"Generated {output} with captured response and sampled UI"

elab "#generate_cpp_sampled_filter_generic " step:ident tuning:ident
    captureSyntax:(cppStateCapture)? preparedSyntax:(cppPrepared)? resetSyntax:(cppReset)? bankSyntax:(cppBank)?
    uiSyntax:(cppUIResponse)?
    "[" entries:cppResponse,* "]" " as " cppName:ident " to " path:str : command => do
  let pairs ← entries.getElems.mapM fun entry => do
    match entry with
    | `(cppResponse| $r:ident as $m:ident) => pure (r.getId, m.getId.toString)
    | _ => throwError "C++ codegen: invalid response entry"
  let code ← liftTermElabM <| generateFilterResponses step.getId pairs cppName.getId.toString true (some tuning.getId) true
    (preparedSyntax.map (fun p => p.raw[1].getId))
    (resetSyntax.map (fun p => p.raw[1].getId))
    (bankSyntax.map (fun p => p.raw[1].getId))
    (bankSyntax.map (fun p => p.raw[3].getId))
    (stateCapture := captureSyntax.map (fun p => p.raw[1].getId))
    (uiResponse := uiSyntax.map (fun p => (p.raw[1].getId, p.raw[3].getId)))
  let output : System.FilePath := path.getString
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  logInfo m!"Generated {output} with captured response and sampled UI"

/-- Generate the same sampled processor and snapshot for a response evaluated by
an external reader, such as an audited response table. -/
elab "#generate_cpp_sampled_processor_generic " step:ident tuning:ident
    captureSyntax:(cppStateCapture)? "resetWith" reset:ident
    " as " cppName:ident " to " path:str : command => do
  let code ← liftTermElabM <| generateFilterResponses step.getId #[] cppName.getId.toString true
    (some tuning.getId) (reset := some reset.getId) (externalResponse := true)
    (stateCapture := captureSyntax.map (fun p => p.raw[1].getId))
  let output : System.FilePath := path.getString
  if let some parent := output.parent then IO.FS.createDirAll parent
  IO.FS.writeFile output code
  logInfo m!"Generated {output} with captured response coordinates"

end DSP.Codegen
