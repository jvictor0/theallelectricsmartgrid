#include "doctest.h"
#include "../support/GlobalEnv.hpp"
#include "../support/QuadDelayFrameFixture.hpp"
#include "LiveGrainCapture.hpp"
#include "../support/LiveDelayRig.hpp"
#include "TimeWarpInverter.hpp"
#include "../support/TimeRig.hpp"
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <memory>

namespace
{

constexpr size_t x_testSize = 1 << 16;
using Inverter = TimeWarpInverter<x_testSize>;

}

DOCTEST_TEST_CASE("DelayWarp: generated grain capture preserves wrapped taps and silent missing lanes")
{
    using Capture = LiveGrainCapture<float, 4>;
    using Frame = QuadDelayFrameFixture<SampleTimer::x_oversample>::Buffer;
    using LiveTape = decltype(QuadDelaySend::Module::State::m_processor.m_core.m_audio.m_writer.m_tape.m_delayLine);
    constexpr size_t x_liveSize = std::tuple_size_v<LiveTape>;
    struct TapeView
    {
        std::array<QuadFloat, 2048> m_samples{};

        const QuadFloat& operator[](size_t index) const
        {
            DOCTEST_REQUIRE(index < std::tuple_size_v<LiveTape>);
            return m_samples[index % m_samples.size()];
        }
    } tape;

    for (size_t i = 0; i < tape.m_samples.size(); ++i)
    {
        float x = static_cast<float>(i);
        tape.m_samples[i] = QuadFloat(x, x * x, -x, 1);
    }

    // Independent Catmull-Rom weights for the four recorded samples.
    //
    const auto expected = [&](double position, size_t lane)
    {
        const auto base = static_cast<int64_t>(std::floor(position));
        const double t = position - std::floor(position);
        const auto at = [&](int offset)
        {
            return tape.m_samples[static_cast<size_t>(base + offset) % tape.m_samples.size()][lane];
        };
        return 0.25 * (at(-1) * (-t + 2*t*t - t*t*t) + at(0) * (2 - 5*t*t + 3*t*t*t)
            + at(1) * (t + 4*t*t - 3*t*t*t) + at(2) * (-t*t + t*t*t));
    };

    std::array<float, 4096> hann;
    hann.fill(0.5f);
    struct CaptureView
    {
        TapeView& m_audio;
        const std::array<float, 4096>& m_hann;
        Frame m_previous;
        Frame m_current;
    } captured{{tape}, hann, {}, {}};

    constexpr std::array<double, 3> x_starts{static_cast<double>(x_liveSize) - 0.25, -0.5, 7.0};
    const Capture::Input input{{std::tuple{x_starts[0], true}, std::tuple{x_starts[1], true},
        std::tuple{x_starts[2], true}, std::tuple{std::numeric_limits<double>::quiet_NaN(), false}}};
    Capture::Process(captured, input);
    DOCTEST_CHECK(captured.m_previous.m_table[0][2] != captured.m_current.m_table[0][2]);
    for (size_t index : {0u, 1u, 2u, 1023u, 1024u, 4095u})
    {
        for (size_t channel = 0; channel < x_starts.size(); ++channel)
        {
            const double time = x_starts[channel] + static_cast<double>(index);
            DOCTEST_CHECK(captured.m_current.m_table[index][channel] == doctest::Approx(expected(time, channel)).epsilon(1e-6));
            DOCTEST_CHECK(captured.m_previous.m_table[index][channel] == doctest::Approx(expected(time - 1024, channel)).epsilon(1e-6));
        }

        DOCTEST_CHECK(captured.m_current.m_table[index][3] == 0);
        DOCTEST_CHECK(captured.m_previous.m_table[index][3] == 0);
    }
}

DOCTEST_TEST_CASE("DelayWarp: ascending inverse mapping crosses negative time and zero")
{
    auto storage = std::make_unique<Inverter>();
    auto& inverter = *storage;
    constexpr double x_realBase = 17700716.0;
    double realTime = x_realBase;
    for (int n = 0; n < 64; ++n)
    {
        inverter.Write(-32.0 + n, realTime++);
    }

    DOCTEST_CHECK(inverter.GetRealTime(-20.5) - x_realBase == doctest::Approx(11.5).epsilon(1e-7));
    DOCTEST_CHECK(inverter.GetRealTime(-0.5) - x_realBase == doctest::Approx(31.5).epsilon(1e-7));
    DOCTEST_CHECK(inverter.GetRealTime(0.5) - x_realBase == doctest::Approx(32.5).epsilon(1e-7));
}

