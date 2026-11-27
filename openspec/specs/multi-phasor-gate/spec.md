# Multi-Phasor Gate Specification

## Purpose
The Multi-Phasor Gate (`MultiPhasorGateInternal` in `private/src/MultiPhasorGate.hpp`) converts per-voice trigger requests from the sequencer into per-voice trigger and gate signals by tracking absolute modulated global phase from the phasor-timebase. Its trigger logic (`NonagonTrigLogic`) combines LameJuis pitch-changed triggers, index-arp sub-triggers, mutes, trio interrupt rules, and unison mastering into trigger requests; the gate stage then times note starts and gate-offs against each voice's normalized phase and publishes envelope timing to the AHD envelopes via `AHDControl` (see ahd-envelopes). The nonagon-sequencer supplies the inputs on each engine sample while the timebase runs.

## Requirements

### Requirement: Per-Voice Trigger Emission
The system SHALL emit a per-voice trigger by setting its lane’s trigger flag to `m_trigs[i] && m_newTrigCanStart[i] && !m_mute[i]` each time `Process` runs, and SHALL clear the voice’s release flag on the sample a trigger is emitted. The emitted trigger is the single "start a note" signal consumed downstream: the sequencer latches pitch and records a note event from it, and the DSP voices start their AHD envelopes from it.

#### Scenario: Trigger accepted for an unmuted voice
- **WHEN** `m_trigs[i]` is true, `m_newTrigCanStart[i]` is true, and `m_mute[i]` is false for voice i
- **THEN** the voice’s trigger flag is true for that sample and the voice’s release flag is set false
- **AND** `m_gate[i]` becomes true and new bounds capture the current global phase and voice cycle ratio

#### Scenario: Muted voice still tracks phase but emits no trigger
- **WHEN** `m_trigs[i]` and `m_newTrigCanStart[i]` are true but `m_mute[i]` is true
- **THEN** the voice’s trigger flag is false and `m_gate[i]` stays false
- **AND** `m_preGate[i]` is set true and `m_bounds[i].Set(globalPhase, m_trioCycleRatio[group])` still records the gate start, so phase tracking continues while muted

### Requirement: Trigger Source Selection Per Trio
The trigger logic SHALL request a trigger for voice i (`m_trigs[i]`) when the voice's trio is configured to fire on pitch-changed and the voice's LameJuis pitch-changed flag is set, or when the trio is configured to fire on sub-trigger and the voice's index-arp sub-trigger flag is set. Defaults are `m_trigOnPitchChanged = true` and `m_trigOnSubTrigger = false` per trio. The pitch-changed flag is set only when the phasor-timebase reports a change on the current sample and the LameJuis lane raised its trigger; the sub-trigger flag requires the index arp's `m_triggered` plus the same change condition (see nonagon-sequencer).

#### Scenario: Default configuration fires on pitch change only
- **WHEN** a trio uses default trigger configuration and voice i's LameJuis pitch-changed flag is true while its sub-trigger flag is also true
- **THEN** `m_trigs[i]` is true because pitch-changed firing is enabled
- **AND** disabling `m_trigOnPitchChanged` for that trio with `m_trigOnSubTrigger` still false yields `m_trigs[i]` false even though the sub-trigger flag is set

#### Scenario: Sub-trigger mode fires from the index arp
- **WHEN** a trio has `m_trigOnSubTrigger = true` and voice i's index arp triggered on a sample with a Theory of Time change
- **THEN** `m_trigs[i]` is true even if the LameJuis pitch did not change

### Requirement: New-Trigger Permission and Early Mute
The trigger logic SHALL allow a new trigger to start (`m_newTrigCanStart[i]`) only when the transport is running and the checked voice is not early-muted, and SHALL clear `m_trigs[i]` when the checked voice is early-muted. `m_earlyMuted` is reserved for future mute logic and is currently always set false by the sequencer.

#### Scenario: Transport stopped blocks new notes
- **WHEN** `m_running` is false and voice i's trigger source fires
- **THEN** `m_newTrigCanStart[i]` is false and the voice’s trigger flag stays false
- **AND** a voice whose gate is already tracking phase reaches gate-off and receives a release request because `m_newTrigCanStart[i]` is false at the half-period point

### Requirement: Trio Interrupt Rules
The trigger logic SHALL cancel voice i's trigger request when, for any lower-index voice j with `m_interrupt[trio(i)][trio(j)]` enabled, voice j has a trigger request this sample and is not muted. Voices within the same trio SHALL be exempt from interrupting each other while that trio has a unison master assigned.

