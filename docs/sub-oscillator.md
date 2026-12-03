# Sub Oscillator

Each voice has a mono sine oscillator one octave below its current pitch, including in Physical Modeling mode. Its amp section determines whether it sounds. The Sub page controls its volume, wavefolder, and envelope smoothing independently for each voice, with the usual trio, scene, gesture, and modulation behavior.

## Controls

For normalized knob position `x` from 0 to 1:

- **VOL**, top row column 0: `(20^x - 1) / 19`, from exact silence to unity, applied after shaping and DC removal.
- **DRIV**, top row column 1: `0.125 * 64^x`, from 0.125× to 8×, with unity at the midpoint.
- **RISE**, top row column 2: `0.001 * 1000^x` seconds, from 1 ms to 1 s.
- **FALL**, top row column 3: `0.001 * 5000^x` seconds, from 1 ms to 5 s.
- **SHAP**, second row column 1: a continuous scan through seven wavefolder landmarks, defaulting to tanh saturation.

The former 32× Drive maximum is replaced by 8×. Saved normalized Drive positions and their persisted `SubTanhGain` names remain intact, but nonzero positions now produce less drive. Shape is appended as `SubShape`, preserving existing parameter IDs. A default instance starts at Shape zero; partial patch loads retain the normal rule that missing encoder roots preserve their current values.

The first visualizer slot shows the sub's time-domain waveform using the standard audio scope, synchronized to each sub oscillator's fractional phase-wrap top. The spectrum analyzer spans the remaining two slots. Both show shaped, DC-blocked, enveloped sub audio before frequency compensation and volume, follow the active trio, and share the usual all-voices/individual-voice selector and voice colors. The analyzer omits the main filter-response overlay.

## Wavefolder

With `z = drive * sine`, compute `t = tanh(z)` using the existing rational approximation and `s = sin(z)` using the shared sine table. The oscillator enters the wavefolder at full amplitude. Shape moves between these equally spaced landmarks with adjacent linear crossfades.

| Shape | Raw landmark | Harmonics for a steady sine |
| --- | --- | --- |
| 0 | `t` | Odd; saturation |
| 1/6 | `t-t*t*t` | Odd; tanh cubic fold |
| 2/6 | `t-t*t*s` | Odd; mixed cubic fold |
| 3/6 | `t-t*s*s` | Odd; mixed cubic fold |
| 4/6 | `t-s*s*s` | Odd; mixed cubic fold |
| 5/6 | `s-s*s*s` | Odd; single and triple sine folding |
| 1 | `s` | Odd; sine folding |

This order groups similar functions. After introducing the tanh cubic fold, each step replaces one factor of tanh with sine, then removes the sine cubic fold. Every landmark and crossfade is odd-symmetric and approaches a sine at low drive, retaining its fundamental. At higher drive, folding can suppress or reverse the fundamental. With fixed Drive and Shape, the envelope scales the same waveform throughout the note.

The processor uses the sine table's output directly, including its small numerical residue at zero; there is no zero-input override. One shared 5 Hz one-pole high-pass per voice follows the crossfade. Its state persists across note and parameter changes and may produce a short settling tail.

The sub sets the signed fundamental of a unit sine to unity before DC removal. For the raw Shape morph `y` and original sine `x`, it applies `x + (y - b*x)`, where `b` is the signed fundamental of `y`. The higher harmonics follow the raw shapes. Peaks and RMS can vary with Drive and Shape.

At startup the Lean-generated initializer projects the seven landmarks at 257 evenly spaced normalized Drive positions. It publishes one immutable 14 KiB table shared by every voice. Each of the 256 closed-interval segments stores a value and delta per landmark. Each lane looks up its modulated Drive and interpolates the two adjacent landmark coefficients with the same weight as the raw Shape morph. The real-number model uses the exact sine projection.

[`Wavefolder.lean`](../formal/DSP/Wavefolder.lean) defines morphing, fundamental replacement, and DC removal. [`Wavefolder/Table.lean`](../formal/DSP/Wavefolder/Table.lean) defines table preparation and interpolation. `WavefolderGeneric<Size>::Process` accepts audio in [-1,1] and Drive and Shape in [0,1]. Each call consumes one engine sample per lane, computes one driven sine and tanh, and updates independent DC state without allocations.

## Signal Path

