#include "doctest.h"
#include "../support/GlobalEnv.hpp"
#include "../support/LiveDelayRig.hpp"
#include "../support/Signal.hpp"
#include <cmath>

DOCTEST_TEST_CASE("Quad Delay attack below 0.05 is immediate and resumes smoothing at the boundary")
{
    const float settings[] = {0.0f, std::nextafter(0.05f, 0.0f), 0.05f, 0.75f, 0.02f};
    for (size_t pass = 0; pass < std::size(settings); ++pass)
    {
        GlobalEnv::ResetPerTest();
        LiveDelayRig rig(8192);
        TestSignal::WhiteNoise noise(0x5eed);
        for (size_t lane = 0; lane < 4; ++lane)
        {
            rig.Knob(LiveDelayRig::Param::ResynthSlewUp)[lane] = settings[(pass + lane) % std::size(settings)];
        }

        const auto& core = rig.m_delay->m_state.m_processor.m_core;
        const auto& targets = core.m_resynth.m_analysisMagnitude;
        for (size_t tick = 0; tick < 32768 * SampleTimer::x_oversample && targets[85][0] == 0; ++tick)
        {
            rig.Process(QuadFloat::Splat(0.1f * noise.Next()), {});
        }

        for (size_t lane = 0; lane < 4; ++lane)
        {
            const float knob = rig.Knob(LiveDelayRig::Param::ResynthSlewUp)[lane];
            DOCTEST_CAPTURE(knob);
            DOCTEST_CAPTURE(lane);
            const double rate = knob < 0.05f ? 0.5 : std::pow(2048.0, 1.0 - knob) / 4096.0;
            DOCTEST_CHECK(core.m_grain.m_slew[lane] == doctest::Approx(rate).epsilon(1e-5));
            for (size_t bin : {size_t{1}, size_t{85}, targets.size() - 1})
            {
                const float target = targets[bin][lane];
                const float actual = core.m_resynth.m_synthesisMagnitude[bin][lane];
                DOCTEST_REQUIRE(target > 0);
                if (knob < 0.05f)
                {
                    DOCTEST_CHECK(actual == target);
                }
                else
                {
                    const double alpha = 1.0 - std::exp(-2.0 * M_PI * rate);
                    DOCTEST_CHECK(actual / target == doctest::Approx(alpha).epsilon(1e-5));
                    DOCTEST_CHECK(actual < target);
                }
            }
        }
    }
}

DOCTEST_TEST_CASE("Quad Delay is silent before a warmed impulse and returns finite energy")
{
    GlobalEnv::ResetPerTest();
    LiveDelayRig rig(8192);
    constexpr size_t x_ratio = SampleTimer::x_oversample;
    constexpr size_t x_impulse = (16384 + 317) * x_ratio;
    double energy = 0.0;
    for (size_t tick = 0; tick < 32768 * x_ratio; ++tick)
    {
        const float impulse = x_impulse <= tick && tick < x_impulse + x_ratio ? 1.0f : 0.0f;
        const QuadFloat out = rig.Process(QuadFloat(impulse, 0, 0, 0), {});
        for (size_t lane = 0; lane < 4; ++lane)
        {
            DOCTEST_REQUIRE(std::isfinite(out[lane]));
            DOCTEST_REQUIRE(std::abs(out[lane]) < 2.0f);
            if (tick < x_impulse)
            {
                DOCTEST_REQUIRE(out[lane] == 0.0f);
            }
        }

        energy += out[0] * out[0];
    }

    DOCTEST_CHECK(energy > 1e-4);
    DOCTEST_CHECK(energy < 2.0 * x_ratio);
}

DOCTEST_TEST_CASE("Quad Delay stays bounded as feedback, tape speed and tempo change")
{
    GlobalEnv::ResetPerTest();
    LiveDelayRig rig(4096);
    TestSignal::WhiteNoise knobs(0xFEEDFACEULL);
    TestSignal::WhiteNoise signal(0xABCD1234ULL);
    QuadFloat tail{};
    float peak = 0.0f;
    for (size_t tick = 0; tick < 2 * SampleTimer::x_sampleRate; ++tick)
    {
        if (tick % 512 == 0)
        {
            const float unit = 0.5f + 0.5f * knobs.Next();
            rig.Knob(LiveDelayRig::Param::DelayFeedback) = QuadFloat::Splat(0.7f * unit);
            rig.m_clock.SetGlobalPeriodSamples((0.5 + 1.5 * unit) * LiveDelayRig::x_hostPeriod * SampleTimer::x_oversample);
            rig.SetSwitch(LiveDelayRig::Param::DelayReadSpeed, static_cast<int>(15 * unit));
        }

        tail = rig.Process(QuadFloat::Splat(0.1f * signal.Next()), tail);
        for (size_t lane = 0; lane < 4; ++lane)
        {
            DOCTEST_REQUIRE(std::isfinite(tail[lane]));
            peak = std::max(peak, std::abs(tail[lane]));
        }
    }

    DOCTEST_CHECK(peak > 1e-4f);
    DOCTEST_CHECK(peak < 10.0f);
}
