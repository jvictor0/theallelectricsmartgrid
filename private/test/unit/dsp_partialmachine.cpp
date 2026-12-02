// dsp_partialmachine.cpp  --  unit tests for PartialMachine
//
// PartialMachine drives generated spectral analysis and tracking +
// synthesis (SynthesisContext + quad SynthesisDFT) + OLA read-back every x_H samples.
//
// Wiring (from SquiggleBoy.hpp):
//   m_partialMachine.Process(m_mixer.m_send[2], m_partialMachineState)
//   The Input struct is built by PartialMachine::InputSetter::SetInput().
//   Production uses a 256-partial budget. Most tests construct an input with
//   a smaller budget and pass-all reduction; the budget test uses SetInput().
//
// SpectralModel constants (Bits=12):
//   x_tableSize = 4096, x_H = x_tableSize / 4 = 1024, x_maxAtoms = 256
//
// OLA latency: at least one hop (x_H = 1024 samples) before any synthesis
// audio emerges; in practice 2-3 hops for atoms to reach usable magnitude.
// We warm up for 4 * x_H samples before making assertions.
//
// NOTE: DOCTEST_CONFIG_NO_SHORT_MACRO_NAMES; use DOCTEST_ prefixes.

#include "doctest.h"

#include <algorithm>
#include <complex>
#include <cmath>
#include <cstdint>
#include <iterator>
#include <vector>

#include "../support/GlobalEnv.hpp"
#include "../support/NanScan.hpp"
#include "../support/Signal.hpp"

#include "PartialMachine.hpp"
#include "SampleTimer.hpp"

#include <memory>

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

namespace
{

// Build a basic PartialMachine::Input that allows synthesis:
//   - wide-open bandwidth (accept all frequencies)
//   - reductionFeedback = 0 (immediate gating)
//
PartialMachine::Input MakeBasicInput()
{
    PartialMachine::Input inp;

    inp.m_spectralModelInput.m_numAtoms = 64;  // modest; keeps test fast

    // Slew: immediate (alpha = 1 = instantaneous).
    //
    inp.m_spectralModelInput.m_slewUpAlpha   = FrequencyDependentParameter::Parameter(1.0f);
    inp.m_spectralModelInput.m_slewDownAlpha = FrequencyDependentParameter::Parameter(1.0f);
    inp.m_spectralModelInput.m_omegaPortamentoAlpha = FrequencyDependentParameter::Parameter(1.0f);

    // Wide octave density: accept nearby atoms.
    //
    inp.m_spectralModelInput.m_omegaDensity = FrequencyDependentParameter::Parameter(1.0f);

    // Low gain threshold so low-amplitude partials are tracked.
    //
    inp.m_spectralModelInput.m_gainThreshold = 1e-4f;

    // SynthesisContext: wide-open filter (bwBase = very low, bwWidth = very large),
    // full volume, no bass cut, spread azimuth.
    //
    inp.m_synthesisContextInput.m_bwBaseFrequency = FrequencyDependentParameter::Parameter(1.0f / 4096.0f);
    inp.m_synthesisContextInput.m_bwWidth         = FrequencyDependentParameter::Parameter(4096.0f);
    inp.m_synthesisContextInput.m_volume          = FrequencyDependentParameter::Parameter(1.0f);
    inp.m_synthesisContextInput.m_bassCutoff      = FrequencyDependentParameter::Parameter(1.0f / 4096.0f);
    inp.m_synthesisContextInput.m_azimuthFactor   = FrequencyDependentParameter::Parameter(0.25f);
    inp.m_synthesisContextInput.m_reductionFeedback = FrequencyDependentParameter::Parameter(0.0f);
    inp.m_synthesisContextInput.m_unison          = FrequencyDependentParameter::Parameter(0.0f);
    inp.m_synthesisContextInput.m_pitchShiftDepth = FrequencyDependentParameter::Parameter(1.0f);
    inp.m_synthesisContextInput.m_pitchShift      = FrequencyDependentParameter::Parameter(0.0f);
    inp.m_synthesisContextInput.m_azimuthOffset   = 0.0;

    return inp;
}

constexpr size_t kHopSize   = 1024;  // Host-rate hop
constexpr int    kWarmupHops = 5;    // warmup hops before assertions
constexpr int    kWarmup     = kWarmupHops * static_cast<int>(kHopSize);

}  // namespace

