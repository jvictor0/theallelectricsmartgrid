# AHD Envelopes Specification

## Purpose

AHD shapes voice amplitude, modulation, and physical-model excitation. All three use the same signed phase integration, with per-voice state and independent knob settings.

## Requirements

### Requirement: Multichannel Envelope Control

The sequencer SHALL publish one generated control per trio. Forward trigger and release are lane masks. Signed modulated phase delta, positive unmodulated release delta, captured hold factor, and the signed offset from a crossed voice-cell boundary to the current sample are shared within a trio. The change packet SHALL identify the boundary phase, its direction, and the lanes that start a note on that edge.

Each active envelope SHALL read its own lane after the Deep Vocoder applies its forward-trigger veto. The envelope SHALL report an effective forward trigger through `m_triggered`, a cell crossing through `m_voiceCellCrossed`, and outer-state transitions through `m_changed`.

#### Scenario: Sibling envelopes share lane events

- **WHEN** one voice is triggered and another is released in the same group
- **THEN** the amp, modulation, and physical-model AHDs each consume the event for their lane independently

### Requirement: Signed Phase Integration

AHD SHALL integrate signed delta in global cycles. A new ordinary trigger SHALL capture `holdFactor` and start attack from the current raw level on the receiving sample. Attack SHALL add `deltaPhase * attackIncrement` up to level 1. Hold SHALL accumulate `deltaPhase / (holdLoops * holdFactor)` as a fractional position while output remains 1. Decay SHALL subtract `deltaPhase * decayIncrement` from the level down to 0. A step crossing a stage boundary SHALL carry its remaining travel forward or backward. A zero-length hold SHALL be skipped on the next nonzero step. Ordinary reverse attack SHALL clamp at the trigger's starting level.

Held progress SHALL use the width captured on forward trigger or restored from the recorded observation. The hold knob SHALL map through a zeroed exponential curve to 0–16 voice cells. Live timing changes SHALL preserve stage position and affect subsequent phase travel.

#### Scenario: Topology edit during a hold

- **WHEN** a voice triggers with a hold factor of 1/4, then the current voice cell width changes to 1/8
- **THEN** the active hold continues at the width of 1/4
- **AND** a new trigger captures 1/8

#### Scenario: Hold edit during a decay

- **WHEN** the hold setting changes during decay
- **THEN** the decay stage and its current position are preserved

### Requirement: Startup Increment Calibration

The input setter SHALL calibrate the exponential attack and decay ranges at construction. The increment for a duration SHALL be four seconds divided by that duration, measured in level per global cycle. Amp and modulation SHALL offer attack from 1 ms to 2.5 s and decay from 10 ms to 10 s. Physical modeling SHALL offer attack from 100 µs to 2.5 s and decay from 500 µs to 2.5 s.

#### Scenario: Ramp times at the reference tempo

- **WHEN** global phase advances one cycle per four seconds at a constant rate
- **THEN** a full-scale attack or decay lasts the duration selected by its knob
- **AND** doubling the phase rate halves the elapsed time needed to traverse the same phase interval

### Requirement: Idle Accumulation and Reverse Trigger

At decay completion, AHD SHALL go Idle at zero level and retain any phase overshoot in an idle accumulator. An armed idle envelope SHALL add subsequent signed deltas. When the accumulator becomes negative it SHALL resume from the end of decay, applying the negative remainder with current rates.

Each envelope SHALL record its stage immediately before every observed forward voice-cell crossing. Each record carries its global phase, captured hold factor, attack start level, and the phase anchor needed to resume a plateau. A backward crossing SHALL discard later records. A reverse trigger SHALL restore the newest surviving record and apply the remaining phase delta. Without a surviving record, the envelope continues its signed integration.

Attack and decay SHALL resume from the current level. Idle and hold SHALL resume at zero and one respectively, using the saved phase anchor. If the current level has yet to reach the plateau, the envelope SHALL integrate reverse attack toward idle or reverse decay toward hold. It SHALL restore plateau progress at the phase where it reaches that level. Forward travel during recovery SHALL use the ordinary stage integrator.

Observed grid changes and mute changes SHALL preserve history. When a running envelope receives a transport stop or start, it SHALL clear history. Physical Modeling processes its envelope only while selected and may resume the history it last observed when it is selected again.

#### Scenario: Reverse trigger restores the prior stage

- **WHEN** a backward crossing carries a reverse trigger and the newest surviving record is a decay
- **THEN** the envelope resumes decay from the current level and applies the remainder of the sample's signed phase delta

#### Scenario: Reverse trigger restores a plateau after a live timing edit

- **WHEN** a reverse trigger restores idle while the current level is above zero
- **THEN** the envelope reverses attack to zero, restores idle progress using the recorded phase anchor, and applies any remaining travel

### Requirement: Release Ramp on Interruption

Explicit release SHALL disarm idle tracking. A non-Idle envelope SHALL ramp down from its current raw output by `decayIncrement * releaseDelta * releaseFactor` each call and become Idle at zero. The accumulator SHALL use double precision. The positive release delta SHALL follow the unmodulated clock even while transport is stopped. The release factor SHALL default to one engine sample per call and affect only explicit release.

#### Scenario: Release continues after Stop

- **WHEN** transport stops while an envelope is releasing
- **THEN** release continues at the basic clock rate
- **AND** the phase reset contributes no extra travel

### Requirement: Amplitude Scaling With Polarity
The system SHALL maintain both a raw output (`m_rawOutput`, the pure 0-1 envelope shape) and an amplitude-scaled output (`m_output`). With amplitude polarity true, `m_output = m_rawOutput * amplitude`; with polarity false (inverted), `m_output = (1 - amplitude) + m_rawOutput * amplitude`, so amplitude 0 yields a constant 1.0. The voice amp envelope uses polarity false (amplitude blends between drone and full envelope shaping) and the modulation envelope uses polarity true (see voice-architecture).

#### Scenario: Inverted polarity at zero amplitude
- **WHEN** an envelope has polarity false and amplitude 0.0
- **THEN** `m_output` is 1.0 regardless of the envelope stage while `m_rawOutput` still traces the attack-hold-decay shape

#### Scenario: Positive polarity scales the shape
- **WHEN** an envelope has polarity true and amplitude 0.5
- **THEN** `m_output` equals half of `m_rawOutput` at every point, peaking at 0.5 during hold

### Requirement: Two Envelope Instances Per Voice With Scope Output
Each voice SHALL host two AHD instances driven by the same Nonagon control timing, the main amp envelope (`m_ahd`) and the modulation envelope (`m_modulationAHD`) — with independent attack, hold, decay, and amplitude parameters set through separate `InputSetter`s. Their outputs SHALL be written as whole trio vectors on every engine sample to the per-voice scope channels `VoiceScopes::AmpEnvelope` and `VoiceScopes::ModulationEnvelope`, which store every engine sample at level zero and are accepted by the UI before painting. The trigger marks the start of a recording. A voice cell crossing while the envelope is Idle marks the end of an open recording.

#### Scenario: Independent shapes from shared timing
- **WHEN** a voice is triggered with the amp envelope set to a short decay and the modulation envelope set to a long decay
- **THEN** both envelopes enter attack on the same sample, the `AmpEnvelope` scope trace returns to zero first, and the `ModulationEnvelope` trace continues until its own decay completes

#### Scenario: Scope recording ends on an idle voice cell crossing
- **WHEN** voice i's amp envelope is triggered and later crosses a voice cell boundary while Idle with the recording open
- **THEN** the `VoiceScopes::AmpEnvelope` channel records a start mark at the trigger sample and an end mark at the voice cell crossing, in engine-sample coordinates
