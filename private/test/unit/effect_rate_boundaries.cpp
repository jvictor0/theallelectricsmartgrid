#include "support/QuadReverbInputSetter.hpp"
#include "../support/PartialMachineFixture.hpp"
#include "../support/LiveDelayRig.hpp"
// Effect and I/O rate boundaries, written against SampleTimer::x_oversample.
// The core suite runs them at the production ratio;
// smartgrid_passthrough_rate_tests runs the same cases at ratio 1.
//
#include "doctest.h"

#include <cmath>
#include <limits>
#include <memory>
#include <tuple>
#include <utility>
#include <vector>

#include "../support/GlobalEnv.hpp"
#include "../support/TimeRig.hpp"
#include "DeepVocoder.hpp"
#include "DiscreteFourierTransform.hpp"
#include "Metering.hpp"
#include "PartialMachine.hpp"
#include "QuadDelaySend.hpp"
#include "QuadDelayRotationSmoothing.hpp"
#include "QuadReverb.hpp"
#include "TimeWarpInverter.hpp"

#ifdef SMARTGRID_TEST_OVERSAMPLE
static_assert(SampleTimer::x_oversample == SMARTGRID_TEST_OVERSAMPLE);
#endif

namespace
{

constexpr size_t x_ratio = SampleTimer::x_oversample;

// Amplitude of the component at cyclesPerSample, by projection. Windows
// holding whole cycles have no leakage.
//
double ToneAmplitude(const std::vector<float>& signal, double cyclesPerSample)
{
    double real = 0.0;
    double imag = 0.0;
    for (size_t i = 0; i < signal.size(); ++i)
    {
        double phase = 2.0 * M_PI * cyclesPerSample * static_cast<double>(i);
        real += signal[i] * std::cos(phase);
        imag += signal[i] * std::sin(phase);
    }

    return 2.0 * std::sqrt(real * real + imag * imag) / static_cast<double>(signal.size());
}

double MeanSquare(const std::vector<float>& signal)
{
    double sum = 0.0;
    for (float value : signal)
    {
        sum += value * value;
    }

    return sum / static_cast<double>(signal.size());
}

// Smallest and largest RMS over consecutive blocks.
//
std::pair<double, double> BlockRmsRange(const std::vector<float>& signal, size_t blockSize)
{
    double minRms = std::numeric_limits<double>::infinity();
    double maxRms = 0.0;
    for (size_t start = 0; start + blockSize <= signal.size(); start += blockSize)
    {
        double sum = 0.0;
        for (size_t i = start; i < start + blockSize; ++i)
        {
            sum += signal[i] * signal[i];
        }

        double rms = std::sqrt(sum / static_cast<double>(blockSize));
        minRms = std::min(minRms, rms);
        maxRms = std::max(maxRms, rms);
    }

    return std::make_pair(minRms, maxRms);
}

// Renders a partial-machine response to a quad input pattern; returns the
// four-channel sum of the last window.
//
std::vector<float> RenderPartialMachine(QuadFloat pattern, double cyclesPerSample, size_t numSamples, size_t windowSize)
{
    GlobalEnv::ResetPerTest();
    auto rig = std::make_unique<PartialMachineFixture>();
    std::vector<float> window;
    for (size_t n = 0; n < numSamples; ++n)
    {
        float tone = 0.5f * static_cast<float>(std::sin(2.0 * M_PI * cyclesPerSample * static_cast<double>(n)));
        QuadFloat output = rig->Process(pattern * tone);
        if (n + windowSize >= numSamples)
        {
            window.push_back(output.Sum());
        }
    }

    return window;
}


}