1. The continuously running sub sine uses half the current voice base frequency.
2. The wavefolder applies Drive, Shape, level compensation, and DC removal to the full-amplitude sine.
3. The exponential main amp envelope supplies the sub envelope's target when `m_subRunning` is true, and zero otherwise. Independent rise and fall smoothing produces the envelope, which scales the wavefolder output. This is the Sub scope and modulation tap.
4. Frequency-dependent voice gain, Sub Volume, and voice gain produce `m_subOut`, which enters its own mono lane's mixer saturation and metering before center panning into the quad bus.

[`SubOscillator.lean`](../formal/DSP/SubOscillator.lean) defines the sine and fractional wrap observation, envelope smoothing, scope tap, and gain application. The voice supplies the half-frequency pitch, the main amp envelope, and the latched unison eligibility.

## Normalization measurements

The table uses a steady unit sine, with the envelope held at one and the DC blocker and downstream gains excluded. The sweep evaluates the app's tanh curve `clamp(z * (27 + z²) / (27 + 9z²), −1, 1)` and uses ideal sine for its two sine evaluations. Each result uses 262,144 uniformly spaced phases, cross-checked at 131,072. Linear RMS, fundamental amplitude, and peak differed by less than `1e-8` between the two resolutions. A C++ comparison using the native sine table and rational tanh agreed within `8e-7` in the raw linear measurements. The reachable-peak column shows the previous compensation, using the measured reachable peak for each landmark.

Each cell is **RMS / fundamental / peak** in dB relative to a unit sine. The reference values are RMS `1/√2`, fundamental amplitude `1`, and peak `1`. `Inv.` means the fundamental has reversed polarity. With `r = sqrt(mean(y²))` and signed sine coefficient `b = 2 * mean(y * sin(phase))`, the RMS column applies gain `1/(√2*r)` and the fundamental column applies `1/|b|`, preserving the original polarity.

