import Nonagon.Time
import Nonagon.HarmonicRank

namespace Nonagon

open DSP.Codegen

structure Section where
  high : Fin 3 → UInt8
  total : Fin 3 → UInt8

def Section.empty : Section := ⟨fun _ => 0, fun _ => 0⟩

structure SectionWithValue (R : Type) where
  selectedSection : Section
  value : R

inductive Strategy where
  | none | lowest | gcd | closest | closestModOne | percentile
  deriving DecidableEq

structure VoiceChooser where
  lens : Lens
  baseStrategy : Strategy
  strategy : Strategy

structure HarmonicSheaf (R : Type) where
  entries : Vector (SectionWithValue R) 64
  chooser : Voice → VoiceChooser
  pitchOrder : Vector (Fin 64) 64

def canonicalize (lens : Lens) (slice : TimeSlice) : TimeSlice := lens &&& slice

private def nextFreeBits (lens : Lens) (bits : TimeSlice) : TimeSlice :=
  let next := Index.addNat bits.toNat (Index.addNat lens.toNat 1 (by have := lens.isLt; omega))
    (by unfold Index.addNat; have := bits.isLt; have := lens.isLt; omega)
  BitVec.ofNat 6 next &&& ~~~lens

/-- Enumerate the free-bit subsets in ascending order, starting after the representative. -/
private def foldOtherCandidates {A : Type} (lens : Lens) (representative : TimeSlice)
    (step : A → Fin 64 → A) (initial : A) : A :=
  (DSP.foldUntil 64 (fun (cursor : TimeSlice × A) =>
    let next := nextFreeBits lens cursor.1
    if next.toNat == 0 then .done cursor
    else .yield (next, step cursor.2 (representative ||| next).toFin)) (0, initial)).2

private def classSize (lens : Lens) : Nat :=
  (Fin.foldl 6 (fun (count : BitVec 7) slot => if lens.getLsb slot then count else count <<< (1 : Nat))
    (1 : BitVec 7)).toNat

private theorem classSize_pos (lens : Lens) : 0 < classSize lens :=
  (show ∀ i : Fin 64, 0 < classSize (BitVec.ofFin i) by decide +kernel) lens.toFin

private def orderIndex (slot : TimeSlice) : TimeSlice :=
  BitVec.ofNat 6 (Index.addNat slot.toNat 1 (by have := slot.isLt; omega))

/-- Filter a cached stable order by the actual lens class, retaining equal pitches at separate ranks. -/
def rankedSection {R : Type} (sheaf : HarmonicSheaf R) (lens : Lens) (slice : TimeSlice)
    (rank : Nat → Nat) : SectionWithValue R :=
  let representative := canonicalize lens slice
  let count := classSize lens
  let wanted := min (rank count) (Index.subNat count 1 (classSize_pos lens))
  let result := DSP.foldUntil 64 (fun (cursor : TimeSlice × Nat × Fin 64) =>
    let index := sheaf.pitchOrder.get cursor.1.toFin
    if (canonicalize lens ⟨index⟩).toNat == representative.toNat then
      if zero : cursor.2.1 = 0 then .done (cursor.1, 0, index)
      else .yield (orderIndex cursor.1, Index.subNat cursor.2.1 1 (by omega), cursor.2.2)
    else .yield (orderIndex cursor.1, cursor.2.1, cursor.2.2)) (0, wanted, representative.toFin)
  sheaf.entries.get result.2.2

/-- The input index breaks ties, so matching pitches retain ascending slice order. -/
def stablePitchBefore {R : Type} (entries : Vector (SectionWithValue R) 64)
    (less : R → R → Bool) (i j : Fin 64) : Bool :=
  let a := (entries.get i).value
  let b := (entries.get j).value
  if i.val < j.val then !less b a else less a b