DOCTEST_TEST_CASE("PartialMachine density knob narrows one octave to one cent")
{
    PartialMachine::InputSetter setter;
    PartialMachine::InputSetter::Input knobInput;
    PartialMachine::Input input;

    knobInput.m_density = QuadFloat(0.0f, 0.0f, 0.0f, 0.0f);
    setter.SetInput(knobInput, input);
    for (float density : input.m_spectralModelInput.m_omegaDensity.m_parameters)
    {
        DOCTEST_CHECK(density == doctest::Approx(1.0f));
    }

    knobInput.m_density = QuadFloat(1.0f, 1.0f, 1.0f, 1.0f);
    setter.SetInput(knobInput, input);
    for (float density : input.m_spectralModelInput.m_omegaDensity.m_parameters)
    {
        DOCTEST_CHECK(density == doctest::Approx(1.0f / 1200.0f));
    }
}

DOCTEST_TEST_CASE("PartialMachine pitch depth spans unshifted to one octave exponentially")
{
    PartialMachine::InputSetter setter;
    PartialMachine::InputSetter::Input knobInput;
    PartialMachine::Input input;
    struct Case
    {
        float m_depth;
        float m_pitch;
        float m_expectedRatio;
    };

    const Case cases[] =
    {
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.5f, 1.0f},
        {0.0f, 1.0f, 1.0f},
        {0.5f, 0.0f, 0.70710678f},
        {0.5f, 0.5f, 1.0f},
        {0.5f, 1.0f, 1.41421356f},
        {1.0f, 0.0f, 0.5f},
        {1.0f, 0.5f, 1.0f},
        {1.0f, 1.0f, 2.0f},
        {0.0f, 1.0f, 1.0f}
    };

    for (const auto& example : cases)
    {
        DOCTEST_CAPTURE(example.m_depth);
        DOCTEST_CAPTURE(example.m_pitch);
        knobInput.m_pitchShiftDepth = QuadFloat(example.m_depth, example.m_depth, example.m_depth, example.m_depth);
        knobInput.m_pitchShift = QuadFloat(example.m_pitch, example.m_pitch, example.m_pitch, example.m_pitch);
        setter.SetInput(knobInput, input);
        for (int lane = 0; lane < FrequencyDependentParameter::x_numParameters; ++lane)
        {
            DOCTEST_CAPTURE(lane);
            float ratio = PartialMachine::SynthesisContext::GetPitchShiftFactor(
                PartialMachine::Index(0.5f, lane), input.m_synthesisContextInput);
            DOCTEST_CHECK(ratio == doctest::Approx(example.m_expectedRatio).epsilon(1e-6f));
        }
    }
}

DOCTEST_TEST_CASE("PartialMachine bounds incoming peaks and retained tails to 256 partials")
{
    PartialMachine::InputSetter setter;
    PartialMachine::InputSetter::Input knobInput;
    knobInput.m_density = QuadFloat(1.0f, 1.0f, 1.0f, 1.0f);
    PartialMachine::Input input;
    setter.SetInput(knobInput, input);
    input.m_spectralModelInput.m_slewDownAlpha = PartialMachine::Parameter(0.0f);
    PartialMachineCore core;
    auto view = core.BorrowModel();
    const auto tracking = PartialMachine::TrackingInput(input.m_spectralModelInput);

    for (size_t frame = 0; frame < 2; ++frame)
    {
        DOCTEST_CAPTURE(frame);
        core.m_analysis.Init();
        for (size_t i = 0; i < 300; ++i)
        {
            float frequency = static_cast<float>(3 + 2 * frame + 6 * i) / PartialMachine::x_tableSize;
            float magnitude = 0.02f + 0.0001f * static_cast<float>(i);
            core.m_analysis.WriteWindowedPartial(0.0f, magnitude, frequency);
        }

        SpectralModel32::Process(view, tracking);

        DOCTEST_REQUIRE(core.m_peakCount == 300);
        float weakestRetainedFrequency = static_cast<float>(3 + 2 * frame + 6 * 44) / PartialMachine::x_tableSize;
        DOCTEST_CHECK(std::get<0>(core.m_peaks.m_entries[0]) == doctest::Approx(weakestRetainedFrequency));
        DOCTEST_CHECK(core.m_count == PartialMachineCore::x_maxAtoms);
        for (bool claimed : core.m_claimed)
        {
            DOCTEST_CHECK_FALSE(claimed);
        }
    }
}

