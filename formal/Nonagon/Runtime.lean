import Nonagon.Processor
import Nonagon.MelodyView
import DSP.Processor

namespace Nonagon.Runtime

structure ProcessInput where
  settings : NonagonSettings Float
  anyChange : Bool
  change : TimeChange
  sample : SampleTime Float

def process (input : ProcessInput) : StateM (NonagonState Float Float) (ProcessOutput Float) :=
  Nonagon.process input.settings input.anyChange input.change input.sample

instance : DSP.StatefulProcessor (NonagonState Float Float) ProcessInput (ProcessOutput Float) := ⟨process⟩

structure InitInput where
  matrix : LogicMatrixConfig

def init (input : InitInput) : NonagonState Float Float :=
  Nonagon.init input.matrix

def selectPitch := Nonagon.chooseSection (R := Float)

def sectionTimbre (selected : Section) (axis : Fin 3) : Float :=
  let total := selected.total axis
  if total == 0 then 0
  else Float.ofNat (selected.high axis).toNat / Float.ofNat total.toNat

structure NoteInput where
  note : VoiceNote Float

structure NoteOutput where
  volts : Float
  timbre : Fin 3 → Float

def note (input : NoteInput) : NoteOutput :=
  ⟨input.note.voltsPerOctave, sectionTimbre input.note.pitch.selectedSection⟩

structure IndicatorsInput where
  time : TimeConfig
  arp : ArpConfig Float
  state : NonagonState Float Float
  tick : ClockTick arpHistory

structure MatrixRow where
  activeCount : Fin 7
  high : Fin 6 → Bool
  gate : Bool

structure Indicators where
  slice : TimeSlice
  rows : Fin 6 → MatrixRow
  dimensions : Fin 3 → UInt8
  cellRatios : Trio → Nat
  arpSlots : Voice → Option (Fin 8)
  reachable : Trio → Fin 6 → Fin 7 → Bool

private def highParticipant (row : LogicOperation) (slice : TimeSlice) (bit : Loop) : Bool :=
  match row.inputs bit with
  | .normal => slice.getLsb bit
  | .inverted => !slice.getLsb bit
  | .muted => false

def indicators (input : IndicatorsInput) : Indicators :=
  let config : NonagonConfig Float := ⟨input.time, input.arp, input.state.logic.2⟩
  let matrix := input.state.logic.1
  let slice := timeSliceAt input.time input.tick
  { slice
    rows := fun i =>
      let row := matrix.operations i
      ⟨countTimeBits (fun bit => row.inputs bit != .muted), highParticipant row slice,
       (row.evaluate slice).any Prod.snd⟩
    dimensions := (evaluate matrix slice).total
    cellRatios := fun trio =>
      let width := voiceCellWidth config trio
      DSP.Codegen.Index.divNat (input.time.period globalLoop).val width.val width.property.1
    arpSlots := fun voice => do
      let clock ← clockSelect input.arp voice
      let point := selectedClockPoint input.time input.tick (some clock) (resetSelect input.arp voice)
      some ((input.arp.settings voice).rhythm.slot point.position.val (by decide))
    reachable := fun trio i count =>
      let lens := (matrix.laneChooser trio).lens
      let row := matrix.operations i
      let fixed := countTimeBits (fun bit => lens.getLsb bit && highParticipant row slice bit)
      let free := countTimeBits (fun bit => !lens.getLsb bit && row.inputs bit != .muted)
      let limit := DSP.Codegen.Index.addNat fixed.val free.val (by
        have := fixed.isLt
        have := free.isLt
        omega)
      decide (fixed.val ≤ count.val ∧ count.val ≤ limit) }

structure VoiceQuery where
  config : NonagonConfig Float
  voice : Voice
  tick : ClockTick arpHistory

structure VoicePreview where
  time : TimePoint
  choice : Float
  pitch : SectionWithValue (Pitch Float)
  motive : Int × Int

def voice (input : VoiceQuery) : VoicePreview :=
  let point := voicePoint input.config input.voice input.tick
  ⟨point.time, point.choice, point.pitch, motiveAt input.config input.voice input.tick point.time.clock⟩

structure WindowQuery where
  time : TimeConfig
  arp : ArpConfig Float
  lens : Lens
  visible : Voice → Bool
  tick : WindowTick

def window (input : WindowQuery) : ViewWindow :=
  windowAt input.tick (viewPeriod input.time input.arp input.lens input.visible)

structure RankInput where
  harmonic : HarmonicSheaf (PitchProduct Float 6)
  lens : Lens
  slice : TimeSlice

structure RankedPitches where
  pitches : Vector Float32 64
  numPitches : Fin 65

/-- Collect one lens class in its cached stable order. -/
def rankedPitches (input : RankInput) : StateM RankedPitches Unit := do
  let representative := canonicalize input.lens input.slice
  set ({ pitches := Vector.ofFn fun _ => 0, numPitches := 0 } : RankedPitches)
  Fin.foldlM 64 (fun _ slot => do
    let index := input.harmonic.pitchOrder.get slot
    if (canonicalize input.lens ⟨index⟩).toNat == representative.toNat then
      let count ← DSP.focus (·.numPitches) (fun state numPitches => { state with numPitches }) get
      if room : count.val < 64 then
        let value := (input.harmonic.entries.get index).value.toPitch.volts.toFloat32
        DSP.focus (·.pitches) (fun state pitches => { state with pitches })
          (modify (·.set count.val value room))
        DSP.focus (·.numPitches) (fun state numPitches => { state with numPitches })
          (set (DSP.Codegen.Index.addFin count.val 1 65 (by omega)))
    ) ()

def readNote := note
def readIndicators := indicators
def voiceAt := voice

end Nonagon.Runtime
