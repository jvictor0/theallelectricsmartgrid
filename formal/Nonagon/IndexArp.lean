import Nonagon.Time
import Nonagon.HarmonicRank
import Nonagon.SelectorMath
import Mathlib.Tactic.Linarith

namespace Nonagon

open DSP.Codegen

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

abbrev ArpNoteIndex := {note : Int // -1 ≤ note ∧ note ≤ 7}

structure ArpCoordinates where
  rhythmSlot : Fin 8
  motivePosition : Int
  noteIndex : ArpNoteIndex
  deriving DecidableEq, Repr

private def enabledCount (rhythm : Rhythm 8) (includeSlot : Fin 8 → Bool) : Fin 9 :=
  HarmonicRank.countFin (fun slot => includeSlot slot && rhythm.gate slot) (by decide)

def slotNoteIndex (rhythm : Rhythm 8) (slot : Fin 8) : ArpNoteIndex :=
  let count := enabledCount rhythm (fun i => i.val ≤ slot.val)
  have bounded := count.isLt
  let enabled := Index.ofNat count.val (by
    change Index.Fits (count.val : Int)
    unfold Index.Fits
    omega)
  have range : (0 : Int) ≤ enabled ∧ enabled ≤ 8 := by
    change (0 : Int) ≤ (count.val : Int) ∧ (count.val : Int) ≤ 8
    omega
  ⟨Index.sub enabled 1 (by unfold Index.Fits; omega), by unfold Index.sub; omega⟩

def coordinates {R : Type} (settings : ArpSettings R) (position : Int) : ArpCoordinates :=
  let rhythm := settings.rhythm
  let slot := rhythm.slot position (by decide)
  let length := rhythm.lengthInt (by decide)
  ⟨slot, Index.floorDiv position length (rhythm.lengthInt_pos (by decide)),
    slotNoteIndex rhythm slot⟩

def heldLookback (rhythm : Rhythm 8) (resetCount : Nat) : Nat :=
  -- A reset can join the trailing and leading rests of two partial motives.
  let length := rhythm.length
  let doubled := DSP.Codegen.Index.mulNat 2 length (by
    have short : length ≤ 8 := rhythm.size.property.2
    omega)
  if resetCount == 0 then length else min doubled resetCount

def heldPosition (clock : ClockPoint) (distance : Fin (arpHistory + 1)) : Int :=
  have distanceFits : distance.val ≤ arpHistory := by omega
  let offset := DSP.Codegen.Index.ofNat distance.val (by
    change -(2 ^ 63 : Int) ≤ (distance.val : Int) ∧ (distance.val : Int) < 2 ^ 63
    unfold arpHistory at distanceFits
    omega)
  let position := clock.position.val
  have lower := clock.position.property.1
  have upper := clock.position.property.2
  have nextFits : DSP.Codegen.Index.Fits (position - offset) := by
    change -(2 ^ 63 : Int) ≤ position - (distance.val : Int) ∧
      position - (distance.val : Int) < 2 ^ 63
    have distanceLe : (distance.val : Int) ≤ (arpHistory : Int) := by exact_mod_cast distanceFits
    exact ⟨le_sub_iff_add_le.mpr ((Int.add_le_add_left distanceLe _).trans lower),
      (Int.sub_le_self _ (by omega)).trans_lt upper⟩
  let previous := DSP.Codegen.Index.sub position offset nextFits
  if 0 < clock.reset.val then
    if negative : previous < 0 then
      DSP.Codegen.Index.add previous clock.reset.toInt (by
        have positive : (0 : Int) ≤ (clock.reset.val : Int) := by omega
        have bound : (clock.reset.val : Int) < 2 ^ 63 := by exact_mod_cast clock.reset.property
        unfold DSP.Codegen.Index.Fits
        change -(2 ^ 63 : Int) ≤ previous + (clock.reset.val : Int) ∧
          previous + (clock.reset.val : Int) < 2 ^ 63
        have left := nextFits.1
        change -(2 ^ 63 : Int) ≤ previous at left
        omega)
    else previous
  else previous

/-- Recover the held note by searching backwards in forward musical order. -/
def forwardCoordinates {R : Type} (settings : ArpSettings R) (clock : ClockPoint) : ArpCoordinates :=
  let current := coordinates settings clock.position.val
  if settings.rhythm.gate current.rhythmSlot then current
  else
    let lookback := heldLookback settings.rhythm clock.reset.val
    Fin.foldl arpHistory (fun older step =>
      let distance : Fin (arpHistory + 1) :=
        ⟨Index.subNat arpHistory step.val step.isLt.le, Nat.lt_succ_of_le (Nat.sub_le ..)⟩
      if distance.val < lookback then
        let candidate := coordinates settings (heldPosition clock distance)
        if settings.rhythm.gate candidate.rhythmSlot then candidate else older
      else older) ⟨current.rhythmSlot, 0, ⟨0, by decide⟩⟩

variable {R : Type} [SelectorMath R]

def choiceFromPhase (settings : ArpSettings R) (position : R) : R :=
  let one : R := (1 : Nat)
  let two : R := (2 : Nat)
  let wrapped := if settings.cycle then
    let withinTwo := position - two * SelectorMath.floor (position / two)
    if withinTwo > one then two - withinTwo else withinTwo
  else SelectorMath.fract position
  let proportion := if settings.invert then one - wrapped else wrapped
  settings.min + proportion * (settings.max - settings.min)

def choicePhase (settings : ArpSettings R) (noteIndex : ArpNoteIndex) (motivePosition : Int) : R :=
  -- Retro counts the stored slots, including those beyond the active rhythm length.
  let count := enabledCount settings.rhythm (fun _ => true)
  have bounded := count.isLt
  let note := if settings.retro then
    let enabled := Index.ofNat count.val (by
      change Index.Fits (count.val : Int)
      unfold Index.Fits
      omega)
    Index.sub enabled noteIndex.val (by
      have lower := noteIndex.property.1
      have upper := noteIndex.property.2
      change Index.Fits ((count.val : Int) - noteIndex.val)
      unfold Index.Fits
      omega)
  else noteIndex.val
  settings.offset + (note : R) * settings.interval + (motivePosition : R) * settings.pageInterval

def choiceValue (settings : ArpSettings R) (noteIndex : ArpNoteIndex) (motivePosition : Int) : R :=
  choiceFromPhase settings (choicePhase settings noteIndex motivePosition)

def arpChoice (arp : ArpConfig R) (voice : Voice) (clock : ClockPoint) : R :=
  let settings := arp.settings voice
  if (clockSelect arp voice).isNone then choiceValue settings ⟨0, by decide⟩ 0
  else
    let held := forwardCoordinates settings clock
    choiceValue settings held.noteIndex held.motivePosition

/-- In the exact interpretation, wrapping and inversion stay inside the selector range. -/
theorem choiceFromPhase_bounds {R : Type} [Field R] [LinearOrder R] [FloorRing R]
    [IsStrictOrderedRing R] (settings : ArpSettings R) (position : R)
    (ordered : settings.min ≤ settings.max) :
    settings.min ≤ choiceFromPhase settings position ∧
      choiceFromPhase settings position ≤ settings.max := by
  let one : R := (1 : Nat)
  let two : R := (2 : Nat)
  have oneEq : one = 1 := Nat.cast_one
  have twoEq : two = 2 := Nat.cast_ofNat
  have floorEq (x : R) : SelectorMath.floor x = (Int.floor x : R) := rfl
  have fractEq (x : R) : SelectorMath.fract x = Int.fract x := rfl
  let f := position - two * SelectorMath.floor (position / two)
  have h0 : 0 ≤ f := by
    simp only [f, twoEq, floorEq]
    linarith [Int.floor_le (position / 2)]
  have h2 : f < 2 := by
    simp only [f, twoEq, floorEq]
    linarith [Int.lt_floor_add_one (position / 2)]
  have fract : 0 ≤ Int.fract position ∧ Int.fract position ≤ 1 :=
    ⟨Int.fract_nonneg _, (Int.fract_lt_one _).le⟩
  let wrapped := if settings.cycle then (if f > one then two - f else f) else SelectorMath.fract position
  have wrappedRange : 0 ≤ wrapped ∧ wrapped ≤ 1 := by
    simp only [wrapped, oneEq, twoEq, fractEq]
    split
    · split <;> constructor <;> linarith
    · exact fract
  let proportion := if settings.invert then one - wrapped else wrapped
  have weight : 0 ≤ proportion ∧ proportion ≤ 1 := by
    simp only [proportion, oneEq]
    split
    · constructor <;> linarith [wrappedRange.1, wrappedRange.2]
    · exact wrappedRange
  have diff : 0 ≤ settings.max - settings.min := sub_nonneg.mpr ordered
  have prodNonnegative := mul_nonneg weight.1 diff
  have prodUpper := mul_le_mul_of_nonneg_right weight.2 diff
  have result : settings.min ≤ settings.min + proportion * (settings.max - settings.min) ∧
      settings.min + proportion * (settings.max - settings.min) ≤ settings.max := by
    constructor <;> linarith
  exact result

end Nonagon