DOCTEST_TEST_CASE("PartialMachine keeps both off-bin tones across hops")
{
    PartialMachineCore core;
    const auto tracking = PartialMachine::TrackingInput(MakeBasicInput().m_spectralModelInput);
    for (size_t hop = 0; hop < 5; ++hop)
    {
        PartialMachine::AnalysisWindow window;
        for (size_t i = 0; i < PartialMachine::x_tableSize; ++i)
        {
            const float sample = static_cast<float>(i + hop * PartialMachine::x_H) / PartialMachine::x_tableSize;
            window.m_table[i] = Math4096::Hann(i)
                * (0.22f * Math4096::Cos2pi(32.375f * sample) + 0.11f * Math4096::Sin2pi(49.125f * sample));
        }

        core.Analyze(window, tracking);
        DOCTEST_REQUIRE(core.m_count >= 2);
        const auto first = PartialMachine::ReadAtom(core.m_atoms.m_entries[0]);
        const auto second = PartialMachine::ReadAtom(core.m_atoms.m_entries[1]);
        DOCTEST_CHECK(std::abs(first.m_synthesisOmega * PartialMachine::x_tableSize - 32.375f) < 0.025f);
        DOCTEST_CHECK(std::abs(second.m_synthesisOmega * PartialMachine::x_tableSize - 49.125f) < 0.025f);
        DOCTEST_CHECK(std::abs(first.m_synthesisMagnitude - 0.055f) < 2e-4f);
        DOCTEST_CHECK(std::abs(second.m_synthesisMagnitude - 0.0275f) < 2e-4f);
    }
}

DOCTEST_TEST_CASE("PartialMachine reduction feedback changes pitch takeover on the next hop")
{
    constexpr float start = 64.0f / PartialMachine::x_tableSize;
    constexpr float incoming = 65.0f / PartialMachine::x_tableSize;
    auto input = MakeBasicInput();
    input.m_spectralModelInput.m_omegaDensity = PartialMachine::Parameter(0.5f);
    input.m_synthesisContextInput.m_bwBaseFrequency = PartialMachine::Parameter(2 * start);
    input.m_synthesisContextInput.m_bwWidth = PartialMachine::Parameter(1.0f);
    PartialMachineCore withoutFeedback;
    PartialMachineCore withFeedback;
    for (auto* core : {&withoutFeedback, &withFeedback})
    {
        core->m_count = 1;
        core->m_atoms.m_entries[0] = {start, std::log2(start), 0.04f, 0.0f, {0.0f, 0}, start, 0.04f, 0.0};
        input.m_synthesisContextInput.m_reductionFeedback = PartialMachine::Parameter(core == &withFeedback ? 1.0f : 0.0f);
        core->Render(core->m_synthesis, PartialMachine::SynthesisInput(input));
    }

    auto amplitude = [](const PartialMachineCore& core) { return std::abs(core.m_synthesis.m_components[64][0]); };
    DOCTEST_CHECK(amplitude(withoutFeedback) > 0.0f);
    DOCTEST_CHECK(amplitude(withFeedback) == amplitude(withoutFeedback));
    DOCTEST_CHECK(std::get<6>(withoutFeedback.m_atoms.m_entries[0]) == doctest::Approx(0.04f));
    DOCTEST_CHECK(std::get<6>(withFeedback.m_atoms.m_entries[0]) == doctest::Approx(0.0100475f));

    PartialMachine::AnalysisWindow window;
    for (size_t i = 0; i < PartialMachine::x_tableSize; ++i)
    {
        window.m_table[i] = 0.08f * Math4096::Cos2pi(incoming * static_cast<float>(i)) * Math4096::Hann(i);
    }

    const auto tracking = PartialMachine::TrackingInput(input.m_spectralModelInput);
    withoutFeedback.Analyze(window, tracking);
    withFeedback.Analyze(window, tracking);
    DOCTEST_REQUIRE(withoutFeedback.m_count == 1);
    DOCTEST_REQUIRE(withFeedback.m_count == 1);
    DOCTEST_CHECK(std::get<0>(withoutFeedback.m_atoms.m_entries[0]) == start);
    DOCTEST_CHECK(std::get<0>(withFeedback.m_atoms.m_entries[0]) == doctest::Approx(incoming));
}

