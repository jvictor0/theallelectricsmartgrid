# Phase Vocoder Specification

## Purpose
The phase vocoder (`Resynthesizer` in `private/src/Resynthesis.hpp`, driven by `GrainManager`/`QuadGrainManager` in `private/src/DelayLine.hpp`) is a grain-based spectral resynthesis engine that decouples perceived pitch from playback rate. The quad-delay reads its delay lines through a warped-time read head; without correction, variable read speed would shift pitch. The phase vocoder analyzes overlapping Hann-windowed grains, measures per-bin instantaneous frequency from inter-frame phase deviation, builds PVDR leader/follower phase relationships (after the "phase vocoder done right" principle) so partial groups stay coherent, and synthesizes each grain through three unison oscillators with optional rational pitch shift and per-partial magnitude slew. This capability also covers the Deep Vocoder (`private/src/DeepVocoder.hpp`), a spectral quantizer integrated into `SquiggleBoy` that snaps sequencer note pitches to prominent spectral atoms of an external audio input and gates triggers when no atom qualifies.
## Requirements
### Requirement: Grain Launch and Dual-Frame Analysis
The system SHALL launch a new analysis/synthesis grain every analysis hop of H = N/4 host samples, where N = 4096 is the grain size (`Resynthesizer::x_bits = 12`, `x_hopDenom = 4`, so H = 1024 host samples, ~21.3 ms). `GrainManager::Process` runs every engine sample, so the launch interval is `Resynthesizer::GetSynthesisHopSamples()` = H * `x_oversample` engine samples. Each launch captures two Hann-windowed frames of host-rate audio. The mapped read position anchors the current frame, and the previous frame lies H host samples earlier (`GrainManager::StartGrain`). The previous frame primes `m_prevAnalysisPhase`/`m_prevAnalysisMagnitudes`; the current frame is DFT-transformed for analysis. The synthesized spectrum SHALL be inverse-transformed into an N * `x_oversample`-sample engine-rate `SynthesisFrame` covering the same 85.333 ms, Hann-windowed (`Resynthesizer::Synthesize`), and overlap-added into one preallocated `OLAGeneric` ring read once per engine sample and divided by 1.5, giving 75% overlap-add reconstruction. Quad Delay SHALL use a 6-hop ring with one synthesis hop of nominal output latency and per-channel cubic-interpolated PM reads; sample playback SHALL retain its existing output timing and storage. Frame sizes and launch cadence SHALL remain unchanged.

#### Scenario: Grains overlap at 75%
- **WHEN** the quad delay runs steadily
- **THEN** `GrainManager::Process` launches one grain every 1024 * `x_oversample` engine samples (`Resynthesizer::GetSynthesisHopSamples()`)
- **AND** at any instant four overlapping 85.333 ms Hann-windowed frames sum into the delay output

#### Scenario: Analysis frames are separated by exactly one hop
- **WHEN** a grain launches with a resolved frame start `startTime`
- **THEN** the current analysis frame reads samples `startTime .. startTime + 4095` and the previous frame reads `startTime - 1024 .. startTime + 3071`, both multiplied by `Math4096::Hann`
- **AND** sample banks use the mapped read position as the current frame's first sample, while Quad Delay uses the mapped read position bounded by the recorded frontier as its exclusive right edge

### Requirement: Instantaneous Frequency from Phase Deviation
The system SHALL compute a per-bin instantaneous frequency `m_omegaInstantaneous[bin]` (cycles per host sample) by subtracting the expected phase advance `omegaBin * H` from the measured inter-frame phase difference, wrapping the residual to the principal argument in (-0.5, 0.5], and adding the correction back: `omega = omegaBin + PrincArg(deltaPhi - omegaBin * H) / H` (`Resynthesizer::SetAnalysisOmega`). This is what keeps pitch stable when the read head moves at non-unity speed.

#### Scenario: Bin-centered sinusoid measures its own frequency
- **WHEN** the analyzed signal is a stationary sinusoid exactly at bin k's center frequency k/4096
- **THEN** the measured phase advance equals the expected advance, the principal-argument residual is 0, and `m_omegaInstantaneous[k]` equals k/4096

