import Nonagon.Time
import Mathlib.Algebra.Order.Floor.Ring

namespace Nonagon

structure ArpSettings (R : Type) where
  offset : R
  interval : R
  pageInterval : R
  min : R
  max : R
  invert : Bool
  retro : Bool
  cycle : Bool
  rhythm : Rhythm 8

structure ArpConfig (R : Type) where
  settings : Voice → ArpSettings R
  clock : Trio → Option Loop
  reset : Trio → Option Loop

def clockSelect {R : Type} (arp : ArpConfig R) (voice : Voice) : Option Loop :=
  arp.clock (trioOf voice)

def resetSelect {R : Type} (arp : ArpConfig R) (voice : Voice) : Option Loop :=
  arp.reset (trioOf voice)

structure ArpCoordinates where
  rhythmSlot : Fin 8
  motivePosition : Int
  noteIndex : Int
  deriving DecidableEq, Repr

def slotNoteIndex (rhythm : Rhythm 8) (slot : Fin 8) : Int :=
  let enabled := (List.finRange 8).countP (fun i => i.val ≤ slot.val && rhythm.gate i)
  (enabled : Int) - 1

def coordinates {R : Type} (settings : ArpSettings R) (position : Int) : ArpCoordinates :=
  let slot := settings.rhythm.slot position
  ⟨slot, position / (settings.rhythm.length : Int), slotNoteIndex settings.rhythm slot⟩

def heldDistances (rhythm : Rhythm 8) (resetCount : Nat) : List Nat :=
  -- A reset can join the trailing and leading rests of two partial motives.
  let length := rhythm.length
  let lookback := if resetCount == 0 then length else min (2 * length) resetCount
  List.range' 1 (lookback - 1)

def heldPosition (position : Int) (resetCount distance : Nat) : Int :=
  let previous := position - (distance : Int)
  if resetCount > 0 && previous < 0 then previous + (resetCount : Int) else previous

/-- Recover the held note by searching backwards in forward musical order. -/
def forwardCoordinates {R : Type} (settings : ArpSettings R) (position : Int)
    (resetCount : Nat) : ArpCoordinates :=
  let current := coordinates settings position
  if settings.rhythm.gate current.rhythmSlot then current
  else (heldDistances settings.rhythm resetCount).foldr (fun distance older =>
    let candidate := coordinates settings (heldPosition position resetCount distance)
    if settings.rhythm.gate candidate.rhythmSlot then candidate else older)
    ⟨current.rhythmSlot, 0, 0⟩

variable {R : Type} [Field R] [LinearOrder R] [FloorRing R]

def choiceFromPhase (settings : ArpSettings R) (position : R) : R :=
  let wrapped := if settings.cycle then
    let withinTwo := position - 2 * (Int.floor (position / 2) : R)
    if withinTwo > 1 then 2 - withinTwo else withinTwo
  else Int.fract position
  let proportion := if settings.invert then 1 - wrapped else wrapped
  settings.min + proportion * (settings.max - settings.min)

def choicePhase (settings : ArpSettings R) (noteIndex motivePosition : Int) : R :=
  -- Retro counts the stored slots, including those beyond the active rhythm length.
  let enabled := (List.finRange 8).countP settings.rhythm.gate
  let note := if settings.retro then (enabled : Int) - noteIndex else noteIndex
  settings.offset + (note : R) * settings.interval + (motivePosition : R) * settings.pageInterval

def choiceValue (settings : ArpSettings R) (noteIndex motivePosition : Int) : R :=
  choiceFromPhase settings (choicePhase settings noteIndex motivePosition)

def arpChoice (arp : ArpConfig R) (voice : Voice) (position : Int) (resetCount : Nat) : R :=
  let settings := arp.settings voice
  if (clockSelect arp voice).isNone then choiceValue settings 0 0
  else
    let held := forwardCoordinates settings position resetCount
    choiceValue settings held.noteIndex held.motivePosition

end Nonagon