// ---------------------------------------------------------------------------
// 1. Silence in -> output finite (may be non-zero due to OLA ring but bounded).
// ---------------------------------------------------------------------------
//
DOCTEST_TEST_CASE("PartialMachine: silence in -> output finite and near-zero")
{
    GlobalEnv::ResetPerTest();

    PartialMachine pm;
    PartialMachine::Input inp = MakeBasicInput();

    const int N = kWarmup + 256;
    std::vector<float> ch0(static_cast<size_t>(N));

    for (int i = 0; i < N; ++i)
    {
        QuadFloat in(0.0f, 0.0f, 0.0f, 0.0f);
        QuadFloat out = pm.Process(in, inp);
        ch0[static_cast<size_t>(i)] = out[0];
    }

    TestNan::AssertClean(ch0.data(), ch0.size());

    // After warmup with silence in, output should be near zero (no atoms).
    //
    for (int i = kWarmup; i < N; ++i)
    {
        DOCTEST_INFO("silence@" << i << "=" << ch0[static_cast<size_t>(i)]);
        DOCTEST_CHECK(std::abs(ch0[static_cast<size_t>(i)]) < 0.01f);
    }
}

// ---------------------------------------------------------------------------
// 2. Sine input -> output is finite, bounded, not silent after latency.
// ---------------------------------------------------------------------------
//
DOCTEST_TEST_CASE("PartialMachine: sine input -> non-silent output, finite")
{
    GlobalEnv::ResetPerTest();

    PartialMachine pm;
    PartialMachine::Input inp = MakeBasicInput();

    // 440 Hz sine at 48 kHz, amplitude 0.5.
    //
    const double sampleRate = static_cast<double>(SampleTimer::x_sampleRate);
    TestSignal::Sine sine(440.0, sampleRate, 0.5f);

    const int N = kWarmup + 2 * static_cast<int>(kHopSize);
    std::vector<float> ch0(static_cast<size_t>(N));

    for (int i = 0; i < N; ++i)
    {
        float s = sine.Next();
        QuadFloat in(s, s, s, s);
        QuadFloat out = pm.Process(in, inp);
        ch0[static_cast<size_t>(i)] = out[0];
    }

    TestNan::AssertClean(ch0.data(), ch0.size());

    // Post-warmup: at least some non-zero output.
    //
    float rms = 0.0f;
    int count = 0;
    for (int i = kWarmup; i < N; ++i)
    {
        float v = ch0[static_cast<size_t>(i)];
        rms += v * v;
        ++count;
    }
    rms = std::sqrt(rms / std::max(count, 1));
    DOCTEST_INFO("PartialMachine sine RMS post-warmup=" << rms);
    DOCTEST_CHECK(rms > 1e-6f);  // not completely silent

    // Bounded.
    //
    for (size_t i = 0; i < ch0.size(); ++i)
    {
        DOCTEST_CHECK(std::abs(ch0[i]) < 5.0f);
    }
}

// ---------------------------------------------------------------------------
// 3. Stress: random seeded parameter modulation + white-noise input.
//    Assert NaN-clean, bounded output, atom count within x_maxAtoms.
// ---------------------------------------------------------------------------
//
DOCTEST_TEST_CASE("PartialMachine: stress - random modulation, finite+bounded")
{
    GlobalEnv::ResetPerTest();

    PartialMachine pm;
    TestSignal::WhiteNoise audioNoise(0xDEADBEEF1234ULL);
    TestSignal::WhiteNoise rng(0xFEEDFACE5678ULL);

    // 1 second of audio at 48 kHz.
    //
    const int N = 48000;
    bool anyBad = false;
    float maxAbs = 0.0f;

    for (int i = 0; i < N; ++i)
    {
        // Modulate parameters every hop.
        //
        PartialMachine::Input inp = MakeBasicInput();
        if (i % static_cast<int>(kHopSize) == 0)
        {
            // Randomly scale bwWidth, volume, reductionFeedback.
            //
            float r = rng.Next() * 0.5f + 0.5f;  // [0,1]
            inp.m_synthesisContextInput.m_volume =
                FrequencyDependentParameter::Parameter(r);
            inp.m_synthesisContextInput.m_bwWidth =
                FrequencyDependentParameter::Parameter(1.0f + r * 100.0f);

            // Vary numAtoms between 16 and 64.
            //
            inp.m_spectralModelInput.m_numAtoms =
                16 + static_cast<size_t>(r * 48.0f);
        }

        float s = audioNoise.Next() * 0.3f;
        QuadFloat in(s, s, s, s);
        QuadFloat out = pm.Process(in, inp);

        for (size_t ch = 0; ch < 4; ++ch)
        {
            float v = out[ch];
            if (std::isnan(v) || std::isinf(v))
            {
                anyBad = true;
            }
            else
            {
                maxAbs = std::max(maxAbs, std::abs(v));
            }
        }

        // Probe atom count in bounds.
        //
        size_t atomCount = pm.m_core.m_count;
        DOCTEST_INFO("atom count at i=" << i << " = " << atomCount);
        DOCTEST_CHECK(atomCount <= PartialMachineCore::x_maxAtoms);
    }

    DOCTEST_INFO("stress maxAbs=" << maxAbs);
    DOCTEST_CHECK(!anyBad);
    DOCTEST_CHECK(maxAbs < 10.0f);
}

