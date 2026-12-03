# PolyXFader LFOs

The primary Low-Frequency Oscillators (LFOs) in the Smart Grid One use the generated DSP in `formal/DSP/PolyXFader.lean` through `private/src/PolyXFader.hpp`.

## Phase-Synchronized Mixing

PolyXFader multiplies the Theory of Time master phase by each contributing loop’s cycle ratio. Voice and quad LFOs use the modulated musical phase. The Theory of Time phase-modulation LFO reads the previous sample’s unmodulated phase, starting from phase zero at the beginning of each transport run. While stopped, both LFO phase domains continue from their last running phase at nominal tempo. Starting transport snaps the LFOs to the new run’s phase. PolyXFader has no independent phase accumulator.

Waveform evaluation first reduces `phase + phaseShift + 0.75` to a fractional cycle in double precision, then applies the effective shaping multiplier. An effective multiplier of 2.5 produces two full lobes and a final shorter lobe with half amplitude in each input cycle. This periodic shaping is preserved even at large absolute phase values.

Running topology edits still require simultaneous old and new parent modulated musical boundaries. A ratio change applies immediately to the musical master phase. An integer change in the resulting loop phase leaves the waveform unchanged.

The normalized weighted mix feeds the live output and the sample-and-hold capture directly. Components with zero blend weight are skipped.

The two Quad and six Trio LFOs share a snapshot of the modulated master phase, loop ratios and clock-derived multiplier ceilings. Each LFO owns its controls, blend weights and sample-and-hold state. The smallest clock-derived ceiling lets the generated processor determine whether any of its multipliers need limiting.

The exact packed ramp proof starts with nonnegative requested multipliers and
per-loop ceilings. It establishes the unit-interval lookup contract lane by
lane for both multiplier paths, including fractional last lobes. The native
lookup checks the floating-point result in debug builds.
[Packed ramp proof](../formal/DSP/PolyXFader/Proofs.lean)

Lean's `Input.HasMappedMultipliers` contract puts each requested Mult in the nominal range [1, 16]. The exact exponential encoder map proves that range for normalized input in [0, 1]. The generated processor accepts the native Float32 requests directly and applies the same per-loop ceilings to values affected by rounding.

Voice and quad LFO scopes anchor at the most recent transport run’s phase zero, expressed in the shared continuous history coordinate. They publish a period of `1 / gcd(active cycle ratios)`. The period GCD and axis update run during `PopulateUIState`, before the scope bank publishes. The display reads the corresponding phase in the current or previous cycle through the shared inverse, keeping a full logical-period axis even before one cycle has been recorded.

Sample-and-hold captures the current normalized mix. The held value passes through a 500 Hz one-pole low-pass before blending with the live mix. The filter runs every sample, including when the S+H mix is zero.

## Features

The PolyXFader LFOs support a variety of shaping and modulation options:

- **Skew (Attack Fraction)**: Controls the symmetry of the waveform, similar to a pulse-width or ramp-skew control (`m_attackFrac`).
- **Phase Shift**: Offsets the starting phase of the LFO (`m_phaseShift`).
- **Shape**: Crossfades from triangle to raised cosine over 0–0.5, then from raised cosine to the fixed gain-8 saturated cosine over 0.5–1. The two shapes use direct lookups in the shared 4096-entry cosine and saturated-sine tables. After wrapping the continuous clock, the attack/decay calculation produces the unit-interval ramp used by the lookups. Fractional multiplier lobes retain their reduced amplitude.
- **Multiplier**: Scales the frequency of the LFO relative to the input phasors. Each loop uses the smaller of the mapped Mult and `9155.2734375 Hz / that loop's nominal rate`. The nominal rate is the master tempo times the loop's cycle ratio. A loop keeps its own effective Mult as the blend moves or another loop changes rate.
- **Sample and Hold (S+H) Mix**: The LFO output can be blended with a Sample and Hold (S+H) value. The S+H value is captured whenever `m_trig` is asserted, and the mix between the continuous LFO and the stepped S+H is controlled by the `m_shFade` parameter. Voice LFOs trigger from the voice AHD gate; quad LFOs trigger from each channel's active delay-loop top.

## Usage

These LFOs are used extensively throughout the system:
- **Phase-Modulation LFO**: The Theory of Time uses a dedicated PolyXFader to modulate the global clock phase. It uses the same triangle → sine → tanh-shaped sine curve as the voice and quad LFOs. Its normalized Skew knob maps to attack fractions 0.1–0.9 on an evaluation copy; the stored knob and its slow control filter remain normalized. Time reversals and fractional-Mult lobes are preserved.
- **Voice LFOs**: Each voice (`SquiggleBoyVoice`) has two dedicated `SquiggleLFO` instances (which wrap `PolyXFaderInternal`) for per-voice modulation. Their phase-shift knobs spread the nine voices by thirds (`voice % 3 / 3`).
- **Quad LFOs**: `SquiggleBoy` runs the same two PolyXFader shapes as two four-lane `SquiggleLFOGeneric<4>` instances, one lane per quad channel, on the `QuadLFOs` encoder bank. Their parameters are read as interpolated four-lane encoder values. Phase-shift knobs spread those channels by quarters (`channel / 4`), and each channel's Sample-and-Hold captures when that channel's active delay loop crosses its modulated cycle boundary. Outputs feed Quad modulator slots 6 and 7.

## Related
- [Theory of Time](theory-of-time.md)
- [DSP Overview](dsp-overview.md)
