import DSP.AHD
import Nonagon.Trigger

namespace Nonagon

open DSP.AHD (Events PhaseDeltas)

structure HalfCellGate (R : Type) where
  start : R
  endExclusive : R
  deriving DecidableEq

abbrev GateBounds (R : Type) := Voice → Option (HalfCellGate R)

structure TriggerChange where
  tick : GlobalTick
  fires : Voice → Bool
  release : Voice → Bool
  voiceCellCrossed : Trio → Bool

def TriggerChange.forward (tick : GlobalTick) (output : TriggerOutput) (release : Voice → Bool)
    (crossed : Trio → Bool) : TriggerChange :=
  ⟨tick, output.fires, release, crossed⟩

def updateDeltas {R : Type} (deltas : PhaseDeltas R) : StateM (PhaseDeltas R) Unit :=
  set deltas

def HalfCellGate.contains {R : Type} [LE R] [LT R] [DecidableLE R] [DecidableLT R]
    (gate : HalfCellGate R) (phase : R) : Bool :=
  decide (gate.start ≤ phase ∧ phase < gate.endExclusive)

def phaseAtTick {R : Type} [IntCast R] [NatCast R] [Div R] (time : TimeConfig) (tick : GlobalTick) : R :=
  (tick : R) / ((time.period globalLoop).val : R)

variable {R : Type} [Field R] [LinearOrder R] [FloorRing R]

/-- Publish forward trigger and release controls at a Theory of Time change. -/
def onAnyChange {S : Type} (config : NonagonConfig S) (change : TriggerChange) :
    StateM (GateBounds R) ((Trio → Events R 3) × GateBounds R) := do
  let previous ← get
  let start := phaseAtTick config.time change.tick
  let holdFactor := fun trio => phaseAtTick config.time ((voiceCellWidth config trio).val : Int)
  let bounds := fun voice =>
    if change.fires voice then some ⟨start, start + holdFactor (trioOf voice) / 2⟩
    else previous voice
  set bounds
  return (fun trio =>
    { trigger := fun lane => change.fires (voiceInTrio trio lane)
      release := fun lane => change.release (voiceInTrio trio lane)
      holdFactor := holdFactor trio
      voiceCellCrossed := change.voiceCellCrossed trio
      subsampleTrigger := 0 }, bounds)

end Nonagon
