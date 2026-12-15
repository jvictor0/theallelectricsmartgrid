import DSP.SmartGridOne.Module
import DSP.Widening
import Nonagon.Runtime

namespace SmartGridOne.Nonagon

open DSP.Codegen.Index
open _root_.Nonagon (Voice Trio Loop)

structure RequestedOperation where
  rhs : Vector Bool 7
  switch : Fin 3
  elements : Fin 6 → _root_.Nonagon.MatrixSwitch

structure RequestedInterval where
  interval : _root_.Nonagon.AccumulatorInterval

structure RequestedMute where
  coMutes : Vector Bool 6

structure RequestedChooser where
  strategy : _root_.Nonagon.Strategy
  baseStrategy : _root_.Nonagon.Strategy

structure RequestedLane where
  coMuteInput : RequestedMute
  chooserInput : RequestedChooser

structure RequestedMatrix where
  operationInput : Fin 6 → RequestedOperation
  accumulatorInput : Fin 3 → RequestedInterval
  laneInput : Fin 3 → RequestedLane

structure RequestedRhythm where
  rhythm : Vector Bool 8
  rhythmLength : Int

structure RequestedArps (R : Type := Float32) [DSP.UnitPhaseBounds R] where
  input : Voice → RequestedRhythm
  clockSelect : Trio → Int
  resetSelect : Trio → Int
  zoneHeight : Vector (KnobValue R) 9
  zoneOverlap : Vector (KnobValue R) 9
  offset : Vector (KnobValue R) 9
  interval : Vector (KnobValue R) 9
  pageInterval : Vector (KnobValue R) 9
  invert : Vector Bool 9
  retro : Vector Bool 9
  cycle : Vector Bool 9

