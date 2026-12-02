# Phase-Driven AHD Envelopes

The Nonagon's amp, modulation, and physical-modeling envelopes run the same
[generated playback](../formal/DSP/AHD/Playback.lean). Each envelope receives
signed phase travel, release travel, trigger flags, and the global phase of
a crossed voice-cell boundary or a turnaround. The clock and trigger routing belong to the
sequencer. Ordinary samples call the shared
[stage integrator](../formal/DSP/AHD.lean) directly. A separate event path
handles crossings, release, transport changes, and recovery. A crossing
that only records history still renders one full ordinary phase step.

## Stage timing

An ordinary trigger starts attack from the current raw output and captures `holdFactor`, the width of one voice cell in global cycles. The trigger starts at the crossed boundary. Playback applies the remaining phase travel before emitting the sample. AHD accumulates signed phase travel using the current controls:

| Stage | Step |
| --- | --- |
| Attack | Add `deltaPhase * attackIncrement` to the raw level until it reaches 1. |
| Hold | Add `deltaPhase / (holdLoops * holdFactor)` to the completed fraction while the raw level stays at 1. |
| Decay | Subtract `deltaPhase * decayIncrement` from the raw level until it reaches 0. |

A step carries leftover travel across stage boundaries in either direction. A zero-length hold is skipped on the next nonzero step. Changing a rate preserves existing progress and applies to future travel. A hold knob edit preserves the fraction already completed. The next trigger captures any change to the voice cell width.

At construction, the input setter calibrates attack and decay knob ranges as `4 seconds / duration`, giving increments in level per global cycle. At the reference tempo of four seconds per global cycle, a full-scale ramp takes the time selected by the knob. Amp and modulation use attack settings of 1 ms to 2.5 s and decay settings of 10 ms to 10 s. Physical modeling uses 100 µs to 2.5 s and 500 µs to 2.5 s. Doubling the phase speed halves subsequent ramp times.

## Reverse playback and release

Each envelope records its state immediately before a forward voice-cell
crossing, including crossings without an attack. Records carry the global
phase, prior captured hold factor, and attack start level. Mute and grid edits
preserve the recorded past. Transport stop clears it, even when the phase
clock remains active for a gate tail.

When crossing backward, the envelope discards records ahead of the crossed
phase. A reverse trigger uses the newest surviving record. If the envelope
has already passed that record's phase, it can use an older predecessor.
The current sample's remaining travel is applied after the reverse trigger.
When the clock finishes a backward run between crossings, it sends the phase
through the AHD control so each affected ring can discard later observations.
If a turn and crossing share a sample, their lower phase is the cutoff. A trio
that already handled a crossing on the last backward sample keeps that cutoff.

A reverse trigger resumes the recorded attack or decay at the present level.
Idle and hold resume their saved stage progress at zero and one. If the
present level differs, playback follows a reverse attack toward idle or a
reverse decay toward hold, then restores the plateau's elapsed time at the
phase where the ramp reaches it. Any remaining phase continues through the
restored stage. Turning forward uses the ordinary ramp.
Without an eligible record, a reverse trigger leaves the current envelope
trajectory alone.

Lean proves that ordinary samples use the shared signed phase step, that the
ring retains the same prefix as the phase-ordered cutoff, and that restoring
a recorded stage preserves the current level at the crossing. With fixed
controls and matched effective triggers, an initially silent envelope gives
the same levels along the forward and reverse traces in exact arithmetic.
The ring supplies the required observations for strictly ordered, supported
boundaries in a two-cycle window. This can include envelopes that span
multiple cells. The trace has no release or transport stop.
[Ring refinement](../formal/DSP/AHD/HistoryRefinement.lean) · [Trace theorem](../formal/Nonagon/AHDRewindHistory.lean)

Native tests cover reversing through attack, hold, and decay and compare
ordinary playback with the original generated integrator while settings move.

Release ramps down by releaseDelta × decayIncrement × releaseFactor. Its
positive clock is independent of reverse travel and remains available while
transport is stopped. A forward trigger takes precedence over release.
Transport restart begins with silent envelopes and empty histories before it
processes the tick-zero trigger. The first sample applies one nominal step
from that boundary, with zero phase modulation on the startup sample.
Scopes start on ordinary triggers and close an open recording when a
voice-cell crossing coincides with Idle.

## Implementation proof coverage

