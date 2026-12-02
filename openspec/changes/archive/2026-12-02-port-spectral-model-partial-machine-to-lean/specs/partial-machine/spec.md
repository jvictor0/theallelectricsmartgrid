## ADDED Requirements

### Requirement: Generated Spectral Tracking and Synthesis
The Partial Machine SHALL compose the spectral tracker and renderer in a hop generated from Lean. The hop SHALL apply reduction feedback after deriving that hop's rendered magnitude. Exact ties in candidate ranking or assignment SHALL use deterministic ordering.

#### Scenario: Feedback changes the following pitch takeover
- **WHEN** two runs begin a hop with the same tracked magnitude and reduction and differ only in feedback
- **THEN** both runs render the same magnitude for that hop
- **AND** the next hop evaluates pitch takeover against the stored magnitude resulting from each run's feedback

## MODIFIED Requirements

### Requirement: Mono Summation and Hop-Based Spectral Analysis
The system SHALL sum each incoming engine-rate quad sample to mono (`QuadFloat::Sum`), decimate the sum through an order-8 Butterworth `DownsamplerGeneric`, and write one decimated sample per host frame into a 4096-host-sample circular analysis buffer. Every hop of H = 1024 host samples, the buffer is Hann-windowed (`Math4096::Hann`) and passed to the Lean-generated spectral hop. Extraction SHALL use log-domain parabolic interpolation for frequency and fit a complex coefficient against the Hann synthesis kernel for magnitude and frame-start phase. Each fitted partial SHALL be subtracted in place before the next coefficient fit. The production input setter SHALL configure a 256-partial budget (`InputSetter::x_numAtoms`): analysis peaks SHALL be capped by analysis magnitude before tracking, and the final tracked set SHALL be capped by synthesis magnitude. Extraction SHALL still examine the full spectrum, and peaks discarded by this budget SHALL NOT be restored to the residual.

#### Scenario: Quad send collapses to one analysis stream
- **WHEN** voices feed the Partial Machine send with different quad pan positions
- **THEN** analysis sees the arithmetic sum of all four channels as a single mono stream, with no retained input pan position

#### Scenario: Peak interpolation lands between bins
- **WHEN** a sinusoid lies between two DFT bins
- **THEN** the extracted atom's analysis frequency is the parabola-interpolated peak position (k + p)/4096 cycles per sample rather than a bin center, and its magnitude and phase come from the fitted complex Hann coefficient

#### Scenario: Dense input and lingering tails respect the matching budget
- **WHEN** a frame contains more than 256 eligible analysis peaks
- **THEN** only the 256 strongest analysis peaks enter matching
- **AND** after merging, births, and pruning, at most 256 synthesis atoms remain for the next frame
- **AND** the next assignment has at most 256 old atoms and 256 incoming peaks, even when previous partials are still decaying

### Requirement: Bell-Curve Reduction with Feedback
The system SHALL scale each atom's synthesis magnitude by a reduction factor (`SynthesisContext::GetReduction`): unity between the base frequency (`m_bwBaseFrequency`) and base × width (`m_bwWidth`), falling at -12 dB per octave below the base and -12 dB per octave above base × width. The reduction-feedback parameter (`m_reductionFeedback`) interpolates the atom's stored synthesis magnitude toward the reduced value (floored at the death magnitude 1e-5), so at high feedback repeated reduction progressively re-shapes the tracked atom itself rather than only its output.

#### Scenario: Skirts fall at -12 dB per octave
- **WHEN** the base frequency corresponds to 500 Hz, the width factor is 2, and volume is unity
- **THEN** atoms between 500 Hz and 1000 Hz pass at full magnitude, an atom at 250 Hz is reduced by 12 dB, and an atom at 2000 Hz is reduced by 12 dB

#### Scenario: Feedback erodes attenuated atoms
- **WHEN** reduction feedback is at maximum and an atom sits deep in the reduction skirt
- **THEN** each synthesis frame writes the reduced magnitude back into the atom's synthesis magnitude, so the atom decays toward the death floor and the next tracking hop uses the resulting magnitude. At zero feedback the stored magnitude is unaffected by reduction

