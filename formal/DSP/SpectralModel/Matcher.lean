import DSP.Codegen.Control
import DSP.Codegen.Index
import Init.Data.Vector.Basic

namespace DSP.SpectralModel

open Codegen.Index

abbrev TrackIndex := Fin 256
abbrev Endpoint := Fin 257

structure MatchAtom (R : Type) where
  logFrequency : R
  magnitude : R
  density : R
  deriving Inhabited

structure MatchPeak (R : Type) where
  logFrequency : R
  magnitude : R
  deriving Inhabited

structure Score (R : Type) where
  theta : R
  count : R
  deriving Inhabited

structure Span where
  lower : Endpoint
  upper : Endpoint
  deriving Inhabited

structure Block where
  atoms : Span
  peaks : Span
  deriving Inhabited

structure Matcher (R W : Type) where
  atoms : Vector (MatchAtom R) 256
  peaks : Vector (MatchPeak R) 256
  forward : Vector (Score W) 257
  backward : Vector (Score W) 257
  assignment : Vector Endpoint 256
  pending : Vector Block 9
  deriving Inhabited

structure MatchInput where
  atoms : Endpoint
  peaks : Endpoint

private def noneMatched : Endpoint := 256

def matchTheta {R : Type} [OfNat R 0] [OfNat R 1] [OfScientific R]
    [Sub R] [Neg R] [Div R] [Mul R] [LT R] [LE R] [DecidableLT R] [DecidableLE R]
    (atom : MatchAtom R) (peak : MatchPeak R) : R :=
  let difference := peak.logFrequency - atom.logFrequency
  let distance := if difference < 0 then -difference else difference
  if atom.density < distance || peak.magnitude / atom.magnitude < 0.001 then -1
  else if atom.density ≤ 0 then peak.magnitude
  else peak.magnitude * (1 - distance / atom.density)

private def better {W : Type} [LT W] [DecidableLT W] [BEq W] (a b : Score W) : Bool :=
  b.theta < a.theta || (a.theta == b.theta && b.count < a.count)

private def plus {W : Type} [Add W] (a b : Score W) : Score W :=
  ⟨a.theta + b.theta, a.count + b.count⟩

private def writeScore {R W : Type} (reverse : Bool) (index : Endpoint) (score : Score W) :
    StateM (Matcher R W) PUnit :=
  if reverse then
    modify fun state => { state with backward := state.backward.set index score }
  else
    modify fun state => { state with forward := state.forward.set index score }

private def readScore {R W : Type} (reverse : Bool) (index : Endpoint) : StateM (Matcher R W) (Score W) := do
  if reverse then return (← get).backward.get index else return (← get).forward.get index

private def atOffset (span : Span) (ordered : span.lower.val ≤ span.upper.val)
    (reverse : Bool) (index : Fin (span.upper.val - span.lower.val)) : TrackIndex :=
  have hi := span.upper.isLt
  have ix := index.isLt
  if reverse then
    ⟨subNat span.upper.val (addNat index.val 1 (by omega)) (by unfold addNat; omega),
      by unfold subNat addNat; omega⟩
  else addFin span.lower.val index.val 256 (by omega)

private def width (span : Span) (ordered : span.lower.val ≤ span.upper.val) : Nat :=
  subNat span.upper.val span.lower.val ordered

private def computeRow {R W : Type} [OfNat R 0] [OfNat W 0] [OfNat W 1] [LT R] [DecidableLT R]
    [Add W] [LT W] [DecidableLT W] [BEq W]
    (widen : R → W) (theta : MatchAtom R → MatchPeak R → R)
    (block : Block) (reverse : Bool) : StateM (Matcher R W) PUnit := do
  if atomsOrdered : block.atoms.lower.val ≤ block.atoms.upper.val then
    if peaksOrdered : block.peaks.lower.val ≤ block.peaks.upper.val then
      let atoms := width block.atoms atomsOrdered
      let peaks := width block.peaks peaksOrdered
      have bound : peaks ≤ 256 := by unfold peaks width subNat; omega
      writeScore reverse 0 ⟨0, 0⟩
      Fin.foldlM peaks (fun _ col =>
        writeScore reverse (addFin col.val 1 257 (by have h := col.isLt; omega)) ⟨0, 0⟩) PUnit.unit
      Fin.foldlM atoms (fun _ row => do
        let atom := (← get).atoms.get (atOffset block.atoms atomsOrdered reverse row)
        let _ ← Fin.foldlM peaks (fun (diagonal, left) col => do
          have colBound := col.isLt
          let column := addFin col.val 1 257 (by omega)
          let above ← readScore reverse column
          let best := if better left above then left else above
          let candidate := (← get).peaks.get (atOffset block.peaks peaksOrdered reverse col)
          let value := theta atom candidate
          let next := if value < 0 then best else
            let matched := plus diagonal ⟨widen value, 1⟩
            if better matched best then matched else best
          writeScore reverse column next
          pure (above, next)) (⟨0, 0⟩, ⟨0, 0⟩)
        pure ()) PUnit.unit