The [DSP and Nonagon audit](../formal/DSP/Audit.lean) covers properties of the
Lean routines exported by [GenerateDSP](../formal/GenerateDSP.lean) and proofs
that relate those routines to the steady rewind trace.

| Proof | Implementation behavior checked |
| --- | --- |
| [Stage bounds](../formal/DSP/AHD/StageBounds.lean), [phase progress](../formal/DSP/AHD/PhaseProgress.lean), and [interior steps](../formal/DSP/AHD/IntegratorProofs.lean) | The shared integrator updates stage progress and carries leftover phase across a stage boundary. |
| [Sample playback](../formal/Nonagon/AHDHistoryPlaybackProofs.lean) and [restoration](../formal/DSP/AHD/RestoreProofs.lean) | Ordinary samples take the shared step. At matched crossings, playback records or restores the expected stage and preserves the level. |
| [Ring refinement](../formal/DSP/AHD/HistoryRefinement.lean) and [steady rewind](../formal/Nonagon/AHDRewindHistory.lean) | The bounded history operations implement the specified cutoff and record selection. The resulting steady phase trace retraces its levels under the supported-window and matched-trigger conditions. |

These proofs use exact arithmetic for the stage and playback routines. The
steady trace splits travel and crossings into actions. The full routed
self-modulation loop, including decimation and host-frame interpolation,
still has no rewind theorem.

The [reversal example](../formal/DSP/AHD/ReversalError.lean) uses the shared
stage integrator with a phase-pure attack rate `a(q) = a0 + L*q`. On every
trip from phase zero to `h` and back, endpoint sampling adds `L*h^2` to the
level. Lean checks that the error can get arbitrarily close to full scale
with arbitrarily small steps and without leaving attack. Exact signed
integration has zero net progress over each round trip.

### Continuous interpretation of the shared integrator

Within a stage, `attackIncrement`, `1 / holdPhase`, and `decayIncrement`
are the derivatives of normalized stage progress with respect to global phase
`q`. Hold progress advances while the output stays at one. During decay the
output is one minus progress, so its phase derivative is `-decayIncrement`.
The signed phase change `deltaPhase` is the integral of `dq/dt` over a sample.

The [integrator proof](../formal/DSP/AHD/AnalogProofs.lean) shows that one call
with held controls evaluates the continuous AHD shape at the arriving phase
in exact arithmetic, including across stage boundaries. For a continuous
phase-derived rate `r`, the same proof file shows that integrating `r(q(t))`
times `dq/dt` over time equals integrating `r` between the endpoint phases.
It follows that a return to the same phase contributes zero net progress
within a stage. When a step stays in one stage, supplying the phase-average
rate to the existing update produces exactly that integral. The app supplies
one sampled rate per call.

For [phase-derived analog modulation](../formal/DSP/AHD/PhaseModulatedRewind.lean),
the attack, hold, and decay integrals supply one continuous phase coordinate
for the active envelope. Feed the difference of that coordinate at the two
endpoints to the shared integrator with unit attack and decay rates. The
integrator reproduces the same level at a common global phase in either
direction, even with different step sizes or across stage boundaries. This
exact-arithmetic step covers travel within one triggered envelope. The
[analog history proof](../formal/Nonagon/AHDAnalogRewind.lean) composes
those steps across matched retriggers in the supported history window. At a
reverse crossing, the unchanged observe and restore operations recover the
old core's progress. The stage integrals then recover its original trigger
phase from that progress and the saved edge. The app uses sampled phase
differences and sampled controls.

The [self-modulation corollary](../formal/DSP/AHD/PhaseModulatedRewind.lean)
uses the same step with instantaneous feedback. The attack and decay clocks
integrate the rates selected by the current envelope level, and hold takes
its duration from the control at level one. Lean proves that the integrator
replays this self-modulated waveform at each phase in either direction.

The [self-modulated history theorem](../formal/Nonagon/AHDAnalogRewind.lean)
extends that result to matched retriggers in the retained window. The saved
incoming level and hold duration select the old envelope's feedback clocks.
Inverting the restored progress gives the phase elapsed since its trigger.
Subtracting that elapsed phase from the saved crossing phase recovers the
original trigger. The proof uses the existing ring and assumes exact,
instantaneous feedback.

### Sampling error within one stage