### Requirement: Bipolar Pitch Shift
The system SHALL multiply each atom's synthesis frequency by `pitchShiftDepth^pitchShift` (`GetPitchShiftFactor`), where the pitch-shift control is mapped bipolar to [-1, +1] (knob value 2k - 1) and the depth parameter ranges exponentially from zero cents (1.0) to one octave (2.0). Full clockwise shifts every atom up by the depth interval, full counterclockwise shifts down by the same interval, and center applies no shift. Each emitted copy SHALL use frequency `synthesisOmega * detune * pitchShiftRatio` and phase `synthesisPhase * detune * pitchShiftRatio`. The stored phase accumulator SHALL continue to advance by the unshifted `H * synthesisOmega`.

#### Scenario: Octave depth sweeps two octaves of shift
- **WHEN** `PartialMachinePitchShiftDepth` is at maximum (factor 2.0)
- **THEN** the pitch-shift knob at maximum doubles every atom's frequency, at minimum halves it, and at center leaves frequencies unchanged (factor 2^0 = 1)

### Requirement: Ordered One-to-One Spectral Matching
The system SHALL compute the complete assignment of existing atoms to new analysis peaks before changing tracked frequencies or magnitudes. The generated matcher SHALL sort old atoms by their held target's analysis log2 frequency and sort analysis peaks by log2 frequency. Each old atom and each peak MAY participate in at most one match, and matches SHALL preserve frequency order without crossings. Synthesis magnitude, portamento, pitch shift, and unison SHALL NOT determine this order.

A pair SHALL be eligible only when `octaveDistance <= density` and `analysisMagnitude / synthesisMagnitude >= 0.001`. Here `octaveDistance = abs(peak.logAnalysisOmega - atom.logAnalysisOmega)` and density is evaluated at the old atom's stored parameter index. The score SHALL be `theta = analysisMagnitude * max(0, 1 - octaveDistance / density)`. Zero density SHALL permit only an exact-frequency match, scored at its full analysis magnitude.

The assignment SHALL maximize the sum of theta over all matches; only equal total scores SHALL prefer more matches. Zero-score pairs at an eligible window boundary MAY be matched by this tie-break. Reconstruction SHALL use the matcher's fixed member workspace and two score rows, with O(oldAtomCount * analysisPeakCount) time and O(x_maxAtoms) workspace, without an allocated matrix of all candidate pairs.

#### Scenario: Stationary partial identities survive changing magnitudes
- **WHEN** two existing partials have distinct analysis frequencies and the next frame contains those same frequencies with different magnitudes
- **AND** both exact-frequency continuations satisfy the gain threshold
- **THEN** the maximum-score assignment retains both continuations even if synthesis magnitudes are ordered differently
- **AND** portamento or unison cannot reverse the order used for matching

#### Scenario: Global score takes precedence over the number of matches
- **WHEN** a valid one-match assignment has higher total theta than every valid two-match assignment
- **THEN** the matcher chooses the one-match assignment
- **AND** the remaining atoms and peaks follow unmatched decay, domination, or birth rules

#### Scenario: Nearby continuation can beat a farther louder peak
- **WHEN** one old atom has two eligible analysis peaks and no competing old atoms
- **THEN** it chooses the peak with greater theta, which can be the closer but quieter peak

#### Scenario: Weak peak cannot reserve a match
- **WHEN** a peak's magnitude is less than 0.001 times an old atom's synthesis magnitude
- **THEN** that pair is excluded before the assignment is solved
- **AND** the peak remains available to another eligible atom or for birth

#### Scenario: Match results are complete and reusable
- **WHEN** spectral matching completes
- **THEN** the assignment identifies which peak, if any, matches each old atom independently of domination
- **AND** old atoms still retain their pre-match state until the caller applies the results
- **AND** the next hop computes its assignment from the current atom and peak sets

### Requirement: Five-Voice Unison Expansion
The system SHALL expand each atom into a center copy plus two symmetric detuned pairs. Pair p (1-2) uses interpolation `interp = min(1, (3 - p) × unison)`; each side voice gets gain `(4^interp - 1) / 3`, detune `1.06^(±interp)`, and azimuth offset `±interp / 2^(4-p)`. All five gains SHALL then be RMS-normalized so their squared gains sum to one. Correlation between overlapping copies can still change the resulting loudness.

#### Scenario: Unison at zero leaves one copy
- **WHEN** the unison parameter is 0
- **THEN** every pair's interpolation is 0, side gains are 0, and the atom synthesizes as a single copy at its own frequency and azimuth with gain 1 after normalization