DOCTEST_TEST_CASE("Rate boundaries: reverb keeps its physical delay times, modulation and damping")
{
    GlobalEnv::ResetPerTest();
    QuadReverbInputSetter setter;
    constexpr float x_engineSamplesPerReferenceSample = SampleTimer::x_sampleRate / 192000.0f;
    constexpr float x_widen[] = {0.978615137775f, 1.0f, 0.986803398875f, 0.989701964951f};

    QuadReverbInputSetter::Input knobs;
    const auto minimum = setter.Process(knobs);
    for (size_t channel = 0; channel < 4; ++channel)
    {
        DOCTEST_CHECK(SampleTimer::CycPerSampToHz(minimum.m_dampingBase[channel])
            == doctest::Approx(23.4375).epsilon(1e-6));
        DOCTEST_CHECK(minimum.m_delaySamples[channel] == doctest::Approx(
            240.0f * x_engineSamplesPerReferenceSample * x_widen[channel]));
    }

    knobs.m_dampingBaseKnob = QuadFloat::Splat(1);
    const auto maximumDamping = setter.Process(knobs).m_dampingBase;
    for (size_t channel = 0; channel < 4; ++channel)
    {
        DOCTEST_CHECK(SampleTimer::CycPerSampToHz(maximumDamping[channel])
            == doctest::Approx(24000.0).epsilon(1e-6));
    }

    const auto base = setter.Process(knobs).m_delaySamples;
    knobs.m_delayOffsetKnob = QuadFloat(0.0f, 0.25f, 0.5f, 1.0f);
    const auto expected = base + QuadFloat(-200, -100, 0, 200) * x_engineSamplesPerReferenceSample;
    DOCTEST_CHECK(setter.Process(knobs).m_delaySamples == expected);
    DOCTEST_CHECK(QuadReverb::x_delayCapacity == 262144);
    DOCTEST_CHECK(QuadReverb::x_maxDelaySamples + QuadReverb::x_modulationSamples < QuadReverb::x_delayCapacity);
}

DOCTEST_TEST_CASE("Rate boundaries: a reverb impulse first arrives after the physical loop delay")
{
    GlobalEnv::ResetPerTest();
    auto reverb = std::make_unique<QuadReverb>();
    const size_t delaySamples = 1920 * x_ratio;
    reverb->ComputeCoefficients({QuadFloat::Splat(static_cast<float>(delaySamples)), QuadFloat(),
        QuadFloat::Splat(static_cast<float>(SampleTimer::HzToCycPerSamp(0.5))), QuadFloat::Splat(65536.0f),
        QuadFloat::Splat(QuadReverb::x_defaultSaturatorGain)});

    double before = 0.0;
    for (size_t n = 0; n + 1 < delaySamples; ++n)
    {
        const auto input = n == 0 ? QuadFloat::Splat(0.5f) : QuadFloat();
        const auto output = reverb->Process(input);
        before += (output * output).Sum();
    }

    const auto first = reverb->Process(QuadFloat());
    DOCTEST_CHECK(before < 1e-12);
    DOCTEST_CHECK((first * first).Sum() > 1e-7);
}

DOCTEST_TEST_CASE("Rate boundaries: grains launch every analysis hop's duration in engine samples")
{
    GlobalEnv::ResetPerTest();
    LiveDelayRig rig(0);
    auto& core = rig.m_delay->m_state.m_processor.m_core;
    DOCTEST_CHECK(std::size(core.m_resynth.m_transform.m_output.m_table) == 4096 * x_ratio);
    std::vector<size_t> launches;
    for (size_t n = 0; n <= 4096 * x_ratio; ++n)
    {
        rig.Process({}, {});
        if (core.m_audio.m_playback.m_clock.m_remaining == 1024 * x_ratio)
        {
            launches.push_back(n);
        }
    }

    std::vector<size_t> expected = {0, 1024 * x_ratio, 2048 * x_ratio, 3072 * x_ratio, 4096 * x_ratio};
    DOCTEST_CHECK(launches == expected);
}

DOCTEST_TEST_CASE("Rate boundaries: Quad Delay rotation remains addressable at every switch setting")
{
    GlobalEnv::ResetPerTest();
    LiveDelayRig rig(0);
    auto& state = rig.m_delay->m_state;
    const double alpha = state.m_rotation.m_alpha;
    DOCTEST_REQUIRE(1.0 - alpha >= 0.5);
    DOCTEST_REQUIRE(1.0 - alpha <= 1.0);
    for (int setting = 0; setting < 5; ++setting)
    {
        DOCTEST_CAPTURE(setting);
        rig.SetSwitch(LiveDelayRig::Param::DelayRotate, setting);
        state.m_rotation.m_phases = {0.0, 1.0, std::nextafter(1.0, 0.0), std::numeric_limits<double>::denorm_min()};
        rig.Process({}, {});
        const auto& rotation = state.m_processor.m_spec.m_mapped.m_rotation;
        DOCTEST_CHECK(rotation[0] == static_cast<float>(alpha * setting * 0.25));
        for (size_t lane = 0; lane < 4; ++lane)
        {
            DOCTEST_REQUIRE(state.m_rotation.m_phases[lane] >= 0.0);
            DOCTEST_REQUIRE(state.m_rotation.m_phases[lane] <= 1.0);
            DOCTEST_REQUIRE(std::isfinite(rotation[lane]));
            DOCTEST_CHECK(rotation[lane] == static_cast<float>(state.m_rotation.m_phases[lane]));
        }

        if (setting == 4)
        {
            DOCTEST_CHECK(rotation[1] == 1.0f);
        }
    }
}

