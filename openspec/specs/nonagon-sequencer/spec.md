# Nonagon Sequencer Specification

## Purpose
The Nonagon combines the phasor timebase, the LameJuis pitch calculation, the index arp, and the AHD controls into a nine-voice polyphonic sequencer. It emits per-voice gates, volt-per-octave pitches, and timbre coefficients and records note events for MIDI and UI consumption.
## Requirements
### Requirement: Nine Voices in Three Trios
The system SHALL manage exactly 9 voices arranged in 3 trios — voices 0–2 (Water), 3–5 (Earth), and 6–8 (Fire) — where each trio shares a single LameJuis lane for its pitch logic.
Per-trio settings (clock select, reset select, co-mutes, section choice strategy, trigger modes, octave switches, unison master) apply to all three voices of the trio; per-voice settings (rhythm, range, mute) apply individually.

#### Scenario: Trio voices share one lane
- **WHEN** voice 4 needs a pitch
- **THEN** it reads channel 1 of LameJuis lane 1 (4 / 3 = trio 1, 4 mod 3 = channel 1)

### Requirement: Fixed Per-Sample Pipeline Order
The system SHALL advance Theory of Time first and record a start-of-loop marker on an unmodulated global crossing. It SHALL process clock changes with the current accepted grid and settings, compute gate levels and AHD controls every sample, and then publish its outputs and note events. A stopped timebase SHALL maintain accepted topology and periods while clearing phase, tick positions, gates, and crossings.

#### Scenario: Pipeline runs in order on a changing sample
- **WHEN** an engine sample is processed and at least one time loop's integer position changed on it
- **THEN** the timebase advances to that sample before any sequencer logic
- **AND** the resulting note and gate decisions feed that sample's AHD controls and output publication

#### Scenario: Stopped sample maintains timebase state
- **WHEN** the user transport is not running and no voice gate keeps the timebase alive
- **THEN** the timebase advance takes its not-running path
- **AND** the sequencer publishes closed gates and no trigger pulses

### Requirement: Change-Gated Sequencer Evaluation
While the user transport is running, the system SHALL evaluate new note and trigger decisions on timebase change events. While stopped, it SHALL refresh preview settings at host-frame boundaries and accept timebase changes without starting notes.

#### Scenario: Quiet sample preserves pitches
- **WHEN** the user transport is running and no time loop position changes, no topology edit is accepted, and no transport transition occurs on a sample
- **THEN** neither the index arp nor LameJuis is processed that sample
- **AND** every voice retains its held pitch and emits no trigger pulse

### Requirement: Whole-Cycle Tick Wiring to the Index Arp
The system SHALL use AnyTick(loop) to supply loop clock events and read flags for dimensions selected by each lane's lens. It SHALL also supply each LameJuis input with its gate value and a separate AnyTick(loop) flag so input configuration accepts modulated crossings independently of Boolean gate changes. For a selected trio clock that ticked, it SHALL sample the signed whole-cycle coordinate GetLoopCyclePosition(clockSelect, resetSelect). A tick SHALL remain observable when loop gate values repeat or self reset keeps the position at zero. With no clock selected (-1), clock position SHALL be zero and no clock event supplied; a read without a clock SHALL reset the arp coordinates. A tick from another loop SHALL leave the selected clock position unchanged.

#### Scenario: Clock tick samples the whole-cycle coordinate
- **WHEN** trio 2's selected clock loop ticks on a changing sample
- **THEN** its clock position is GetLoopCyclePosition(clockSelect[2], resetSelect[2])
- **AND** an unchanged loop gate does not suppress the clock

#### Scenario: Non-selected tick only updates matching reads
- **WHEN** only a loop other than trio 2's selected clock ticks
- **THEN** trio 2's clock position keeps its previous value
- **AND** voices of lanes that read the ticked dimension get their read flag set

