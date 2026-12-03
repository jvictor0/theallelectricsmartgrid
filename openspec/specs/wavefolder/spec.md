# Wavefolder Specification

## Purpose
Defines the reusable engine-rate, lane-generic wavefolder: similarity-ordered tanh/sine cubic shaping, continuous morphing, fundamental compensation, and persistent per-lane DC removal. Sub oscillator integration is specified in source-machine-oscillators.

## Requirements

### Requirement: Generic morphing wavefolder
The processor SHALL process one engine sample for any supported lane count, with independent normalized Drive and Shape per lane. Physical gain is `0.125 * 64^Drive`. For `t=tanh(gain*input)` and `s=sin(gain*input)`, Shape SHALL linearly crossfade adjacent, equally spaced landmarks in this order: `t`, `t-t^3`, `t-t^2*s`, `t-t*s^2`, `t-s^3`, `s-s^3`, `s`. The sine and tanh SHALL each be evaluated once for the driven audio vector and reused by the polynomial landmarks. The processor SHALL use the sine table directly without a zero-input override and SHALL allocate no memory during processing.

#### Scenario: Endpoints and intermediate morphs
- **WHEN** Shape selects a landmark or a position between adjacent landmarks
- **THEN** the pre-DC result matches that landmark or their linear interpolation with the configured level compensation
- **AND** crossing each landmark remains continuous

#### Scenario: Independent lanes
- **WHEN** different lanes receive different gains, shapes, and input streams
- **THEN** each lane matches an independent mono processor

### Requirement: Fundamental compensation and DC removal
The wavefolder SHALL apply `x + (y - b*x)` to the raw Shape morph `y` and input `x`, where `b` is the signed fundamental coefficient of the morph for a unit sine. The processor SHALL share one startup-prepared table of the seven coefficients at 257 uniformly spaced normalized Drive positions, use piecewise linear interpolation, and blend coefficients with the same Shape weight as the raw samples. A single 5 Hz one-pole high-pass per lane SHALL follow this correction, at the engine rate, retaining state across gain and shape changes. All outputs SHALL remain finite over the supported full-scale input and Sub drive ranges.

#### Scenario: Raw fundamental changes polarity
- **WHEN** a unit sine drives a shape whose raw fundamental is zero or negative
- **THEN** the corrected output before DC removal retains a positive fundamental near unity
- **AND** the raw higher harmonics remain in the corrected waveform

#### Scenario: Low drive retains the fundamental
- **WHEN** a steady sine is processed at any landmark with gain 0.125
- **THEN** the fundamental contains at least 99 percent of the measured odd-harmonic energy
- **AND** the settled output has negligible DC and even-harmonic energy

#### Scenario: Silent modulation and settling
- **WHEN** input is zero and filter state is settled while Gain and Shape change
- **THEN** output remains zero within floating-point precision
- **AND** previous signal history decays according to the 5 Hz pole instead of being reset by controls

#### Scenario: Fold endpoint crosses zero
- **WHEN** a gain makes a folding function zero at full input
- **THEN** compensation and output remain finite and interior signal content is preserved