DOCTEST_TEST_CASE("Rate boundaries: Quad Delay launches against empty history at both clock grid limits")
{
    GlobalEnv::ResetPerTest();
    LiveDelayRig rig(LiveDelayRig::x_hostPeriod);
    using Param = LiveDelayRig::Param;
    auto& time = rig.m_clock.m_tot;
    auto& delay = *rig.m_delay;
    struct SmoothingInput
    {
        double m_ratio;
    };

    const double alpha = QuadDelayRotationSmoothing::Evaluate(SmoothingInput{static_cast<double>(x_ratio)}).m_alpha;
    DOCTEST_REQUIRE(delay.m_state.m_rotation.m_alpha == alpha);
    rig.SetSwitch(Param::DelayTime, 5);
    for (auto& clockLoop : time.m_sample.m_loops)
    {
        std::get<2>(clockLoop) = 1;
        std::get<6>(clockLoop) = true;
    }

    auto& countdown = delay.m_state.m_processor.m_core.m_audio.m_playback.m_clock.m_remaining;
    for (const double phase : {-0x1p34, 0x1p34})
    {
        for (const size_t ratio : {size_t{1}, TheoryOfTimeBase::x_maxNominalCycleRatio})
        {
            std::get<2>(time.m_sample.m_loops[0]) = ratio;
            time.m_phaseClock.m_phase = phase;
            const double magnitude = std::abs(phase);
            const double ulp = std::nextafter(magnitude, std::numeric_limits<double>::infinity()) - magnitude;
            const double period = 1.0 / static_cast<double>(ratio);
            for (int setting = 0; setting < 16; ++setting)
            {
                DOCTEST_CAPTURE(phase);
                DOCTEST_CAPTURE(ratio);
                DOCTEST_CAPTURE(setting);
                rig.SetSwitch(Param::DelayReadSpeed, setting);
                countdown = 0;
                SampleTimer::IncrementSample();
                const auto output = delay.Process({}, {}, rig.m_encoders, time);
                DOCTEST_CHECK(countdown == 1024 * x_ratio);
                for (size_t lane = 0; lane < 4; ++lane)
                {
                    const double read = delay.HeadOutput().m_readPhase[lane];
                    DOCTEST_CHECK(std::isfinite(read));
                    DOCTEST_CHECK(delay.ActiveLoops()[lane] == 0);
                    DOCTEST_CHECK(read >= phase - period - 16 * ulp);
                    DOCTEST_CHECK(read <= phase + 16 * ulp);
                    DOCTEST_CHECK(output[lane] == 0.0f);
                    if (ratio == 1 && setting == 10)
                    {
                        DOCTEST_CHECK(read == phase - 1.0);
                    }
                }
            }
        }
    }
}

DOCTEST_TEST_CASE("Rate boundaries: the delay line is written once per host frame")
{
    GlobalEnv::ResetPerTest();
    LiveDelayRig rig(2048);
    const auto& tape = rig.m_delay->m_state.m_processor.m_core.m_audio.m_writer.m_tape;
    DOCTEST_CHECK_FALSE(std::isfinite(tape.m_latestSampleTime));
    const size_t numSamples = 4096 * x_ratio;
    for (size_t n = 0; n < numSamples; ++n)
    {
        rig.Process(QuadFloat::Splat(0.5f), {});
        const size_t completedFrames = (n + 1) / x_ratio;
        if (completedFrames != 0)
        {
            DOCTEST_REQUIRE(tape.m_latestSampleTime == static_cast<double>(completedFrames));
        }
        else
        {
            DOCTEST_REQUIRE_FALSE(std::isfinite(tape.m_latestSampleTime));
        }
    }

    // Writes land on the engine clock's completed host samples.
    //
    DOCTEST_CHECK(tape.m_firstSampleTime == 1.0);
    DOCTEST_CHECK(tape.m_delayLine[0][0] == 0.0f);
    DOCTEST_CHECK(tape.m_delayLine[4096][0] != 0.0f);
    DOCTEST_CHECK(tape.m_delayLine[4097][0] == 0.0f);
}