private def assignLeaf {R W : Type} [OfNat R 0] [OfNat W 0] [OfNat W 1] [LT R] [DecidableLT R]
    [LT W] [DecidableLT W] [BEq W]
    (widen : R → W) (theta : MatchAtom R → MatchPeak R → R) (block : Block)
    (atomsNonempty : block.atoms.lower.val < block.atoms.upper.val)
    (peaksOrdered : block.peaks.lower.val ≤ block.peaks.upper.val) : StateM (Matcher R W) PUnit := do
  let atomIndex : TrackIndex := ⟨block.atoms.lower.val, by omega⟩
  let atom := (← get).atoms.get atomIndex
  let (_, peak) ← Fin.foldlM (width block.peaks peaksOrdered) (fun (best, choice) col => do
    let index := atOffset block.peaks peaksOrdered false col
    let value := theta atom ((← get).peaks.get index)
    let candidate : Score W := ⟨widen value, 1⟩
    if !(value < 0) && better candidate best then
      pure (candidate, ⟨index.val, by omega⟩)
    else pure (best, choice)) (⟨0, 0⟩, noneMatched)
  modify fun state => { state with assignment := state.assignment.set atomIndex peak }

private def splitAt {R W : Type} [OfNat R 0] [OfNat W 0] [OfNat W 1] [LT R] [DecidableLT R]
    [Add W] [LT W] [DecidableLT W] [BEq W]
    (widen : R → W) (theta : MatchAtom R → MatchPeak R → R) (block : Block)
    (atomsNonempty : block.atoms.lower.val < block.atoms.upper.val)
    (peaksNonempty : block.peaks.lower.val < block.peaks.upper.val) :
    StateM (Matcher R W) (Block × Block) := do
  let half := divNat (width block.atoms (by omega)) 2 (by decide)
  have midpointBound : block.atoms.lower.val + half < 257 := by
    unfold half divNat width subNat
    omega
  let middle := addFin block.atoms.lower.val half 257 midpointBound
  let left := { block with atoms := ⟨block.atoms.lower, middle⟩ }
  let right := { block with atoms := ⟨middle, block.atoms.upper⟩ }
  computeRow widen theta left false
  computeRow widen theta right true
  let columns := width block.peaks (by omega)
  have bound : columns ≤ 256 := by unfold columns width subNat; omega
  let (_, best) ← Fin.foldlM (addNat columns 1 (by omega)) (fun (incumbent : Score W × Endpoint) col => do
    have h : col.val ≤ columns := by have := col.isLt; unfold addNat at this; omega
    let forward ← readScore false ⟨col.val, by omega⟩
    let backward ← readScore true ⟨subNat columns col.val h, by unfold subNat; omega⟩
    let candidate := plus forward backward
    if better candidate incumbent.1 then pure (candidate, ⟨col.val, by omega⟩) else pure incumbent)
    (⟨0, 0⟩, (0 : Endpoint))
  let pivotIndex := addNat block.peaks.lower.val best.val (by omega)
  let pivot := if h : pivotIndex < 257 then (⟨pivotIndex, h⟩ : Endpoint) else block.peaks.upper
  pure ({ left with peaks := ⟨block.peaks.lower, pivot⟩ },
    { right with peaks := ⟨pivot, block.peaks.upper⟩ })

/-- Determine a noncrossing assignment from sorted old atoms and sorted peaks.
    Scores compare total weight first and use match count to break score ties. -/
def assign {R W : Type} [OfNat R 0] [OfNat W 0] [OfNat W 1] [LT R] [DecidableLT R]
    [Add W] [LT W] [DecidableLT W] [BEq W]
    (widen : R → W) (theta : MatchAtom R → MatchPeak R → R)
    (input : MatchInput) : StateM (Matcher R W) PUnit := do
  Fin.foldlM input.atoms.val (fun _ index => modify fun state =>
    { state with assignment := state.assignment.set index.val noneMatched (by have := index.isLt; omega) }) PUnit.unit
  modify fun state => { state with pending := state.pending.set 0 ⟨⟨0, input.atoms⟩, ⟨0, input.peaks⟩⟩ }
  let _ ← foldUntilM 511 (fun (depth : Fin 10) => do
    if nonempty : 0 < depth.val then
      let index := subNat depth.val 1 (by omega)
      have room : index < 9 := by unfold index subNat; omega
      let block := (← get).pending.get ⟨index, room⟩
      let remaining : Fin 10 := ⟨index, by omega⟩
      if atomsNonempty : block.atoms.lower.val < block.atoms.upper.val then
        if peaksNonempty : block.peaks.lower.val < block.peaks.upper.val then
          if block.atoms.upper.val == addNat block.atoms.lower.val 1 (by omega) then
            assignLeaf widen theta block atomsNonempty (by omega)
            pure (.yield remaining)
          else if pushFits : addNat index 1 (by omega) < 9 then
            let (left, right) ← splitAt widen theta block atomsNonempty peaksNonempty
            modify fun state => { state with pending := state.pending.set index right room }
            modify fun state => { state with pending := state.pending.set (addFin index 1 9 pushFits) left }
            pure (.yield (addFin index 2 10 (by unfold addNat at pushFits; omega)))
          else pure (.done 0)
        else pure (.yield remaining)
      else pure (.yield remaining)
    else pure (.done 0)) (1 : Fin 10)
  pure ()

def assign32 := assign Float32.toFloat (matchTheta (R := Float32))

end DSP.SpectralModel