// ---------------------------------------------------------------------------
// 4. Few-partial input (two sines): output finite and bounded.
// ---------------------------------------------------------------------------
//
DOCTEST_TEST_CASE("PartialMachine: two-partial sine input -> finite output")
{
    GlobalEnv::ResetPerTest();

    PartialMachine pm;
    PartialMachine::Input inp = MakeBasicInput();

    const double sampleRate = static_cast<double>(SampleTimer::x_sampleRate);
    TestSignal::Sine sine1(440.0,  sampleRate, 0.3f);
    TestSignal::Sine sine2(880.0,  sampleRate, 0.2f);

    const int N = kWarmup + 512;
    std::vector<float> ch0(static_cast<size_t>(N));

    for (int i = 0; i < N; ++i)
    {
        float s = sine1.Next() + sine2.Next();
        QuadFloat in(s, s, s, s);
        QuadFloat out = pm.Process(in, inp);
        ch0[static_cast<size_t>(i)] = out[0];
    }

    TestNan::AssertClean(ch0.data(), ch0.size());

    for (size_t i = 0; i < ch0.size(); ++i)
    {
        DOCTEST_CHECK(std::abs(ch0[i]) < 5.0f);
    }
}

DOCTEST_TEST_CASE("Synthesis DFT panned bin-centered partial writes Hann taps per channel")
{
    using DFT = PartialMachine::SynthesisDFT;
    DFT dft;
    constexpr size_t k = 8;
    dft.m_components[k] = DFT::ComplexVector(QuadFloat(1.0f, 0.0f, 0.0f, 0.0f), QuadFloat());

    dft.WriteBinCenteredWindowedPartial(
        k,
        DFT::ComplexVector(std::complex<float>(2.0f, 0.0f)) * QuadFloat(1.0f, 0.5f, 0.0f, 0.0f));

    DOCTEST_CHECK(dft.m_components[k - 1][0].real() == doctest::Approx(-0.5f));
    DOCTEST_CHECK(dft.m_components[k][0].real() == doctest::Approx(2.0f));
    DOCTEST_CHECK(dft.m_components[k + 1][0].real() == doctest::Approx(-0.5f));
    DOCTEST_CHECK(dft.m_components[k][1].real() == doctest::Approx(0.5f));
    DOCTEST_CHECK(dft.m_components[k - 1][1].real() == doctest::Approx(-0.25f));
    DOCTEST_CHECK(dft.m_components[k][2].real() == doctest::Approx(0.0f));
}

