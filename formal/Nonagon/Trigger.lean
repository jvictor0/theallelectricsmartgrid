import Nonagon.Melody

namespace Nonagon

structure VoiceTriggerInput where
  pitchChanged : Bool
  subTrigger : Bool
  deriving DecidableEq, Repr

structure TriggerInput where
  running : Bool
  voice : Voice → VoiceTriggerInput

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
def voiceTriggerInput {R : Type} [DecidableEq R] (config : NonagonConfig R) (voice : Voice)
    (ticked : Loop → Bool) (previous current : VoicePoint R) : VoiceTriggerInput :=
  let lens := (config.harmonic.chooser voice).lens
  let readTick := (List.finRange 6).any fun loop => lens.getLsb loop && ticked loop
  let clockTick := (clockSelect config.arp voice).any ticked
  { pitchChanged := (readTick || clockTick) && (previous.pitch.value != current.pitch.value)
    subTrigger := clockTick && (config.arp.settings voice).rhythm.gateAt current.time.clockPosition }

def triggerInputFromVoicePoints {R : Type} [DecidableEq R] (config : NonagonConfig R)
    (running : Bool) (ticked : Loop → Bool) (previous current : Voice → VoicePoint R) : TriggerInput :=
  let inputs := Vector.ofFn fun voice => voiceTriggerInput config voice ticked (previous voice) (current voice)
  ⟨running, inputs.get⟩

def triggerInputAtTicks {R : Type} [Field R] [LinearOrder R] [FloorRing R] (config : NonagonConfig R)
    (running : Bool) (ticked : Loop → Bool) (previous current : GlobalTick) : TriggerInput :=
  triggerInputFromVoicePoints config running ticked
    (fun voice => voicePoint config voice previous) (fun voice => voicePoint config voice current)

def voiceInTrio (trio : Trio) (channel : Fin 3) : Voice :=
  ⟨3 * trio.val + channel.val, by
    have ht := trio.isLt
    have hc := channel.isLt
    omega⟩

/-- A trio's grid contains all crossings of its clock and of its voices' read loops. -/
def voiceCellWidth {R : Type} (config : NonagonConfig R) (trio : Trio) : PeriodTicks :=
  config.time.cellWidth fun loop =>
    let read := (List.finRange 3).any fun lane =>
      (config.harmonic.chooser (voiceInTrio trio lane)).lens.getLsb loop
    config.arp.clock trio == some loop || read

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
    earlier.val < voice.val && (earlierTrio != trio || (config.unisonMaster trio).isNone) &&
      config.interrupts trio earlierTrio && prior[earlier] && !config.muted earlier
  prior.set voice (config.requests input voice && !interrupted)

/-- Route same-sample requests in voice order, preserving mute and transport for the caller. -/
def processTriggers (config : TriggerConfig) (input : TriggerInput) : TriggerOutput :=
  let requests := (List.finRange 9).foldl (routeRequest config input) (Vector.replicate 9 false)
  ⟨requests.get, input.running, config.muted, config.source⟩

def TriggerOutput.fires (output : TriggerOutput) (voice : Voice) : Bool :=
  output.requested voice && output.canStart && !output.muted voice

/-- The two sides of one forward lattice crossing. -/
def forwardTriggerInputAt {R : Type} [Field R] [LinearOrder R] [FloorRing R]
    (config : NonagonConfig R) (tick : GlobalTick) : TriggerInput :=
  triggerInputAtTicks config true (fun loop => tick % ((config.time.period loop).val : Int) == 0)
    (tick - 1) tick

/-- Reconstruct the trigger decision at one boundary in forward musical order. -/
def forwardTriggersAt {R : Type} [Field R] [LinearOrder R] [FloorRing R]
    (config : NonagonConfig R) (routing : TriggerConfig) (tick : GlobalTick) : TriggerOutput :=
  processTriggers routing (forwardTriggerInputAt config tick)

def forwardFiresAt {R : Type} [Field R] [LinearOrder R] [FloorRing R]
    (config : NonagonConfig R) (routing : TriggerConfig) (voice : Voice) (tick : GlobalTick) : Bool :=
  (forwardTriggersAt config routing tick).fires voice

end Nonagon
