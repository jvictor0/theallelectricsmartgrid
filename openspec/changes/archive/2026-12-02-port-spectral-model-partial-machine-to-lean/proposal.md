## Why

The spectral tracker and Partial Machine renderer share envelope state across hops. Generating both from Lean lets the app use the same state transitions that are checked and tested in Lean.

## What Changes

- Generate spectral peak extraction, ordered matching, atom tracking, and residual smoothing from Lean.
- Compose the Lean tracker with Lean Partial Machine synthesis and commit reduction feedback at the hop boundary.
- Use deterministic tie ordering and retain zero pitch shift at minimum depth.
- Switch Deep Vocoder to the shared generated tracker and remove the obsolete C++ spectral model.
- Validate production timing with 1024 host samples per callback.

## Capabilities

### New Capabilities

### Modified Capabilities

- `phase-vocoder` covers Deep Vocoder analysis and continued voice associations.
- `partial-machine` covers the generated hop, reduction feedback, and the actual pitch-depth range.

## Impact

The Lean DSP generator, Partial Machine DSP wrapper, visualizer inputs, core tests, and iPad measurements are affected. Deep Vocoder reuses the tracker with scalar controls and retains its note selection and UI entry points.
