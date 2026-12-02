import DSP.Codegen.Control
import DSP.Codegen.Index
import Init.Data.Vector.Basic

namespace DSP.SpectralModel

open Codegen.Index

structure SortBuffer (A : Type) (capacity : Nat) where
  entries : Vector A capacity

variable {A : Type} {n : Nat}

private def swap (a b : Fin n) : StateM (SortBuffer A n) PUnit := do
  let first := (← get).entries.get a
  let second := (← get).entries.get b
  modify fun state => { entries := state.entries.set a second }
  modify fun state => { entries := state.entries.set b first }

private def siftDown (less : A → A → Bool) (size : Fin (n + 1))
    (start : Fin n) (bounded : n ≤ 2048) : StateM (SortBuffer A n) PUnit := do
  let _ ← foldUntilM 12 (fun root => do
    have rootBound := root.isLt
    let twice := mulNat root.val 2 (by omega)
    let child := addNat twice 1 (by unfold twice mulNat; omega)
    have sizeBound := size.isLt
    if leftInHeap : child < size.val then
      let left : Fin n := ⟨child, by omega⟩
      let next := addNat child 1 (by omega)
      let best ← if rightInHeap : next < size.val then do
        let right : Fin n := ⟨next, by omega⟩
        let leftValue := (← get).entries.get left
        let rightValue := (← get).entries.get right
        pure (if less leftValue rightValue then right else left)
      else pure left
      let rootValue := (← get).entries.get root
      let bestValue := (← get).entries.get best
      if less rootValue bestValue then
        swap root best
        pure (.yield best)
      else pure (.done root)
    else pure (.done root)) start
  pure ()

/-- In-place heap sort of the active prefix. The largest legal heap has
    eleven edges from root to leaf. The comparator determines the output order. -/
def sort (less : A → A → Bool) (count : Fin (n + 1)) (bounded : n ≤ 2048) :
    StateM (SortBuffer A n) PUnit := do
  let half := divNat count.val 2 (by decide)
  have halfBound : half ≤ n := by unfold half divNat; omega
  have countBound := count.isLt
  Fin.foldlM half (fun _ offset => do
    have offsetBound := offset.isLt
    let last := subNat half (addNat offset.val 1 (by omega)) (by unfold addNat; omega)
    have bound : last < n := by unfold last subNat addNat; omega
    siftDown less count ⟨last, bound⟩ bounded) PUnit.unit
  Fin.foldlM count.val (fun _ offset => do
    have offsetBound := offset.isLt
    let last := subNat count.val (addNat offset.val 1 (by omega)) (by unfold addNat; omega)
    if nonempty : 0 < last then
      have bound : last < n := by unfold last subNat addNat; omega
      let root : Fin n := ⟨0, by omega⟩
      swap root ⟨last, bound⟩
      siftDown less ⟨last, by omega⟩ root bounded) PUnit.unit

end DSP.SpectralModel