#### Scenario: Self reset keeps the clock event
- **WHEN** the selected clock ticks with itself as reset
- **THEN** clock position is zero and a clock event is still supplied

#### Scenario: Rhythm edit does not clock the sequencer
- **WHEN** a gate, size, or reset edit occurs without a timebase crossing or other timebase change
- **THEN** the edit alone does not cause an arp clock or sequencer evaluation

### Requirement: Per-Voice Trigger Emission Rules
The system SHALL request a trigger for a voice when the timebase crosses an eligible boundary and the trio enables either the observed pitch change or the index arp's rhythmic sub-trigger. Requests SHALL follow the unison, interrupt, and mute rules.
When a trio's unison master is set, all three voices of the trio evaluate the master voice's pitch-changed and sub-trigger flags. When interrupt is enabled from trio A to trio B, a triggering, unmuted lower-index voice in trio B cancels the trigger of a higher-index voice in trio A on the same sample. Muted voices never start a note.

#### Scenario: Pitch-changed trigger
- **WHEN** trig-on-pitch-changed is enabled for a trio, a read loop or its arp clock ticks, and the selected pitch differs across that tick in the current accepted configuration
- **THEN** a trigger is requested for the corresponding voice

#### Scenario: Interrupt cancels a higher voice
- **WHEN** interrupt is enabled for voice i's trio against voice j's trio, j < i, and voice j triggers unmuted on the same sample
- **THEN** voice i's trigger is cancelled for that sample

#### Scenario: Muted voice does not sound
- **WHEN** a voice is muted and its trigger condition is met
- **THEN** the request starts no note and opens no audio gate
- **AND** a request that survived interrupt routing flashes the mute pad during the corresponding half-cell gate interval

#### Scenario: Unmuting during a flash
- **WHEN** a muted voice is unmuted while its mute pad is flashing
- **THEN** the flash alone opens no audio gate or AHD trigger

### Requirement: Output Gate Lifecycle
The system SHALL use a half-open gate interval from the note's boundary phase through the first half of its captured voice cell. On backward cell entry it SHALL evaluate the gate for the cell it entered. A voice that has an open note SHALL record a note-off when its gate goes low. The mute pad SHALL read its own pre-mute gate interval, evaluated before the per-voice mute, without changing the audio gate or triggering an envelope.

#### Scenario: Gate turns off and records note end
- **WHEN** voice 7 has an open note and its gate goes low
- **THEN** the note writer records a note-off for voice 7 at the current wrapped unmodulated global phase position
- **AND** the generated control gate for voice 7 becomes false

### Requirement: Pitch Output with Trio Octave Switches
The system SHALL compute each triggered voice's volt-per-octave output by taking the selected lane pitch (using the unison master's channel when set) and applying the trio octave switches: `output = pitch + octave[trio] + SpreadOffset(spread[trio], voiceInTrio)`.
Spread offsets are: Tight adds 0 to all voices; OneUp adds 1 octave to the third voice; TwoUp adds 1 octave to the second and third voices; Loose adds the voice's index within the trio (0, 1, 2 octaves).

#### Scenario: Loose spread staggers octaves
- **WHEN** a trio with octave 0 and spread Loose triggers all three voices on a pitch of 0.585 V/oct
- **THEN** the voices output 0.585, 1.585, and 2.585 V/oct respectively

### Requirement: Extra Timbre Distribution
The system SHALL latch three extra timbre values per voice at trigger time, taken from the selected section's per-accumulator coefficients (high count divided by total count, in [0, 1]; see lamejuis-sequencer), and hold them until the voice next triggers.
The latched values are emitted in `m_output.m_extraTimbre[voice][0..2]` and recorded with the note event.

#### Scenario: Timbres latch on trigger
- **WHEN** a voice triggers while its selected section has 2 of 4 operations high on an accumulator
- **THEN** the corresponding extra timbre output for that voice is 0.5
- **AND** the value persists unchanged until the voice's next trigger