#### Scenario: Off-center energy is corrected
- **WHEN** a sinusoid lies between bins so that bin k's phase advances more per hop than `OmegaBin(k) * H` predicts
- **THEN** `m_omegaInstantaneous[k]` is raised above k/4096 by the wrapped phase residual divided by H, so synthesis reproduces the true frequency rather than the bin center

### Requirement: PVDR Leader/Follower Relationship Build
The system SHALL build a PVDR (phase relationship tracker) for each grain (`PVDR.Storage.analyzeWith` in the Lean frame). Bins are drained from a magnitude-ordered priority queue so high-energy bins are processed first. A bin popped on its previous-frame magnitude becomes a leader (`m_parent == m_bin`) with phase delta `m_omegaInstantaneous[bin] * H`; its immediate neighbors (bin ± 1) that are not yet computed attach as followers, storing the analysis-phase difference to their parent as `m_delta`. The traversal flattens ancestry when attaching followers so each one references a root leader with an accumulated delta. Each channel SHALL maintain a persistent Low/Triggered/High Schmitt state per bin. The reference maximum SHALL be the largest magnitude across that channel's current and reference analysis frames. A Low bin SHALL become Triggered above `maxMagnitude * 10^(-60/20)`; Triggered SHALL become High on the next grain unless it falls Low. A bin SHALL become Low below `maxMagnitude * 10^(-72/20)`, or at exact silence, including when the reference maximum is zero. Threshold equality SHALL preserve Low or High state. High bins SHALL NOT retrigger merely because their magnitude rises. Low bins SHALL be marked small and given a uniformly random phase delta. There SHALL be no separate −160 dB cutoff.

#### Scenario: Strong fundamental leads its neighborhood
- **WHEN** a grain contains a strong component in bin 38 and weaker energy in bins 37 and 39
- **THEN** bin 38 becomes a leader with delta `m_omegaInstantaneous[38] * 1024`, and bins 37 and 39 become followers whose `m_parent` is 38 and whose deltas are their analysis-phase differences from bin 38

#### Scenario: Low bins are randomized
- **WHEN** a bin's Schmitt state is Low
- **THEN** its PVDR result is marked `m_small` with a random delta in [-0.5, 0.5), it is excluded from leader status (`PVDR::IsLeader` is false), and shifted synthesis layers skip it

#### Scenario: Hysteresis prevents repeated triggering
- **WHEN** a Low bin crosses above −60 dB relative to the reference maximum
- **THEN** it is Triggered for that grain and High on the next grain if it remains at or above −72 dB
- **AND** subsequent magnitude rises do not retrigger it until it has fallen Low and crossed above −60 dB again
- **AND** a High bin between −72 and −60 dB remains tracked while a Low bin in that band remains small

#### Scenario: Channel reset rearms phase acquisition
- **WHEN** the resynthesizer clears one channel
- **THEN** its PVDR graph is cleared and all its Schmitt states become Low without changing other channels
- **AND** a full resynthesizer clear rearms every channel
- **AND** ordinary per-grain graph clearing preserves Schmitt history

### Requirement: Synthesis Phase Fixup
The system SHALL update each oscillator's persistent per-bin synthesis phase once per grain from the PVDR results (`Oscillator::FixupPhases`). A Triggered leader SHALL set the synthesis phase exactly to that leader bin's current analysis phase, without adding an advance or scaling the reset by detune. On High grains, the leader's phase SHALL advance by its delta multiplied by the oscillator's detune factor. Low bins SHALL retain their random-increment handling. A follower's phase SHALL be set to its parent's new phase plus its stored delta, and the follower's `m_omegaInstantaneous` SHALL be overwritten with the parent's so the group shares one frequency. A follower's own Triggered state SHALL NOT independently reset its phase or its leader's phase.

#### Scenario: A returning leader reacquires analysis phase
- **WHEN** a leader emerges from Low into Triggered after a silence gap
- **THEN** all three oscillators set that leader's synthesis phase exactly to its current analysis phase, regardless of their previous phase values
- **AND** its followers inherit the leader's new phase through their existing analysis offsets
- **AND** the next High grain resumes ordinary detuned phase propagation

