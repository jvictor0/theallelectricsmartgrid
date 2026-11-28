import DSP.Codegen.Index
import Nonagon.Melody

namespace Nonagon

structure VoiceTriggerInput where
  pitchChanged : Bool
  subTrigger : Bool
  deriving DecidableEq, Repr

structure TriggerInput where
  running : Bool
  voices : Vector VoiceTriggerInput 9

def TriggerInput.voice (input : TriggerInput) (voice : Voice) : VoiceTriggerInput :=
  input.voices.get voice

structure TriggerConfig where
  onPitchChange : Trio → Bool
  onSubTrigger : Trio → Bool
  muted : Voice → Bool
  unisonMaster : Trio → Option (Fin 3)
  /-- Whether a request from the second trio can interrupt the first trio. -/
  interrupts : Trio → Trio → Bool

structure TriggerOutput where
  requested : Voice → Bool
  canStart : Bool
  muted : Voice → Bool
  sourceVoice : Voice → Voice

/-- Both points use the same accepted config. The tick mask describes the observed crossing. -/
def voiceTriggerInput {R : Type} (config : NonagonConfig R) (voice : Voice)
    (ticked : Loop → Bool) (previous current : VoicePoint R) : VoiceTriggerInput :=
  let lens := (config.harmonic.chooser voice).lens
  let readTick := (List.finRange 6).any fun loop => lens.getLsb loop && ticked loop
  let clockTick := (clockSelect config.arp voice).any ticked
  { pitchChanged := (readTick || clockTick) && (!previous.pitch.value.same current.pitch.value)
    subTrigger := clockTick && (config.arp.settings voice).rhythm.gateAt current.time.clockPosition (by decide) }

def triggerInputFromVoicePoints {R : Type} (config : NonagonConfig R)
    (running : Bool) (ticked : Loop → Bool) (previous current : Voice → VoicePoint R) : TriggerInput :=
  ⟨running, Vector.ofFn fun voice => voiceTriggerInput config voice ticked (previous voice) (current voice)⟩

def triggerInputAtTicks {R : Type} [SelectorMath R] (config : NonagonConfig R)
    (running : Bool) (ticked : Loop → Bool) (previous current : ClockTick arpHistory) : TriggerInput :=
  let before := voicePointsAt config previous
  let after := voicePointsAt config current
  triggerInputFromVoicePoints config running ticked before.get after.get

theorem triggerInputAtTicks_eq_of_div {R : Type} [SelectorMath R]
    (config : NonagonConfig R) (running : Bool) (ticked : Loop → Bool)
    (p q a b : ClockTick arpHistory)
    (before : ∀ loop, p.val / (config.time.period loop).toInt =
      a.val / (config.time.period loop).toInt)
    (after : ∀ loop, q.val / (config.time.period loop).toInt =
      b.val / (config.time.period loop).toInt) :
    triggerInputAtTicks config running ticked p q = triggerInputAtTicks config running ticked a b := by
  have h (voice : Voice) : voiceTriggerInput config voice ticked
      ((voicePointsAt config p).get voice) ((voicePointsAt config q).get voice) =
      voiceTriggerInput config voice ticked
        ((voicePointsAt config a).get voice) ((voicePointsAt config b).get voice) := by
    simp only [voiceTriggerInput, (voicePointsAt_observables_eq_of_div config p a before voice).1, (voicePointsAt_observables_eq_of_div config q b after voice).1,
      (voicePointsAt_observables_eq_of_div config q b after voice).2]
  unfold triggerInputAtTicks triggerInputFromVoicePoints
  simp only [h]

def voiceInTrio (trio : Trio) (channel : Fin 3) : Voice :=
  have ht := trio.isLt
  have hc := channel.isLt
  let first := DSP.Codegen.Index.mulNat 3 trio.val (by omega)
  let voice := DSP.Codegen.Index.addNat first channel.val (by
    unfold first DSP.Codegen.Index.mulNat
    omega)
  ⟨voice, by unfold voice first DSP.Codegen.Index.addNat DSP.Codegen.Index.mulNat; omega⟩

/-- A trio's grid contains all crossings of its clock and of its voices' read loops. -/
def voiceCellWidth {R : Type} (config : NonagonConfig R) (trio : Trio) : PeriodTicks :=
  config.time.cellWidth fun loop =>
    let read := (List.finRange 3).any fun lane =>
      (config.harmonic.chooser (voiceInTrio trio lane)).lens.getLsb loop
    (config.arp.clock trio).any (fun clock => clock.val == loop.val) || read

theorem globalCellWidth_dvd_voiceCellWidth {R : Type} (config : NonagonConfig R) (trio : Trio) :
    config.time.globalCellWidth.val ∣ (voiceCellWidth config trio).val :=
  config.time.globalCellWidth_dvd_cellWidth _

def TriggerConfig.source (config : TriggerConfig) (voice : Voice) : Voice :=
  let trio := trioOf voice
  ((config.unisonMaster trio).map (voiceInTrio trio)).getD voice

def TriggerConfig.requests (config : TriggerConfig) (input : TriggerInput) (voice : Voice) : Bool :=
  let trio := trioOf voice
  let source := input.voice (config.source voice)
  (config.onPitchChange trio && source.pitchChanged) ||
    (config.onSubTrigger trio && source.subTrigger)

def routeRequest (config : TriggerConfig) (input : TriggerInput) (prior : Vector Bool 9)
    (voice : Voice) : Vector Bool 9 :=
  let trio := trioOf voice
  let interrupted := (List.finRange 9).any fun earlier =>
    let earlierTrio := trioOf earlier
    earlier.val < voice.val && (earlierTrio.val != trio.val || (config.unisonMaster trio).isNone) &&
      config.interrupts trio earlierTrio && prior[earlier] && !config.muted earlier
  prior.set voice (config.requests input voice && !interrupted)

/-- Route same-sample requests in voice order, preserving mute and transport for the caller. -/
def processTriggers (config : TriggerConfig) (input : TriggerInput) : TriggerOutput :=
  let requests := Fin.foldl 9 (routeRequest config input) (Vector.ofFn fun _ => false)
  ⟨requests.get, input.running, config.muted, config.source⟩

def TriggerOutput.fires (output : TriggerOutput) (voice : Voice) : Bool :=
  output.requested voice && output.canStart && !output.muted voice

/-- The two sides of one forward lattice crossing. -/
def tickedAtBoundary (time : TimeConfig) (tick : ClockTick arpHistory) (loop : Loop) : Bool :=
  let period := time.period loop
  DSP.Codegen.Index.floorMod tick.val period.toInt period.toInt_pos == 0

def forwardTriggerInputAt {R : Type} [SelectorMath R]
    (config : NonagonConfig R) (previous tick : ClockTick arpHistory) : TriggerInput :=
  triggerInputAtTicks config true (tickedAtBoundary config.time tick) previous tick

/-- Reconstruct the trigger decision at one boundary in forward musical order. -/
def forwardTriggersAt {R : Type} [SelectorMath R]
    (config : NonagonConfig R) (routing : TriggerConfig) (previous tick : ClockTick arpHistory) : TriggerOutput :=
  processTriggers routing (forwardTriggerInputAt config previous tick)

def forwardFiresAt {R : Type} [SelectorMath R]
    (config : NonagonConfig R) (routing : TriggerConfig) (voice : Voice) (tick : GlobalTick) : Bool :=
  (forwardTriggersAt config routing (ClockTick.forQuery (tick - 1)) (ClockTick.forQuery tick)).fires voice

end Nonagon
