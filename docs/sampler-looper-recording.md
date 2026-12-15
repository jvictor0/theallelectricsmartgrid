# Sampler-Looper Recording

Each voice can capture a trio lane, save the loop-aligned recording as a WAV,
and reload its recording directory into an `AudioBufferBank`.

## Recording Sources

Recording is routed through `RecordingConfig`. A track's source selection chooses
which trio's same-lane voice should provide audio. For example, lane 2 on a track
configured for `Water` records Water lane 2's output into that track's own
recording buffer. A voice can select one of the internal trio sources:

- `Water`
- `Earth`
- `Fire`
- `None`

Internal recording uses `RecordingBufferWriter` on the selected source voice to
fan out source samples to every active destination `RecordingBuffer`.

> **Not yet implemented:** external sampling. `RecordingConfig::Source` currently
> exposes only the internal trio sources (`Water`/`Earth`/`Fire`/`None`); there is
> no external source. A future extension could add an external source writer that
> feeds selected destination buffers, which then persist into sample directories
> and reload sample banks after saved files appear on disk.

`RecordingManager` coordinates recording by voice or by trio. It resolves each
voice's selected source writer, starts or stops the voice's own recording buffer,
and registers or deregisters that buffer with the source writer.

## Recording Buffers

`RecordingBuffer` is a mono in-memory capture buffer. It has a fixed capacity and
an explicit state machine:

- `Idle`
- `Recording`
- `Done`
- `Error`

On start, a buffer in `Idle` clears previous audio and stores the current absolute unmodulated
global phase from `TheoryOfTime`. While recording, the selected source
voice's `RecordingBufferWriter` pushes one sample into every registered
destination buffer each audio tick. On stop, the destination buffer stores the
stop position and computes how the captured span relates to the available
`TheoryOfTime` loops.

This start/stop phase information is what lets a recording become a loop rather
than a raw slice of audio. If the recording span does not map cleanly into the
supported loop range, the buffer enters `Error` instead of producing a file.

## Loop-Aligned Persistence

When a recording is persisted, `RecordingBuffer::WriteToFile()` writes a mono WAV
through `MultichannelWavWriter`.

The write is phase-aware:

- If recording starts and stops within the same global-loop turn, the file is
  padded before and after the captured audio so the result fills the loop.
- If recording wraps across the global-loop boundary, the wrapped tail is written
  first, silence fills the gap, and the beginning of the capture is written last.
- If the chosen loop requires multiple repeats, the same loop-aligned material is
  written repeatedly.

The result is a sample that fits exactly one full loop of the selected time
relationship.

## Sample Directories

Sample directories are relative to the configured sample root. A track with an
existing sample directory writes its recording into that directory. A track
without an existing directory can create a timestamp-named directory under the
sample root (of the form `YYYY-MM-DDTHH-MM-SS_voiceN`) and use that directory as
its sample bank.

Recorded files use the name form `_recording_NNNNN.wav`. The number is one greater
than the highest existing `_recording_NNNNN` index in the target directory
(`FindNextRecordingFileIndex`), so each recording is appended as the next sample
in that directory.

Multiple tracks may share one sample directory. After recording, the system
reloads known sample directories instead of trying to identify every track that
points at the changed directory. Reloading is inexpensive, and the simpler rule
keeps shared-directory behavior predictable.

`AudioBufferBank` stores each loaded sample with its source file name. Directory
reloads can reuse buffers whose file names are still present and add newly recorded files.

## Related

- [Source Machine](source-machine.md)
- [I/O Task Thread](io-task-thread.md)
- [Theory of Time](theory-of-time.md)
- [State Saver](state-saver.md)