DOCTEST_TEST_CASE("ResidualMachine writes bin-centered Hann residual")
{
    GlobalEnv::ResetPerTest();

    using DFT = PartialMachine::SynthesisDFT;
    using Context = PartialMachine::SynthesisContext;
    PartialMachine pm;
    PartialMachine::Input input = MakeBasicInput();
    auto& warp = input.m_spectralModelInput.m_parameterInput.m_linearFreqs;
    warp.m_parameters[0] = 1.125f;
    warp.m_parameters[1] = 0.75f;
    warp.m_parameters[2] = 1.75f;
    warp.m_parameters[3] = 1.25f;
    input.m_synthesisContextInput.m_azimuthFactor.m_parameters[3] = 0.375f;
    input.m_synthesisContextInput.m_azimuthOffset = 0.11;

    pm.m_core.m_residualSeed = 0;
    constexpr size_t x_bins[] = {1, 17, DFT::x_maxComponents - 1};
    // High 24 bits from the first three SplitMix64 words at seed zero.
    //
    constexpr float x_phaseWords[] = {14819496.0f, 7239838.0f, 443485.0f};
    DFT expected;
    for (size_t draw = 0; draw < std::size(x_bins); ++draw)
    {
        const size_t bin = x_bins[draw];
        const float phase = x_phaseWords[draw] / 16777216.0f;
        pm.m_core.m_residual[bin] = 1.0f;
        const float frequency = static_cast<float>(bin) / DFT::x_tableSize;
        const auto lane = FrequencyDependentParameter::GetIndexForFrequency(
            frequency, input.m_spectralModelInput.m_parameterInput);
        const auto geometry = Context::Geometry(frequency, lane, input.m_synthesisContextInput);
        const auto gains = Context::Pan(geometry.m_azimuth, geometry.m_radius);
        const std::complex<float> carrier(Math4096::Cos2pi(phase), Math4096::Sin2pi(phase));
        expected.WriteBinCenteredWindowedPartial(bin, DFT::ComplexVector(carrier) * gains);
    }

    DFT dft;
    dft.m_components[0] = DFT::ComplexVector(std::complex<float>(1.0f, 1.0f));
    pm.m_core.Render(dft, PartialMachine::SynthesisInput(input));
    DOCTEST_CHECK(pm.m_core.m_residualSeed == 0xdaa66d2c7ddf743full);
    for (size_t bin = 0; bin < DFT::x_maxComponents; ++bin)
    {
        DOCTEST_CAPTURE(bin);
        for (size_t channel = 0; channel < 4; ++channel)
        {
            DOCTEST_CAPTURE(channel);
            DOCTEST_CHECK(std::abs(dft.m_components[bin][channel] - expected.m_components[bin][channel]) < 1e-7f);
        }
    }
}

DOCTEST_TEST_CASE("PartialMachine residual feedback writes reduced magnitude back")
{
    GlobalEnv::ResetPerTest();

    PartialMachine pm;
    PartialMachine::Input input = MakeBasicInput();
    input.m_synthesisContextInput.m_bwBaseFrequency = FrequencyDependentParameter::Parameter(0.25f);
    input.m_synthesisContextInput.m_bwWidth = FrequencyDependentParameter::Parameter(1.0f);
    input.m_synthesisContextInput.m_reductionFeedback = FrequencyDependentParameter::Parameter(1.0f);

    constexpr size_t k = 8;
    pm.m_core.m_residual[k] = 1.0f;
    pm.m_core.Render(pm.m_core.m_synthesis, PartialMachine::SynthesisInput(input));
    pm.m_core.m_synthesis.InverseTransform(pm.m_core.m_synthesisFrame, PartialMachine::SynthesisDFT::x_maxComponents);
    pm.m_ola.Write(pm.m_core.m_synthesisFrame);

    DOCTEST_CHECK(pm.m_core.m_residual[k] < 1.0f);
    DOCTEST_CHECK(pm.m_core.m_residual[k] >= 1e-5f);
}

DOCTEST_TEST_CASE("PartialMachine silent input stays silent across residual feedback hops")
{
    for (float feedback : {0.0f, 0.5f, 1.0f})
    {
        GlobalEnv::ResetPerTest();
        PartialMachine pm;
        const auto seed = pm.m_core.m_residualSeed;
        auto input = MakeBasicInput();
        input.m_spectralModelInput.m_slewDownAlpha = PartialMachine::Parameter(0.25f);
        input.m_synthesisContextInput.m_reductionFeedback = PartialMachine::Parameter(feedback);
        float peak = 0.0f;
        bool finite = true;
        for (size_t sample = 0; sample < 12 * kHopSize; ++sample)
        {
            auto output = pm.Process(QuadFloat(), input);
            for (size_t channel = 0; channel < 4; ++channel)
            {
                finite = finite && std::isfinite(output[channel]);
                peak = std::max(peak, std::abs(output[channel]));
            }
        }

        DOCTEST_CAPTURE(feedback);
        DOCTEST_CHECK(finite);
        DOCTEST_CHECK(peak == 0.0f);
        DOCTEST_CHECK(pm.m_core.m_residualSeed == seed);
    }
}

