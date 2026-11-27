import Nonagon.HarmonicSheaf
import Nonagon.IndexArp

namespace Nonagon

/-- Time, arpeggiator, and harmonic inputs to melody evaluation. -/
structure NonagonConfig (R : Type) where
  time : TimeConfig
  arp : ArpConfig R
  harmonic : HarmonicSheaf R

structure VoicePoint (R : Type) where
  time : TimePoint
  choice : R
  pitch : SectionWithValue R

abbrev Melody (R : Type) := GlobalTick → VoicePoint R

variable {R : Type} [Field R] [LinearOrder R] [FloorRing R]

def voicePoint (config : NonagonConfig R) (voice : Voice) (tick : GlobalTick) : VoicePoint R :=
  let time := timePoint config.time tick (clockSelect config.arp voice) (resetSelect config.arp voice)
  let choice := arpChoice config.arp voice time.clockPosition time.resetCycleCount
  ⟨time, choice, chooseSection config.harmonic voice time.timeSlice choice⟩

/-- Each voice is a total function on the absolute modulated Theory of Time lattice. -/
def melodies (config : NonagonConfig R) : Voice → Melody R :=
  voicePoint config

end Nonagon