| Drive | Shape | Reachable peak | Divide by tanh(Drive) | Match sine RMS | Match fundamental amplitude |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 0.125 | 0/6 | +0.01 / +0.01 / 0.00 | +0.01 / +0.01 / 0.00 | 0.00 / 0.00 / -0.01 | 0.00 / 0.00 / -0.01 |
| 0.125 | 1/6 | +0.04 / +0.04 / 0.00 | -0.09 / -0.09 / -0.14 | 0.00 / 0.00 / -0.04 | 0.00 / 0.00 / -0.04 |
| 0.125 | 2/6 | +0.04 / +0.04 / 0.00 | -0.09 / -0.09 / -0.14 | 0.00 / 0.00 / -0.04 | 0.00 / 0.00 / -0.04 |
| 0.125 | 3/6 | +0.04 / +0.04 / 0.00 | -0.09 / -0.09 / -0.14 | 0.00 / 0.00 / -0.04 | 0.00 / 0.00 / -0.04 |
| 0.125 | 4/6 | +0.04 / +0.04 / 0.00 | -0.09 / -0.09 / -0.14 | 0.00 / 0.00 / -0.04 | 0.00 / 0.00 / -0.04 |
| 0.125 | 5/6 | +0.04 / +0.04 / 0.00 | -0.08 / -0.08 / -0.12 | 0.00 / 0.00 / -0.04 | 0.00 / 0.00 / -0.04 |
| 0.125 | 6/6 | +0.01 / +0.01 / 0.00 | +0.02 / +0.02 / +0.02 | 0.00 / 0.00 / -0.01 | 0.00 / 0.00 / -0.01 |
| 0.25 | 0/6 | +0.04 / +0.04 / 0.00 | +0.04 / +0.04 / 0.00 | 0.00 / 0.00 / -0.04 | 0.00 / 0.00 / -0.04 |
| 0.25 | 1/6 | +0.18 / +0.18 / 0.00 | -0.36 / -0.36 / -0.54 | 0.00 / 0.00 / -0.18 | 0.00 / 0.00 / -0.18 |
| 0.25 | 2/6 | +0.18 / +0.18 / 0.00 | -0.36 / -0.37 / -0.54 | 0.00 / 0.00 / -0.18 | 0.00 / 0.00 / -0.18 |
| 0.25 | 3/6 | +0.18 / +0.18 / 0.00 | -0.37 / -0.37 / -0.55 | 0.00 / 0.00 / -0.18 | 0.00 / 0.00 / -0.18 |
| 0.25 | 4/6 | +0.18 / +0.18 / 0.00 | -0.37 / -0.37 / -0.55 | 0.00 / 0.00 / -0.18 | 0.00 / 0.00 / -0.18 |
| 0.25 | 5/6 | +0.16 / +0.16 / 0.00 | -0.32 / -0.32 / -0.48 | 0.00 / 0.00 / -0.16 | 0.00 / 0.00 / -0.16 |
| 0.25 | 6/6 | +0.02 / +0.02 / 0.00 | +0.09 / +0.09 / +0.07 | 0.00 / 0.00 / -0.02 | 0.00 / 0.00 / -0.02 |
| 0.5 | 0/6 | +0.15 / +0.15 / 0.00 | +0.15 / +0.15 / 0.00 | 0.00 / 0.00 / -0.15 | 0.00 / 0.00 / -0.15 |
| 0.5 | 1/6 | +0.73 / +0.70 / 0.00 | -1.39 / -1.42 / -2.12 | 0.00 / -0.03 / -0.73 | +0.03 / 0.00 / -0.70 |
| 0.5 | 2/6 | +0.76 / +0.73 / 0.00 | -1.43 / -1.46 / -2.20 | 0.00 / -0.03 / -0.76 | +0.03 / 0.00 / -0.73 |
| 0.5 | 3/6 | +0.79 / +0.76 / 0.00 | -1.47 / -1.51 / -2.27 | 0.00 / -0.03 / -0.79 | +0.03 / 0.00 / -0.76 |
| 0.5 | 4/6 | +0.83 / +0.79 / 0.00 | -1.52 / -1.55 / -2.34 | 0.00 / -0.03 / -0.83 | +0.03 / 0.00 / -0.79 |
| 0.5 | 5/6 | +0.72 / +0.70 / 0.00 | -1.29 / -1.32 / -2.02 | 0.00 / -0.03 / -0.72 | +0.03 / 0.00 / -0.70 |
| 0.5 | 6/6 | +0.09 / +0.09 / 0.00 | +0.34 / +0.34 / +0.25 | 0.00 / 0.00 / -0.09 | 0.00 / 0.00 / -0.09 |
| 1 | 0/6 | +0.54 / +0.52 / 0.00 | +0.54 / +0.52 / 0.00 | 0.00 / -0.02 / -0.54 | +0.02 / 0.00 / -0.52 |
| 1 | 1/6 | +1.36 / +0.90 / 0.00 | -4.75 / -5.21 / -6.11 | 0.00 / -0.46 / -1.36 | +0.46 / 0.00 / -0.90 |
| 1 | 2/6 | +1.08 / +0.48 / 0.00 | -5.21 / -5.81 / -6.29 | 0.00 / -0.60 / -1.08 | +0.60 / 0.00 / -0.48 |
| 1 | 3/6 | +0.75 / -0.05 / 0.00 | -5.70 / -6.50 / -6.46 | 0.00 / -0.80 / -0.75 | +0.80 / 0.00 / +0.05 |
| 1 | 4/6 | +0.38 / -0.71 / 0.00 | -6.23 / -7.31 / -6.61 | 0.00 / -1.08 / -0.38 | +1.08 / 0.00 / +0.71 |
| 1 | 5/6 | +0.83 / +0.10 / 0.00 | -5.28 / -6.01 / -6.11 | 0.00 / -0.72 / -0.83 | +0.72 / 0.00 / -0.10 |
| 1 | 6/6 | +0.40 / +0.39 / 0.00 | +1.08 / +1.07 / +0.68 | 0.00 / -0.01 / -0.40 | +0.01 / 0.00 / -0.39 |
| 2 | 0/6 | +1.43 / +1.30 / 0.00 | +1.43 / +1.30 / 0.00 | 0.00 / -0.13 / -1.43 | +0.13 / 0.00 / -1.30 |
| 2 | 1/6 | -2.30 / -7.75 / 0.00 | -10.45 / -15.90 / -8.15 | 0.00 / -5.45 / +2.30 | +5.45 / 0.00 / +7.75 |
| 2 | 2/6 | -2.70 / -7.70 / 0.00 | -11.04 / -16.04 / -8.34 | 0.00 / -5.00 / +2.70 | +5.00 / 0.00 / +7.70 |
| 2 | 3/6 | -2.84 / -7.88 / 0.00 | -11.34 / -16.38 / -8.50 | 0.00 / -5.04 / +2.84 | +5.04 / 0.00 / +7.88 |
| 2 | 4/6 | -2.61 / -8.30 / 0.00 | -11.26 / -16.96 / -8.65 | 0.00 / -5.70 / +2.61 | +5.70 / 0.00 / +8.30 |
| 2 | 5/6 | -2.91 / -8.18 / 0.00 | -11.07 / -16.34 / -8.15 | 0.00 / -5.27 / +2.91 | +5.27 / 0.00 / +8.18 |
| 2 | 6/6 | +1.45 / +1.24 / 0.00 | +1.59 / +1.38 / +0.14 | 0.00 / -0.21 / -1.45 | +0.21 / 0.00 / -1.24 |
| 4 | 0/6 | +2.30 / +1.91 / 0.00 | +2.30 / +1.91 / 0.00 | 0.00 / -0.40 / -2.30 | +0.40 / 0.00 / -1.91 |
| 4 | 1/6 | -5.70 / -21.77 / 0.00 | -14.00 / -30.06 / -8.29 | 0.00 / -16.07 / +5.70 | +16.07 / 0.00 / +21.77 |
| 4 | 2/6 | -1.45 / -1.91 / 0.00 | +3.44 / +2.99 / +4.89 | 0.00 / -0.45 / +1.45 | +0.45 / 0.00 / +1.91 |
| 4 | 3/6 | -1.44 / -2.25 / 0.00 | -1.44 / -2.25 / 0.00 | 0.00 / -0.81 / +1.44 | +0.81 / 0.00 / +2.25 |
| 4 | 4/6 | -1.05 / -1.31 / 0.00 | +2.08 / +1.82 / +3.13 | 0.00 / -0.26 / +1.05 | +0.26 / 0.00 / +1.31 |
| 4 | 5/6 | +0.36 / -8.49 / 0.00 (Inv.) | -7.93 / -16.79 / -8.29 (Inv.) | 0.00 / -8.86 / -0.36 (Inv.) | +8.86 / 0.00 / +8.49 (Inv.) |
| 4 | 6/6 | -0.82 / -17.58 / 0.00 (Inv.) | -0.82 / -17.58 / 0.00 (Inv.) | 0.00 / -16.76 / +0.82 (Inv.) | +16.76 / 0.00 / +17.58 (Inv.) |
| 8 | 0/6 | +2.68 / +2.05 / 0.00 | +2.68 / +2.05 / 0.00 | 0.00 / -0.62 / -2.68 | +0.62 / 0.00 / -2.05 |
| 8 | 1/6 | -8.79 / -34.14 / 0.00 | -17.08 / -42.43 / -8.29 | 0.00 / -25.35 / +8.79 | +25.35 / 0.00 / +34.14 |
| 8 | 2/6 | -3.17 / -7.90 / 0.00 | +2.85 / -1.88 / +6.02 | 0.00 / -4.73 / +3.17 | +4.73 / 0.00 / +7.90 |
| 8 | 3/6 | -2.76 / -6.88 / 0.00 | -2.76 / -6.88 / 0.00 | 0.00 / -4.12 / +2.76 | +4.12 / 0.00 / +6.88 |
| 8 | 4/6 | -3.69 / -7.56 / 0.00 | +2.33 / -1.54 / +6.02 | 0.00 / -3.87 / +3.69 | +3.87 / 0.00 / +7.56 |
| 8 | 5/6 | -1.54 / -19.60 / 0.00 | -9.83 / -27.89 / -8.29 | 0.00 / -18.06 / +1.54 | +18.06 / 0.00 / +19.60 |
| 8 | 6/6 | +0.70 / -6.57 / 0.00 | +0.70 / -6.57 / 0.00 | 0.00 / -7.27 / -0.70 | +7.27 / 0.00 / +6.57 |

