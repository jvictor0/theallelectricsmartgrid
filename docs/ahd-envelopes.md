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

## Amp muting ASD

Each amp lane runs an ASD ramp with a persistent gate, high while Theory of Time is running and the lane is unmuted. It shares the amp's knob increments and takes the magnitude of the phase delta. A high gate moves the value toward 1 using the attack increment and a low gate moves it toward 0 using the decay increment. The input uses the modulated delta while running and the basic release delta while stopped.

The amp uses an effective envelope depth of `1 - (1 - ampDepth) * muteEnvelope`. As the muting envelope falls to zero, the amp moves toward full envelope depth. Once both envelopes reach zero, amp output is silent.
