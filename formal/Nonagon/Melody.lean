import Nonagon.HarmonicSheaf
import Nonagon.IndexArp

namespace Nonagon

/-- Time, arpeggiator, and harmonic inputs to melody evaluation. -/
structure NonagonConfig (R : Type) where
  time : TimeConfig
  arp : ArpConfig R
  harmonic : HarmonicSheaf (PitchProduct R 6)

structure VoicePoint (R : Type) where
  time : TimePoint
  choice : R
  pitch : SectionWithValue (Pitch R)

abbrev Melody (R : Type) := GlobalTick → VoicePoint R

variable {R : Type} [SelectorMath R]

private def voicePointWithTime (config : NonagonConfig R) (voice : Voice) (time : TimePoint) : VoicePoint R :=
  let choice := arpChoice config.arp voice time.clock
  ⟨time, choice, chooseSection ⟨config.harmonic, voice, time.timeSlice, choice⟩⟩

def voicePoint (config : NonagonConfig R) (voice : Voice) (tick : ClockTick arpHistory) : VoicePoint R :=
  voicePointWithTime config voice (timePoint config.time tick (clockSelect config.arp voice)
    (resetSelect config.arp voice))

private def loopKey (loop : Option Loop) : Nat := (loop.map Fin.val).getD 6

/-- All voices at a tick share the slice. Matching clock/reset pairs also share their clock point. -/
def voicePointsAt (config : NonagonConfig R) (tick : ClockTick arpHistory) : Vector (VoicePoint R) 9 :=
  let slice := timeSliceAt config.time tick
  let keys := Vector.ofFn fun (trio : Trio) =>
    (loopKey (config.arp.clock trio), loopKey (config.arp.reset trio))
  let source := Vector.ofFn fun (trio : Trio) =>
    let key := keys.get trio
    Fin.foldl 3 (fun best other =>
      let candidate := keys.get other
      if other.val < best.val && candidate.1 == key.1 && candidate.2 == key.2 then other else best) trio
  let clocks := Vector.ofFn fun trio =>
    if (source.get trio).val == trio.val then
      selectedClockPoint config.time tick (config.arp.clock trio) (config.arp.reset trio)
    else ClockPoint.zero
  Vector.ofFn fun voice =>
    voicePointWithTime config voice ⟨tick.val, slice, clocks.get (source.get (trioOf voice))⟩

theorem voicePointsAt_logCorrect (config : NonagonConfig ℝ)
    (correct : ∀ i, (config.harmonic.entries.get i).value.logCorrect)
    (tick : ClockTick arpHistory) (voice : Voice) :
    let pitch := ((voicePointsAt config tick).get voice).pitch.value
    pitch.fractionOctaves = pitch.fraction.log2 := by
  have getOfFn {A : Type} {n : Nat} (f : Fin n → A) (i : Fin n) : (Vector.ofFn f).get i = f i :=
    Vector.getElem_ofFn i.isLt
  simp only [voicePointsAt, getOfFn, voicePointWithTime]
  exact chooseSection_logCorrect _ correct

/-- Each voice is a total function on the absolute modulated Theory of Time lattice. -/
def melodies (config : NonagonConfig R) : Voice → Melody R :=
  fun voice tick => voicePoint config voice (ClockTick.forQuery tick)

private theorem clockPoint_eq_of_div (period : PeriodTicks) (reset : Option PeriodTicks)
    (x y : ClockTick arpHistory) (h : x.val / period.toInt = y.val / period.toInt) :
    clockPoint period reset x = clockPoint period reset y := by
  by_cases positive : 0 < (resetCycleCount period reset).val
  · simp only [clockPoint, positive, dite_true]
    congr 1
    apply Subtype.ext
    exact congrArg (· % (resetCycleCount period reset).toInt) h
  · simp only [clockPoint, positive, dite_false]
    congr 1
    exact Subtype.ext h

/-- The batched pitches and clock positions are determined by the six loop quotients. -/
theorem voicePointsAt_observables_eq_of_div (config : NonagonConfig R)
    (x y : ClockTick arpHistory)
    (h : ∀ loop, x.val / (config.time.period loop).toInt = y.val / (config.time.period loop).toInt)
    (voice : Voice) :
    ((voicePointsAt config x).get voice).pitch = ((voicePointsAt config y).get voice).pitch ∧
      ((voicePointsAt config x).get voice).time.clockPosition =
        ((voicePointsAt config y).get voice).time.clockPosition := by
  have slice : timeSliceAt config.time x = timeSliceAt config.time y := by
    unfold timeSliceAt
    congr 1
    funext loop
    simp only [clockPoint_eq_of_div _ _ x y (h loop)]
  have clock (selected reset : Option Loop) :
      selectedClockPoint config.time x selected reset = selectedClockPoint config.time y selected reset := by
    cases selected with
    | none => rfl
    | some loop => exact clockPoint_eq_of_div _ _ x y (h loop)
  have getOfFn {A : Type} {n : Nat} (f : Fin n → A) (i : Fin n) :
      (Vector.ofFn f).get i = f i :=
    Vector.getElem_ofFn i.isLt
  simp only [voicePointsAt, getOfFn, voicePointWithTime, TimePoint.clockPosition,
    slice, clock, and_self]

end Nonagon