- **Shared tanh divisor.** At 2× drive the middle folds sit around −10 to −11 dB RMS. At 8× drive two mixed folds reach +6.02 dB peak while the tanh cubic fold is −17.08 dB RMS.
- **RMS match.** The plain tanh loses 0.62 dB of fundamental at 8× relative to the unit sine. The tanh cubic fold loses 25.35 dB and still reaches +8.79 dB peak. Harmonics account for the rest of the RMS energy.
- **Fundamental match.** At 8× the tanh cubic fold reaches +25.35 dB RMS and +34.14 dB peak. The fundamental crosses zero at roughly 3.554× and 6.717× for the sine cubic fold, and 3.832× and 7.016× for plain sine folding. Between those pairs the fundamental is inverted. Any morph between landmarks with opposite fundamental polarity at the same drive also crosses zero. No finite scalar gain can recover the fundamental at those crossings.

A lookup table covering interpolated Shape values would need the signed fundamental coefficients and either direct RMS measurements at intermediate shapes or the adjacent landmarks' covariance. For interpolation weight `w`, the fundamental is `(1-w)*b₀ + w*b₁` and the mean square is `(1-w)²*r₀² + w²*r₁² + 2*w*(1-w)*mean(y₀*y₁)`. These expressions apply to the compensated waveforms being crossfaded.