DOCTEST_TEST_CASE("Rate boundaries: delay tones keep their gain and shift by the requested octave")
{
    const double hostCycles = 18.0 / 4096.0;
    for (bool shifted : {false, true})
    {
        DOCTEST_CAPTURE(shifted);
        GlobalEnv::ResetPerTest();
        LiveDelayRig rig(8192);
        rig.SetKnob(LiveDelayRig::Param::ResynthShiftFade, QuadFloat::Splat(shifted ? 1.0f : 0.0f));
        const size_t numSamples = 32768 * x_ratio;
        const size_t windowSize = 4096 * x_ratio;
        std::vector<float> window;
        for (size_t n = 0; n < numSamples; ++n)
        {
            double host = static_cast<double>(n) / x_ratio;
            float tone = 0.01f * static_cast<float>(std::cos(2.0 * M_PI * hostCycles * host));
            float output = rig.Process(QuadFloat(tone, 0.0f, 0.0f, 0.0f), {})[0];
            if (n + windowSize >= numSamples)
            {
                window.push_back(output);
            }
        }

        double targetCycles = (shifted ? 2.0 : 1.0) * hostCycles / x_ratio;
        double amplitude = ToneAmplitude(window, targetCycles);
        double meanSquare = MeanSquare(window);
        DOCTEST_INFO("amplitude " << amplitude << " mean square " << meanSquare);
        const auto [minRms, maxRms] = BlockRmsRange(window, 1024 * x_ratio);
        DOCTEST_CHECK(maxRms / minRms < 1.01);
        DOCTEST_CHECK(amplitude > 0.0100);
        DOCTEST_CHECK(amplitude < 0.0112);
        DOCTEST_CHECK(meanSquare > 0.00005);
        DOCTEST_CHECK(meanSquare < 0.000063);
        DOCTEST_CHECK(meanSquare - amplitude * amplitude / 2.0 < 1e-9);

        using Spectrum = DiscreteFourierTransformGeneric<float, 1, x_ratio == 1 ? 12 : 14>;
        auto table = std::make_unique<Spectrum::Table>();
        auto spectrum = std::make_unique<Spectrum>();
        DOCTEST_REQUIRE(window.size() == Spectrum::x_tableSize);
        for (size_t i = 0; i < window.size(); ++i)
        {
            table->m_table[i][0] = window[i];
        }

        spectrum->Transform(*table);
        const size_t targetBin = shifted ? 36 : 18;
        for (size_t bin = 1; bin < Spectrum::x_maxComponents; ++bin)
        {
            if (bin != targetBin)
            {
                DOCTEST_REQUIRE(std::abs(spectrum->m_components[bin][0]) < 1e-5f);
            }
        }
    }
}

DOCTEST_TEST_CASE("Rate boundaries: the delay stays finite through maximum feedback")
{
    GlobalEnv::ResetPerTest();
    LiveDelayRig rig(4800);
    rig.SetKnob(LiveDelayRig::Param::DelayFeedback, QuadFloat::Splat(1.0f));
    RGen gen;
    QuadFloat output = QuadFloat::Splat(0.0f);
    float peak = 0.0f;
    const size_t numSamples = SampleTimer::x_sampleRate * 2;
    for (size_t n = 0; n < numSamples; ++n)
    {
        QuadFloat noise = n < SampleTimer::x_sampleRate / 10
            ? QuadFloat(gen.UniGen(), gen.UniGen(), gen.UniGen(), gen.UniGen()) * 2.0f - QuadFloat::Splat(1.0f)
            : QuadFloat::Splat(0.0f);
        output = rig.Process(noise, output);
        for (size_t i = 0; i < 4; ++i)
        {
            DOCTEST_REQUIRE(std::isfinite(output[i]));
            peak = std::max(peak, std::abs(output[i]));
        }
    }

    DOCTEST_INFO("peak " << peak);
    DOCTEST_CHECK(peak > 0.001f);
    DOCTEST_CHECK(peak < 8.0f);
}

