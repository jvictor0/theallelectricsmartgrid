#!/usr/bin/env python3
"""Compare all generated state/output fields with native Lean, bit for bit."""

import os
from pathlib import Path
import re
import shlex
import struct
import subprocess

from test_dsp_tuning import test_tuning
from test_dsp_multiband import test_multiband


ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build/lean"
GENERATED = BUILD / "generated"
FIXTURES = BUILD / "codegen-test/fixtures"


def test_response(cases, output):
    """Compare pure calls with independently chosen coefficients and inputs per lane."""
    inputs, expected, labels = [], [], []
    for precision in (32, 64):
        tag = "zohResponse32" if precision == 32 else "zohResponse"
        rows = [case.split()[1:] for case in cases if case.split()[0] == tag]
        assert rows, f"No {precision}-bit response reference cases"
        for width in (1, 2, 3, 4):
            for start in range(0, len(rows), width):
                lanes = rows[start:start + width]
                lanes += [lanes[-1]] * (width - len(lanes))
                inputs.append(f"zohResponse {precision} {width} 1")
                inputs.append(" ".join(value for lane in lanes for value in lane[:6]))
                expected.append(" ".join(value for lane in lanes for value in lane[6:]))
                labels.append(f"ZOH response, {precision} bits, {width} channels, batch {start}")
    actual = subprocess.run(
        [str(output / "channels-runner")], input="\n".join(inputs) + "\n",
        check=True, capture_output=True, text=True, timeout=30,
    ).stdout.splitlines()
    assert len(actual) == len(expected), "Response C++ returned a different number of results"
    for label, found, wanted in zip(labels, actual, expected):
        assert found == wanted, f"{label}\nLean: {wanted}\nC++:  {found}"
    print(f"ZOH response codegen: {len(expected)} pure vector calls match native Lean and scalar C++ "
          "bit for bit at widths 1, 2, 3, 4 in float and double.")


def test_channels(cases, compiler, output, input_counts):
    """Pack distinct scalar trajectories into SIMD lanes, retaining C++ state."""
    trajectories = {}
    for case in cases:
        columns = case.split()
        tag = columns[0]
        precision = 32 if tag.endswith("32") else 64
        kind = tag.removesuffix("32")
        if kind in ("swap", "gain"):
            continue
        split = 1 + input_counts[kind]
        state, sample, expected = columns[1:split - 1], columns[split - 1], columns[split:]
        if kind == "coupled":
            fmt = ("f", "I") if precision == 32 else ("d", "Q")
            coefficients = [0.75, -0.125, 0.25, 0.5, 0.5, -0.25, 0.75, -0.5, 0.125]
            state = [str(struct.unpack(fmt[1], struct.pack(fmt[0], x))[0]) for x in coefficients] + state
        chains = trajectories.setdefault((kind, precision), [])
        if not chains or len(chains[-1]) == 64 or chains[-1][-1][2][:len(state)] != state:
            chains.append([])
        chains[-1].append((state, sample, expected))

    inputs, expected, labels = [], [], []
    for (kind, precision), chains in trajectories.items():
        for width in (1, 2, 3, 4):
            for start in range(0, len(chains), width):
                lanes = chains[start:start + width]
                lanes += [lanes[-1]] * (width - len(lanes))
                # Unequal lengths get separate batches; every continued lane
                # must have a reference sample for the entire trajectory.
                lengths = {len(lane) for lane in lanes}
                if len(lengths) != 1:
                    batches = [[lane] * width for lane in lanes]
                else:
                    batches = [lanes]
                for batch in batches:
                    steps = len(batch[0])
                    inputs.append(f"{kind} {precision} {width} {steps}")
                    inputs.append(" ".join(value for lane in batch for value in lane[0][0]))
                    for step in range(steps):
                        inputs.append(" ".join(lane[step][1] for lane in batch))
                        expected.append(" ".join(value for lane in batch for value in lane[step][2]))
                        labels.append(f"{kind}, {precision} bits, {width} channels, batch {start}, step {step}")

    runner = output / "channels-runner"
    subprocess.run(compiler + [
        "-std=c++17", "-O2", "-fno-fast-math", "-ffp-contract=off",
        "-Wall", "-Wextra", "-Werror", "-I", str(GENERATED), "-I", str(ROOT / "private/src"),
        "-I", str(FIXTURES),
        str(ROOT / "formal/DSP/Tests/codegen_channels_runner.cpp"), "-o", str(runner),
    ], check=True)
    actual = subprocess.run(
        [str(runner)], input="\n".join(inputs) + "\n", check=True,
        capture_output=True, text=True, timeout=60,
    ).stdout.splitlines()
    assert len(actual) == len(expected), "Multichannel C++ returned a different number of results"
    for label, found, wanted in zip(labels, actual, expected):
        assert found == wanted, f"{label}\nLean: {wanted}\nC++:  {found}"
    print(f"Multichannel codegen: {len(expected)} vector steps match native Lean bit for bit "
          "at widths 1, 2, 3, 4 in float and double.")