#### Scenario: Raising unison staggers the pairs
- **WHEN** the unison parameter is 0.5
- **THEN** pair 1 reaches full interpolation (min(1, 2 × 0.5) = 1) with detunes 1.06 and 1/1.06 and azimuth offsets ±1/8, pair 2 is at interpolation 0.5, and the active copies' gains are scaled by the common RMS factor so the squared gains sum to one

### Requirement: Quad Panning and Overlap-Add Synthesis
The system SHALL place each unison copy in the quad field by converting azimuth and radius to coordinates `x = 0.5 + 0.5 × tanh(2 × radius × cos2pi(azimuth))` and `y = 0.5 + 0.5 × tanh(2 × radius × sin2pi(azimuth))` using the DSP tanh approximation and applying the shared quad pan mapping once per copy. Every copy is written into the four-lane `SynthesisDFT` (`DiscreteFourierTransformGeneric<float, 4, 12>`) as a windowed partial with one shared phase and frequency and a per-channel magnitude of copy magnitude times quad distribution; each atom's synthesis phase then advances by `H × synthesisOmega`. Each synthesis frame SHALL be inverse-transformed once into an engine-rate quad frame of 4096 * `x_oversample` samples, interpolating the 4096-point host-rate spectrum without changing its bins, and overlap-added by `OLAGeneric` (`private/src/OLA.hpp`) at 75% overlap into the continuous quad return, which is produced every engine sample. The OLA SHALL add no window or normalization; the partial writers supply the synthesis Hann. Each channel SHALL match an independent mono transform of that channel's components. `QuadComponentFrequencyResponse` SHALL use this same `Pan` mapping so the per-speaker overlay matches DSP placement.

#### Scenario: Radius zero reaches the center
- **WHEN** an atom's radius is 0
- **THEN** its pan coordinates are (0.5, 0.5) and the pan mapping distributes it equally toward all four speakers, while radius 1 at azimuth 0 sits on a tanh-shaped circle at `x = 0.5 + 0.5 × tanh(2)` rather than the field edge

#### Scenario: Continuous output between hops
- **WHEN** `PartialMachine::Process` is called on samples between analysis hops
- **THEN** it returns the next overlap-added quad sample from the OLA buffer without recomputing the spectral frame

### Requirement: Residual Spectral Analysis
The system SHALL compute an analysis residual on each Partial Machine analysis hop after extracting input atoms. Each analysis peak SHALL store the frame-start phase of its fitted complex Hann coefficient and an analysis magnitude equal to half that coefficient's magnitude (A/4 for an isolated cosine of amplitude A). Extraction SHALL subtract each fitted complex Hann component in place at its estimated frequency. The remaining DFT magnitude at component `k` SHALL be the analysis residual input for envelope bucket `k`.

#### Scenario: Pure tracked partial leaves low residual
- **WHEN** the analysis frame contains a single sinusoid that is extracted as an atom
- **THEN** residual analysis stores that atom's analysis phase and writes the atom back into the DFT at opposite phase
- **AND** the residual bucket magnitudes near the atom frequency are lower than the original DFT magnitudes at those bucket frequencies

#### Scenario: Broadband energy remains after atom cancellation
- **WHEN** the analysis frame contains a sinusoid plus broadband noise
- **THEN** residual analysis cancels the extracted sinusoid from the DFT
- **AND** residual bucket magnitudes still report the remaining broadband energy component-by-component

### Requirement: Residual Model Bucket Smoothing
The spectral model SHALL store an envelope magnitude for each of the 2048 DFT buckets and reuse precomputed bucket log frequencies for parameter indexing. Each hop SHALL fold the analysis residual magnitude into the stored envelope using the attack or decay parameter at that bucket’s mapped index. Synthesis SHALL read the smoothed envelope at the corresponding DFT bucket index.

#### Scenario: Residual attack follows frequency-dependent lane
- **WHEN** a residual bucket receives a larger analysis residual magnitude than its stored magnitude
- **THEN** the residual model updates that bucket using `m_slewUpAlpha` evaluated at the parameter index for the bucket's precomputed log-frequency value

#### Scenario: Residual decay follows frequency-dependent lane
- **WHEN** a residual bucket receives a smaller analysis residual magnitude than its stored magnitude
- **THEN** the residual model updates that bucket using `m_slewDownAlpha` evaluated at the parameter index for the bucket's precomputed log-frequency value

