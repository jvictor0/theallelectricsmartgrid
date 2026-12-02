# Building and reclaiming worktree output

Use the existing worktree and reuse its builds across edits, reviews, and retries.
Commands below run from the checkout root. From elsewhere, use
`make -C /absolute/path/to/worktree <target>` or
`make -f /absolute/path/to/worktree/Makefile <target>`; paths are resolved from
the Makefile, not the caller's working directory. The app Makefile also supports
`make -C JUCE/SmartGridOne <app-target>` and an absolute `-f` path.

## Shared build cache

Make builds use `~/.cache/theallelectricsmartgrid` by default, or
`$XDG_CACHE_HOME/theallelectricsmartgrid` when `XDG_CACHE_HOME` is set. Set
`SMARTGRID_BUILD_CACHE_DIR` to an absolute directory to choose another location.
Use the same writable directory in every worktree. Add that directory to the
active [Codex permission profile](https://learn.chatgpt.com/docs/permissions)
for sandboxed builds. To use a cache local to one worktree, set
`SMARTGRID_BUILD_CACHE_DIR="$PWD/build/cache"`.

The cache holds Lean toolchains, compiled Lake artifacts, downloaded Mathlib
archives, and JUCE source snapshots. CMake, Xcode, and Lake keep their build
directories under each worktree's `build/`, so branches can build independently.

### JUCE

App builds, `ios-deploy` (and `deploy-ios`), `clang-tidy`, and the MIDI and
visualizer test targets use a shared JUCE source snapshot keyed by the pinned
submodule commit. The first build uses the main checkout's Git objects when
available, or fetches that commit from the submodule URL. `make juce-deps`
prepares the snapshot and prints the source path. Treat the snapshot as read-only.

For JUCE development, Projucer, or opening the Xcode projects directly, run:

```sh
make juce-setup
```

This checks out the pinned submodule in the current worktree. Make builds prefer
an existing local JUCE checkout, including any local JUCE edits.

## Build and test

| Command | Default output directory |
| --- | --- |
| `make build` / `make run` | `build/xcode/macos/Release/` |
| `make build-sanitized` / `make run-sanitized` | `build/xcode/macos/Debug/` |
| `make ios-build` / `make ios-install` / `make ios-deploy` | `build/xcode/ios/Release/` |
| `make core-test` | `build/core/RelWithDebInfo/` |
| `make perf-build` / `make perf-test` / `make perf-run` / `make perf-sgrec` / `make perf-responses` | `build/tools/perf/Release/` (results in `build/results/`) |
| `make perf-ipad-build` / `make perf-ipad` | `build/tools/perf-ipad/Release/` (results in `~/Documents/SmartGridOne/perf.sqlite3`) |
| `make visualizers-test` | `build/visualizers/Release/` |
| `make midi-test` | `build/midi/Release/` |
| `make clang-tidy` | `build/clang-tidy/report.txt` |
| `make lean-test` / `make lean-dsp-test` | Studio build workspace, generated headers returned to `build/lean/generated/` |
| `make lean-dsp-codegen` / `make lean-dsp-codegen-test` | Studio build workspace, generated headers returned to `build/lean/generated/` |
| `make lean-inverse-codegen` / `make lean-inverse-test` | Studio build workspace, generated headers returned to `build/lean/generated/` |
| `make lean-dsp-generate` | Updates the headers in `formal/DSP/generated/` from build-tree generation |
| `make perf-ladder-build` / `make perf-ladder PERF_ARGS="9 4194304"` | Builds/runs the ladder comparison in `build/tools/perf/Release/` |
| `make perf-comb-build` / `make perf-comb PERF_ARGS="9 8388608"` | Builds/runs only the generated stereo/quad comb benchmark in `build/tools/perf/Release/` |

The CMake families also expose `core-configure` / `core-build`,
`visualizers-configure` / `visualizers-build`, and `midi-configure` / `midi-build`.
Each build reconfigures the same cache and builds incrementally; test targets
build first and run CTest with failure output. Use `JOBS=6` to change CMake build
parallelism (default 4), and `CMAKE_ARGS='...'` for additional configure options.
The core requires CMake, a C++17 compiler, Python 3, pkg-config, and libFLAC.
JUCE tests require macOS. When `ccache` is on `PATH`, the core, MIDI,
visualizer, and desktop performance builds use it automatically. Its default
store is `ccache/` under the shared cache directory, and `CCACHE_DIR` overrides
it. Use `CCACHE=` to disable the launcher. Hits depend on the compiler flags
and paths in the compile command, including the debug-info configuration.

Use `CORE_CONFIG=Debug`, `VISUALIZERS_CONFIG=Debug`, or `MIDI_CONFIG=Debug` for
separate debug test builds. Core tests default to RelWithDebInfo with assertions
enabled; do not disable assertions to speed up validation. Do not use
`CMAKE_ARGS` to override the configuration or binary directory behind Make's back.
For a focused core run after `make core-build`:

```sh
build/core/RelWithDebInfo/smartgrid_tests --test-case='SequencerUI:*'
```

Native app targets use `CONFIG=Release` by default; `CONFIG=Debug` selects a
separate build. Sanitized targets always use the project's Debug configuration,
which enables AddressSanitizer. Each Xcode configuration contains `DerivedData/`,
`Intermediates/` (including precompiled headers), and `Products/SmartGridOne.app`.
Make explicitly supplies these paths, including the product directory that the
generated Xcode projects otherwise override. Use these Make targets for the
contained command-line workflow; opening a project directly in Xcode uses the
IDE's own DerivedData preferences. `XCODE_FLAGS='...'` passes additional Xcode
options. Keep the path settings intact. Xcode app and iPad performance builds
compile into their worktree's own build directories.

`ios-install` uses the selected configuration's existing app and fails if it is
missing. `ios-deploy` builds successfully before installing and launching;
`deploy-ios` is its alias. Direct `scripts/ios_deploy.py` defaults to the canonical
iOS Release product; pass `--app` for another configuration. Device overrides and
setup are described in [ipad-tools.md](ipad-tools.md).

Run only one build/test at a time per output directory, including across separate
Make processes. Use separate configurations or an explicitly chosen build
directory for simultaneous builds with different options. A fresh build or an
output location outside the worktree needs a concrete technical reason; do not
create a new `/tmp` tree for each edit, review, or retry. Historical audit and
experiment documents retain their original commands and evidence paths.

## Performance benchmarks

`make perf-test` builds the separate optimized Release harness and smoke-tests
component, encoder matrix replay, and full SynthRig workloads. `make perf-run`
records serial repeated timings in ms CPU/sec audio, without launching the app.
See [the benchmark guide](../private/test/perf/README.md) for workload selection,
input captures, measurement boundaries, and before/after comparisons. These
targets do not change the core tests' assertion-enabled configuration.

For an SGREC performance investigation, run
`make perf-sgrec SGREC_ARGS='"/path/to/jam.sgrec" --callback-frames 512'`.
This validates and replays the whole control timeline, saving CPU/wall timings
for each callback-sized window and percentile/worst-callback summaries. Supply
the callback size from the app's audio route log; SGREC storage blocks are not
device callbacks. See the [SGREC benchmark guide](../private/test/perf/README.md#sgrec-control-timeline-replay)
for duration limits, serial repeats, output files and interpretation limits.

## Lean specifications

Lean commands from this repository run through the native macOS queue on
`ssh studio`. Install the worker with `python3 scripts/lean_studio.py install`,
then run `make lean-setup` and `make lean-cache` to populate its pinned toolchain
and Mathlib cache. The Studio needs access to the dependency sources or an
existing cache for the same toolchain and manifest.

From any worktree, use the existing entry points.

```sh
make lean-test
scripts/lean.sh build DSP
scripts/lean.sh env lean -DwarningAsError=true formal/DSP/Audit.lean
python3 scripts/lean_studio.py --detach make lean-dsp-test
python3 scripts/lean_studio.py status
python3 scripts/lean_studio.py wait JOB_ID
python3 scripts/lean_studio.py cancel JOB_ID
```

The trusted Codex project config gives the workspace sandbox proxy access to
the Studio at `192.168.1.79`. The queue client uses that proxy with the existing
`studio` SSH alias. Set `HostName 192.168.1.79` in that alias and verify the
Studio's SSH host key before using it from Codex. Run
`python3 scripts/lean_studio.py status` to check the connection.

For the standalone AHD models, run `scripts/lean.sh build AHDModel`.
This optional target includes the model axiom audit.

Submissions include the current tracked files and non-ignored new files,
including uncommitted edits and deletions. For `make lean-test`, the submitter
also includes the historical encoder sources pinned in `formal/Encoder/head.json`.
The submitter and the Studio audit both check those sources against the manifest's
SHA-256 hashes. A file under `build/lean/scratch/`
that is passed as an argument is included. List additional scratch inputs in
`SMARTGRID_LEAN_INPUTS` if the check needs them. Standalone Lean commands,
including `env lean --run`, build their imports on the Studio. Direct checks can
return compiler outputs under `build/lean/scratch/` or `build/lean/generated/`
using Lean's output flags. For files written by Lean programs, pass a
`--return-output PATH` option to `lean_studio.py` before `lake` for each file.

The queue runs one submission at a time, including all steps of a Lean Make
target. The worker reuses its private Studio build workspace and shared caches.
It starts Lake with 16 workers and gives each project Lean compiler four threads.
Veil needs a worker to record proof results while elaboration waits for them.
The native watcher samples the process group from source sync
through build completion. It defaults to a 128 GiB budget and retries once at
160 GiB after a job-budget stop if system pressure is normal. Set
`SMARTGRID_LEAN_MEMORY_MIB` for a different initial budget. The watcher pauses
starts during memory pressure and stops the active group at critical pressure.

The CLI waits for completion by default, forwarding stdout and stderr
separately. Disconnecting from SSH or interrupting a wait leaves the job on
the Studio. The job ID and returned files are recorded locally under
`build/results/lean-studio/`. Generation targets return new and changed headers
from their `formal/` output directory. If a file changed in the calling worktree
while a generation job ran, the result directory retains the Studio outputs
and a patch for review.
If the worker crashes, check the recorded process group with `status` and
confirm the old build is idle before running
`python3 scripts/lean_studio.py unlock --force`.

`make lean-test` checks the reusable DSP filter proofs, encoder and phase-time
Lean/Veil state machines, contract proofs, proof axioms, and C++ source references.
Model coverage and proof boundaries are documented in [formal/DSP/README.md](../formal/DSP/README.md),
[formal/Encoder/README.md](../formal/Encoder/README.md)
and [formal/PhaseTime/README.md](../formal/PhaseTime/README.md).

`make lean-dsp-test` runs the DSP proofs and axiom audit plus a native executable
smoke test of the generic one-pole, SVF, morph and ladder filters with
`Float` (and `Float32` for the one-poles). The full `lean-test` target also
includes this executable check.
The filter arithmetic and state updates are shared by the executable cores and
the real-number proofs;
the smoke test does not establish floating-point error bounds.
It also checks the standalone C++ processor generator, compares native Lean/C++
execution, and compares every header emitted by `GenerateDSP.lean` with its
checked-in copy. Test-only headers live in `build/lean/codegen-test/fixtures/`.
The check covers scalar and `Generic<Number, Size>` headers. The generic
headers use the app's `MultiChannelNumber` at widths 1, 2, 3 and 4 with `float`
and `double`. Run
`make lean-dsp-generate` to refresh those headers for review. See the
[codegen guide](../formal/DSP/Codegen/README.md) for the supported Lean subset and
the distinction between model proofs and code-generation tests.

The app's delay/reverb damping filters and SVF consumers include the checked-in
generated TPT headers. CMake targets and both Xcode projects include
`formal/DSP/generated` and compile with `-fno-fast-math -ffp-contract=off`, matching
the codegen arithmetic contract. Explicit `FusedMultiplyAdd` calls remain fused.
App builds consume the checked-in C++ headers without invoking Lean.

`make lean-inverse-generate` refreshes the checked-in Theory of Time inverse
reader and writer. `make lean-inverse-test` builds their model equivalence
proofs, checks regeneration, and compares reads from native Lean, generated
C++, and the frozen inverse. `make lean-test` includes these checks.

## Measuring a Lean processor

Use `make response-survey-plan` to price a finite noise survey and `make response-survey` to train a byte-bounded table and audit its coverage. The [survey guide](../scripts/response_survey/README.md) describes the processor interface, Metal runner, regional queries and replay.

## Cleanup and completion

When keeping a worktree, `make clean` removes these complete disposable trees,
including every configuration, CMake cache, generated JUCE overlay, Xcode cache,
intermediate, product, and clang-tidy report inside them:

```text
build/core/             build/visualizers/       build/midi/
build/xcode/macos/      build/xcode/ios/         build/clang-tidy/
build/tools/
```

Cleanup does not invoke Xcode, accept output-path overrides, or remove the whole
`build/` directory. It checks all targets before deletion and refuses symlinked
target directories or ancestors. Source files, pinned `third_party/` dependencies,
`scripts/.venv-ios`, legacy build directories, external `/tmp` output, global
DerivedData, and other worktrees are outside its scope. Never run cleanup while
a build/test uses those directories.

Keep unique experiment results, recordings, and logs worth preserving under
`build/results/` (ignored and preserved by `make clean`) or outside disposable
build trees. Move any needed CTest logs out of their build tree before cleaning.

At completion, finish validation and land through the repository Git workflow.
Preserve unique results and other needed ignored files outside the worktree,
then archive/remove that worktree through its owning tool. Codex uses
`archive_worktree`; its snapshot does not preserve ignored output. If this task
initialized submodules, deinitialize those clean dependencies before archiving
because the managed archive tool does not accept initialized submodules. Do not
run a redundant `make clean` immediately before removing the checkout.
