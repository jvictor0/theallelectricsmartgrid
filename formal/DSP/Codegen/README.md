# Lean processors to C++ structs

The [tuned comb runtime](../Filters/TunedDecayComb/Runtime.lean) owns the delay
ring and crossfade schedule. Its app wrapper dispatches the generated tuning
actions and adapts snapshots to the UI. Standalone comb branch, tuning, and
response exports also serve the native comparison tests. The comb and
Schroeder delay filters use `CircularBufferGeneric` storage.
Its `MultiChannelArray` indexes a frame normally with a scalar. With packed
indices it takes lane `ch` from frame `indices[ch]`. Several reads with shared
circular offsets can be gathered together, computing the starting address once
per lane. Lean selects the offsets for the reverb's cubic read.
Stereo and quad processing, tuning, response and ring wraparound are covered
by native Lean/C++ comparisons. See the [delay proof and integration
overview](../README.md#delay-filter-codegen-and-app-integration).

[SquiggleBoyQuadReverb.hpp](../../../private/src/SquiggleBoyQuadReverb.hpp) exposes the
192 kHz reverb API. Its constructor and `ComputeCoefficients` take a
`LogicalSpec` with per-channel delay in samples, linear feedback, damping base
in cycles per sample, damping width, and tanh input gain. `Process` takes a quad
audio sample and returns the quad output. The processor retains the delay and
filter histories across coefficient updates.

[The Lean runtime](../Filters/SquiggleBoyQuadReverb/Runtime.lean) defines the
owning state, initialization, tuning, and sample schedule. Diffusion stores
each stage at its declared capacity in a fixed product. The common emitter
lowers the [Schroeder stages](../Filters/SchroederAllPass/Storage.lean) and their
parent together. Lean computes the tap ages, cubic interpolation, and all-pass
recurrence. Native storage operations access the rings.
The main delay uses the same [cubic read](../DelayBuffer/Quad.lean) with a
packed conversion of its four requested delay lengths. Each all-pass stage owns a
[wandering random LFO](../WanderingRandomLFO.lean) per lane and a delay ring.
The reverb gives each clock a distinct seed and a peak offset of 128 samples. Every 32 samples, the
stream draws an exponential speed with a mean of one knot per 1,920,000 samples
and applies a 48,000-sample one-pole to the speed. It evaluates the spline at
frame boundaries and linearly interpolates between those values.
The common emitter generates the framed and sample-rate LFO initializers and
steps. Lean owns both SplitMix64 seed streams, speed updates, knot traversal,
and interpolation. Normal `StateM` record updates write the phase and countdown
in place, and separate generated calls handle speed refresh, knots, and frame
renewal. The reverb calls the scalar LFO actions through `DSP.focus` and
gathers their outputs in Lean. The app selects a reverb export for the
sample precision and frame mode.
See the [framed spline proofs](../SmoothRandomLFO/FramedProofs.lean).
The fixed-tap transfer proofs describe an analytical reference.

The arithmetic evaluator lowers the mixer, saturation, damping cutoffs, and
cubic interpolation. The delay codegen test compares reverb output and spline
knot crossings against native Lean in float and double.

The generated filters are under [generated](../generated): the ZOH and TPT
one-poles, TPT highpass and base-width band, `TPTSVF`, `MorphingTPTSVF`, the
three `TPTSVF4Pole` variants, `TPTLadder` and `LinkwitzRileySplitter4BandGeneric`. Each is a
standalone C++17 header with nested `State` and `Input` records, stored
`m_state`, and `void Process(Input& input)`. Compact processors expose current
observations in a separate `Output m_output`; coefficients and recurrence
memories stay in `m_state`. The ZOH one-pole retains `m_state.m_y` because its
output is itself the recurrence memory. Headers have no Lean runtime dependency. Delay and reverb now use `TPTBaseWidthGeneric<float, 4>` through
the app wrapper [TPTBaseWidthFilter.hpp](../../../private/src/TPTBaseWidthFilter.hpp);
the app also uses generated SVFs in the source mixer, both shape machines,
the Naive Reupping Ladder's band-pass envelope followers, and the physical-modeling source.
[TPTSVFFilter.hpp](../../../private/src/TPTSVFFilter.hpp) preserves the app's
`SetCutoffAndResonance` mapping: natural frequency in cycles per engine sample,
clamped to 0.499, and `Q = 0.5 * 11^resonance`. Q is per section in the four-pole
high-pass cascade. Thus zero resonance gives -6.02 dB per section at cutoff
(-12.04 dB for the cascade), not a Butterworth -3 dB convention. Generated coefficient and morph trig now use
`Math4096` instead of `Math`, and arithmetic uses explicit FMA. Physical modeling
uses the generated quarter-circle LP/BP/HP morph with its input clamped to [0, 1].
Snapshots compose power responses; saturation, envelope and sample-rate reduction
remain outside these linear response plots. The separate
[CoupledProcessor.hpp](../generated/CoupledProcessor.hpp) exercises the
`State × Output` form, nested coefficients and two interacting state variables.

The splitter and multiband saturator are exported only as `Generic` headers. The other filters also have a `Generic` header, such as
[TPTSVFGeneric.hpp](../generated/TPTSVFGeneric.hpp), parameterized by
`Number` (`float` or `double`) and `Size`. These include the app's
`MultiChannelNumber.hpp`; add `private/src` to the compiler's include path.

The backend in [Cpp.lean](Cpp.lean) reads an elaborated Lean function and its
record definitions. It does not contain a one-pole arithmetic template.

The response-bearing filter headers also contain a coefficient-only nested
`Snapshot` and static squared-magnitude response methods, alongside its
processing state and `Process`. Scalar and Generic headers have the same
organization. Single-output filters use `MagnitudeSquared`; the SVF provides named methods for its lowpass, bandpass, highpass, notch, and all-pass outputs. The responses
are generated from the same Lean definitions used in their proofs. See the
[response proof walkthrough](../Filters/Responses/README.md) for the transfer
connection, cascade/mixing/feedback composition, tuning contracts and endpoints.

## Sampled UI and coherent snapshots

The `snapshotWith` clause of `#generate_cpp_sampled_filter` and `_generic` exports
a Lean `State → Snapshot` function as `MakeSnapshot()`. The tuner returns only
the next state. [StateResponse.lean](../Filters/StateResponse.lean) defines the
installed-coefficient snapshots and response kernels. Its proofs connect the
one-pole and SVF responses to the ideal warped-gain formulas under exact
arithmetic.

Composite processors can export a read-only state action, as the comb and
physical-model processors do. `HasSnapshot` lets the Lean composite call its
children's snapshot functions. The sampled history calls the generated reader
on capture. The ideal-response specifications in
[Capture.lean](../Filters/Capture.lean) use paired preparation for their
specification-derived responses.

The shared [GeneratedFilterUI.hpp](../../../private/src/GeneratedFilterUI.hpp)
adapts the raw record and selected function to `TransferFunctionGeneric`. It
supplies lane metadata and prepared-frequency conversion. It has no virtual
snapshot or complex-response requirement. Evaluation uses the generated filter's
chosen numeric precision; the existing sampler stores float power values.

A single-response generic sampled filter can add
`prepareUIWith prepare evaluateWith evaluate`. The generated preparation takes
the raw snapshot and returns a UI-only record. The generated evaluator reads
that record with the usual frequency input. The UI prepares the sampled cohort
before evaluating the frequency grid.

```cpp
using Filter = OnePoleTPTLowPassGeneric<float, 3>;
Filter filter{};
Filter::UIState ui;
SampledSnapshotWriter<Filter::UIState> writer;
writer.Bind(&ui);
filter.ComputeCoefficients({Filter::Vector::Splat(0.01f)});
filter.PopulateUIStateSample(writer);
```

Call the writer at the normal audio cadence; it preserves the existing host-frame
and random sampling policy. The all-tap SVF exposes `LowPassUIState`,
`HighPassUIState`, `BandPassUIState`, `NotchUIState`, and `AllPassUIState`.
`TPTSVFLowPassGeneric`, `TPTSVFHighPassGeneric`, `TPTSVFBandPassGeneric`,
`TPTSVFNotchGeneric`, and `TPTSVFAllPassGeneric` are separate generated audio
specializations (with scalar counterparts), one header per export. Each saves
only its selected tap and exposes `MagnitudeSquared` and `UIState`. They use
the shared Lean `Processor.mapOutput`, with a simulation proof for each selection;
there is no tap-selection logic in the backend.

`GeneratedFilterView<Filter, &Filter::MagnitudeSquared>` adapts a selected
processor to a composable response `Snapshot`. The app wrappers do this for
their LP/HP/BP filters. A handwritten composite can store these snapshots,
capture children in one callback, and multiply their power responses for a cascade.
Lean nested filters continue composing their own snapshots and kernels directly.
Parallel sums and feedback still need phase during algebraic derivation; their
final generated kernel is squared magnitude, not a product of branch powers.

The sampled UI now carries powers throughout, including order statistics, and
plots `10*log10(power)`. Legacy handwritten complex helpers remain for internal
phase-sensitive composition and reference tests. The app's mastering crossover
uses the generated LR splitter. The old
handwritten crossover and generated `LinkwitzRileyCrossover` have been retired.

`LinkwitzRileySplitter4BandGeneric` uses the separate processing/tuning/snapshot
export. It has static `MakeSnapshot(spec)`, with no `UIState`, sampled publisher,
or emitted response kernel. Consumers such as the multiband saturator own the UI
and compose the splitter snapshot into their response. The splitter's Lean response and
reconstruction proofs remain available for that composition.

## Authoring and generation

Author a pure function of one of these shapes, using named records:

```lean
def step (state : State) (input : Input) : State := ...
def process (state : State) (input : Input) : State × Output := ...
```

An export can run an ordinary `StateM` action and project its result into either
form. The evaluator unfolds the state transitions and preserves reads of the
old value before storing the returned state. A field of type `Vector A n`
with a closed capacity uses indexed storage. `Vector.ofFn` over that field emits
one counted loop and `Vector.get` reads at a bounded index. Finite function fields
can also be applied at runtime indices. `Fin n → Bool` uses a packed word for up
to 64 entries and a fixed array of words for larger tables. In bounded exports a
Boolean tabulation emits a counted loop. Other `Fin n → A` tables retain their
existing layout and support runtime access to the corresponding array.
Functions indexed by a fieldless enum use its constructor order for the table
layout. Native callers supply a valid constructor tag.
An `Option A` field stores a presence flag and the payload. The evaluator uses
the same two fields to read options from generated records and native calls
such as PVDR's heap pop.

[`DSP.Gather`](../Channels/Gather.lean) takes a lane-indexed read of packed
values. Output lane `i` is lane `i` of the result of calling that read with
`i`. A callback can use different object and sample indices on each lane.
The common packed lowering emits the individual bounded reads and assembles
them into one `MultiChannelNumber`.

A packed state action can declare `{R : Type} {lanes : Nat}` before its
instances. The export binds `lanes` to the C++ template parameter `Size`.
`Fin lanes → A` inputs and state fields are borrowed lane arrays. A gather over
that bound emits a lane loop and can gather a product of packed results from
one callback. Packed delay ages use the same bound for their unsigned indices.

Use `PackedIndex lanes bound` for one bounded index per lane. It lowers to
`MultiChannelNumber<std::uint32_t, Size>` with its Lean bound erased.
`GatherScalars` packs the return values of a lane-local callback. The callback
can return fixed-precision scalars when the destination uses the same precision.
`ReadLane.read` can select a scalar directly from a packed value in storage.
The wavetable gather takes packed level and sample indices and uses these
operations to load only the requested channel at each address.

For local scalar scratch space, [Scratch.ofFn](Scratch.lean) uses a literal
capacity and a runtime count with a proof that it fits. The initializer takes
a `Fin count` and fills those slots in order. A read requires proof of both
the capacity bound and the slot's initialization. The emitter allocates the
stack array and initializes only that prefix. It rejects copies and escapes
of the scratch buffer.

`#generate_cpp_effect` compiles a `StateM` action over a borrowed native
storage view. Binds sequence native reads and writes. The emitter validates
that effects use the current storage and that branches retain it. A loop
threads the latest handle through its step. The generated `Process` returns
the action's value using the same scalar and aggregate layouts as a pure view.
`PUnit` produces a `void` method. Actions that use const storage methods
can take a const storage view. Mark a borrowed-storage effect export
`callable` before its other modifiers to preserve calls to it from subsequent
borrowed-storage exports. The caller includes the callee's header, passes
the current storage by reference, and erases proof arguments. The native
compiler chooses whether to inline the C++ call.
Native clock arithmetic stores `Int` in `int64_t` and `Nat` in `size_t`.
Runtime additions, subtractions, multiplications, divisions, remainders,
greatest common divisors, and narrowing integer casts use proof-bearing
`Codegen.Index` operations in every export. Closed arithmetic on literals
is evaluated at generation time, and the resulting literal must fit its
native representation. Signed floor division and remainder use Lean's
Euclidean convention with a proven positive divisor. Natural subtraction
requires proof that the difference is nonnegative. Explicit saturation
in `Index.saturatingToNat` clamps negative indices to zero, as in Lean.
The fixed-width `Float.toInt64` conversion truncates toward zero, saturates
at the signed 64-bit limits, and returns zero for NaN. `Int64.ofInt` and
`Int64.toInt` preserve the value within the native representation.
A closed `BitVec n` up to 64 bits uses one unsigned native word. Bitwise
operations preserve the logical width, and out-of-range shifts and bit
tests produce zero and false respectively.
`Word32Lanes` uses the same bit-vector lowerings with
`MultiChannelNumber<std::uint32_t, Size>` in packed exports. Each lane wraps
independently and converts to the sample precision through `Convert`. The
lane index primitive returns the corresponding index in each lane.

The [native allowlist](NativeBindings.lean) binds Lean names to storage types
and methods, existing C++ records, and numerical and packed operations. Both
scalar calls and packed arithmetic class fields use this list. The common
emitter handles language constructs such as casts, branches, and finite loops
and interprets the registered lowerings for the selected number type.

Lean checks the proof arguments of the operations in [Index.lean](Index.lean).
The emitter erases those arguments and lowers the operations directly.
`Index.addFin` additionally requires a static result bound within the
native index range. Unsigned index operations that rely on a 64-bit word
emit a compile-time size check. A borrowed storage export that assumes
a proof about its input or state must declare
`#generate_cpp_effect name with_contract as ...`. The native caller
establishes that contract.

The bounded backend also carries a Lean `Rat` as its reduced signed
numerator and positive signed denominator. Addition, subtraction, and
multiplication require a result range proof at
[`Codegen.Rational`](Rational.lean). The native implementation uses wider
intermediates, normalizes the result, and erases the proof before narrowing
the two words. Comparison stays exact. `Rational.toFloat` converts each word
to binary64 before dividing, with the same evaluation order in Lean and C++.

Add `scalar_inputs` before `as` on a borrowed storage export whose input record
contains only scalar fields. The Lean function still takes a record. Its C++
`Process` takes those fields as individual value parameters in declaration
order. This keeps the caller from creating a temporary record when the native
compiler keeps the procedure out of line.

`#generate_cpp_state` takes an input-to-`StateM` definition and emits a
`Process` method over a mutable C++ record with the Lean fields. An input of
type `PUnit` omits the C++ input parameter. `get` saves old values, `set`
installs a record, and `modify` and `modifyGet` write changed fields within
the branch that updates them. Finite monadic folds carry the same storage
through each iteration. A previously exported `#generate_cpp_state` action
can be called directly from another action. Add `outlined` before `as` to
keep its code in a separate function, or add `owning` to emit the state layout
alongside the method. These state exports take their generated `Input` record
by const reference.

`#generate_cpp_state_generic … outlined` keeps a packed state action out of line.
A generated caller must use the same sample type, width, and arithmetic instances.
Use `scalar_inputs` with or without `outlined` to pass scalar or packed sample fields by value.

Use `#generate_cpp_state … borrow_input as …` when the input borrows data
from another processor. It emits a templated read-only input view and takes
the caller's state by reference. Add `owning` after `borrow_input` to emit a
concrete `State` record when the generated layout implements the operations
the action needs.

When a branch installs a `Vector.ofFn` into an indexed state field, the
emitter can fill that field directly. It saves the tabulation inputs and
other pending field values before the first store. During the loop, reads
whose saved state origin overlaps the destination use the saved storage.
Reads from disjoint fields can still borrow their current storage. A branch
that retains the current array emits no array assignment. Production exports
set `dsp.codegen.requireDirectTabulation`, which rejects any state tabulation
that would otherwise allocate a temporary destination and copy it back.

`#generate_cpp_view_callable` exports a pure call that other generated
functions can invoke. A compatible aggregate field can be passed by const
reference. The emitter tracks state writes at generation time and uses a
saved value when an intervening write may invalidate the reference. Scalar
fields are passed by value. Packed and constructed fields are materialized
when their layout cannot be passed directly to the view.

`DSP.focus` runs a child action on one field of its parent. The emitter checks
the getter and setter and passes the field by reference. Use it to access a
child filter or a ring and to read small fields of a state that contains native
storage. `DSP.focusWith` applies the same rule to a transition with a proof
about the selected child. The emitter erases the proof and keeps the child
as the receiver for native storage and generated adapter operations.
The `owning` forms of `#generate_cpp_state` and `#generate_cpp_state_generic`
emit the layout, including fixed products and registered native members.
Native layout registrations can use static type parameters such as capacity
and can refer to the generic sample type and channel count when available.

Mixed-precision state actions use `Widening` and `LaneOps`. The generic
arithmetic parameter `R` becomes `MultiChannelNumber<Number, Size>`. Its
associated `WideType R` becomes `MultiChannelNumber<double, Size>`, and their
associated scalar types become `Number` and `double`. Explicit precision
changes use `Convert`, and explicit scalar broadcasts use `Splat`. The real
interpretation uses real numbers at both precisions with identity conversions.
For a packed module, `laneCount R` comes from its `PackedLayout R` instance.
The generic export uses the same compile-time `Size` for lane indices, storage
and gathers. PolyXFader uses one state action for the trio and quad knob banks.

`#generate_cpp_view_into` writes a pure record result into a compatible output
view. The emitter snapshots the result before writing, so the input and output
can refer to the same state record.

`#generate_cpp_view` accepts `always_inline` before `as` when a measured native
call boundary warrants forcing the compiler to inline `Evaluate`.

For composition, prefer `State × Output`: persistent coefficients and recurrence
memories belong in `State`; current-sample observations belong in `Output`.
The parent keeps child memories, consumes child outputs locally, and returns
only the observations it exposes. The backend unfolds this Lean composition
and removes unused pure temporaries. There is no runtime tap mask or separate
C++ implementation of a child filter. Returning all child taps inside the
parent's state would make their stores observable again.

Existing proved models can retain their richer state representation.
[Processor/Compact.lean](../Processor/Compact.lean) supplies `compact`, which
saves the persistent fields and restores an equivalent model state before its
next step. A simulation proof must show that the omitted observations cannot
affect that step. The existing `Processor.run_simulation` then identifies the
entire output stream, including for arbitrary initial histories and inputs.
This is a Lean representation change, not a backend permission to ignore
returned fields. Arithmetic and FMA order still come from the original step.

The SVF/LR/multiband `Runtime` modules establish this pattern. Restored SVF taps
and splitter leaf observations are dummy zeros that disappear during export;
the recurrence never reads them. Tuning, prepared installation and reset
commute with the state projection. The multiband output retains the exact
before/after saturation values consumed by C++ meters. Differential tests
continue running the original model and compare every retained memory and
exposed observation against generated execution.

The original proof models use the first form, with observations stored as fields.
Production filters export their compact `Runtime.process` adapters. The TPT
one-poles, base-width filter, morph, four-pole cascades and TPT ladder use this
pattern in [Filters/Runtime.lean](../Filters/Runtime.lean). The
[Naive Reupping Ladder adapter](../Filters/NaiveReuppingLadder/Runtime.lean)
uses it as well. Their `simulation` theorems transfer complete executions
through `run_simulation`. The `prepare_save` theorems identify tuned memory
and captured snapshots. ZOH's output remains stored once as true history. Float-specialized wrappers choose executable binary64 arithmetic. [GenerateDSP.lean](../../GenerateDSP.lean)
exports them, for example:

```lean
#generate_cpp DSP.TPTSVF.Runtime.processFloat as TPTSVF to "build/lean/generated/TPTSVF.hpp"
```

For multichannel output, export the same generic step directly:

```lean
#generate_cpp_generic DSP.TPTSVF.Runtime.process as TPTSVFGeneric to "build/lean/generated/TPTSVFGeneric.hpp"
```

This interprets the step's arithmetic parameter `R` as
`MultiChannelNumber<Number, Size>`. Its arithmetic instances become vector
operations, literals become `Vector::Splat`, and `IfLess.ifLess` becomes
`Vector::IfLess`. All coefficients, state and output fields of type `R` are
per channel. Fixed `Fin n → R` state dimensions remain `std::array<Vector, n>`;
the state dimension and the channel count are independent.

The generic export uses the same recurrence as `stepFloat` and the lifted
proofs. It takes no proof arguments and retains the scalar exporter's tested
compiler boundary.

For a filter with a response, export processing and response together. The
native allowlist supplies the frequency record binding.

```lean
#generate_cpp_filter_generic DSP.OnePoleZOHLowPass.step
  response DSP.OnePoleZOHLowPass.Snapshot.magnitudeSquared
  as OnePoleZOHLowPassGeneric to "build/lean/generated/OnePoleZOHLowPassGeneric.hpp"
```

The response has shape `Snapshot R → ResponseFrequency R → R`. The filter
export assembles the two Lean definitions in one C++ struct, with nested
`State`, audio `Input`, and coefficient `Snapshot`. Its `Frequency` alias refers
to `::ResponseFrequencyGeneric<Vector>` from the app's
[ResponseFrequency.hpp](../../../private/src/ResponseFrequency.hpp). There is
no separate response struct or generated frequency copy. `#generate_cpp_filter`
does the same for a scalar specialization.

Filters with several outputs name each method explicitly. They share a single
snapshot and frequency type, which the exporter checks by Lean type identity:

```lean
#generate_cpp_filter_responses_generic DSP.TPTSVF.Runtime.process
  [DSP.TPTSVF.Snapshot.lowPassMagnitudeSquared as LowPassMagnitudeSquared,
   DSP.TPTSVF.Snapshot.bandPassMagnitudeSquared as BandPassMagnitudeSquared,
   DSP.TPTSVF.Snapshot.highPassMagnitudeSquared as HighPassMagnitudeSquared,
   DSP.TPTSVF.Snapshot.notchMagnitudeSquared as NotchMagnitudeSquared]
  as TPTSVFGeneric to "build/lean/generated/TPTSVFGeneric.hpp"
```

The scalar form is `#generate_cpp_filter_responses`. Empty lists, duplicate or
reserved method names and mismatched snapshot/frequency types are rejected.

The common C++ record stores `m_cyclesPerSample`, `m_sinHalf`, and `m_cosHalf`
as vectors, and `m_zInverse` as `MultiChannelComplex`. That existing complex
type owns `m_real` and `m_imag` vectors. The Lean record mirrors this nesting
with `zInverse : ComplexValue R`. Codegen reads those same member paths directly.
The external binding validates the Lean record shape; compiling and comparing
against the actual C++ header checks the representation boundary.

The UI's `ResponseFrequency` alias is the one-lane double-vector form. Typed
snapshots use `ResponseFrequencyGeneric<MultiChannelNumber<double, Size>>`.
The plot caches one-lane prepared frequencies, and `ResponseAll` widens each
frequency once before its snapshot loop. Scalar query adapters do the same
widening for individual queries. Direct vector calls can supply different
frequencies per lane; DC selection in high-pass and SVF responses is per lane.

[ResponseFrequency.lean](../ResponseFrequency.lean) defines `fromHalfAngle` to
build the complex delay from prepared sine and cosine. A functor map converts
precision or selects lanes; `broadcast` shares one frequency across channels.
These are data operations; the exact trigonometric interpretation lives in
[ResponseFrequency/Proofs.lean](../ResponseFrequency/Proofs.lean).

For example, the prepared object below can be passed directly to either the
generated response or a handwritten three-channel snapshot:

```cpp
using Filter = OnePoleZOHLowPassGeneric<double, 3>;
using Vector = Filter::Vector;
const Filter::Snapshot snapshot{Vector(0.1, 0.2, 0.3)};
const auto frequency = Filter::Frequency::Hz(1000, 48000);
const Vector squared = Filter::MagnitudeSquared(snapshot, frequency);
```

The generated method takes const references and returns magnitude squared.
It uses explicit FMA and a safe denominator for zero alpha. Snapshot capture
from the generated processor and its UI sampling adapter remain caller work.
Each filter keeps its own coefficient snapshot; there is no filter typeclass
or inheritance requirement.

The standalone `#generate_cpp_function` and `#generate_cpp_function_generic`
forms remain available for other pure kernels. They accept a named snapshot
and a numeric or registered-record input, returning the same numeric type.
Add `returning_record` after the method name to export a named `Output` record.
`#generate_cpp_record` emits a new data template. Existing C++ templates used
as Lean records are declared in the native allowlist.

Run from the repository root:

```sh
make lean-dsp-generate
make lean-dsp-test
```

`lean-dsp-generate` regenerates and updates the reviewable headers under
`formal/DSP/generated/`. `lean-dsp-codegen` generates only the build-tree copies.
`lean-dsp-test` checks the Lean proofs and axiom audit, generates and compiles
the C++ tests, compares native execution, and checks that the reviewable headers
match current generation. It does not silently update a stale header.

All incremental compiler output and test results stay under `build/lean/`.
Use `CXX=clang++` (or another C++17 compiler) to select the native test compiler.

## Coefficient updates

The sampled filter exports use a tuned form that assembles three source
functions: processing, coefficient preparation, and one or more responses.

```lean
#generate_cpp_tuned_filter_generic DSP.OnePoleTPTLowPass.step
  DSP.OnePoleTPTLowPass.computeCoefficients
  [DSP.OnePoleTPTLowPass.Snapshot.magnitudeSquared as MagnitudeSquared]
  as OnePoleTPTLowPassGeneric to "build/lean/generated/OnePoleTPTLowPassGeneric.hpp"
```

The scalar form is `#generate_cpp_tuned_filter` with specialized Float/Float32
functions. The updater has shape `LogicalSpec R → State R → State R`; its state
identity and target precision must match the processor. The generated method is
`void ComputeCoefficients(const LogicalSpec& spec)`, with `LogicalSpec` nested
alongside `State` and `Snapshot`. It stores only fields whose returned expression
is different from the original field, after capturing all new values. This
preserves simultaneous record-update semantics while avoiding history writes.
The production tuners separately prove that all history fields remain unchanged.

Sampled-filter exports may additionally name `prepared <Lean function>` before
their response list. With a state-derived snapshot, the preparer has its own
input record and returns the next state. The generated method is
`ComputeCoefficientsFromPrepared(const PreparedCoefficients& spec)`.
`TPTSVF` uses this for already known integrator gain `g` and damping `k`.
Its ordinary cutoff/Q tuning shares the same coefficient calculation.
The older paired export uses `ComputeCoefficientsFromSnapshot` with the
response record as the prepared input.

`Trig.sin2pi/cos2pi/tanPi` lower to `Math4096::Sin2pi/Cos2pi/TanPi`.
`SatSin.sin2pi` lowers to `Math4096::SatSin2pi`, a periodic lookup of the
gain-eight clamped rational saturation of a bipolar sine.
For inputs already in [0, 1], `UnitPhase R` carries the range proof and
`UnitTrig` uses the direct table lookup. The backend erases the proof.
An owning generic state action or standalone function with a proof parameter
declares `with_contract`, and its native entry establishes the contract.
Both lookup paths share tables of starting values and precomputed deltas.
`ExpDecay.expNegTwoPi` lowers to `MultiChannelNumber::Exp()` after multiplication
by the target-precision −2π constant. Scalar exports use the one-lane vector
overloads as well, including for exponential decay. The recognized native Lean
wrappers use libm; **coefficient preparation is deliberately an approximation
boundary**, unlike the bit-identical arithmetic tests for steps and responses.
Generated coefficient tests check direct Math4096/Exp results bit for bit and
measure native-Lean differences separately. No trig identities are asserted for
the lookup table or Float arithmetic.

See the [tuning theorem inventory](../Filters/Tuning/README.md) for parameter
units, validity regions, cutoff/peak proofs, nested reuse, and intentional
convention differences from the handwritten app. Snapshots and frequency-query
preparation retain their existing interfaces.

## Generated interface

Fields acquire an `m_` prefix unless they already have it. C++ identifiers must
be ASCII and cannot contain double underscores. The enclosing processor name
must start with an uppercase letter and cannot be `State`, `Input` or `Output`.
Generic exports also reserve `Number`, `Size` and `Vector`.

The generated processor is an aggregate. The caller supplies the initial state,
including coefficients and stored responses; the backend does not invent an
initialization or reset policy. For example:

```cpp
OnePoleZOHLowPass processor{{0.5, 0.0}};
OnePoleZOHLowPass::Input input{1.0};
processor.Process(input);
```

A three-channel instance, with independent coefficients, is:

```cpp
using Filter = OnePoleZOHLowPassGeneric<float, 3>;
using Vector = Filter::Vector;
Filter processor{{Vector(0.1f, 0.2f, 0.3f), Vector()}};
Filter::Input input{Vector(1.0f, 2.0f, 3.0f)};
processor.Process(input);
```

In the scalar example, the stored output `m_state.m_y` is `0.5`; the coefficient stays
`0.5`. The coefficient `alpha` is the input weight, ideally `1 - exp(-T/tau)`,
as in the app's `OPLowPassFilter`. Coefficient preparation, such as an SVF's
a1, a2 and a3 or a morph's cosine and sine, is now provided by the generated
`ComputeCoefficients` method. Initialize history explicitly before the first call;
the tuner updates coefficients in place and preserves history.

For each call, a state-only `step(state_n, input_n)` returns `state_{n+1}`, and
`process(state_n, input_n)` returns `(state_{n+1}, output_n)`. Projected old values
are captured, and existing expression temporaries are reused. A processor stores
each changed leaf after its last old-value read and the last computation using
its saved result. Complete conditional branches are scheduling boundaries;
stores cannot split an `if`/`else`. Unchanged fields are not rewritten. This
preserves state swaps and outputs that observe old values without keeping an
entire filter tree's results live until the end of the sample. Arithmetic order,
FMA boundaries and all returned state/output fields are unchanged. Coefficient
updaters retain their capture-before-commit order, including when a prepared
snapshot argument aliases the cached snapshot. In the `State × Output` form
the previous `m_output` is not an implicit input to subsequent calls; persistent
history belongs in `State`. A `resetWith` function may return `State × Output`
to clear exposed observations together with histories; the backend checks both
record identities. A state-only reset retains the previous output record.

The ZOH one-pole stores the output at the end of the current held-input
interval. The TPT filters store the current-sample responses of their solved
zero-delay loops, which depend on the current input.

## Supported subset

- Monomorphic, pure functions with exactly two arguments, returning either the
  incoming state type or a `State × Output` pair whose first component is it.
- Pure-function exports of a named snapshot record and numeric or shared-record
  input to a result of the same numeric type, with no state mutation.
- Shared record templates with one number type parameter. Supported fields
  follow the same rules as processor records; duplicate exports and conflicting
  C++ names are rejected.
- Named records, nested records and fixed `Fin n` vectors/matrices, with
  `Float`, `Float32` or `Bool` leaves. Vectors become `std::array` and dimensions
  are capped at 256 per axis. Inherited records, dependent elements and vectors
  of records are rejected.
- Safe helper definitions, generic arithmetic instantiated with the built-in
  floating-point operations, record construction/update/projection, pairs and
  local bindings and statically specialized structural recursion over closed
  natural numbers. Each value binding is emitted once and shared; function-valued
  bindings and helpers are specialized before emission.
- Floating-point addition, subtraction, multiplication, division, negation, explicit `FMA`,
  `<`, `<=` and Boolean equality tests; `if` expressions over supported Boolean
  conditions using the standard Boolean/float decision functions. Each branch's
  operations stay inside that branch in C++.
- Finite numeric literals. Hexadecimal literals preserve the exact bits selected
  by Lean's literal conversion; zero and one use their exact decimal spellings.

Generic export accepts one leading arithmetic type parameter `R : Type`,
followed by instances of `Add`, `Sub`, `Mul`, `Div`, `Neg`, `OfNat` (with a
literal numeral), `OfScientific`, `IfLess`, `FMA`, `Trig` and `ExpDecay`, then the two runtime records.
Other generic parameters and operations are rejected. Shared `Bool` fields
can still control whole-vector branches; channel-dependent selection uses
`IfLess`, with no conversion to a shared Boolean. Literals are converted by
Lean separately at both precisions and the C++ template selects the matching
bits. A generic literal must be finite in both precisions.

Unknown external functions, alternative `implemented_by` implementations,
unsafe/partial functions, recursion with a runtime major argument, dynamic
allocation, general pattern matching, integer fields, and unsupported types or
operations fail generation. There is no fallback to hand-translated arithmetic.
The exporter reads the number-type specialization explicitly; it never silently
replaces `ℝ` with floating point.

Compile generated code with strict floating-point arithmetic and implicit contraction
disabled (`-fno-fast-math -ffp-contract=off` in the test harness). Operation order
is preserved; the backend does not apply real-number algebraic rewrites or
fuse ordinary multiply/add expressions. Explicit `FMA.fma a b c` in the source
maps to `std::fma(a, b, c)` for scalar export and
`Vector::FusedMultiplyAdd(a, b, c)` for generic export. Native Lean calls `fma`
or `fmaf`, so these operations round once even with implicit contraction disabled.
The exact-arithmetic instance in `DSP.FMA.Algebra` interprets FMA as `a*b+c`;
`LawfulFMA` records this law for proofs, with no such instance for floating point.
The ZOH, TPT, SVF, morph and ladder steps and state-space/IIR accumulations
use explicit FMA; composite filters inherit it. These outputs may differ in
low bits from the earlier separate multiply/add versions. The native comparisons use the host's normal
floating-point environment. Different rounding modes, flush-to-zero settings,
compiler options or target platforms require their own validation.

## Evidence and proof boundary

`DSP.OnePoleZOHLowPass.step_matches_interval` proves that the real specialization of
the exported step returns the analog endpoint under the stated ODE and
continuity assumptions. The existing `analog_matches_digital` proves sampled
equivalence for the recurrence across all intervals. The TPT filters' `realizes`
theorems state their transfers from rest. These results share the same generic
arithmetic and state update as each `stepFloat`.

The shared [ResponseFrequency/Proofs.lean](../ResponseFrequency/Proofs.lean)
defines `ofCyclesPerSample f` using exact real sine and cosine, proves the
half-angle identity, and proves that the prepared delay equals `exp(-2πif)`.
`prepared.Represents f` is the proposition that the real record equals that
exact preparation. This proposition is separate from the data; it is neither
stored in generated C++ nor asserted for floating-point approximations.

For the ZOH response, `Snapshot.magnitudeSquared_eq_normSq` in
[Response/Proofs.lean](../Filters/OnePoleZOHLowPass/Response/Proofs.lean) proves
that the real interpretation of the exported kernel equals `Complex.normSq`
of the shared digital transfer when given `ofCyclesPerSample frequency`, for
nonnegative alpha. The companion theorem `_of_prepared` accepts any real
record with a `Represents` proof. The channel lemmas in
[Channels.lean](../Filters/OnePoleZOHLowPass/Channels.lean) establish pointwise
evaluation and lift that identity to independently parameterized real channels,
at either a broadcast frequency or individually prepared frequencies.
Generation reads `Snapshot.magnitudeSquared` itself; it does not read or
reconstruct a formula from the proof term.

The backend is **not a formally verified compiler**, and these theorems do not
prove IEEE rounding behavior or the compiled C++ executable. The code generator,
Lean compiler/runtime used for native reference execution, C++ compiler and
floating-point environment remain part of the trusted implementation boundary.

The scalar differential test executes the actual Lean source functions and
compares every generated state/output field bit for bit. It covers:

- ZOH and TPT one-pole trajectories with changing inputs, endpoint/near-one coefficients,
  signed-zero initial states and subnormal values.
- Trajectories of every TPT composite from random coefficients, integrator states
  and stored responses, including both morph halves and ladders with feedback.
- A distinct processor that swaps state fields, branches, and emits old-state
  values, so assignment order and independent outputs are exercised.
- A binary32 processor using division, negation, comparisons and decimal
  constants, with both conditional branches exercised.
- A coupled two-state processor using generic state-space arithmetic, nested
  coefficient records, fixed vectors/matrices and nonzero direct feedthrough.
- Explicit FMA at both precisions, checked against known bit patterns for
  cancellation, intermediate overflow, subnormals, signed zero and infinity.
- Rejection of unsupported field types, external operations, unsafe definitions,
  alternate literal/conditional implementations and mismatched returned state types,
  in both result forms.

The multichannel test packs independently generated native Lean trajectories
into `float` and `double` vectors of widths 1, 2, 3 and 4. C++ keeps its own
state between samples, and every logical field/channel is compared bit for
bit. Three-channel padding is poisoned with NaN and excluded from the logical
fields. Coverage includes every filter, the coupled state-space processor,
mixed morph halves, state swaps with old-state outputs, selection at equality
and NaN, decimal rounding, and the explicit FMA cases. Unsupported generic ordering, external literal
implementations, returned-state mismatches and reserved names are rejected.

The input/reference corpus is retained at `build/lean/codegen-test/reference.txt`.
It also contains 4,240 native Lean ZOH response cases, executed in both precisions
and packed into 8,834 pure vector calls at widths 1, 2, 3 and 4. Every result is
compared bit for bit with both scalar and generic generated C++. Coverage
includes mixed zero/positive alpha lanes, alpha one and its predecessor, DC,
Nyquist, signed zero, subnormal inputs and binary32 squared coefficients, and
random independent coefficients and prepared sine values. The compiler corpus
uses arbitrary data in the other frequency fields; a second kernel reads all
five numeric leaves, including both components of `MultiChannelComplex`. C++
assertions check that both kernels and the handwritten ZOH response use the
same shared frequency type at double precision. Three-channel padding is poisoned. The native response
smoke tests separately use trigonometric preparation and compare against complex
denominator components. Core tests pass one prepared object to handwritten and
generated ZOH responses, and compare independent vector-frequency lanes with
scalar response queries, including mixed DC and Nyquist endpoints. Other exporter fixtures cover unused arguments and
direct returns, and rejection checks cover unsupported argument/result shapes,
mixed number types, external operations, invalid shared records and conflicting names.

Passing these checks is implementation evidence, not a universal compiler proof
or a floating-point error bound.

## Atomic storage

[`DSP.Atomic`](../Atomic.lean) defines atomic cells and fixed-capacity buffers.
Their loads and stores are state actions over borrowed storage, and array
accesses take a `Fin` slot. The C++ lowering uses lock-free scalar
`std::atomic` storage and sequentially consistent accesses. The
`static_capacity` record-state export takes a Lean capacity before its input
and state and uses the C++ receiver's `x_capacity` for that parameter.

## Circular storage and delay preparation

```lean
#generate_cpp_generic DSP.DelayKernels.Runtime.Comb.process as TunedDecayCombCoreGeneric
  to "build/lean/generated/TunedDecayCombCoreGeneric.hpp"
#generate_cpp_preparation_generic DSP.DelayKernels.Runtime.prepareCoefficients
  as TunedDecayCombTuningGeneric to "build/lean/generated/TunedDecayCombTuningGeneric.hpp"
```

The comb and Schroeder cores use the compact `State × Output` convention.
Their runtime simulations preserve the original rich model's output streams;
native differential checks still execute that original model as the oracle.
The standalone preparation command reuses the filter-bank preparation emitter:
it takes one scalar or record input, returns a record, and exports a stateless
`static Prepared Prepare(const Input&)` (a vector argument for arithmetic scalar inputs).
The generated comb state actions use the same Lean preparation definition
when they accept a new target.

The allowlisted [circular buffer](../../../private/src/CircularBuffer.hpp)
implements fixed-capacity storage for `DelayBuffer`. Lean callers supply the
taps, offsets, and samples, and order the storage operations. Reads preserve
the head. `Push` writes one slot and advances once. For power-of-two capacities
no greater than half the native unsigned maximum, the buffer uses the modular
forms proved by `address_mod` and `advance_mod`. The proof
`modulo_intermediates_bounded` establishes that the intermediates fit the
native index. Other capacities use the conditional forms from `address` and
`advance`. Native comparisons check reads, writes, and gathers against Lean.
`ReadAge` accepts `[0,Capacity)`, `ReadDelay` accepts `[1,Capacity]`, and
`ReadDelays` gathers independent channel taps.

[`FourierStorage.View`](../FourierStorage.lean) exposes caller-owned sample
and spectrum buffers as bounded vectors. Lean writes coefficients and edits
samples using the ordinary array lowering. The [native view](../../../private/src/FourierStorage.hpp)
passes the same buffers and the caller's workspace to the real transform
kernels. It preserves DC, omits the source Nyquist bin and supports
reconstruction on the same or a larger power-of-two grid. A generated call
must forward the caller's Fourier interpretation. A Lean caller that chooses
a concrete substitute transform can run that interpretation in Lean.

Quad Delay owns a typed [spectral frame](../Resynthesis/FrameRuntime.lean).
Its coefficient arrays, graph columns, per-lane RNG seeds, transforms and
workspace live in the generated module state. The module and its isolated
frame benchmark use `renderOwned1` or `renderOwned4`, selected by engine rate.
The staged driver used by the historical PVDR experiment lives with the experiment.

The storage operations called by the kernels are shared FFT, IFFT, and
[bounded priority queue](../PriorityQueueStorage.lean) push and pop. The Lean
queue uses `Batteries.BinaryHeap`. The [queue refinement](../Resynthesis/FrameQueueProof.lean)
proves that packing the graph entries preserves the queue operations and the
returned entry. Lean reads and writes bins, gates, links,
and samples directly. It also advances the shared SplitMix64 stream, applies
the Hann coefficient from the borrowed cosine table, and selects the Schmitt
or fixed-floor gate classifier. The common arithmetic lowering handles the
coefficient magnitude and phase, pitch ratio, shifted-bin rounding, slew
approximation, and polar conversion. Polar conversion uses the shared
4,096-entry trig lookup.

[The owned-frame refinement](../Resynthesis/OwnedFrameRefinement.lean) applies
`renderExactOwned_refines` to the exact-real interpretation of the delay’s
owned frame. For an accepted capture and matching per-lane PVDR graphs it
relates the retained spectral state and rendered waveform to the mathematical
model. The [packed stage refinement](../Resynthesis/FramePackedRefinement.lean)
and `FrameStorage.processOne_fresh_refines` describe intermediate models used
by the proofs. Production calls `renderOwned1` or `renderOwned4`.
`FrameStorage.trackLane_heap_empty` and `FrameStorage.trackLanes_heap_empty`
establish the empty-queue handoff across lane traversals in both gate modes.
The [packed traversal proof](../Resynthesis/FramePackedTraversalProof.lean)
relates those operations to the frame's actual Lean graph columns, priority
queue, gates, and RNG state. It proves that a traversal begun with a cleared
graph and an empty queue ends with the queue empty.

The native comparison checks graph indices, gate and RNG state, slew,
synthesis phases, and sampled spectrum and waveform values from the
production C++ frame against the Lean reference.

`FrameStorage.graphQueueMaximum` accounts for the exact heap's entries and
proves maximum priority on the states reached from empty. The
`steadyVocoder_graphQueue_sinusoid` theorem uses this heap in the exact Hann
model. It requires interior input and shifted bins, positive amplitude, unity
wet gain, no unison, immediate magnitude slew, an on-grid pitch shift, and
four active overlap-add grains.

`FrameStorage.trackLane_storage_safe` covers both gate modes and either
native precision. It bounds the queue by 4094 entries in its 4096-entry
buffer and the graph by 2047 records in its 2048-record buffer. Seeding
spends one slot per active bin. In the drain each added entry also records a
fresh bin, and each successful pop first releases a slot. The adapter
initializes a queue slot before growing the heap prefix and tests for
emptiness before popping. The Lean push operation requires a proof of room
and the frame establishes it with a capacity check on the borrowed queue.
The native operation also asserts capacity in debug builds. The
`resultIndices_put` and `resultIndices_computed` lemmas model graph appends
and the reverse-index membership check. They permit stale indices after a
clear and justify link reads from the initialized prefix.

The same traversal theorem proves finite push priorities when the previous
and current analysis magnitude tables are finite. The seed uses previous
magnitudes. Root and neighbor visits use current magnitudes. None of those
queue operations perform magnitude arithmetic. The native measurement
`sqrt(real * real + imag * imag)` can overflow even for finite transform
coefficients, so finiteness is a premise on measurement outputs. The
particular ordering of equal priorities is unspecified.

The native heap uses the built-in scalar ordering. Codegen checks that the
Lean ordering agrees before lowering a push or pop.
The Hann proof uses strict priority for its two decisive pops. Applying the
exact frame result to native execution also depends on the packed transform
conventions, valid frame ports, phase draws, and the quality of the rounded
arithmetic and native coefficient lookups.
Skipping a pass with zero gain preserves the exact accumulation. Its native
counterpart relies on finite synthesis magnitudes and the default IEEE
rounding mode. Phase fixup still runs for every oscillator.

The general processor exporter supports fixed topology vectors up to 256
elements. An allowlisted ring uses its declared capacity through the native
storage binding.

`DelayMath` adds `exp2`, `floor`, `phaseTurns` and `decay` to preparation.
`phaseTurns(y,x)` lowers to `Math::ATan2(y,x)/(2*pi)`; `Math::ATan2` delegates to
`std::atan2` for each lane. `decay(x)` means `exp(-log(1000)*x)` and uses the
existing vector exponential. The app tunes the comb in double precision,
which uses libm for exponentiation. Float `Exp2` requires inputs in
`[-126, 127]`. Native real instances keep exact pi, complex argument, floor
and logarithms. The double-precision reference uses libm.

The delay tests retain their native corpus at
`build/lean/codegen-test/delay-reference.txt`. Processing and ring state match
bit for bit at stereo/quad widths. The tests use double precision for the comb
and both precisions for Schroeder all-pass. Tuning validates normalization and
bounded delays as well as reconstructed peak gain and loop phase. This distinguishes
the sensitivity of fractional-delay coefficients from the accuracy of the
assembled response.

The comb adapter stores its generated core persistently inside each branch.
Coefficient installation also updates the native delay taps and preserves the
live memory. Processing calls that core directly; snapshot capture reads its
coefficients. This adapter change and the buffer-specific modular lowering do
not extend the general processor exporter.

## Fixed topology processors with snapshot capture

The Naive Reupping Ladder uses the sampled-processor export to capture its
applied controls for the app's measured response table:

```lean
#generate_cpp_sampled_processor_generic DSP.NaiveReuppingLadder.Runtime.process DSP.NaiveReuppingLadder.Runtime.tune
  snapshotWith DSP.NaiveReuppingLadder.Runtime.snapshot
  resetWith DSP.NaiveReuppingLadder.Runtime.reset
  as NaiveReuppingLadderCoreGeneric to "build/lean/generated/NaiveReuppingLadderCoreGeneric.hpp"
```

`resetWith` checks the complete state type. The Lean reset preserves the
applied controls that the snapshot reads. `Tanh` lowers to clamped cubic rational
arithmetic with explicit FMA. The real proof instance uses exact tanh.

The splitter uses a processing/tuning/capture export without a response method:

```lean
#generate_cpp_tuned_snapshot_generic DSP.LinkwitzRileySplitter.step4Band
  DSP.LinkwitzRileySplitter.computeCoefficients4Band DSP.LinkwitzRileySplitter.makeSnapshot4Band
  as LinkwitzRileySplitter4BandGeneric to "build/lean/generated/LinkwitzRileySplitter4BandGeneric.hpp"
```

Capture takes one logical specification and returns a coefficient record.
The generated `MakeSnapshot` is static. The exporter compares complete state
and specification types, including fixed topology parameters, so equal layouts
or a shared record name cannot hide incompatible signatures. Literal Nat
comparisons used for static band selection are evaluated during specialization;
external, unsafe, or dynamic topology definitions remain rejected. Recursive
record types reduce to fixed nested records. No runtime vector of records is
needed. Per-band transfers remain proof definitions for a later consumer.

## Coupled channels and packed prepared banks

The four-band multiband saturator uses the same sampled-filter backend. Its
`State × Output` result includes a fixed array of saturation-observation records;
record arrays are emitted as `std::array` with a named nested element struct.
The shared `ChannelMean` arithmetic operation lowers to `MeanBroadcast`, with a
function-channel Lean interpretation and native differential tests. All other
arithmetic remains pointwise. Static natural equality and constant Boolean
conditions are folded only through the known primitive definitions.

A generic sampled filter may add:

```lean
preparedBank DSP.MultibandSaturator.Runtime.install4Band prepareWith DSP.LinkwitzRileySplitter.prepareSection
```

This emits a `PreparedSpec` and `InstallPrepared` method that preserve histories.
With `snapshotWith`, installation returns only the state and capture reads it
separately. The installer is checked against the same state record as tuning.
It takes its prepared record by value to keep its inputs independent of the
destination during installation.
The pure installer is always inlined so this value does not become an aggregate
copy across a function-call boundary.
Callers can construct a local bank for the compiler to eliminate without
retaining a second expanded coefficient bank in the processor.
`Preparation<Width>::Prepare`
is a nested pure factory accepting a numeric or record input and returning a
`Prepared` record. Its arithmetic width is independent of the audio width, so
three cutoffs can share a Math4096 call before their fields are broadcast into
the audio bank. The factory uses the existing expression evaluator, including
external-operation checks and FMA/trig lowering.

The evaluator tracks closed literal arithmetic at both float and double
precision. A cosine whose phase is exactly an eighth-cycle multiple at the
target precision uses `Math4096::CosEighth`, a constexpr entry shared with the
runtime table. This lets C++ fold the LR damping and its reciprocal, retaining
the table's float rounding even for double arithmetic. Other constant phases
and all runtime phases keep the normal Math4096 lookup; the generator does not
substitute a higher-precision transcendental result or approximate nearby phases.

Unused pure expression temporaries are removed after result projection. This
avoids computing or retaining the unused side of a compound result such as the
pair of LR weights. Mutable branch joins, persistent stores and output stores
are retained. The normal codegen suite also checks the multiband core against
native Lean, including every stored field, all meter observations and the power
response.