DOCTEST_TEST_CASE("Rate boundaries: the live delay keeps valid lanes and queued tails through missing history")
{
    GlobalEnv::ResetPerTest();
    LiveDelayRig rig(4096);
    rig.SetKnob(LiveDelayRig::Param::DelayTimeFactor, QuadFloat(0.875f, 0.125f, 0.125f, 0.125f));
    constexpr size_t x_loseHistory = 16384;
    double missingEnergy = 0;
    double validEnergy = 0;
    double tailEnergy = 0;
    for (size_t n = 0; n < (x_loseHistory + 3072) * x_ratio; ++n)
    {
        if (n == x_loseHistory * x_ratio)
        {
            rig.SetKnob(LiveDelayRig::Param::DelayTimeFactor, QuadFloat::Splat(0.875f));
        }

        const auto tone = static_cast<float>(0.2 * std::sin(2.0 * M_PI * 18.0 * n / (4096.0 * x_ratio)));
        const auto output = rig.Process(QuadFloat::Splat(tone), {});
        missingEnergy += output[0] * output[0];
        if (12288 * x_ratio <= n && n < x_loseHistory * x_ratio)
        {
            validEnergy += output[1] * output[1];
        }
        else if ((x_loseHistory + 1024) * x_ratio <= n)
        {
            tailEnergy += output[1] * output[1];
        }
    }

    DOCTEST_CHECK(missingEnergy == 0.0);
    DOCTEST_CHECK(validEnergy > 1.0);
    DOCTEST_CHECK(tailEnergy > 1.0);
}

DOCTEST_TEST_CASE("Rate boundaries: delay tape heads count cycles at either engine rate")
{
    GlobalEnv::ResetPerTest();
    LiveDelayRig rig(8192);
    rig.m_clock.SetGlobalPeriodSamples(static_cast<double>(SampleTimer::x_sampleRate));
    rig.Process({}, {});
    double start = rig.m_delay->m_writeHead;
    const size_t numSamples = 4800 * x_ratio;
    for (size_t n = 0; n < numSamples; ++n)
    {
        rig.Process({}, {});
    }

    DOCTEST_CHECK(rig.m_delay->m_writeHead - start == doctest::Approx(0.1));
    DOCTEST_CHECK(rig.m_clock.GlobalPeriodSamples() == doctest::Approx(48000.0 * x_ratio));
    DOCTEST_CHECK(rig.m_delay->HeadOutput().m_loopPeriod[0] == 1.0);
}

DOCTEST_TEST_CASE("Rate boundaries: the partial machine analyzes decimated mono input every host hop")
{
    GlobalEnv::ResetPerTest();
    auto rig = std::make_unique<PartialMachineFixture>();
    DOCTEST_CHECK(std::size(rig->m_machine.Stream().m_machine.m_transform.m_output.m_table) == 4096 * x_ratio);
    const size_t numSamples = 4096 * x_ratio + 3;
    for (size_t n = 0; n < numSamples; ++n)
    {
        rig->Knob(PartialMachineFixture::Param::PartialMachineUnison) = QuadFloat::Splat(static_cast<float>(n + 1) / numSamples);
        rig->Process({});
        const size_t lastHop = (n + 1) / (1024 * x_ratio) * (1024 * x_ratio);
        DOCTEST_REQUIRE(rig->m_machine.m_state.m_processor.m_spec.m_synthesis.m_controls.m_unison[0] ==
            static_cast<float>(lastHop) / numSamples);
    }

    const auto& captureClock = rig->m_machine.Stream().m_capture.m_clock;
    DOCTEST_CHECK(captureClock.m_hostIndex == (numSamples / x_ratio) % PartialMachine::x_tableSize);
    DOCTEST_CHECK(captureClock.m_subSample == numSamples % x_ratio);
}

DOCTEST_TEST_CASE("Rate boundaries: partial-machine tones keep pitch, gain and continuity")
{
    GlobalEnv::ResetPerTest();
    const double cyclesPerSample = 18.0 / (4096.0 * x_ratio);
    const size_t numSamples = 12 * 4096 * x_ratio;
    const size_t windowSize = 4096 * x_ratio;
    std::vector<float> window = RenderPartialMachine(QuadFloat::Splat(1.0f), cyclesPerSample, numSamples, windowSize);
    double amplitude = ToneAmplitude(window, cyclesPerSample);
    double meanSquare = MeanSquare(window);
    std::pair<double, double> rmsRange = BlockRmsRange(window, 1024 * x_ratio);
    double minRms = rmsRange.first;
    double maxRms = rmsRange.second;
    DOCTEST_INFO("amplitude " << amplitude << " mean square " << meanSquare << " RMS range " << minRms << " to " << maxRms);
    DOCTEST_CHECK(amplitude == doctest::Approx(2.258).epsilon(0.015).scale(0.0));
    DOCTEST_CHECK(meanSquare - amplitude * amplitude / 2.0 < 1e-3 * meanSquare);
    DOCTEST_CHECK(maxRms / minRms < 1.01);
}

