# The Nonagon (Sequencer)

The Nonagon sequences nine voices in three trios. The C++ host advances Theory of
Time, packs the accepted clock and panel settings, and invokes the generated Lean
processor. Panel settings and their patch keys live in the C++ host.
[Host](../private/src/TheNonagon.hpp) · [Processor](../formal/Nonagon/Processor.lean)

## Sample flow

1. Theory of Time advances one sample. The clock keeps moving while transport
   runs or a voice gate is still high.
2. On a clock change, initialization, or a stopped host frame, Nonagon passes the
   accepted tick span and current settings to the processor. It accepts logic
   matrix edits, refreshes the harmonic sheaf when needed, and evaluates pitch
   and trigger decisions in the accepted grid.
3. Every sample updates audio and pre-mute display gates and sends signed
   phase and release deltas to the AHDs. The generated playback step records
   forward cell crossings and reads the saved envelope stage on rewind.
4. The host exposes gates, held pitch, and timbre. It records forward attacks
   and gate ends in the note writer.

Transport restart closes old notes and presents a fresh tick-zero crossing
with one nominal forward step and zero phase modulation.

## Voice timing and loop rhythms

A trio's voice cell width is the greatest common divisor of the global period,
the selected arp clock period, and the periods of its read loops, in global
ticks. A note gate occupies half a voice cell. An AHD captures the cell width in
global phase units on attack and uses it to scale hold.

Each of the six input bits now has an editable loop rhythm, defaulting to a full cycle on and a full cycle off. Rhythm edits hold until that loop's next modulated tick and do not create synthetic sequencer changes. The left rhythm and right ancestor-reset pages are available in Wrld.Bldr's TheoryOfTimeRhythm mode; see [Controller Integrations](ui-controller-integrations.md).

## Trio octave and spread

The host packs each voice’s trio octave and spread into the generated settings. A held note carries the resulting octave offset together with its harmonic pitch and section.

---

## Note writer

The `NonagonNoteWriter` acts as a bridge between the core sequencer logic and the outside world (like MIDI out or UI piano rolls). It records `EventData` containing the voice index, pitch, wrapped unmodulated global phase position, and extra timbres. Unmodulated global cycle crossings split held notes at the display-loop boundary.

---

## Related

- [Sequencer UI State](sequencer-ui-state.md) — Published inputs and forward pitch queries outside the audio thread, including current implementation limits.
- [Theory of Time](theory-of-time.md)
- [LameJuis](lamejuis.md)
- [Legacy Multi-Phasor Gate reference](multi-phasor-gate.md)
- [Glossary](glossary.md)
- [Nonagon rewrite follow-up](nonagon-follow-up.md)
