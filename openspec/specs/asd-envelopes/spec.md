# ASD Envelopes Specification

## Purpose
ASD (Attack-Sustain-Decay) envelopes provide persistent gate-driven ramps for voice muting. They integrate phase deltas and preserve their current value across gate changes and transport transitions.

## Requirements

### Requirement: Gate-Driven ASD Integration
The system SHALL provide an ASD envelope whose control contains a persistent gate instead of a trigger. Its value SHALL start at zero. Each call with gate high SHALL set value to `min(1, value + abs(dt) * attackIncrement)`; each call with gate low SHALL set value to `max(0, value - abs(dt) * decayIncrement)`. It SHALL retain double-precision accumulation and render a float output. It SHALL have no amplitude or sustain-level parameter. Changing the gate or rates SHALL preserve the current value before applying that call's step. A generic wrapper SHALL process independent voice lanes.

#### Scenario: Gate changes during a ramp
- **WHEN** attack has reached 0.25 and the gate becomes low
- **THEN** decay starts from 0.25 using the decay increment without resetting value
- **AND** a later high gate attacks from the then-current value and remains high without event resubmission

#### Scenario: Reverse motion cannot reverse the ramp
- **WHEN** the ToT delta changes sign with unchanged magnitude
- **THEN** a high gate continues raising value and a low gate continues lowering it at the same rate
- **AND** zero delta leaves value unchanged and a large delta clamps exactly to the selected endpoint

### Requirement: ASD Theory of Time Units
The ASD input SHALL receive the signed modulated global phase delta while Theory of Time is running and the positive unmodulated release delta while stopped. ASD SHALL integrate the magnitude of that delta. Transport resets SHALL contribute no extra phase travel.

#### Scenario: Stopped decay follows tempo
- **WHEN** ToT stops while ASD value is nonzero and the gate is low
- **THEN** ASD continues toward zero using the basic clock and retains its value across the phase reset apart from the current sample's decay step
- **AND** doubling tempo doubles subsequent decay speed