The [sampled integrator proof](../formal/DSP/AHD/SampledSegmentError.lean)
runs the shared phase step on a monotone grid. Each input rate is sampled
at the arriving phase, and each arriving position must stay inside the stage
and respect the attack floor. Over a phase interval of length `S`, with
maximum step `h`, the exact-arithmetic level error relative to the exact
integral from the same initial position is at most `L * h * S / 2` for a
Lipschitz stage rate with constant `L`. The Sobolev estimate is
`h * S * RMS(rate')`. A pointwise modulus of continuity `w` gives
`S * w(h)`, including Hölder rates with `w(h) = C * h^s`.

The sample step adds the signed rectangle at each endpoint. A forward
traversal uses the right endpoint, and a reverse traversal uses the left
endpoint. The rate is after the control mapping. In hold it is the
reciprocal of the positive hold duration, and the level stays at one.
The [quadrature lemmas](../formal/DSP/AHD/SegmentError.lean) also compare
two grids and bound the contribution of an unmatched starting slice.

### Sampling error across stages

The [cross-stage sampled proof](../formal/DSP/AHD/SampledCrossingError.lean)
runs the exact-real ordinary playback step on a monotone grid between
retriggers. It proves that the step renders the endpoint-held phase model
exactly, even when one sample crosses several stages. Each stage uses its
own held rate over its share of the sample. Armed idle retains phase age,
so the same correspondence covers reverse travel out of idle.

Let `h` be the maximum phase step and `S` the length of a comparison window
containing the grid, trigger, and analog attack and hold endpoints. A stage
with rate modulus `ω` has progress budget `E = S * ω(h)`. For a Lipschitz
rate this gives `E = S * L * h`. A square-integrable phase derivative gives
the conservative budget `E = S * sqrt(h) * ‖rate′‖₂` by its square-root
modulus. Hold uses inverse hold loops as its rate. A zero-length hold can
be represented by zero analog width when the sampled hold duration is zero
throughout the traversal.

With incoming level difference `e₀`, the attack end shifts by at most
`T_A = (E_A + e₀) / A_min`. The hold end shifts by at most
`T_H = (E_H + H_max * T_A) / H_min`. The raw level error at a common phase
is at most `max(e₀ + E_A, E_D + D_max * T_H)`, including when one trajectory
has crossed a boundary and the other is still in the previous stage. When
the window also contains the analog decay endpoint, the same calculation
bounds its shift by `(E_D + D_max * T_H) / D_min`. The constants use positive
lower and finite upper bounds on the stage rates.

## Standalone AHD models

The optional `AHDModel` library has its own
[audit](../formal/AHDModel/Audit.lean). Its results describe independent
renderers and quadrature rules. Their proofs can pass after the generated
stage integrator changes.

### Analog phase modulation and feedback

The [analog rewind theorem](../formal/AHDModel/Analog.lean) integrates the
attack and decay rates and the inverse hold setting over signed global phase.
For positive continuous rates bounded away from zero, those integrals locate
the stage boundaries. A zero hold is represented by a skipped hold. Reversing
travel and restoring each retained retrigger observation replays the raw level
at each matched phase. This model assumes exact integration and retains the
prior envelope at every retrigger.

The [zero-delay feedback model](../formal/DSP/AHD/AnalogFeedback.lean) applies
each timing control to the envelope's current raw level. Inverting the
integral of the reciprocal attack or decay rate constructs a waveform that
satisfies that feedback equation. During hold the raw level is one, so
self-modulated hold takes its duration from the control evaluated at one.
The [signed-travel proof](../formal/AHDModel/FeedbackRewind.lean) uses the
same reciprocal-rate coordinates for positive and negative travel through
attack and decay. With retained retrigger observations, exact zero-delay
rewind reproduces every raw level of the matched forward traversal.

## Amp muting ASD

Each amp lane runs an ASD ramp with a persistent gate, high while Theory of Time is running and the lane is unmuted. It shares the amp's knob increments and takes the magnitude of the phase delta. A high gate moves the value toward 1 using the attack increment and a low gate moves it toward 0 using the decay increment. The input uses the modulated delta while running and the basic release delta while stopped.

The amp uses an effective envelope depth of `1 - (1 - ampDepth) * muteEnvelope`. As the muting envelope falls to zero, the amp moves toward full envelope depth. Once both envelopes reach zero, amp output is silent.