abbrev HostInt := {n : Int // -(2 ^ 31) ≤ n ∧ n < 2 ^ 31}

structure RequestedRouting where
  mute : Vector Bool 9
  trigOnSubTrigger : Vector Bool 3
  trigOnPitchChanged : Vector Bool 3
  interrupt : Trio → Vector Bool 3
  unisonMaster : Trio → HostInt

structure RequestedOctaves where
  octave : Trio → HostInt
  spread : Trio → Fin 4

structure RequestedSettings (R : Type := Float32) [DSP.UnitPhaseBounds R] where
  matrix : BorrowedInput RequestedMatrix
  arps : BorrowedInput (RequestedArps R)
  routing : BorrowedInput RequestedRouting
  octaves : BorrowedInput RequestedOctaves

structure ArpKnobs (R : Type := Float32) [DSP.UnitPhaseBounds R] where
  height : KnobValue R
  overlap : KnobValue R
  offset : KnobValue R
  interval : KnobValue R
  pageInterval : KnobValue R

private def optionalIndex (n : Nat) (index : Int) : Option (Fin n) :=
  if valid : 0 ≤ index ∧ index < (n : Int) then
    some ⟨toNat index valid.1, by unfold toNat; omega⟩
  else none

private def acceptMatrix (input : RequestedMatrix) : _root_.Nonagon.LogicMatrixConfig :=
  let operation := fun row =>
    let source := input.operationInput row
    let target := hostOrdinal source.switch
    let inverse := subNat 2 target.val (by have := target.isLt; omega)
    (⟨fun column => hostOrdinal (source.elements column), source.rhs.get,
      ⟨inverse, by unfold inverse subNat; omega⟩⟩ : _root_.Nonagon.LogicOperation)
  let chooser := fun trio =>
    let lane := input.laneInput trio
    let muted : BitVec 6 := Fin.foldl 6 (fun mask column =>
      if lane.coMuteInput.coMutes.get column then BitVec.or mask (shiftLeftBounded 1 column) else mask) 0
    (⟨BitVec.not muted, hostOrdinal lane.chooserInput.baseStrategy,
      hostOrdinal lane.chooserInput.strategy⟩ : _root_.Nonagon.VoiceChooser)
  ⟨operation, (fun trio => hostOrdinal (input.accumulatorInput trio).interval), chooser⟩

private structure TrioArpBounds (R : Type) where
  first : R × R
  second : R × R
  third : R × R

variable {R : Type} [DSP.UnitPhaseBounds R] [OfNat R 0] [Add R] [Sub R] [Mul R] [DSP.Widening R]

private def trioBounds (knobs : Voice → ArpKnobs R) (trio : Trio) : TrioArpBounds R :=
  let first := knobs (_root_.Nonagon.voiceInTrio trio 0)
  let second := knobs (_root_.Nonagon.voiceInTrio trio 1)
  let third := knobs (_root_.Nonagon.voiceInTrio trio 2)
  let firstMax := 0 + first.height.val
  let secondMin := firstMax - second.height.val * second.overlap.val
  let secondMax := secondMin + second.height.val
  let thirdMin := secondMax - third.height.val * third.overlap.val
  let thirdMax := thirdMin + third.height.val
  ⟨(0, firstMax), (secondMin, secondMax), (thirdMin, thirdMax)⟩

private def acceptArp {S : Type} (toTime : R → S) (input : RequestedArps R) (knobs : Voice → ArpKnobs R) : _root_.Nonagon.ArpConfig S :=
  let firstTrio := trioBounds knobs 0
  let secondTrio := trioBounds knobs 1
  let thirdTrio := trioBounds knobs 2
  let settings := fun voice =>
    let k := knobs voice
    let trioIndex := (_root_.Nonagon.trioOf voice).val
    let trio := if trioIndex == 0 then firstTrio else if trioIndex == 1 then secondTrio else thirdTrio
    let lane := _root_.Nonagon.voiceLane voice
    let (lo, hi) := if lane.val == 0 then trio.first else if lane.val == 1 then trio.second else trio.third
    let source := input.input voice
    let length := if source.rhythmLength < 1 then 1 else if 8 < source.rhythmLength then 8 else source.rhythmLength
    have lower : 0 < length := by
      dsimp only [length]
      split
      · decide
      · split <;> omega
    have upper : length ≤ 8 := by
      dsimp only [length]
      split
      · decide
      · split <;> omega
    let size := toNat length (by omega)
    let rhythm : _root_.Nonagon.Rhythm 8 := ⟨⟨size, by unfold size toNat; omega⟩, source.rhythm.get⟩
    ({
      offset := toTime k.offset.val
      interval := toTime k.interval.val
      pageInterval := toTime k.pageInterval.val
      min := toTime lo
      max := toTime hi
      invert := input.invert.get voice
      retro := input.retro.get voice
      cycle := input.cycle.get voice
      rhythm} : _root_.Nonagon.ArpSettings S)
  ⟨settings, (fun trio => optionalIndex 6 (input.clockSelect trio)),
    (fun trio => optionalIndex 6 (input.resetSelect trio))⟩

private def acceptRouting (input : RequestedRouting) : _root_.Nonagon.TriggerConfig :=
  let master := fun trio : Trio =>
    let absolute := input.unisonMaster trio
    let first := mulNat trio.val 3 (by have := trio.isLt; omega)
    have small : first < 7 := by unfold first mulNat; have := trio.isLt; omega
    have firstLo : 0 ≤ (first : Int) := Int.natCast_nonneg _
    have firstHi : (first : Int) < 7 := by exact_mod_cast small
    let start := ofNat first (by change Fits (first : Int); unfold Fits; omega)
    let localIndex := sub absolute.val start (by
      change Fits (absolute.val - (first : Int))
      unfold Fits
      have := absolute.property
      omega)
    optionalIndex 3 localIndex
  ⟨input.trigOnPitchChanged.get, input.trigOnSubTrigger.get, input.mute.get, master,
    fun trio source => (input.interrupt trio).get source⟩

def spreadOffset (input : RequestedOctaves) (voice : Voice) : Fin 4 :=
  let trio := _root_.Nonagon.trioOf voice
  let lane := _root_.Nonagon.voiceLane voice
  let spread := hostOrdinal (input.spread trio)
  let sum := addNat spread.val lane.val (by have := spread.isLt; have := lane.isLt; omega)
  let step := if spread.val == 3 then lane.val else divNat sum 3 (by decide)
  have small : step < 4 := by
    dsimp only [step]
    split
    · exact Nat.lt_trans lane.isLt (by decide)
    · unfold divNat sum addNat
      have := spread.isLt
      have := lane.isLt
      omega
  ⟨step, small⟩

private def octaveOffset (input : RequestedOctaves) (voice : Voice) : Int :=
  let step := spreadOffset input voice
  have stepHi : (step.val : Int) < 4 := by exact_mod_cast step.isLt
  let move := ofNat step.val (by change Fits (step.val : Int); unfold Fits; omega)
  let trio := _root_.Nonagon.trioOf voice
  let octave := input.octave trio
  add octave.val move (by
    change Fits (octave.val + (step : Int))
    unfold Fits
    have := octave.property
    omega)

def RequestedSettings.acceptWith {S : Type} (input : RequestedSettings R) (toTime : R → S)
    (knobs : Voice → ArpKnobs R) : _root_.Nonagon.NonagonSettings S :=
  ⟨acceptMatrix input.matrix.value, acceptArp toTime input.arps.value knobs, acceptRouting input.routing.value,
    octaveOffset input.octaves.value⟩

def RequestedSettings.accept (input : RequestedSettings R) (knobs : Voice → ArpKnobs R) :
    _root_.Nonagon.NonagonSettings (DSP.WideType R) :=
  input.acceptWith DSP.Widening.widen knobs

end SmartGridOne.Nonagon