def test_all_responses(cases, compiler, output):
    """Every generated response at both precisions, independent coefficients in each lane."""
    runner = output / "responses-runner"
    subprocess.run(compiler + [
        "-std=c++17", "-O2", "-fno-fast-math", "-ffp-contract=off",
        "-Wall", "-Wextra", "-Werror", "-I", str(GENERATED), "-I", str(ROOT / "private/src"),
        str(ROOT / "formal/DSP/Tests/codegen_responses_runner.cpp"), "-o", str(runner),
    ], check=True)
    inputs, expected, labels = [], [], []
    for precision in (32, 64):
        tag = "allResponses32" if precision == 32 else "allResponses"
        rows = [case.split()[1:] for case in cases if case.split()[0] == tag]
        assert rows, f"No TPT response cases for precision {precision}"
        for width in (1, 2, 3, 4):
            for start in range(0, len(rows), width):
                lanes = rows[start:start + width]
                lanes += [lanes[-1]] * (width - len(lanes))
                inputs.append(f"{precision} {width}")
                inputs.append(" ".join(value for lane in lanes for value in lane[:15]))
                expected.append(" ".join(value for lane in lanes for value in lane[15:]))
                labels.append(f"TPT responses, {precision} bits, width {width}, row {start}")
    actual = subprocess.run([str(runner)], input="\n".join(inputs) + "\n", check=True,
                            capture_output=True, text=True, timeout=30).stdout.splitlines()
    assert len(actual) == len(expected), "Different number of TPT response results"
    for label, found, wanted in zip(labels, actual, expected):
        assert found == wanted, f"{label}\nLean: {wanted}\nC++: {found}"
    print(f"Response codegen: {len(expected)} vector batches, 13 responses each, match native Lean "
          "bit for bit in float/double at widths 1, 2, 3, 4; scalar double and independent complex checks pass.")


def test_smooth_random_lfo(compiler, output):
    runner = output / "smooth-random-lfo"
    subprocess.run(compiler + [
        "-std=c++17", "-O2", "-fno-fast-math", "-ffp-contract=off",
        "-Wall", "-Wextra", "-Werror", "-I", str(GENERATED), "-I", str(ROOT / "private/src"),
        str(ROOT / "formal/DSP/Tests/codegen_smooth_random_lfo.cpp"), "-o", str(runner),
    ], check=True)
    subprocess.run([str(runner)], check=True, timeout=30)
    print("Smooth random LFO codegen: de Boor agreement, deterministic draws, and per-lane wraps.")


