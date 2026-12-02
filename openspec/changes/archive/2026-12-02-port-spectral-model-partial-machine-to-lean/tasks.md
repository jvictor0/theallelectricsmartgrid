## 1. Ordered matcher

- [x] 1.1 Generate the bounded two-row matcher and compare decisions against the C++ matcher.

## 2. Spectral model

- [x] 2.1 Port peak extraction, Hann fitting, and residual measurement.
- [x] 2.2 Port tracking, lane mapping, and residual smoothing. Compare hop state with the C++ reference.

## 3. Partial Machine

- [x] 3.1 Generate quad spectrum synthesis and feedback. Validate the two-hop pitch takeover and quiet residual cases.
- [x] 3.2 Compose and switch the production hop and verify the audio and UI entry points.
- [x] 3.3 Run generated DSP and app tests and check 1024-host-sample callbacks on iPad.

## 4. Spectrum and panning performance

- [x] 4.1 Generate packed quad spectrum writes, share pan intermediates, and prepare fixed residual bin coordinates.
- [x] 4.2 Verify generated writes and rendered output, then repeat paired iPad measurements at 1024 host samples.

## 5. Deep Vocoder

- [x] 5.1 Reuse generated peak extraction and matching with scalar slew controls and remap held voices after each hop.
- [x] 5.2 Migrate spectral and vocoder tests to the generated paths and remove the handwritten tracker.
- [x] 5.3 Verify tracking, trigger, UI, and sample-rate behavior on the production paths.