DOCTEST_TEST_CASE("PartialMachine residual feedback permits decay below its magnitude floor")
{
    for (float feedback : {0.0f, 0.5f, 1.0f})
    {
        GlobalEnv::ResetPerTest();
        PartialMachine pm;
        auto input = MakeBasicInput();
        input.m_spectralModelInput.m_slewDownAlpha = PartialMachine::Parameter(0.5f);
        input.m_synthesisContextInput.m_volume = PartialMachine::Parameter(0.0f);
        input.m_synthesisContextInput.m_reductionFeedback = PartialMachine::Parameter(feedback);
        auto& residual = pm.m_core.m_residual;
        residual[8] = 1e-6f;
        PartialMachine::AnalysisWindow silence{};
        for (float expected : {5e-7f, 2.5e-7f, 1.25e-7f})
        {
            pm.m_core.Analyze(silence, PartialMachine::TrackingInput(input.m_spectralModelInput));
            PartialMachine::SynthesisDFT dft;
            pm.m_core.Render(dft, PartialMachine::SynthesisInput(input));
            DOCTEST_CAPTURE(feedback);
            DOCTEST_CHECK(residual[8] == doctest::Approx(expected).epsilon(1e-5).scale(0.0));
            DOCTEST_CHECK(residual[9] == 0.0f);
        }
    }
}

DOCTEST_TEST_CASE("PartialMachine residual synthesis produces finite bounded output")
{
    GlobalEnv::ResetPerTest();

    PartialMachine pm;
    PartialMachine::Input input = MakeBasicInput();

    constexpr size_t k = 32;
    pm.m_core.m_residual[k] = 0.25f;
    pm.m_core.Render(pm.m_core.m_synthesis, PartialMachine::SynthesisInput(input));
    pm.m_core.m_synthesis.InverseTransform(pm.m_core.m_synthesisFrame, PartialMachine::SynthesisDFT::x_maxComponents);
    pm.m_ola.Write(pm.m_core.m_synthesisFrame);

    std::vector<float> output(PartialMachine::x_tableSize * 4);
    for (size_t i = 0; i < PartialMachine::x_tableSize; ++i)
    {
        QuadFloat out = pm.m_ola.Process();
        for (size_t ch = 0; ch < 4; ++ch)
        {
            output[i * 4 + ch] = out[ch];
        }
    }

    TestNan::AssertClean(output.data(), output.size());

    float rms = 0.0f;
    for (float v : output)
    {
        rms += v * v;
        DOCTEST_CHECK(std::abs(v) < 5.0f);
    }

    rms = std::sqrt(rms / static_cast<float>(output.size()));
    DOCTEST_CHECK(rms > 1e-8f);
}