### Requirement: Note Writer Recording
The system SHALL record note events through the NonagonNoteWriter: a note-on per trigger carrying the voice index, volt-per-octave pitch, start position (wrapped unmodulated global phase), and the three extra timbres; a note-off setting the event's end position; and a start-of-loop marker on an unmodulated global cycle-crossing event on the current sample.
A new note-on for a voice that still has an open note first closes the open note at the new start position. At the start-of-loop marker, voices with open notes are closed at position 1.0 and re-recorded starting at position 0, so events never span the loop boundary.

#### Scenario: Global boundary splits held notes
- **WHEN** the global loop crosses an unmodulated cycle boundary while voice 3 has an open note
- **THEN** the open note's end position is set to 1.0
- **AND** a new note-on with identical pitch and timbres is recorded at start position 0

### Requirement: Transport Run-Out and Reset
The system SHALL keep the phasor timebase running while the user transport is on or an audible voice gate remains high. It SHALL clear the AHD's rewind history when transport stops. On restart, the system SHALL close old notes, discard gate intervals and prior envelope state, and process the startup crossing from tick −1 to zero with one nominal forward sample of travel from phase zero. The first note follows the same trigger rules as any other crossing.

#### Scenario: Notes finish after stop
- **WHEN** the performer turns the transport off while a voice gate is high
- **THEN** the timebase keeps running until that gate deactivates
- **AND** once no audible gate is high the timebase stops and both audio and indicator gates close

#### Scenario: Not-running sample updates stopped timebase contract
- **WHEN** the performer leaves the transport stopped
- **THEN** the output gates and AHD rewind history are clear
- **AND** the timebase maintains accepted loop periods and topology while phases, positions, gates, and crossing flags remain cleared

#### Scenario: MIDI Start while a gate is winding down
- **WHEN** the first external clock after MIDI Start arrives while a previous gate is keeping the timebase running
- **THEN** the sequencer closes the old notes and processes the same tick-zero event as a start from a stopped clock
- **AND** the phase modulator starts at zero displacement and the AHD advances by one nominal sample if the new note triggers

### Requirement: External Clock Boundary
The Nonagon sequencer SHALL remain ignorant of MIDI realtime routing and clock synchronization internals. The surrounding SquiggleBoy integration SHALL convert visible realtime clock events into per-sample clock tick status, update the owned clock synchronizer, choose the effective Theory of Time tempo, and then provide normal Nonagon inputs before processing the sample.

#### Scenario: Clock signal stays outside Nonagon logic
- **WHEN** a MIDI clock event becomes visible on an audio sample
- **THEN** the SquiggleBoy integration updates its owned synchronizer before setting Nonagon inputs
- **AND** `TheNonagonInternal::Process` runs with normal timebase inputs and no direct MIDI clock dependency

### Requirement: Per-Sample Tick Status
The system SHALL clear the sample clock tick status after it has been consumed for the current sample, so a single MIDI clock event cannot be processed as multiple ticks on subsequent samples.

#### Scenario: Tick is consumed once
- **WHEN** one visible MIDI clock event is consumed on sample N
- **THEN** the synchronizer receives true for sample N
- **AND** it receives false on sample N + 1 unless another clock event is visible

### Requirement: Voice Cycle Ratios Use the Undoubled Clock and Read LCM
The system SHALL calculate each trio's positive signed 64-bit cycle ratio as the LCM of its selected clock loop cycle ratio and every read (non-co-muted) lens loop cycle ratio, starting at one when no clock is selected. The AHD controls SHALL publish the hold factor as the reciprocal of the voice cycle ratio. AHD SHALL capture the factor on trigger. The note gate SHALL close at 0.5 voice cycles.

#### Scenario: Clock and read ratios combine without doubling
- **WHEN** the voice clock cycle ratio is 3 and the only read loop cycle ratio is 4
- **THEN** the voice ratio is 12 and its hold factor is 1/12 global cycle
- **AND** the note gate closes after an absolute modulated global phase distance of 1/24

