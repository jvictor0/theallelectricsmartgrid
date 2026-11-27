import Nonagon.Time
import Mathlib.Algebra.Order.Floor.Ring

namespace Nonagon

structure Section where
  high : Fin 3 → UInt8
  total : Fin 3 → UInt8

def Section.empty : Section := ⟨fun _ => 0, fun _ => 0⟩

def Section.gcd (left right : Section) : Section :=
  ⟨fun i => min (left.high i) (right.high i), fun _ => 0⟩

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
  sections : Fin 64 → Section
  coefficients : Fin 3 → R
  chooser : Voice → VoiceChooser

def canonicalize (lens : Lens) (slice : TimeSlice) : TimeSlice := lens &&& slice

/-- The canonical representative comes first, followed by the other members in bit order. -/
def candidateSections {R : Type} (sheaf : HarmonicSheaf R) (lens : Lens) (slice : TimeSlice) :
    Section × List Section :=
  let representative := canonicalize lens slice
  let rest := (List.finRange 64).filterMap fun i =>
    let bits : TimeSlice := ⟨i⟩
    if bits != representative && canonicalize lens bits == representative then
      some (sheaf.sections i)
    else none
  (sheaf.sections representative.toFin, rest)

variable {R : Type} [Field R] [LinearOrder R] [FloorRing R]

def evaluateSection (sheaf : HarmonicSheaf R) (entry : Section) : SectionWithValue R :=
  let value := (List.finRange 3).foldl (fun sum axis =>
    sum + sheaf.coefficients axis * ((entry.high axis).toNat : R)) 0
  ⟨entry, value⟩

def bestSection (score : SectionWithValue R → R) (first : SectionWithValue R)
    (rest : List (SectionWithValue R)) : SectionWithValue R :=
  rest.foldl (fun best next => if score next < score best then next else best) first

def nearerSection (target : R) (best next : SectionWithValue R) : SectionWithValue R :=
  if (if best.value < next.value then |next.value - target| ≤ |best.value - target|
      else |next.value - target| < |best.value - target|) then next else best

def liftClosest (target : R) (pitch : SectionWithValue R) : SectionWithValue R :=
  let value := Int.fract pitch.value + (Int.floor target : R)
  let delta := value - target
  let octaveValue :=
    if |delta + 1| ≤ |delta| then value + 1
    else if |delta - 1| < |delta| then value - 1
    else value
  { pitch with value := octaveValue }

/-- Compare the actual pitches after octave placement. The higher pitch owns a midpoint. -/
def closestSection (target : R) (modOne : Bool) (first : SectionWithValue R)
    (rest : List (SectionWithValue R)) : SectionWithValue R :=
  if modOne then
    (rest.map (liftClosest target)).foldl (nearerSection target) (liftClosest target first)
  else rest.foldl (nearerSection target) first

def percentileSection (target : R) (first : SectionWithValue R)
    (rest : List (SectionWithValue R)) : SectionWithValue R :=
  -- Retain duplicate ranks, with traversal order as the tie break for equal values.
  let ranked := (first :: rest).mergeSort (fun a b => a.value ≤ b.value)
  have nonempty : 0 < ranked.length := by simp [ranked]
  let index := min (Int.floor (Int.fract target * (ranked.length : R))).toNat (ranked.length - 1)
  have inRange : index < ranked.length :=
    lt_of_le_of_lt (Nat.min_le_right _ _) (by omega)
  let pitch := ranked[index]
  { pitch with value := pitch.value + (Int.floor target : R) }

def chooseStrategy (sheaf : HarmonicSheaf R) (lens : Lens) (slice : TimeSlice)
    (strategy : Strategy) (target : R) : SectionWithValue R :=
  let (first, rest) := candidateSections sheaf lens slice
  let firstPitch := evaluateSection sheaf first
  let restPitches := rest.map (evaluateSection sheaf)
  match strategy with
  | .none => evaluateSection sheaf .empty
  | .lowest => bestSection (·.value) firstPitch restPitches
  | .gcd => evaluateSection sheaf ((first :: rest).foldl Section.gcd .empty)
  | .closest => closestSection target false firstPitch restPitches
  | .closestModOne => closestSection target true firstPitch restPitches
  | .percentile => percentileSection target firstPitch restPitches

def chooseSection (sheaf : HarmonicSheaf R) (voice : Voice) (slice : TimeSlice)
    (choice : R) : SectionWithValue R :=
  let chooser := sheaf.chooser voice
  let base := chooseStrategy sheaf chooser.lens slice chooser.baseStrategy choice
  chooseStrategy sheaf chooser.lens slice chooser.strategy (choice + base.value)

end Nonagon
