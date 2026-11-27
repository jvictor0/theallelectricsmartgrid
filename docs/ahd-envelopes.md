# Phase-Driven AHD Envelopes

Amp, modulation, and physical modeling each use the stage machine defined in [Lean](../formal/DSP/AHD.lean). The engine sends one `AHDControl<3>` per trio. Trigger, reverse trigger, and release flags are per voice. Voices share the signed phase delta, release delta, hold factor, phase since the forward start, and voice cell crossing flag.

## Stage timing

An ordinary trigger starts attack from the current raw output and captures `holdFactor`, the width of one voice cell in global cycles. The trigger starts at the current sample, so the next delta makes the first step. AHD accumulates signed phase travel using the current controls:

| Stage | Step |
| --- | --- |
| Attack | Add `deltaPhase * attackIncrement` to the raw level until it reaches 1. |
| Hold | Add `deltaPhase / (holdLoops * holdFactor)` to the completed fraction while the raw level stays at 1. |
| Decay | Subtract `deltaPhase * decayIncrement` from the raw level until it reaches 0. |

A step carries leftover travel across stage boundaries in either direction. A zero-length hold is skipped on the next nonzero step. Changing a rate preserves existing progress and applies to future travel. A hold knob edit preserves the fraction already completed. The next trigger captures any change to the voice cell width.

At construction, the input setter calibrates attack and decay knob ranges as `4 seconds / duration`, giving increments in level per global cycle. At the reference tempo of four seconds per global cycle, a full-scale ramp takes the time selected by the knob. Amp and modulation use attack settings of 1 ms to 2.5 s and decay settings of 10 ms to 10 s. Physical modeling uses 100 µs to 2.5 s and 500 µs to 2.5 s. Doubling the phase speed halves subsequent ramp times.

## Reverse playback and release

When forward decay completes, AHD saves the remaining phase travel in its idle accumulator. Subsequent signed deltas add to that accumulator. Crossing below zero resumes decay in reverse from zero level and applies the negative overshoot. Rewinding an ordinary trigger as far as attack clamps the level at its captured starting level.

An explicit reverse trigger supplies `phaseSinceForwardStart` in global cycles. Each envelope captures the hold factor and computes its own duration from a zero-level attack using its current settings. It initializes the idle accumulator to `phaseSinceForwardStart - (1 / attackIncrement + holdLoops * holdFactor + 1 / decayIncrement)`. A positive result counts down as the clock runs backward. A negative result positions the envelope immediately by stepping back from decay completion. The envelope retires when it rewinds past the forward start. The live Nonagon emits ordinary triggers.

An explicit release disarms the idle accumulator and ramps down from the current level by `decayIncrement * releaseDelta * releaseFactor` each call. The gate supplies the positive, unmodulated clock delta, which remains available while stopped. The release factor defaults to one engine sample per call. The [Multi-Phasor Gate](multi-phasor-gate.md) requests release when transport stops or a gate expires while the voice is muted or new triggers are disabled.

Each envelope consumes its own copy of the event flags. An ordinary trigger takes precedence over a reverse trigger, which takes precedence over release. Scopes start on ordinary triggers and close an open recording when a voice cell crossing coincides with Idle.

## Amp muting ASD

Each amp lane runs an ASD ramp with a persistent gate, high while Theory of Time is running and the lane is unmuted. It shares the amp's knob increments and takes the magnitude of the phase delta. A high gate moves the value toward 1 using the attack increment and a low gate moves it toward 0 using the decay increment. The input uses the modulated delta while running and the basic release delta while stopped.

The amp uses an effective envelope depth of `1 - (1 - ampDepth) * muteEnvelope`. As the muting envelope falls to zero, the amp moves toward full envelope depth. Once both envelopes reach zero, amp output is silent.