#### Scenario: Lower-index voice cancels higher-index voice across trios
- **WHEN** `m_interrupt[1][0]` is true, voice 1 (trio 0) has `m_trigs[1]` true and `m_mute[1]` false, and voice 4 (trio 1) also has a trigger request this sample
- **THEN** `m_trigs[4]` is forced false and voice 4 emits no trigger
- **AND** voice 1's own trigger request is unaffected

#### Scenario: Unison trio members do not interrupt each other
- **WHEN** trio 0 has `m_unisonMaster[0] = 0`, self-interrupt `m_interrupt[0][0]` is enabled, and voices 0 and 1 both carry the master's trigger request
- **THEN** voice 1's trigger is not cancelled by voice 0, because same-trio interrupts are skipped while a unison master is set

### Requirement: Unison Master Per Trio
The trigger logic SHALL, when `m_unisonMaster[trioId]` is not -1, evaluate every voice in that trio against the master voice's trigger sources (pitch-changed, sub-trigger, early-mute) instead of its own, while each voice keeps its own independent `m_mute[i]`. When `m_unisonMaster[trioId]` is -1 each voice uses its own sources. The sequencer also reads pitch from the master voice for all trio members when emitting notes.

#### Scenario: All trio voices trigger from the master
- **WHEN** `m_unisonMaster[0] = 2` and only voice 2's pitch-changed flag is set
- **THEN** `m_trigs[0]`, `m_trigs[1]`, and `m_trigs[2]` are all true
- **AND** if `m_mute[1]` is true, voice 1 emits no trigger while voices 0 and 2 do

### Requirement: Gate Duration of Half a Voice Period
The system SHALL turn a voice's gate off when absolute distance from the trigger origin reaches 0.5 in the voice's normalized phase, retaining the intentional half-voice-cycle note duration independently of whole-cycle timebase rhythms. On gate start, `PhasorBounds::Set` records the current absolute modulated global phase and the trio cycle ratio. On each sample, `PhasorBounds::Process` returns the absolute modulated global phase distance from the captured origin multiplied by the captured voice cycle ratio (`abs(globalPhase - startGlobalPhase) * capturedVoiceRatio`). When that normalized phase reaches or exceeds 0.5, `m_gate[i]` and `m_preGate[i]` are cleared. If `!m_newTrigCanStart[i] || m_mute[i]`, the system also sets the voice’s release flag and stops tracking (`m_set[i] = false`).

#### Scenario: Gate goes low at half period
- **WHEN** voice i with a trio cycle ratio of 4 is triggered and the absolute modulated global phase then advances by 0.125 of the global loop
- **THEN** the normalized phase reaches 0.5 (0.125 × 4) and `m_gate[i]` transitions from true to false
- **AND** while the transport is still running and the voice unmuted, the voice’s release flag remains false so the AHD envelope continues through its hold/decay shape

#### Scenario: Active gate retains its trigger-time ratio
- **WHEN** topology changes the requested voice ratio after gate start
- **THEN** the active gate continues using its captured ratio until a new gate trigger

### Requirement: Envelope Timing Published Through AHDControl
The system SHALL publish one `AHDControl<3>` per trio, with per-voice trigger and release flags. The shared step values SHALL be the signed modulated global phase delta and the positive unmodulated release delta. The gate SHALL also publish voice cell crossings and the hold factor. On trigger, the hold factor SHALL equal the reciprocal of the undoubled LCM of the selected clock and all read lens loop cycle ratios, starting at one when no clock is selected.

#### Scenario: Capture voice cell width
- **WHEN** the trio ratio is 8 on a trigger
- **THEN** the gate supplies a hold factor of 1/8 global cycle and AHD captures it
- **AND** later topology edits leave the active envelope’s captured width in place

### Requirement: Gate Signal Scope Limited to Note-Off and Display
The system SHALL drive DSP envelopes exclusively from `AHDControl` (trigger/release events and trigger-time timing configuration); `m_gate[i]` SHALL be used only for note-off bookkeeping and UI display. When `m_gate[i]` is false and no trigger is emitted, the sequencer clears its output gate and records the note end; the UI gate display is fed via `SetGate(i, m_gate[i])`. The aggregate `m_anyGate` SHALL be true whenever any voice's gate is high, and it holds the phasor-timebase running while a note sounds.

#### Scenario: Note end recorded on gate-off
- **WHEN** `m_gate[i]` transitions to false and the voice’s trigger flag is false while the sequencer output gate for voice i is still true
- **THEN** the sequencer records a note-end event at the current wrapped unmodulated global phase position and clears `m_output.m_gate[i]`
- **AND** the AHD envelope is unaffected by the gate-off itself, continuing under `AHDControl` until release or decay completes

#### Scenario: Any held gate keeps the clock running
- **WHEN** the transport stop is requested while at least one voice still has `m_gate[i]` true
- **THEN** `m_anyGate` is true and the phasor-timebase keeps running until all gates have gone low
