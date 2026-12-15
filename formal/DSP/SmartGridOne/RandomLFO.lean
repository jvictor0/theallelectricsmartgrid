import DSP.GangedRandomLFO

namespace SmartGridOne.RandomLFO

open DSP GangedRandomLFO

structure Startup where
  seed : UInt64

def initProcessor {R : Type} [Widening R] [OfNat R 0] [OfNat (WideType R) 0]
    (seed : UInt64) : StateM (ProcessorState R) PUnit := do
  let start : FrameClock := ⟨0, by decide⟩
  let position : Fin frameSize := ⟨0, by decide⟩
  let playback : PlaybackState R := ⟨0, 0, 0, 0, 0, 0, 0, 0, 0, ⟨32, by decide⟩, start, 0, 0, false⟩
  let single : Vector Float32 4 := Vector.ofFn fun _ => 0
  let double : Vector Float 4 := Vector.ofFn fun _ => 0
  let round : RoundState := ⟨seed, single, single, single, double, double, double, double, 0, start, position⟩
  set (⟨playback, round⟩ : ProcessorState R)

def resetProcessor {R : Type} [Widening R] [OfNat R 0] [OfNat (WideType R) 0]
    (input : Startup) : StateM (ProcessorState R) PUnit :=
  initProcessor input.seed

end SmartGridOne.RandomLFO