def pitchOrderWith {R : Type} (entries : Vector (SectionWithValue R) 64)
    (less : R → R → Bool) (irrefl : ∀ a, less a a = false) : Vector (Fin 64) 64 :=
  HarmonicRank.order (stablePitchBefore entries less) (by
    intro i
    simp [stablePitchBefore, irrefl])

abbrev SectionPitch (R : Type) := SectionWithValue (PitchProduct R 6)

def SectionWithValue.toNote {R : Type} (entry : SectionPitch R) : SectionWithValue (Pitch R) :=
  ⟨entry.selectedSection, entry.value.toPitch⟩

private def productLess {R : Type} (left right : PitchProduct R 6) : Bool :=
  left.toPitch.less right.toPitch

def pitchOrder {R : Type} (entries : Vector (SectionPitch R) 64) : Vector (Fin 64) 64 :=
  pitchOrderWith entries productLess (fun a => by
    change a.toPitch.less a.toPitch = false
    exact Bool.eq_false_iff.mpr (fun yes => lt_irrefl _ ((Pitch.less_iff_orderKey _ _).mp yes)))

theorem pitchOrder_correct {R : Type} (entries : Vector (SectionPitch R) 64) :
    Function.Bijective (pitchOrder entries).get ∧
      ∀ i j : Fin 64, i.val < j.val →
        let a := (entries.get ((pitchOrder entries).get i)).value.toPitch.orderKey
        let b := (entries.get ((pitchOrder entries).get j)).value.toPitch.orderKey
        a < b ∨ (a = b ∧ ((pitchOrder entries).get i).val < ((pitchOrder entries).get j).val) := by
  let key (i : Fin 64) := (entries.get i).value.toPitch.orderKey
  have before (i j : Fin 64) :
      stablePitchBefore entries productLess i j = true ↔ key i < key j ∨ (key i = key j ∧ i.val < j.val) := by
    by_cases h : i.val < j.val
    · simp [stablePitchBefore, productLess, h, key]
      exact Bool.eq_false_iff.trans ((not_congr (Pitch.less_iff_orderKey _ _)).trans
        (not_lt.trans le_iff_lt_or_eq))
    · simp [stablePitchBefore, productLess, h, key, Pitch.less_iff_orderKey]
  unfold pitchOrder pitchOrderWith
  obtain ⟨bijective, sorted⟩ := HarmonicRank.order_correct _ _
    (fun i j k ij jk => (before i k).mpr (by
      rcases (before i j).mp ij with h | ⟨h, hi⟩ <;>
        rcases (before j k).mp jk with t | ⟨t, ht⟩
      · exact Or.inl (h.trans t)
      · exact Or.inl (h.trans_le t.le)
      · exact Or.inl (h.le.trans_lt t)
      · exact Or.inr ⟨h.trans t, hi.trans ht⟩))
    (fun i j ne => by
      rcases lt_trichotomy (key i) (key j) with h | h | h
      · exact Or.inl ((before i j).mpr (Or.inl h))
      · have distinct : i.val ≠ j.val := fun equal => ne (Fin.ext equal)
        rcases lt_or_gt_of_ne distinct with ij | ji
        · exact Or.inl ((before i j).mpr (Or.inr ⟨h, ij⟩))
        · exact Or.inr ((before j i).mpr (Or.inr ⟨h.symm, ji⟩))
      · exact Or.inr ((before j i).mpr (Or.inl h)))
  exact ⟨bijective, fun i j lt => (before _ _).mp (sorted i j lt)⟩

variable {R : Type} [SelectorMath R]

def nearerSection (target : R) (best next : SectionWithValue (Pitch R)) : SectionWithValue (Pitch R) :=
  let nextDistance := SelectorMath.abs (next.value.volts - target)
  let bestDistance := SelectorMath.abs (best.value.volts - target)
  bif best.value.less next.value then
    if nextDistance ≤ bestDistance then next else best
  else if nextDistance < bestDistance then
    bif best.value.same next.value then best else next
  else best