#### Scenario: No clock and no read dimensions
- **WHEN** no voice clock is selected and all lens dimensions are co-muted
- **THEN** the voice cycle ratio is 1

### Requirement: UI Pitch Queries Share Sequencer Math
The Nonagon SHALL publish timebase, harmonic, and index-arp UI state during its existing frame publication. A consumer SHALL be able to copy those inputs and evaluate a VoicePoint at a signed global lattice tick without advancing the live engine or invoking audio processing. The result SHALL retain the time point, arp choice value, and raw selected harmonic section and pitch. Evaluation SHALL reuse the timebase, arp, and harmonic chooser calculations rather than duplicate their formulas in a visualizer.
The preview SHALL assume a forward scan with fixed published settings. Its pitch is the raw LameJuis selection before unison routing and octave/spread, and SHALL NOT be presented as a complete emitted-note event: mute/trigger decisions, gate duration, and output latching are outside this query. The initial snapshot SHALL be taken only after valid periods and complete input publication are available. Published fields are individually atomic; this interface SHALL NOT promise one cross-component transactional generation. Snapshot and cache processing SHALL have a single consumer owner outside the audio thread.

#### Scenario: All voices retain their own choices
- **WHEN** a complete Nonagon configuration is published and copied
- **THEN** all nine voice queries use their own arp mapping and their trio's harmonic configuration
- **AND** on enabled steps they agree with live raw lane selections for the same frozen configuration

#### Scenario: A producer update leaves copied queries stable
- **WHEN** the producer publishes different harmonic coefficients during use of a snapshot
- **THEN** existing queries continue using the copied coefficients until the next consumer snapshot

### Requirement: Bounded UI Sequence Caches
The UI SHALL maintain one contiguous sequence cache per voice, containing one VoicePoint per integer global tick. PreProcess SHALL refresh changed snapshots and invalidate all voice caches together. It SHALL seed an empty or disjoint cache at the requested position before Process trims or extends it. Ranges SHALL be half-open, and touching ranges SHALL count as disjoint. Cache operations SHALL NOT read front or back from an empty sequence.
The desired range SHALL contain the current signed position and fit within 1024 points: prefer the containing global cycle plus one neighboring cycle on each side when three cycles fit; otherwise retain the whole containing cycle with balanced spare capacity when one cycle fits; otherwise center a 1024-tick window on the current position. The containing cycle SHALL use floor-based arithmetic for negative positions. Each Process call SHALL append at most 128 points at either end and SHALL run outside the audio thread. A global cycle is a display window, not a promise that arp motives or loop rhythms repeat after that window.

#### Scenario: Bounded incremental fill
- **WHEN** the global period is 2048 and a new cache is seeded at tick zero
- **THEN** the first Process adds 128 points before and after the seed
- **AND** four calls at that position fill the desired range [-512,512) without exceeding 1024 points
- **AND** voices not passed to Process retain only their seeded point

#### Scenario: Short windows fill immediately
- **WHEN** the global period is 32 and a new cache is seeded at tick zero
- **THEN** the first Process fills the desired range [-32,64)

#### Scenario: Touching windows reseed safely
- **WHEN** a populated cache is [-32,64) and the desired range becomes [64,160) for current tick 96
- **THEN** PreProcess reseeds the cache to include tick 96 before trimming
- **AND** the following Process does not access an empty deque

#### Scenario: Negative position belongs to the preceding cycle
- **WHEN** the current tick is -1 and the global period is 1024
- **THEN** the desired range is [-1024,0), containing the current tick

#### Scenario: Harmonic edits invalidate every voice
- **WHEN** a published coefficient, section, lens, or strategy differs from the consumer snapshot
- **THEN** PreProcess replaces the snapshot and reseeds every voice cache before further expansion