def test_packed_storage(compiler, output):
    body = (FIXTURES / "ObjectGather.hpp").read_text().split("static Output Process", 1)[1]
    assert "state.m_table[" in body and "state.m_indexed[" in body
    assert "std::array" not in body, "Gather should read samples without copying table storage"
    assert "< Size" in body and "static_assert(Size ==" not in body
    for grid in ("Same", "Expanded"):
        body = (FIXTURES / f"Fourier{grid}Grid.hpp").read_text().split("static void Process", 1)[1]
        assert "m_synthesis.m_real[" in body and "m_output.m_table[" in body
        assert "std::array" not in body, "Fourier actions should reuse the caller's buffers"
    builder = (GENERATED / "AdaptiveWaveTableBuildLevel.hpp").read_text().split(
        "static void Process", 1
    )[1]
    assert builder.index("m_synthesis.m_real[") < builder.index(".IFFT()") < builder.index("m_output.m_table[")
    assert "std::array" not in builder, "Bank construction should work in the destination level"
    packed = (FIXTURES / "PackedWavetableGather.hpp").read_text()
    for field in ("levels", "samples"):
        assert f"MultiChannelNumber<std::uint32_t, Size> m_{field};" in packed
    assert re.search(r"const Number .*\.m_table\[[^;]+\]\[\w+\];", packed), (
        "The packed lookup should load one requested lane directly"
    )
    for header in ("MorphingWaveTableRead", "VectorPhaseShaperStep"):
        body = (GENERATED / f"{header}.hpp").read_text().split(" Process(", 1)[1]
        assert "Convert<std::uint32_t>()" in body and "Convert<Number>()" in body
        assert re.search(r"% (?:1024\b|static_cast<size_t>\(1024\))", body) and "< 1023" not in body, (
            "Wrap the successor with cyclic indexing"
        )
        last_left = body.rindex(".m_left[")
        first_right = body.index(".m_right[")
        assert "FusedMultiplyAdd" in body[last_left:first_right], (
            "Interpolate the left bank before gathering the right"
        )
        reads = [line.strip() for line in body.splitlines() if ".m_table[" in line]
        assert len(reads) == 8 and all(
            line.startswith("const Number ") and re.search(r"\]\[\w+\];$", line) for line in reads
        ), f"{header} should gather scalar lanes from the borrowed banks"
        assert "std::array" not in body and "static_assert(Size ==" not in body
    shared = (FIXTURES / "GatherRetainingSource.hpp").read_text()
    assert "Vector::FromVector" in shared and "_lanes{};" not in shared, (
        "Retain full branch values when they have users outside the gather"
    )
    runner = output / "packed-storage"
    subprocess.run(compiler + [
        "-std=c++17", "-O2", "-fno-fast-math", "-ffp-contract=off",
        "-Wall", "-Wextra", "-Werror", "-I", str(FIXTURES), "-I", str(GENERATED),
        "-I", str(ROOT / "private/src"),
        str(ROOT / "formal/DSP/Tests/codegen_packed_storage_runner.cpp"), "-o", str(runner),
    ], check=True)
    subprocess.run([str(runner)], check=True, timeout=30)
    print("Packed storage codegen: object gathers and index casts at widths 1, 3, 5, 8; FFT/IFFT at widths 1, 2, 3, 4, 5, 8.")
    print("Morphing wavetable: generated playback passes analytic sample, band, morph, and silence checks at widths 1, 2, 3, 4, 5, 8.")
    print("Adaptive banks: per-band spectral constraints and normalization checked at widths 1 and 3.")