#### Scenario: Followers track leader phase across grains
- **WHEN** consecutive High grains keep bin 38 as leader of followers 37 and 39
- **THEN** each grain advances `m_synthesisPhase[38]` by `m_omegaInstantaneous[38] * 1024 * detune` and sets `m_synthesisPhase[37]` and `m_synthesisPhase[39]` relative to it, so the three-bin group reconstructs one phase-coherent partial with no drift between bins

### Requirement: Rational Pitch Shift with Dry/Shift Crossfade and Alias Guard
The system SHALL synthesize each oscillator as two shift layers (`Oscillator::x_numShifts = 2`): layer 0 always unshifted (Q(1,1)) and layer 1 at a rational musical ratio selected from a fixed table in `QuadDelayInputSetter` (octave down 1/2; fifth down 2/3; fourth down 3/4; minor third down 3/5; major third down 4/5; major third up 5/4; major sixth up 5/3; fourth up 4/3; fifth up 3/2; octave up 2/1). Layer gains crossfade with a fourth-power curve: `gainDry = 1 - fade^4`, `gainShifted = fade^4`. For a shifted layer, each leader's target bin is `BinOmega(omegaInstantaneous * shift)` with phase `synthesisPhase * shift`; followers keep their bin offset from the parent (`targetParent - parent + bin`) and phase delta. A target bin is skipped when it falls outside (0, 2048) or when `WillAlias` holds, i.e. the shifted parent frequency differs from the target bin's center frequency by more than 0.5/H (~23.4 Hz at 48 kHz).

#### Scenario: Fade knob morphs dry to fifth-up
- **WHEN** the shift switch selects 3/2 and the shift-fade knob is 0.5
- **THEN** the dry layer is synthesized with gain 1 - 0.5^4 = 0.9375 and the shifted layer with gain 0.0625, so the spectrum is still dominated by the unshifted map
- **AND** at fade = 1.0 only the 3/2-shifted layer sounds, with every leader bin remapped to `BinOmega(omega * 1.5)` and harmonic followers preserving their PVDR offsets

#### Scenario: Aliasing shifted bins are rejected
- **WHEN** a leader's shifted frequency `omegaInstantaneous * shift` lands more than 0.5/1024 cycles-per-sample away from its target bin's center frequency, or the target bin index falls outside the spectrum
- **THEN** that bin contributes nothing to the shifted layer instead of writing an incoherent component

### Requirement: Three-Oscillator Unison Synthesis
The system SHALL synthesize each grain through exactly three oscillators (`x_numOscillators = 3`) with detune factors 1.0, `m_unisonDetune`, and `1/m_unisonDetune`, each holding independent synthesis phases. Gains are energy-normalized from the unison gain u: the center oscillator gets `sqrt(1 - 2u²/3)` and each side oscillator gets `u/sqrt(3)` (`Input::GetUnisonGainForOscillator`), keeping total energy constant as spread increases. `ResynthesizerGeneric::GetUnisonBase()` SHALL return a vector filled with 1.03 for channel counts other than four; for four channels it SHALL return `2^(C/1200)` with C = 40, 45, 50, and 55 cents in channel order. Quad Delay SHALL use these bases for its exponential unison detune mapping.

#### Scenario: Unison off leaves only the center voice
- **WHEN** `m_unisonGain` = 0
- **THEN** the center oscillator's gain is 1.0 and both detuned oscillators' gains are 0, so the grain is synthesized by the center voice alone

#### Scenario: Full unison weights all three voices equally
- **WHEN** `m_unisonGain` = 1
- **THEN** center gain is sqrt(1/3) ≈ 0.577 and each side gain is 1/sqrt(3) ≈ 0.577, so the three detuned copies carry equal energy and the summed energy matches the unison-off case

#### Scenario: Generic unison base remains available
- **WHEN** a mono or three-channel client requests its unison base
- **THEN** every channel receives 1.03

