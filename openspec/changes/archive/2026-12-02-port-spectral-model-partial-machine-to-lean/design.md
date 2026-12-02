## Context

Partial Machine feeds synthesis attenuation back into the state of the shared spectral tracker. The next hop uses that state for pitch takeover and matching. Deep Vocoder uses the same C++ tracker with scalar controls.

## Goals

- Validate the generated tracker on its own and switch Partial Machine with the composed Lean hop.
- Preserve hop cadence, ordinary tracking decisions, magnitude feedback, and rendering. Use a deterministic order for rare ties.

## Decisions

- Use bounded storage for ordered matching. Keep two score rows and a depth-first worklist for reconstructing the assignment.
- Use the existing Fourier transform and storage contracts. Lean owns the peak scan, synthesis writes, and state updates.
- Store the envelopes in the model. The renderer reads each envelope, renders with the reduced magnitude, then commits the feedback-adjusted envelope for the next hop.
- Keep the C++ entry points for the instrument, scope, and UI. Integrate the generated model and renderer together. Deep Vocoder uses the same generated extraction and matching with scalar slew, unity portamento, and a one-semitone density radius. Each surviving atom carries its pre-hop position through sorting, so an indexed voice follows that atom or clears its association if the atom is dropped.

## Risks and Trade-offs

Inspect the generated matcher and spectrum writes for copies and compare whole 1024-host-sample callbacks on iPad. Use targeted comparisons for wide density, overlapping peaks, phase continuity, and changes in pitch takeover caused by feedback.

## Migration Plan

Validate the matcher first, then extraction and tracking, then synthesis and streaming. Switch the production Partial Machine after the generated path passes the core and callback checks.
