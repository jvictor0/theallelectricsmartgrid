import DSP.Codegen.Control
import DSP.Codegen.Index
import DSP.StateFocus

namespace DSP.AHD.Playback

open DSP.Codegen

/-- Two global cycles on the union of supported clock grids, plus a predecessor. -/
abbrev historyCapacity : Nat := 32541

abbrev Stage := Fin 9

structure RecordedStage (R : Type) where
  stage : Stage
  anchor : R
  holdFactor : R
  startOutput : R

structure Observation (R : Type) where
  phase : R
  stage : Stage
  anchor : R
  holdFactor : R
  startOutput : R
  deriving Inhabited

def Observation.recorded {R : Type} (entry : Observation R) : RecordedStage R :=
  ⟨entry.stage, entry.anchor, entry.holdFactor, entry.startOutput⟩

structure History (R : Type) where
  data : Vector (Observation R) historyCapacity
  first : Fin historyCapacity
  count : Fin (historyCapacity + 1)

namespace History

variable {R : Type}

def empty [Inhabited R] : History R :=
  ⟨Vector.replicate historyCapacity default, 0, 0⟩

def address (first : Fin historyCapacity) (distance : Fin historyCapacity) : Fin historyCapacity :=
  let sum := Index.addNat first.val distance.val (by
    have a := first.isLt
    have b := distance.isLt
    unfold historyCapacity at *
    omega)
  ⟨Index.modNat sum historyCapacity (by decide), Nat.mod_lt _ (by decide)⟩

def read (history : History R) (slot : Fin historyCapacity) : Observation R :=
  history.data.get (address history.first slot)

def lastIndex (history : History R) (present : 0 < history.count.val) : Fin historyCapacity :=
  ⟨Index.subNat history.count.val 1 present, by unfold Index.subNat; have := history.count.isLt; omega⟩

def newestStage (history : History R) : Option (RecordedStage R) :=
  if present : 0 < history.count.val then
    some (history.read (history.lastIndex present)).recorded
  else none

def clear : StateM (History R) Unit := do
  modify fun state => { state with count := 0 }

def append (entry : Observation R) (replace : Bool) : StateM (History R) Unit := do
  let state ← get
  let count := state.count
  let first := state.first
  let full := count.val == historyCapacity
  let slot := if replace then
      if present : 0 < count.val then
        address first ⟨Index.subNat count.val 1 present,
          by unfold Index.subNat; have := count.isLt; omega⟩
      else first
    else if room : count.val < historyCapacity then address first ⟨count.val, room⟩
    else first
  DSP.focus (·.data) (fun state data => { state with data })
    (modify (·.set slot.val entry slot.isLt))
  if !replace then
    if full then
      modify fun state => { state with first := address first 1 }
    else if room : count.val < historyCapacity then
      modify fun state => { state with count := Index.addFin count.val 1 _ (by omega) }

structure Search where
  lower : Fin (historyCapacity + 1)
  upper : Fin (historyCapacity + 1)

/-- Keep a candidate prefix length in [lower, upper]. Search only live slots. -/
def narrow [LE R] [DecidableLE R] (history : History R) (phase : R) (range : Search) :
    ForInStep Search :=
  if hasRoom : range.lower.val < range.upper.val then
    let distance := Index.subNat range.upper.val range.lower.val (Nat.le_of_lt hasRoom)
    let middle := Index.addNat range.lower.val (Index.divNat distance 2 (by decide)) (by
      have hi := range.upper.isLt
      unfold distance Index.subNat Index.divNat historyCapacity at *
      omega)
    have below : middle < range.upper.val := by
      unfold middle distance Index.addNat Index.subNat Index.divNat
      omega
    let slot : Fin historyCapacity := ⟨middle, by have := range.upper.isLt; omega⟩
    if (history.read slot).phase ≤ phase then
      .yield ⟨Index.addFin middle 1 _ (by have := range.upper.isLt; omega), range.upper⟩
    else .yield ⟨range.lower, ⟨middle, by have := range.upper.isLt; omega⟩⟩
  else .done range

def cutCount [LE R] [DecidableLE R] (history : History R) (phase : R) :
    Fin (historyCapacity + 1) :=
  let range : Search := ⟨0, history.count⟩
  (DSP.foldUntil 16 (narrow history phase) range).lower

/-- Strictly later observations form the suffix to discard. The common case
where the top survives needs just one read. -/
def trim [LE R] [DecidableLE R] (phase : R) : StateM (History R) Unit := do
  let state ← get
  if present : 0 < state.count.val then
    if (state.read (state.lastIndex present)).phase ≤ phase then pure ()
    else
      let count := state.cutCount phase
      modify fun state => { state with count }

end History

end DSP.AHD.Playback