private abbrev OctaveOffset := {value : Int // -1 ≤ value ∧ value ≤ 11}

private def closestOffset (delta : R) : OctaveOffset :=
  let distance := SelectorMath.abs delta
  if SelectorMath.abs (delta + ((1 : Nat) : R)) ≤ distance then ⟨1, by decide⟩
  else if SelectorMath.abs (delta - ((1 : Nat) : R)) < distance then ⟨-1, by decide⟩
  else ⟨0, by decide⟩

def liftClosest (target : R) (pitch : SectionWithValue (Pitch R)) : SectionWithValue (Pitch R) :=
  let octave := SelectorMath.octave target
  let delta := (octave.val : R) + pitch.value.fractionOctaves - target
  { pitch with value := pitch.value.place octave (closestOffset delta) }

private structure ClosestCandidate (R : Type) where
  index : Fin 64
  offset : OctaveOffset
  distance : R

private def chooseClosestModOne (sheaf : HarmonicSheaf (PitchProduct R 6)) (lens : Lens)
    (representative : TimeSlice) (target : R) : SectionWithValue (Pitch R) :=
  let octave := SelectorMath.octave target
  let base := (octave.val : R)
  let candidate (index : Fin 64) : ClosestCandidate R :=
    let fraction := (sheaf.entries.get index).value.fractionOctaves
    let offset := closestOffset (base + fraction - target)
    let distance := SelectorMath.abs ((base + (offset.val : R)) + fraction - target)
    ⟨index, offset, distance⟩
  let tiePitch (choice : ClosestCandidate R) : Pitch R :=
    let value := (sheaf.entries.get choice.index).value
    ⟨value.fraction, choice.offset.val, value.fractionOctaves⟩
  let best := foldOtherCandidates lens representative (fun best index =>
    let next := candidate index
    if next.distance < best.distance then
      bif (tiePitch best).same (tiePitch next) then best else next
    else if next.distance ≤ best.distance then
      bif (tiePitch best).less (tiePitch next) then next else best
    else best) (candidate representative.toFin)
  let entry := (sheaf.entries.get best.index).toNote
  { entry with value := entry.value.place octave best.offset }

def chooseStrategy (sheaf : HarmonicSheaf (PitchProduct R 6)) (lens : Lens) (slice : TimeSlice)
    (strategy : Strategy) (target : R) : SectionWithValue (Pitch R) :=
  let representative := canonicalize lens slice
  let first := (sheaf.entries.get representative.toFin).toNote
  match strategy with
  | .none | .gcd => ⟨.empty, .unison⟩
  | .lowest =>
    foldOtherCandidates lens representative (fun best index =>
      let next := (sheaf.entries.get index).toNote
      bif next.value.less best.value then next else best) first
  | .closest =>
    foldOtherCandidates lens representative (fun best index =>
      nearerSection target best (sheaf.entries.get index).toNote) first
  | .closestModOne =>
    chooseClosestModOne sheaf lens representative target
  | .percentile =>
    let selected := rankedSection sheaf lens slice (fun count =>
      Index.saturatingToNat (SelectorMath.floorInt (SelectorMath.fract target * (count : R))))
    let pitch := selected.value.toPitch
    ⟨selected.selectedSection, pitch.place (SelectorMath.octave target)
      ⟨pitch.octave, by
        change -1 ≤ (selected.value.octave.val : Int) ∧ (selected.value.octave.val : Int) ≤ 11
        have := selected.value.octave.isLt
        omega⟩⟩

structure SelectionInput (R : Type) where
  sheaf : HarmonicSheaf (PitchProduct R 6)
  voice : Voice
  slice : TimeSlice
  choice : R

def chooseSection (input : SelectionInput R) : SectionWithValue (Pitch R) :=
  let chooser := input.sheaf.chooser input.voice
  let base := chooseStrategy input.sheaf chooser.lens input.slice chooser.baseStrategy input.choice
  chooseStrategy input.sheaf chooser.lens input.slice chooser.strategy (input.choice + base.value.volts)

end Nonagon