#### Scenario: Equal parameter lanes make residual smoothing scalar
- **WHEN** all attack and decay parameter lanes contain equal values
- **THEN** residual buckets use the same smoothing behavior regardless of their bucket frequency

#### Scenario: Residual envelope query matches DFT component index
- **WHEN** Partial Machine synthesis asks the residual model for the envelope at DFT bucket `k`
- **THEN** the residual model returns the smoothed residual magnitude stored at index `k`

### Requirement: Residual Quad Synthesis
The Partial Machine renderer SHALL add residual energy into the same four-channel `SynthesisDFT` frame as tracked partial atoms. For each target quad DFT bucket, the residual machine SHALL read the residual envelope at the same DFT bucket index, compute frequency-dependent reduction and quad pan placement from that bucket frequency, compute per-channel magnitude as `residualEnvelope * reduction * pan[channel]`, choose a random phase for the synthesis frame, create a complex value with that magnitude and phase, and add the four channels together to the corresponding Hann taps in the spectrum. That write SHALL add the on-bin Hann kernel `0.5` at bin `k` and `-0.25` at `k-1` and `k+1`, omit DC, omit a missing upper neighbor at the last stored bin, and leave true DC writes as a no-op. Residual synthesis SHALL also apply the reduction-feedback parameter to the residual bucket's stored magnitude, writing the feedback-shaped reduced magnitude back into the residual model. Zero residual envelopes SHALL remain zero. For positive envelopes, exponential feedback interpolation SHALL start at the actual envelope and use a target floor no greater than min(deathMagnitude, envelope), so feedback cannot manufacture residual energy from silence or raise an already quieter envelope to the death magnitude.

#### Scenario: Residual buckets share the partial synthesis frame
- **WHEN** a Partial Machine synthesis frame is built
- **THEN** tracked atoms and residual buckets are written into the same `SynthesisDFT`
- **AND** the frame is inverse-transformed once and submitted to the OLA for continuous quad output

#### Scenario: Residual reduction matches frequency response
- **WHEN** a residual bucket frequency is outside the bell-curve pass band
- **THEN** residual synthesis reduces the queried envelope magnitude with the same `SynthesisContext::GetReduction` behavior used for atoms at that frequency

#### Scenario: Residual reduction feedback writes back to model
- **WHEN** residual synthesis processes bucket `k` with nonzero reduction feedback
- **THEN** it writes a feedback-shaped magnitude back into residual model magnitude `k`
- **AND** the feedback target is the reduced residual magnitude with a floor capped by both the death magnitude and the current envelope

#### Scenario: Residual pan follows bucket frequency
- **WHEN** a target quad DFT bucket is synthesized from the residual envelope
- **THEN** its quad distribution is computed from the same radius and azimuth mapping used for atoms at that bucket frequency

#### Scenario: Residual envelope and target bucket have matching indexes
- **WHEN** residual synthesis writes quad DFT component `k`
- **THEN** it uses residual model magnitude `k` as the envelope input for that component

#### Scenario: Residual phase is decorrelated per synthesis frame
- **WHEN** residual energy is added to target quad DFT buckets in a synthesis frame
- **THEN** each target bucket uses a random phase rather than the canceled input atom phase or a fixed zero phase

#### Scenario: Residual synthesis preserves existing DFT contents
- **WHEN** tracked atoms have already written partial energy into a quad DFT component
- **THEN** residual synthesis adds its Hann-windowed residual energy to the existing component value
- **AND** it does not clear or replace the existing partial energy

#### Scenario: Residual synthesis uses a bin-centered Hann kernel
- **WHEN** residual synthesis writes bucket `k` with complex value `v`
- **THEN** it adds `0.5 * v` to component `k` and `-0.25 * v` to the neighboring stored bins
- **AND** it does not write DC
- **AND** it omits a neighbor tap that would fall outside the stored DFT bins

#### Scenario: Silent input does not seed residual noise
- **WHEN** a fresh Partial Machine processes zero input across multiple analysis and synthesis hops
- **THEN** its residual envelopes and quad output remain zero for any reduction-feedback amount

#### Scenario: Quiet residual tails decay below the floor
- **WHEN** a residual envelope is below the death magnitude and analysis slews it toward silence
- **THEN** feedback does not raise it back to the death magnitude
- **AND** the envelope continues following its analysis decay