## Additive fundamental compensation

The implemented correction leaves the raw harmonic energy intact. The following table uses a dense numerical sine projection of each raw shape, so the fundamental is 0 dB throughout. Each cell is RMS / peak in dB relative to a unit sine.

| Landmark | 1× | 2× | 4× | 8× |
| --- | ---: | ---: | ---: | ---: |
| `t` | +0.01 / −0.43 | +0.16 / −1.50 | +0.60 / −1.30 | +0.96 / −0.73 |
| `t-t³` | +0.09 / −1.10 | +0.26 / −1.18 | +0.17 / −0.28 | +0.08 / −0.07 |
| `t-t²s` | +0.10 / −1.21 | +0.22 / −0.46 | +0.86 / +2.58 | +3.58 / +6.51 |
| `t-ts²` | +0.12 / −1.32 | +0.21 / +0.18 | +0.50 / +1.44 | +1.22 / +3.11 |
| `t-s³` | +0.14 / −1.43 | +0.22 / +0.77 | +0.40 / +1.59 | +3.03 / +6.43 |
| `s-s³` | +0.12 / −1.35 | +0.23 / +0.06 | +0.57 / +1.03 | +0.42 / +1.70 |
| `s` | +0.01 / −0.34 | +0.28 / −1.09 | +2.58 / +3.43 | +2.91 / +3.66 |

## Shaping with a fixed harmonic budget

One option is to dedicate the sine to the fundamental and use Shape to distribute a separate harmonic budget. For example, choose the third and fifth harmonics and set `y = sin(θ) + k(Drive) * (cos(φ)*sin(3θ) + sin(φ)*sin(5θ))`, where Shape moves `φ` from zero to π/2. These harmonics can also be generated as signed Chebyshev polynomials of the original sine. At fixed Drive the fundamental is 1 and RMS is `sqrt((1 + k²)/2)` for every Shape. With `k = 0.4`, RMS is +0.64 dB relative to a sine and peak is bounded by `1 + 0.4√2`, or +3.89 dB. A Drive mapping that increases `k` from near zero can keep low-Drive settings sine-like. [NIST Digital Library of Mathematical Functions, Chebyshev trigonometric representation](https://dlmf.nist.gov/18.5.E1)

To retain more of the existing folds, project out each waveform's measured fundamental (`h = y − b*sin(θ)`) and normalize each residual to RMS `1/√2`. Crossfade the adjacent normalized residuals, normalize that mixture to the same RMS, and add it to a unit sine with weight `k`. Use the tanh landmark's harmonic-to-fundamental ratio, `k = √2 * rms(h₀) / b₀`, to set the harmonic level at each Drive. This gives the fundamental a fixed level and sets the same RMS across Shape at each Drive. A residual near zero can crossfade into a known harmonic to keep the controls continuous.

In a numerical trial of the residual method across 401 logarithmically spaced Drive values and 33 points per Shape interval, the highest sampled peak was +2.70 dB near 6.63× drive at Shape 5/6. At 8×, the fixed fundamental was 0 dB, the RMS was +0.63 dB across Shape, and the highest sampled peak was +2.39 dB. The trial used the same steady-sine model as the normalization table.

## Unison Behavior

On each main amp trigger, `m_subRunning` latches whether this voice is the unison master. With unison disabled, every voice is eligible. With unison enabled, only the selected master enables its sub; other voices' envelopes decay toward zero. The flag starts false and is an eligibility latch, not an indication that the current envelope is audible.