DOCTEST_TEST_CASE("PartialMachine: espace etale parameter slice stays finite under hot noise")
{
    GlobalEnv::ResetPerTest();

    PartialMachine pm;
    PartialMachine::InputSetter setter;
    PartialMachine::InputSetter::Input knobInput;
    PartialMachine::Input input;

    knobInput.m_attack = QuadFloat(0.0667798817f, 0.5f, 0.5f, 0.5f);
    knobInput.m_decay = QuadFloat(0.0f, 0.5f, 0.5f, 0.5f);
    knobInput.m_density = QuadFloat(0.00100000005f, 0.5f, 0.5f, 0.5f);
    knobInput.m_portamento = QuadFloat(0.00100000005f, 0.0f, 0.0f, 0.0f);
    knobInput.m_bwBaseFrequency = QuadFloat(0.117253542f, 0.4f, 0.4f, 0.4f);
    knobInput.m_bwWidth = QuadFloat(0.872154236f, 0.3f, 0.3f, 0.3f);
    knobInput.m_reductionFeedback = QuadFloat(0.00100000005f, 0.0f, 0.0f, 0.0f);
    knobInput.m_bassCutoff = QuadFloat(0.242253527f, 0.0f, 0.0f, 0.0f);
    knobInput.m_azimuthFactor = QuadFloat(0.219369963f, 0.5f, 0.5f, 0.5f);
    knobInput.m_unison = QuadFloat(0.0f, 0.0f, 0.0f, 0.0f);
    knobInput.m_parameterLinearFrequency = QuadFloat(0.192526296f, 0.5f, 0.5f, 0.5f);
    knobInput.m_pitchShiftDepth = QuadFloat(0.00100000005f, 0.0f, 0.0f, 0.0f);
    knobInput.m_pitchShift = QuadFloat(0.50326103f, 0.5f, 0.5f, 0.5f);

    TestSignal::WhiteNoise noise(0xE5FACE57A1EULL);
    bool anyBad = false;
    float maxAbs = 0.0f;
    int firstBadSample = -1;
    int firstBadChannel = -1;
    size_t badAtoms = 0;
    size_t badResiduals = 0;
    size_t badOlaSamples = 0;
    size_t firstBadAtom = 0;
    float badAnalysisOmega = 0.0f;
    float badAnalysisMagnitude = 0.0f;
    float badSynthesisOmega = 0.0f;
    float badSynthesisMagnitude = 0.0f;
    double badSynthesisPhase = 0.0;
    float lastInputSample = 0.0f;

    for (int i = 0; i < 240000; ++i)
    {
        setter.SetInput(knobInput, input);

        float sample = noise.Next() * 4.0f;
        lastInputSample = sample;
        QuadFloat out = pm.Process(QuadFloat(sample, sample, sample, sample), input);
        for (size_t ch = 0; ch < 4; ++ch)
        {
            if (!std::isfinite(out[ch]))
            {
                anyBad = true;
                firstBadSample = i;
                firstBadChannel = static_cast<int>(ch);
                break;
            }

            if (std::isfinite(out[ch]))
            {
                maxAbs = std::max(maxAbs, std::abs(out[ch]));
            }
        }

        if (anyBad)
        {
            break;
        }
    }

    for (size_t i = 0; i < pm.m_core.m_count; ++i)
    {
        const auto atom = PartialMachine::ReadAtom(pm.m_core.m_atoms.m_entries[i]);
        if (!std::isfinite(atom.m_analysisOmega)
            || !std::isfinite(atom.m_analysisMagnitude)
            || !std::isfinite(atom.m_synthesisOmega)
            || !std::isfinite(atom.m_synthesisMagnitude)
            || !std::isfinite(atom.m_synthesisPhase))
        {
            if (badAtoms == 0)
            {
                firstBadAtom = i;
                badAnalysisOmega = atom.m_analysisOmega;
                badAnalysisMagnitude = atom.m_analysisMagnitude;
                badSynthesisOmega = atom.m_synthesisOmega;
                badSynthesisMagnitude = atom.m_synthesisMagnitude;
                badSynthesisPhase = atom.m_synthesisPhase;
            }

            ++badAtoms;
        }
    }

    for (size_t i = 0; i < PartialMachineCore::x_maxComponents; ++i)
    {
        if (!std::isfinite(pm.m_core.m_residual[i]))
        {
            ++badResiduals;
        }
    }

    for (size_t ch = 0; ch < 4; ++ch)
    {
        for (size_t i = 0; i < PartialMachine::x_tableSize; ++i)
        {
            if (!std::isfinite(pm.m_ola.m_buffer[i][ch]))
            {
                ++badOlaSamples;
            }
        }
    }

    DOCTEST_INFO("maxAbs=" << maxAbs);
    DOCTEST_INFO("atomCount=" << pm.m_core.m_count);
    DOCTEST_INFO("firstBadSample=" << firstBadSample);
    DOCTEST_INFO("firstBadChannel=" << firstBadChannel);
    DOCTEST_INFO("lastInputSample=" << lastInputSample);
    DOCTEST_INFO("badAtoms=" << badAtoms);
    DOCTEST_INFO("firstBadAtom=" << firstBadAtom);
    DOCTEST_INFO("badAnalysisOmega=" << badAnalysisOmega);
    DOCTEST_INFO("badAnalysisMagnitude=" << badAnalysisMagnitude);
    DOCTEST_INFO("badSynthesisOmega=" << badSynthesisOmega);
    DOCTEST_INFO("badSynthesisMagnitude=" << badSynthesisMagnitude);
    DOCTEST_INFO("badSynthesisPhase=" << badSynthesisPhase);
    DOCTEST_INFO("badResiduals=" << badResiduals);
    DOCTEST_INFO("badOlaSamples=" << badOlaSamples);
    DOCTEST_CHECK_FALSE(anyBad);
}