### Requirement: Per-Partial Magnitude Slew-Up
The system SHALL slew each bin's synthesis magnitude toward its analysis magnitude through a per-bin one-pole update (`m_synthesisMagnitudes[bin][channel]`); synthesis reads the slewed magnitude, not the raw analysis magnitude, so newly appearing partials bloom gradually rather than stepping in. The slew-up rate is set from `Input::m_slewUp` at every grain start (`SetSlewUp` in `Resynthesizer::Synthesize`), driven by the quad-delay's slew knob. Values below 0.05 select immediate attack; other settings map to a cutoff approaching 0.5 cycles per hop at the fast end and 0.25/1024 cycles per hop at the slow end.

#### Scenario: New partial blooms over several grains
- **WHEN** a partial absent from previous grains appears at full analysis magnitude and the slew-up knob is at its slowest setting
- **THEN** the partial's synthesized magnitude starts near zero and rises toward the analysis magnitude over multiple consecutive grains instead of appearing at full level in one grain

### Requirement: Packed Channels with Independent Phase State
The system SHALL use one `GrainManagerGeneric` per channel group: four channels for Quad Delay and three channels per sampler track. All channels SHALL launch together and share packed transforms and one overlap-add ring, while retaining their own read positions, spectra, PVDR relationships, oscillator phases and resynthesis controls. The generic manager SHALL apply any supplied host-sample offsets after mapping warped time into real time. Quad Delay SHALL supply zero offsets and SHALL have no internal LFO.

#### Scenario: Channel read heads select different audio
- **WHEN** the four delay read heads map to different recorded positions
- **THEN** their grains launch on the same engine sample but analyze each channel's own audio window and preserve independent synthesis phases

#### Scenario: Removing one sampler bank silences only that channel
- **WHEN** a sampler channel's bank is removed while other channels remain loaded
- **THEN** its queued overlap-add audio and persistent resynthesis state are cleared immediately
- **AND** the other channels continue on their existing grain schedule
- **AND** reattaching a bank cannot replay audio queued before removal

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

### Requirement: Deep Vocoder Trigger Cancellation and Bypass
The system SHALL clear a voice's forward trigger through `SetVoiceTrigger` before envelope playback when the Deep Vocoder is enabled and either no atoms exist or no atom meets its threshold, so the voice does not sound. When the global enable flag (`Input::m_enabled`, controlled by the source mixer) is false, `TransformNote` returns the unquantized pitch (`m_pitchCenter * m_pitchRatioPost`) and never cancels triggers. The per-voice outcome is observable through `DeepVocoder::UIState`: `m_usedOmega` holds the winning atom's frequency, or -1.0 when no atom is held, and the current atom set is published as a frequency/magnitude snapshot.

#### Scenario: Silent input gates the sequencer
- **WHEN** the vocoder is enabled and the analyzed input is silent so the spectral model holds no atoms
- **THEN** each affected lane's forward trigger is cleared and no note sounds
- **AND** the corresponding `UIState` voice entries report `m_usedOmega` = -1.0 and `m_atomMagnitude` = 0

#### Scenario: Disabling the vocoder restores normal triggering
- **WHEN** `m_enabled` is false
- **THEN** every trigger proceeds with the sequencer's own pitch times `m_pitchRatioPost`, regardless of the atom set, and the voice's tracked atom is cleared

### Requirement: Current Inputs at Deep Vocoder Note Triggers
TransformNote SHALL receive the current Deep Vocoder input and refresh the triggering voice's pitch center, threshold, slopes, and pre/post pitch ratios before selecting a pitch. It SHALL use the current enable flag immediately. FFT hops SHALL update the analyzed atom set and continuing voice tracking, but SHALL NOT delay new-note input changes. Bypass SHALL preserve the trigger and return the current pitch center times the current post ratio; enabled operation SHALL select from the latest available atoms and cancel a trigger when none qualifies.

#### Scenario: Pitch changes between FFT hops while bypassed
- **WHEN** a new note triggers with a changed pitch before another FFT hop and the vocoder is disabled
- **THEN** the output uses that note's current pitch and post ratio
- **AND** the preceding note's cached pitch is not reused

#### Scenario: Enabled selection uses current note parameters
- **WHEN** a note changes pitch, threshold, slopes, or pitch ratios between FFT hops
- **THEN** selection uses those current inputs against the existing atom set
- **AND** enable changes take effect on that trigger without waiting for analysis