DOCTEST_TEST_CASE("DelayWarp: abrupt forward acceleration cannot overshoot recorded timestamps")
{
    auto storage = std::make_unique<Inverter>();
    auto& inverter = *storage;
    constexpr double x_realBase = 17700716.0;
    double realTime = x_realBase;
    for (int n = 0; n < 20; ++n)
    {
        inverter.Write(10000.0 + n, realTime++);
    }

    inverter.Write(20000, realTime++);
    inverter.Write(20001, realTime++);
    DOCTEST_CHECK(inverter.GetRealTime(12514.25) - x_realBase == doctest::Approx(19.25).epsilon(1e-7));
    DOCTEST_CHECK(inverter.GetRealTime(17504.75) - x_realBase == doctest::Approx(19.75).epsilon(1e-7));
}

DOCTEST_TEST_CASE("DelayWarp: fractional inverse lookup stays between its adjacent timestamps")
{
    auto storage = std::make_unique<Inverter>();
    auto& inverter = *storage;
    inverter.m_payload.m_base[x_testSize - 1] = -1000;
    inverter.m_payload.m_base[0] = 100;
    inverter.m_payload.m_base[1] = 101;
    inverter.m_payload.m_fallback[0] = 101;
    inverter.m_payload.m_base[2] = 9000;
    DOCTEST_CHECK(inverter.GetRealTime(0.5) == doctest::Approx(100.5));
    DOCTEST_CHECK(inverter.GetRealTime(-65535.5) == doctest::Approx(100.5));
}

DOCTEST_TEST_CASE("DelayWarp: reversal preserves old history until forward motion replaces it")
{
    auto storage = std::make_unique<Inverter>();
    auto& inverter = *storage;
    constexpr double x_realBase = 17700716.0;
    double realTime = x_realBase;
    for (int position = 0; position <= 100; ++position)
    {
        inverter.Write(position, realTime++);
    }

    for (int position = 90; position >= 50; --position)
    {
        inverter.Write(position, realTime++);
    }

    DOCTEST_CHECK(inverter.m_writer.m_descending);
    DOCTEST_CHECK(inverter.GetRealTime(60) - x_realBase == doctest::Approx(60).epsilon(1e-7));
    for (int position = 51; position <= 70; ++position)
    {
        inverter.Write(position, realTime++);
    }

    DOCTEST_CHECK_FALSE(inverter.m_writer.m_descending);
    DOCTEST_CHECK(inverter.GetRealTime(60) - x_realBase == doctest::Approx(151).epsilon(1e-7));
    DOCTEST_CHECK(inverter.GetRealTime(80) - x_realBase == doctest::Approx(80).epsilon(1e-7));
}

DOCTEST_TEST_CASE("DelayWarp: held positions resume from the latest recorded timestamp")
{
    auto storage = std::make_unique<Inverter>();
    auto& inverter = *storage;
    constexpr double x_realBase = 17700716.0;
    double realTime = x_realBase;
    const double positions[] = {100, 101, 101, 101, 102, 103, 104};
    for (double position : positions)
    {
        inverter.Write(position, realTime++);
    }

    DOCTEST_CHECK(inverter.GetRealTime(101.5) - x_realBase == doctest::Approx(3.5).epsilon(1e-7));
}

DOCTEST_TEST_CASE("DelayWarp: the first forward interval replaces history immediately after reversal")
{
    for (double offset : {0.0, -60.0})
    {
        auto storage = std::make_unique<Inverter>();
        auto& inverter = *storage;
        constexpr double x_realBase = 17700716.0;
        double realTime = x_realBase;
        for (int position = 0; position <= 100; ++position)
        {
            inverter.Write(offset + position, realTime++);
        }

        for (int position = 90; position >= 50; --position)
        {
            inverter.Write(offset + position, realTime++);
        }

        DOCTEST_CHECK(inverter.GetRealTime(offset + 55) - x_realBase == doctest::Approx(55));
        inverter.Write(offset + 60, realTime++);
        DOCTEST_CHECK(inverter.GetRealTime(offset + 55) - x_realBase == doctest::Approx(141.5));
        DOCTEST_CHECK(inverter.GetRealTime(offset + 59) - x_realBase == doctest::Approx(141.9));
        DOCTEST_CHECK(inverter.GetRealTime(offset + 65) - x_realBase == doctest::Approx(65));
        inverter.Write(offset + 70, realTime++);
        DOCTEST_CHECK(inverter.GetRealTime(offset + 65) - x_realBase == doctest::Approx(142.5));
    }
}

