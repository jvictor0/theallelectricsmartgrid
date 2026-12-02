## MODIFIED Requirements

### Requirement: Deep Vocoder Atom Tracking and V-Shaped Selection
The system SHALL run the Deep Vocoder (`DeepVocoder::Process`, called every engine sample from `SquiggleBoy::ProcessSample`) at the host rate: it decimates the source-mixer's vocoder send through an order-8 Butterworth `DownsamplerGeneric`, appends one sample per host frame to a rolling 4096-host-sample buffer, and extracts and tracks spectral atoms with the shared Lean-generated spectral model every 1024-host-sample hop. Atom frequencies stay in cycles per host sample; `TransformNote` divides them by `x_oversample` (`DeepVocoder::EngineOmega`) to compare with and return voice pitches in cycles per engine sample, and the UI state publishes pitch centers in cycles per host sample to match the atoms. When a sequencer voice triggers, `TransformNote` evaluates every current atom against a V-shaped magnitude threshold `gainThreshold * ratio^slope`, where ratio is the larger of (atomFreq/targetFreq) and (targetFreq/atomFreq), slope is `m_slopeUp` above the target and `m_slopeDown` below, and targetFreq is the voice's pitch center times its `m_pitchRatioPre`. Atoms below their threshold are ignored; among the rest, the atom with the highest score (magnitude / threshold) wins and the voice's frequency becomes the winning atom’s synthesis frequency times `m_pitchRatioPost`. Each of the nine voices carries independent `gainThreshold` (range 0.001-0.2), `slopeUp`/`slopeDown` (range 1/16-16), and pitch-ratio parameters.

#### Scenario: Strongest nearby atom wins
- **WHEN** a voice triggers with target frequency 440 Hz, slopeUp = 2, gainThreshold = 0.01, and atoms exist at 440 Hz (magnitude 0.05) and 880 Hz (magnitude 0.05)
- **THEN** the 440 Hz atom's threshold is 0.01 (ratio 1) giving score 5, while the 880 Hz atom's threshold is 0.01 × 2² = 0.04 giving score 1.25
- **AND** the voice's pitch snaps to the 440 Hz atom's exact synthesis frequency

#### Scenario: Asymmetric slopes prefer atoms below the target
- **WHEN** slopeUp = 3 and slopeDown = 1 for a voice targeting 440 Hz
- **THEN** an atom one octave below (ratio 2) needs magnitude above gainThreshold × 2, while an atom one octave above needs magnitude above gainThreshold × 8, biasing selection toward lower partials

#### Scenario: A held voice follows its atom across hops
- **WHEN** the tracker reorders a surviving atom or removes it at a subsequent hop
- **THEN** the associated voice follows the same surviving atom or clears the association if the atom was removed