DOCTEST_TEST_CASE("Rate boundaries: the partial machine sums its input to mono before analysis")
{
    GlobalEnv::ResetPerTest();
    const double cyclesPerSample = 18.0 / (4096.0 * x_ratio);
    const size_t numSamples = 8 * 4096 * x_ratio;
    const size_t windowSize = 4096 * x_ratio;
    std::vector<float> spread = RenderPartialMachine(QuadFloat(2.0f, 2.0f, 0.0f, 0.0f), cyclesPerSample, numSamples, windowSize);
    std::vector<float> single = RenderPartialMachine(QuadFloat(4.0f, 0.0f, 0.0f, 0.0f), cyclesPerSample, numSamples, windowSize);
    std::vector<float> cancelled = RenderPartialMachine(QuadFloat(1.0f, -1.0f, 1.0f, -1.0f), cyclesPerSample, numSamples, windowSize);
    DOCTEST_CHECK(spread == single);
    DOCTEST_CHECK(MeanSquare(spread) > 1.0);
    DOCTEST_CHECK(MeanSquare(cancelled) < 1e-12);
}

DOCTEST_TEST_CASE("Rate boundaries: the deep vocoder analyzes at the host rate and returns engine pitches")
{
    GlobalEnv::ResetPerTest();
    auto vocoder = std::make_unique<DeepVocoder>();
    DeepVocoder::Input input;
    input.m_enabled = true;
    const double hz = 440.0;
    const size_t numSamples = SampleTimer::x_sampleRate / 2;
    for (size_t n = 0; n < numSamples; ++n)
    {
        float tone = 0.5f * static_cast<float>(std::sin(2.0 * M_PI * SampleTimer::HzToCycPerSamp(hz) * static_cast<double>(n)));
        vocoder->Process(tone, input);
    }

    const auto& captureClock = vocoder->m_state.m_processor.m_stream.m_capture.m_clock;
    DOCTEST_CHECK(captureClock.m_hostIndex == (numSamples / x_ratio) % DeepVocoder::x_tableSize);
    DOCTEST_CHECK(captureClock.m_subSample == numSamples % x_ratio);
    DOCTEST_REQUIRE(vocoder->TrackerModel().m_count != 0);

    DeepVocoder::VoiceInput& voice = input.m_voiceInput[0];
    voice.m_pitchRatioPre.m_expParam = 1.0f;
    voice.m_pitchCenter = static_cast<float>(SampleTimer::HzToCycPerSamp(hz));
    voice.m_pitchRatioPost = 1.0f;
    const auto omega = vocoder->TransformNote(0, input);
    DOCTEST_REQUIRE(omega.has_value());
    DOCTEST_CHECK(SampleTimer::CycPerSampToHz(*omega) == doctest::Approx(hz).epsilon(0.01));

    auto uiState = std::make_unique<DeepVocoder::UIState>();
    vocoder->PopulateUIState(uiState.get());
    DOCTEST_CHECK(SampleTimer::CycPerHostSampToHz(uiState->GetPitchCenter(0)) == doctest::Approx(hz).epsilon(1e-6));
    DOCTEST_CHECK(SampleTimer::CycPerHostSampToHz(uiState->GetUsedOmega(0)) == doctest::Approx(hz).epsilon(0.01));
}

DOCTEST_TEST_CASE("Rate boundaries: meters hold peaks and smooth levels in host frames")
{
    GlobalEnv::ResetPerTest();
    Meter meter;
    for (size_t n = 0; n < x_ratio; ++n)
    {
        meter.Process(Meter::Vector::Splat(n == 0 ? 1.0f : 0.0f));
    }

    for (size_t n = 0; n < (SampleTimer::x_hostSampleRate - 1) * x_ratio; ++n)
    {
        meter.Process(Meter::Vector::Splat(0.0f));
    }

    DOCTEST_CHECK(meter.m_peak[0] == 1.0f);
    for (size_t n = 0; n < 1000 * x_ratio; ++n)
    {
        meter.Process(Meter::Vector::Splat(0.0f));
    }

    DOCTEST_CHECK(meter.m_peak[0] < 1.0f);

    Meter steady;
    float saturated = 0.0f;
    for (size_t n = 0; n < 1000 * x_ratio; ++n)
    {
        saturated = steady.ProcessAndSaturate(Meter::Vector::Splat(0.5f))[0];
    }

    double hostFrames = 1000.0;
    double expected = saturated * saturated * (1.0 - std::pow(1.0 - 0.0008, hostFrames));
    DOCTEST_CHECK(steady.m_rms[0] == doctest::Approx(expected).epsilon(1e-3));
}