DOCTEST_TEST_CASE("DelayWarp: real high-Mult clock retains reversals without losing sustained tone")
{
    struct Setting
    {
        float m_shape;
        float m_index;
        float m_skew;
    };

    const Setting settings[] = {{0, 0.5f, 0.5f}, {1, 0.5f, 0.5f}, {0, 1, 0}, {1, 1, 1}};
    for (Setting setting : settings)
    {
        GlobalEnv::ResetPerTest();
        LiveDelayRig live(0.75 * LiveDelayRig::x_hostPeriod);
        auto& rig = live.m_clock;
        rig.SetGlobalPeriodSamples(192000);
        rig.SetRunning(true);
        rig.m_input.m_phaseModLFOInput.m_center = 1;
        rig.m_input.m_phaseModLFOInput.m_shape = setting.m_shape;
        rig.m_input.m_phaseModLFOInput.m_attackFrac = setting.m_skew;
        rig.m_input.m_lfoMult.m_expParam = 16;
        rig.m_input.m_modIndex.Update(setting.m_index);
        live.SetSwitch(LiveDelayRig::Param::DelayTime, 5);
        bool finite = true;
        bool reversed = false;
        bool negativePosition = false;
        double lastHead = 0;
        double maxAdvance = 0;
        double blockEnergy = 0;
        double minRms = 1;
        double maxRms = 0;
        double toneReal = 0;
        double toneImag = 0;
        int measuredSamples = 0;
        for (int n = 0; n < 576000; ++n)
        {
            rig.AdvanceSample();
            double head = rig.Get()->m_phaseClock.m_phase;
            if (n > 0)
            {
                reversed = reversed || head < lastHead;
                maxAdvance = std::max(maxAdvance, head - lastHead);
            }

            negativePosition = negativePosition || head < 0;
            lastHead = head;
            double phase = 2 * M_PI * SampleTimer::HzToCycPerSamp(750.0) * n;
            const float sample = 0.2f * std::sin(phase);
            const auto output = live.m_delay->Process(QuadFloat::Splat(sample), {}, live.m_encoders, *rig.Get());
            finite = finite && std::isfinite(output[0]);
            if (n >= 384000)
            {
                ++measuredSamples;
                blockEnergy += output[0] * output[0];
                toneReal += output[0] * std::cos(phase);
                toneImag += output[0] * std::sin(phase);
                if (measuredSamples % 1024 == 0)
                {
                    double rms = std::sqrt(blockEnergy / 1024);
                    minRms = std::min(minRms, rms);
                    maxRms = std::max(maxRms, rms);
                    blockEnergy = 0;
                }
            }
        }

        DOCTEST_INFO("shape=" << setting.m_shape << " index=" << setting.m_index << " skew=" << setting.m_skew
            << " RMS=" << minRms << ".." << maxRms << " max advance=" << maxAdvance);
        DOCTEST_CHECK(finite);
        DOCTEST_CHECK(reversed);
        DOCTEST_CHECK(negativePosition);
        DOCTEST_CHECK(maxRms / minRms < 1.001);
        double toneAmplitude = 2.0 * std::hypot(toneReal, toneImag) / measuredSamples;
        DOCTEST_CHECK(toneAmplitude == doctest::Approx(0.2 * 0.5 / std::tanh(0.5)).epsilon(0.02).scale(0.0));
        DOCTEST_MESSAGE("high-Mult shape=" << setting.m_shape << " index=" << setting.m_index << " skew=" << setting.m_skew
            << " RMS=" << minRms << ".." << maxRms << " max advance=" << maxAdvance);
    }
}

