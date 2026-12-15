import DSP.Codegen.Index
import DSP.DelayBuffer.Quad
import DSP.DelayMath
import DSP.StateFocus
import DSP.Wavefolder

namespace DSP.Wavefolder

abbrev DriveSegment := Fin 256
abbrev LandmarkIndex := Fin 7

structure Segment (S : Type := Float32) where
  value : S
  delta : S

structure FundamentalTable (S : Type := Float32) where
  segments : Vector (Segment S) (256 * 7)

private def address (drive : DriveSegment) (shape : LandmarkIndex) : Fin (256 * 7) :=
  let offset := Codegen.Index.mulNat drive.val 7 (by have := drive.isLt; omega)
  Codegen.Index.addFin offset shape.val (256 * 7) (by
    simp only [offset, Codegen.Index.mulNat]
    have := drive.isLt
    have := shape.isLt
    omega)

/-- One quarter cycle suffices because the odd landmarks and the sine
projection give the same integral in each of the four quarters. -/
private def projectKnot (knot : Fin 257) : Landmarks Float :=
  let drive := Float.ofNat knot.val / 256
  let gain := DelayMath.exp2 (drive * 6) * 0.125
  let sums := Fin.foldl 1024 (fun (acc : Landmarks Float) sample =>
    let phase := (Float.ofNat sample.val + 0.5) / 4096
    let x := Trig.sin2pi phase
    let z := gain * x
    let t := Tanh.tanh z
    let s := tableSine z
    let y := landmarks t s
    ⟨acc.tanh + x * y.tanh, acc.tanhFold + x * y.tanhFold,
     acc.tanhTanhSineFold + x * y.tanhTanhSineFold,
     acc.tanhSineSineFold + x * y.tanhSineSineFold,
     acc.tanhMinusSineCube + x * y.tanhMinusSineCube,
     acc.sineFold + x * y.sineFold, acc.sine + x * y.sine⟩) ⟨0, 0, 0, 0, 0, 0, 0⟩
  ⟨sums.tanh / 512, sums.tanhFold / 512, sums.tanhTanhSineFold / 512,
   sums.tanhSineSineFold / 512, sums.tanhMinusSineCube / 512,
   sums.sineFold / 512, sums.sine / 512⟩

private def coefficient (x : Landmarks Float) (i : LandmarkIndex) : Float32 :=
  (if i.val == 0 then x.tanh
   else if i.val == 1 then x.tanhFold
   else if i.val == 2 then x.tanhTanhSineFold
   else if i.val == 3 then x.tanhSineSineFold
   else if i.val == 4 then x.tanhMinusSineCube
   else if i.val == 5 then x.sineFold
   else x.sine).toFloat32

/-- Visit each of the 257 Drive knots once and write the 256 segments in place. -/
def prepareFundamentals (_ : PUnit.{1}) : StateM FundamentalTable PUnit := do
  let _ ← Fin.foldlM 256 (fun left drive => do
    let right := projectKnot (Codegen.Index.addFin drive.val 1 257 (by have := drive.isLt; omega))
    Fin.foldlM 7 (fun _ i => do
      let value := coefficient left i
      let delta := coefficient right i - value
      let slot := address drive i
      modify fun table => {table with segments := table.segments.set slot.val ⟨value, delta⟩ slot.isLt}
      pure ⟨⟩) PUnit.unit
    pure right) (projectKnot 0)
  pure ⟨⟩

section Lookup

variable {R : Type} {lanes : Nat} [LaneOps R] [IfLess R] [DelayBuffer.SampleAges lanes R]
    [OfNat R 5] [OfNat R 6] [OfNat R 255] [OfNat R 256] [Mul R] [Sub R]

def driveMix (drive : R) : SegmentPosition R :=
  segmentPosition (drive * 256) 255

/-- The encoder supplies finite normalized Drive and Shape. Their positions
are floored, capped at the last segment, and converted exactly to unsigned
indices. The native wrappers assert the normalized ranges at the handoff. -/
def LookupBounds (drive shape : R) : Prop :=
  let rows := DelayBuffer.SampleAges.toAges (lanes := lanes) (driveMix drive).first
  let columns := DelayBuffer.SampleAges.toAges (lanes := lanes) (shapeMix shape).first
  ∀ lane, (rows.lane lane).val < 256 ∧ (columns.lane lane).val < 6

def lookup {S : Type} [GatherScalars lanes R S] [Add R] [FMA R]
    (table : FundamentalTable S) (drive shape : R) (bounded : LookupBounds (lanes := lanes) drive shape) :
    SegmentPosition R × R :=
  let drivePosition := driveMix drive
  let shapePosition := shapeMix shape
  let rows := DelayBuffer.SampleAges.toAges (lanes := lanes) drivePosition.first
  let columns := DelayBuffer.SampleAges.toAges (lanes := lanes) shapePosition.first
  let taps : R × R × R × R := GatherScalars.gather (lanes := lanes) fun lane =>
    let row : DriveSegment := ⟨(rows.lane lane).val, (bounded lane).1⟩
    let col : LandmarkIndex := ⟨(columns.lane lane).val, Nat.lt_trans (bounded lane).2 (by decide)⟩
    let next := Codegen.Index.addFin col.val 1 7 (Nat.succ_lt_succ (bounded lane).2)
    let a := table.segments.get (address row col)
    let b := table.segments.get (address row next)
    (a.value, a.delta, b.value, b.delta)
  let (a, da, b, db) := taps
  let left := FMA.fma drivePosition.fraction da a
  let right := FMA.fma drivePosition.fraction db b
  ⟨shapePosition, blend shapePosition.fraction left right⟩

end Lookup

structure TableState (R : Type) [LaneOps R] where
  core : State R
  table : FundamentalTable (ScalarType R)

def processTable {R : Type} {lanes : Nat} [LaneOps R] [Trig R] [Tanh R] [IfLess R]
    [DelayBuffer.SampleAges lanes R] [GatherScalars lanes R (ScalarType R)]
    [OfNat R 1] [OfNat R 2] [OfNat R 3] [OfNat R 4] [OfNat R 5] [OfNat R 6]
    [OfNat R 255] [OfNat R 256] [OfScientific R] [Mul R] [Add R] [Sub R] [FMA R]
    (input : Input R) (bounded : LookupBounds (lanes := lanes) input.drive input.shape) :
    StateM (TableState R) R := do
  let table := (← get).table
  let (mix, fundamental) := lookup table input.drive input.shape bounded
  focus TableState.core (fun s core => {s with core})
    (processWith tableSine mix input.sample input.gain fundamental)

end DSP.Wavefolder
