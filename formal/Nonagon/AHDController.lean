import Nonagon.Trigger

namespace Nonagon

structure HalfCellGate (R : Type) where
  start : R
  endExclusive : R
  deriving DecidableEq

structure PhaseDeltas (R : Type) where
  deltaPhase : R
  releaseDelta : R

structure AHDEvents (R : Type) (n : Nat) where
  trigger : Fin n → Bool
  release : Fin n → Bool
  holdFactor : R
  voiceCellCrossed : Bool

structure AHDControl (R : Type) (n : Nat) extends AHDEvents R n where
  deltas : PhaseDeltas R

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

def AHDEvents.withDeltas {R : Type} {n : Nat} (events : AHDEvents R n) (deltas : PhaseDeltas R) :
    AHDControl R n :=
  { toAHDEvents := events, deltas }

variable {R : Type} [Field R] [LinearOrder R] [FloorRing R]

def phaseAtTick (time : TimeConfig) (tick : GlobalTick) : R :=
  (tick : R) / ((time.period globalLoop).val : R)

def HalfCellGate.contains (gate : HalfCellGate R) (phase : R) : Bool :=
  decide (gate.start ≤ phase ∧ phase < gate.endExclusive)

/-- Publish forward trigger and release controls at a Theory of Time change. -/
def onAnyChange (config : NonagonConfig R) (change : TriggerChange) :
    StateM (GateBounds R) ((Trio → AHDEvents R 3) × GateBounds R) := do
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
      voiceCellCrossed := change.voiceCellCrossed trio }, bounds)

end Nonagon