DOCTEST_TEST_CASE("DelayWarp: unavailable history and fractional reads use explicit timestamps")
{
    TimeWarpInverter<16> inverse;
    DOCTEST_CHECK_FALSE(std::isfinite(inverse.GetRealTime(-1.0)));
    DOCTEST_CHECK_FALSE(std::isfinite(inverse.GetRealTime(0.0)));
    inverse.Write(0.0, 1000000000.0);
    inverse.Write(1.0, 1000000004.0);
    DOCTEST_CHECK(inverse.GetRealTime(0.0) == 1000000000.0);
    DOCTEST_CHECK(inverse.GetRealTime(0.5) == 1000000002.0);
    inverse.Write(4.0, 1000000016.0);
    DOCTEST_CHECK(inverse.GetRealTime(2.5) == doctest::Approx(1000000010.0).epsilon(1e-12));
    inverse.Write(2.0, 1000000100.0);
    inverse.Write(3.0, 1000000112.0);
    DOCTEST_CHECK(inverse.GetRealTime(2.0) == 1000000100.0);
    inverse.Write(4.0, 1000000120.0);
    DOCTEST_CHECK(inverse.GetRealTime(2.5) == doctest::Approx(1000000106.0).epsilon(1e-12));
}

DOCTEST_TEST_CASE("DelayWarp: the clock inverse and host audio share absolute engine timestamps")
{
    GlobalEnv::ResetPerTest();
    constexpr size_t x_origin = static_cast<size_t>(1) << 34;
    SampleTimer::s_instance->m_sample = x_origin;
    LiveDelayRig rig(0);
    rig.m_clock.SetGlobalPeriodSamples(256);
    auto& tape = rig.m_delay->m_state.m_processor.m_core.m_audio.m_writer.m_tape;
    double phaseAtTen = 0;
    double phaseAtEleven = 0;
    for (size_t n = 1; n <= 64; ++n)
    {
        rig.Process(QuadFloat::Splat(0.1f), {});
        if (n == 10)
        {
            phaseAtTen = rig.m_clock.Get()->m_phaseClock.m_phase;
        }
        else if (n == 11)
        {
            phaseAtEleven = rig.m_clock.Get()->m_phaseClock.m_phase;
        }

        if (SampleTimer::IsHostFrame())
        {
            DOCTEST_CHECK(tape.m_latestSampleTime == static_cast<double>(SampleTimer::GetHostSample()));
        }
    }

    DOCTEST_REQUIRE(phaseAtEleven > phaseAtTen);
    const double engineTime = rig.m_clock.Get()->ModulatedInverse().GetRealTime((phaseAtTen + phaseAtEleven) * 0.5);
    DOCTEST_CHECK(engineTime - static_cast<double>(x_origin) == 10.5);
    DOCTEST_CHECK(tape.m_firstSampleTime == static_cast<double>(x_origin / SampleTimer::x_oversample + 1));
    DOCTEST_CHECK(tape.m_latestSampleTime == static_cast<double>(SampleTimer::GetHostSample()));
}

DOCTEST_TEST_CASE("DelayWarp: a one-second delay is silent until recorded audio becomes available")
{
    GlobalEnv::ResetPerTest();
    LiveDelayRig rig(0);
    rig.m_clock.SetGlobalPeriodSamples(65536 * SampleTimer::x_oversample);
    rig.SetKnob(LiveDelayRig::Param::DelayTimeFactor, QuadFloat::Splat(48000.0f / 65536.0f));
    double lateEnergy = 0;
    size_t lateSamples = 0;
    for (size_t n = 0; n < SampleTimer::x_sampleRate * 3 / 2; ++n)
    {
        const float tone = 0.2f * std::sin(2.0 * M_PI * 750.0 * n / SampleTimer::x_sampleRate);
        const float output = rig.Process(QuadFloat::Splat(tone), {})[0];
        DOCTEST_REQUIRE(std::isfinite(output));
        if (n < SampleTimer::x_sampleRate / 2)
        {
            DOCTEST_REQUIRE(output == 0.0f);
        }
        else if (n > SampleTimer::x_sampleRate * 5 / 4)
        {
            lateEnergy += output * output;
            ++lateSamples;
        }
    }

    const double expected = 0.2 * 0.5 / std::tanh(0.5) / std::sqrt(2.0);
    DOCTEST_CHECK(std::sqrt(lateEnergy / lateSamples) == doctest::Approx(expected).epsilon(0.02).scale(0.0));
}