def main():
    reference = subprocess.run(
        [str(BUILD / "artifacts/bin/dsp_codegen_reference")],
        check=True, capture_output=True, text=True, timeout=30,
    ).stdout
    tuning_cases = [case for case in reference.splitlines() if case.startswith("tuning")]
    response_cases = [case for case in reference.splitlines() if case.startswith("zohResponse")]
    all_response_cases = [case for case in reference.splitlines() if case.startswith("allResponses")]
    cases = [case for case in reference.splitlines()
             if not case.startswith(("zohResponse", "allResponses", "tuning"))]
    assert cases, "Lean produced no reference cases"
    input_counts = {
        "zoh": 3, "tpt": 4, "tptHigh": 5, "baseWidth": 8, "svf": 12, "morph": 16,
        "svf4High": 23, "svf4Low": 23, "svf4Band": 23, "ladder": 15, "splitter": 53,
        "swap": 4, "gain": 2, "coupled": 3, "arithmetic": 3, "fma": 3, "fma32": 3,
        "butterworth2": 6, "butterworth4": 11, "butterworth8": 21,
    }
    # Selected exports use the same full-SVF model as their independent oracle.
    selected_cases = []
    for case in cases:
        columns = case.split()
        if columns[0] in ("svf", "svf32"):
            suffix = "32" if columns[0].endswith("32") else ""
            for label in ("LowPass", "HighPass", "BandPass", "Notch", "AllPass"):
                selected_cases.append(" ".join(["svf" + label + suffix] + columns[1:]))
    cases += selected_cases
    for label in ("LowPass", "HighPass", "BandPass", "Notch", "AllPass"):
        input_counts["svf" + label] = 12
    # Project the unchanged rich-model oracle onto retained memories and outputs.
    # This does not execute the compact implementation to obtain expected values.
    projections = {
        "tptHigh": [0, 1, 3], "baseWidth": [0, 1, 4, 5, 6],
        "morph": list(range(6)) + [11, 12, 13, 14],
        "svf4High": list(range(6)) + list(range(11, 17)) + [19],
        "svf4Low": list(range(6)) + list(range(11, 17)) + [17],
        "svf4Band": list(range(6)) + list(range(11, 17)) + [18],
        "ladder": [0, 2, 3, 5, 6, 8, 9, 11, 12, 13],
    }
    for label, index in zip(("LowPass", "HighPass", "BandPass", "Notch", "AllPass"), (6, 8, 7, 9, 10)):
        projections["svf" + label] = list(range(6)) + [index]
    projected = []
    for case in cases:
        columns = case.split()
        kind = columns[0].removesuffix("32")
        if kind in projections:
            count = input_counts[kind] - 1
            before, sample, after = columns[1:count+1], columns[count+1], columns[count+2:]
            assert len(before) == len(after) == count
            indices = projections[kind]
            columns = [columns[0]] + [before[i] for i in indices] + [sample] + [after[i] for i in indices]
        projected.append(" ".join(columns))
    cases = projected
    for kind, indices in projections.items():
        input_counts[kind] = len(indices) + 1
    inputs, expected = [], []
    scalar_cases = [case for case in cases
                    if (not case.split()[0].endswith("32") or case.split()[0] == "fma32")
                    and case.split()[0] not in ("arithmetic", "splitter", "butterworth2", "butterworth4", "butterworth8")]
    for case in scalar_cases:
        columns = case.split()
        split = 1 + input_counts[columns[0]]
        inputs.append(" ".join(columns[:split]))
        expected.append(" ".join(columns[split:]))

    output = BUILD / "codegen-test"
    output.mkdir(parents=True, exist_ok=True)
    (output / "reference.txt").write_text(reference)
    runner = output / "runner"
    compiler = shlex.split(os.environ.get("CXX", "c++"))
    subprocess.run(compiler + [
        "-std=c++17", "-fsyntax-only", "-x", "c++",
        "-I", str(GENERATED), "-I", str(ROOT / "private/src"), "-I", str(FIXTURES), "-",
    ], input='#include "CurveBodyView.hpp"\n', text=True, check=True)
    subprocess.run(compiler + [
        "-std=c++17", "-O2", "-fno-fast-math", "-ffp-contract=off",
        "-Wall", "-Wextra", "-Werror", "-I", str(GENERATED), "-I", str(ROOT / "private/src"),
        "-I", str(FIXTURES),
        str(ROOT / "formal/DSP/Tests/codegen_runner.cpp"), "-o", str(runner),
    ], check=True)
    actual = subprocess.run(
        [str(runner)], input="\n".join(inputs) + "\n",
        check=True, capture_output=True, text=True, timeout=30,
    ).stdout.splitlines()
    assert len(actual) == len(expected), "C++ returned a different number of results"
    for index, (found, wanted) in enumerate(zip(actual, expected)):
        assert found == wanted, (
            f"Case {index}: {inputs[index]}\nLean: {wanted}\nC++:  {found}"
        )

    splitter_header = (GENERATED / "LinkwitzRileySplitter4BandGeneric.hpp").read_text()
    assert "template<typename Number, size_t Size>" in splitter_header
    assert "static Snapshot MakeSnapshot(const LogicalSpec& spec)" in splitter_header
    assert "MagnitudeSquared" not in splitter_header
    assert "std::vector" not in splitter_header
    print(f"C++ codegen: {len(scalar_cases)} native Lean/C++ cases match bit for bit.")
    test_channels(cases, compiler, output, input_counts)
    test_response(response_cases, output)
    test_all_responses(all_response_cases, compiler, output)
    test_smooth_random_lfo(compiler, output)
    test_packed_storage(compiler, output)
    test_tuning(tuning_cases, compiler, output, ROOT)
    test_multiband(compiler, output, ROOT)


if __name__ == "__main__":
    main()
