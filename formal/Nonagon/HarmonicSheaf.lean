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

/-- The bounded scan reads the requested rank from the cached order after
filtering to the current lens class. The fallback is the class representative. -/
theorem rankedSection_eq_filtered {R : Type} (sheaf : HarmonicSheaf R)
    (lens : Lens) (slice : TimeSlice) (rank : Nat → Nat) :
    let representative := canonicalize lens slice
    let order := (List.range' 0 64).map (fun slot => sheaf.pitchOrder.get (BitVec.ofNat 6 slot).toFin)
    let matching := order.filter (fun index =>
      (canonicalize lens ⟨index⟩).toNat == representative.toNat)
    rankedSection sheaf lens slice rank = sheaf.entries.get
      (matching.getD (min (rank (classSize lens)) (classSize lens - 1)) representative.toFin) := by
  let representative := canonicalize lens slice
  let indexAt := fun (slot : Nat) => sheaf.pitchOrder.get (BitVec.ofNat 6 slot).toFin
  let sameClass := fun (index : Fin 64) => (canonicalize lens ⟨index⟩).toNat == representative.toNat
  let step := fun (cursor : TimeSlice × Nat × Fin 64) =>
    let index := sheaf.pitchOrder.get cursor.1.toFin
    if sameClass index then
      if zero : cursor.2.1 = 0 then ForInStep.done (cursor.1, 0, index)
      else .yield (orderIndex cursor.1, Index.subNat cursor.2.1 1 (by omega), cursor.2.2)
    else .yield (orderIndex cursor.1, cursor.2.1, cursor.2.2)
  have advance (start : Nat) : orderIndex (BitVec.ofNat 6 start) = BitVec.ofNat 6 (start + 1) := by
    apply BitVec.eq_of_toNat_eq
    simp [orderIndex, Index.addNat, Nat.mod_add_mod]
  have stepAt (start wanted : Nat) (fallback : Fin 64) :
      step (BitVec.ofNat 6 start, wanted, fallback) =
        if sameClass (indexAt start) then
          if wanted = 0 then ForInStep.done (BitVec.ofNat 6 start, 0, indexAt start)
          else .yield (BitVec.ofNat 6 (start + 1), wanted - 1, fallback)
        else .yield (BitVec.ofNat 6 (start + 1), wanted, fallback) := by
    dsimp only [step, indexAt, Index.subNat]
    rw [advance]
    split <;> rfl
  have scan (fuel start wanted : Nat) (fallback : Fin 64) :
      (DSP.foldUntil fuel step (BitVec.ofNat 6 start, wanted, fallback)).2.2 =
        (((List.range' start fuel).map indexAt).filter sameClass).getD wanted fallback := by
    induction fuel generalizing start wanted with
    | zero => rfl
    | succ fuel ih =>
      rw [List.range'_succ, DSP.foldUntil, stepAt]
      cases hit : sameClass (indexAt start) <;> cases wanted <;>
        simp [hit, ih]
  change sheaf.entries.get (DSP.foldUntil 64 step
    (BitVec.ofNat 6 0, min (rank (classSize lens)) (classSize lens - 1), representative.toFin)).2.2 = _
  rw [scan]

private theorem map_finRange_perm {n : Nat} (f : Fin n → Fin n) (bijection : Function.Bijective f) :
    ((List.finRange n).map f).Perm (List.finRange n) := by
  have unique : ((List.finRange n).map f).Nodup := by
    apply List.pairwise_map.mpr
    exact (List.nodup_finRange n).imp (fun different equal => different (bijection.1 equal))
  apply (List.perm_ext_iff_of_nodup unique (List.nodup_finRange n)).mpr
  intro i
  obtain ⟨source, rfl⟩ := bijection.2 i
  simp

private theorem classSize_eq_filter (lens : Lens) (slice : TimeSlice) :
    ((List.finRange 64).filter (fun i => canonicalize lens ⟨i⟩ == canonicalize lens slice)).length =
      classSize lens := by
  let translate := fun (i : Fin 64) => (BitVec.ofFin i ^^^ slice).toFin
  have inverse : Function.Involutive translate := by
    intro i
    simp [translate, -BitVec.toFin_xor, BitVec.xor_assoc]
  have invariant (value : BitVec 6) :
      ((lens &&& (value ^^^ slice)) == (lens &&& slice)) = ((lens &&& value) == 0) := by
    have distribute : lens &&& (value ^^^ slice) = (lens &&& value) ^^^ (lens &&& slice) := by
      ext i hi
      simp [Bool.and_xor_distrib_left]
    rw [distribute]
    by_cases zero : lens &&& value = 0
    · simp [zero]
    · have different : (lens &&& value) ^^^ (lens &&& slice) ≠ lens &&& slice := by
        intro equal
        apply zero
        apply (BitVec.xor_left_inj (lens &&& slice)).mp
        simpa using equal
      rw [beq_eq_false_iff_ne.mpr different, beq_eq_false_iff_ne.mpr zero]
  let keep := fun (i : Fin 64) => canonicalize lens ⟨i⟩ == canonicalize lens slice
  have translated := ((map_finRange_perm translate ⟨inverse.injective, inverse.surjective⟩).filter keep).length_eq
  rw [List.filter_map] at translated
  have agrees : (keep ∘ translate) = (fun i => (lens &&& BitVec.ofFin i) == 0) := by
    funext i
    exact invariant (BitVec.ofFin i)
  rw [agrees, List.length_map] at translated
  rw [← translated]
  exact (show ∀ i : Fin 64,
    ((List.finRange 64).filter (fun j => ((BitVec.ofFin i : BitVec 6) &&& BitVec.ofFin j) == 0)).length =
      classSize (BitVec.ofFin i) by decide +kernel) lens.toFin

/-- For a cached permutation the scan always finds the clamped rank. -/
theorem rankedSection_hasRank {R : Type} (sheaf : HarmonicSheaf R) (lens : Lens)
    (slice : TimeSlice) (rank : Nat → Nat) (order : Function.Bijective sheaf.pitchOrder.get) :
    let matching := ((List.finRange 64).map sheaf.pitchOrder.get).filter
      (fun i => canonicalize lens ⟨i⟩ == canonicalize lens slice)
    ∃ valid : min (rank (classSize lens)) (classSize lens - 1) < matching.length,
      rankedSection sheaf lens slice rank =
        sheaf.entries.get (matching[min (rank (classSize lens)) (classSize lens - 1)]'valid) := by
  let matching := ((List.finRange 64).map sheaf.pitchOrder.get).filter
    (fun i => canonicalize lens ⟨i⟩ == canonicalize lens slice)
  have count : matching.length = classSize lens :=
    (((map_finRange_perm sheaf.pitchOrder.get order).filter
      (fun i => canonicalize lens ⟨i⟩ == canonicalize lens slice)).length_eq).trans
      (classSize_eq_filter lens slice)
  have valid : min (rank (classSize lens)) (classSize lens - 1) < matching.length := by
    have positive := classSize_pos lens
    rw [count]
    exact Nat.lt_of_le_of_lt (Nat.min_le_right ..) (by omega)
  refine ⟨valid, ?_⟩
  have slots : (List.range' 0 64).map (fun i => (BitVec.ofNat 6 i).toFin) = List.finRange 64 := by
    decide +kernel
  have filterEq (i : Fin 64) :
      ((canonicalize lens ⟨i⟩).toNat == (canonicalize lens slice).toNat) =
        (canonicalize lens ⟨i⟩ == canonicalize lens slice) := by
    cases equal : canonicalize lens ⟨i⟩ == canonicalize lens slice with
    | true => simp [beq_iff_eq.mp equal]
    | false =>
      apply beq_eq_false_iff_ne.mpr
      exact fun h => (beq_eq_false_iff_ne.mp equal) (BitVec.eq_of_toNat_eq h)
  have expandedOrder : (List.range' 0 64).map (fun i =>
      sheaf.pitchOrder.get (BitVec.ofNat 6 i).toFin) = (List.finRange 64).map sheaf.pitchOrder.get := by
    simp only [← slots, List.map_map, Function.comp_def]
  rw [rankedSection_eq_filtered, expandedOrder]
  simp only [filterEq]
  change sheaf.entries.get (matching.getD _ _) =
    sheaf.entries.get (matching[min (rank (classSize lens)) (classSize lens - 1)]'valid)
  rw [List.getD_eq_getElem?_getD, List.getElem?_eq_getElem valid, Option.getD_some]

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

theorem nearerSection_equalDistance (target : ℝ) (best next : SectionWithValue (Pitch ℝ))
    (tie : SelectorMath.abs (next.value.volts - target) =
      SelectorMath.abs (best.value.volts - target)) :
    nearerSection target best next = bif best.value.less next.value then next else best := by
  -- The exact pitch comparison is independent of the distance representation.
  unfold nearerSection
  rw [tie]
  cases best.value.less next.value <;> simp

private abbrev OctaveOffset := {value : Int // -1 ≤ value ∧ value ≤ 11}

private def closestOffset (delta : R) : OctaveOffset :=
  let distance := SelectorMath.abs delta
  if SelectorMath.abs (delta + ((1 : Nat) : R)) ≤ distance then ⟨1, by decide⟩
  else if SelectorMath.abs (delta - ((1 : Nat) : R)) < distance then ⟨-1, by decide⟩
  else ⟨0, by decide⟩

/-- At either adjacent-octave midpoint the higher octave owns the tie. -/
theorem closestOffset_midpoints :
    (closestOffset (-1 / 2 : ℝ)).val = 1 ∧ (closestOffset (1 / 2 : ℝ)).val = 0 := by
  norm_num [closestOffset, SelectorMath.abs]

def liftClosest (target : R) (pitch : SectionWithValue (Pitch R)) : SectionWithValue (Pitch R) :=
  let octave := SelectorMath.octave target
  let delta := (octave.val : R) + pitch.value.fractionOctaves - target
  { pitch with value := pitch.value.place octave (closestOffset delta) }

private structure ClosestCandidate (R : Type) where
  index : Fin 64
  offset : OctaveOffset
  distance : R

private def nearerWrapped (tiePitch : ClosestCandidate R → Pitch R)
    (best next : ClosestCandidate R) : ClosestCandidate R :=
  if next.distance < best.distance then
    bif (tiePitch best).same (tiePitch next) then best else next
  else if next.distance ≤ best.distance then
    bif (tiePitch best).less (tiePitch next) then next else best
  else best

private theorem nearerWrapped_equalDistance (tiePitch : ClosestCandidate ℝ → Pitch ℝ)
    (best next : ClosestCandidate ℝ) (tie : next.distance = best.distance) :
    nearerWrapped tiePitch best next =
      bif (tiePitch best).less (tiePitch next) then next else best := by
  simp [nearerWrapped, tie]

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
    nearerWrapped tiePitch best next) (candidate representative.toFin)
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

private theorem foldOtherCandidates_preserves {A : Type} {P : A → Prop} (lens : Lens)
    (representative : TimeSlice) (step : A → Fin 64 → A) (initial : A)
    (preserves : ∀ a i, P a → P (step a i)) (base : P initial) :
    P (foldOtherCandidates lens representative step initial) := by
  let next := fun (cursor : TimeSlice × A) =>
    let bits := nextFreeBits lens cursor.1
    if bits.toNat == 0 then ForInStep.done cursor
    else .yield (bits, step cursor.2 (representative ||| bits).toFin)
  have run (fuel : Nat) (cursor : TimeSlice × A) (h : P cursor.2) :
      P (DSP.foldUntil fuel next cursor).2 := by
    induction fuel generalizing cursor with
    | zero => exact h
    | succ fuel ih =>
      by_cases stop : (nextFreeBits lens cursor.1).toNat = 0
      · simpa [DSP.foldUntil, next, stop] using h
      · simpa [DSP.foldUntil, next, stop] using
          ih (nextFreeBits lens cursor.1,
            step cursor.2 (representative ||| nextFreeBits lens cursor.1).toFin) (preserves _ _ h)
  exact run 64 (0, initial) base

theorem Pitch.unison_logCorrect : (Pitch.unison (R := ℝ)).fractionOctaves =
    (Pitch.unison (R := ℝ)).fraction.log2 := by
  simp [Pitch.unison, PitchFraction.log2, PitchFraction.numerator, PitchFraction.denominator, PitchFraction.mk]

theorem chooseStrategy_logCorrect (sheaf : HarmonicSheaf (PitchProduct ℝ 6))
    (correct : ∀ i, (sheaf.entries.get i).value.logCorrect)
    (lens : Lens) (slice : TimeSlice) (strategy : Strategy) (target : ℝ) :
    let pitch := (chooseStrategy sheaf lens slice strategy target).value
    pitch.fractionOctaves = pitch.fraction.log2 := by
  let P := fun (entry : SectionWithValue (Pitch ℝ)) =>
    entry.value.fractionOctaves = entry.value.fraction.log2
  have base (i : Fin 64) : P ((sheaf.entries.get i).toNote) := correct i
  cases strategy with
  | none | gcd => exact Pitch.unison_logCorrect
  | lowest =>
    apply foldOtherCandidates_preserves (P := P) _ _ _ _ _ (base _)
    intro best i h
    cases lower : (sheaf.entries.get i).toNote.value.less best.value
    · simpa only [lower, cond_false] using h
    · simpa only [lower, cond_true] using base i
  | closest =>
    apply foldOtherCandidates_preserves (P := P) _ _ _ _ _ (base _)
    intro best i h
    cases higher : best.value.less (sheaf.entries.get i).toNote.value
    · simp only [nearerSection, higher, cond_false]
      split
      · cases best.value.same (sheaf.entries.get i).toNote.value
        · exact base i
        · exact h
      · exact h
    · simp only [nearerSection, higher, cond_true]
      split
      · exact base i
      · exact h
  | closestModOne =>
    unfold chooseStrategy chooseClosestModOne
    exact correct _
  | percentile =>
    unfold chooseStrategy rankedSection
    exact correct _

theorem chooseSection_logCorrect (input : SelectionInput ℝ)
    (correct : ∀ i, (input.sheaf.entries.get i).value.logCorrect) :
    (chooseSection input).value.fractionOctaves = (chooseSection input).value.fraction.log2 :=
  chooseStrategy_logCorrect input.sheaf correct _ _ _ _

end Nonagon
