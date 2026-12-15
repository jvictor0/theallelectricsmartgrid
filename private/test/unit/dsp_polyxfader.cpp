#include "doctest.h"
#include "TheoryOfTime.hpp"

#include <cmath>

namespace
{
void InstallTestTopology(TheoryOfTimeBase::Sample& sample)
{
    TheoryOfTimeBase::Input input;
    for (size_t i = 0; i < TheoryOfTimeBase::x_globalLoop; ++i)
    {
        input.m_input[i] = TheoryOfTimeBase::GetLoop(sample, i).m_input;
    }

    // Accept the topology with the stopped clock, then combine it with the
    // synthetic phase supplied by the test.
    //
    TheoryOfTimeBase clock;
    clock.Process(input);
    for (size_t i = 0; i < TheoryOfTimeBase::x_globalLoop; ++i)
    {
        const auto accepted = clock.GetLoop(i).m_input;
        DOCTEST_REQUIRE(accepted.m_parentIndex == input.m_input[i].m_parentIndex);
        DOCTEST_REQUIRE(accepted.m_parentMult == input.m_input[i].m_parentMult);
    }

    for (size_t i = 0; i < TheoryOfTimeBase::x_numLoops; ++i)
    {
        std::get<2>(sample.m_loops[i]) = static_cast<size_t>(clock.GetCycleRatio(i));
        std::get<3>(sample.m_loops[i]) = static_cast<size_t>(clock.GetPeriodTicks(i));
    }
}

struct PolyXFaderRig
{
    TheoryOfTimeBase m_time;
    PolyXFaderInternal m_fader;
    PolyXFaderInternal::Input m_input = PolyXFaderInternal::MakeInput();

    PolyXFaderRig()
    {
        m_time.m_globalPeriodSamples = 48000.0;
        m_time.m_unmodulatedPhaseClock.m_phase = 0.25;
        std::get<1>(std::get<0>(m_time.m_sample.m_loops[0])) = 3;
        InstallTestTopology(m_time.m_sample);
        m_input.m_phaseShift = -0.75f;
        m_input.m_size = 2;
        m_input.m_center = 0.25f;
        m_input.m_slope = 0.5f;
        m_input.m_mult = 2.0f;
        m_input.m_attackFrac = 0.5f;
        m_input.m_shape = 0.0f;
    }

    void Process(size_t samples)
    {
        for (size_t i = 0; i < samples; ++i)
        {
            m_fader.Process(m_input, m_time, PhaseDomain::Unmodulated);
        }
    }

    // Decay of a slew with a fixed cutoff in Hz at the engine rate.
    //
    static double DecayHz(double cutoffHz, size_t samples)
    {
        return std::exp(-2.0 * M_PI * SampleTimer::HzToCycPerSamp(cutoffHz) * static_cast<double>(samples));
    }
};
}

DOCTEST_TEST_CASE("PolyXFader: live output and capture use the current weighted mix")
{
    PolyXFaderRig rig;
    rig.m_time.m_unmodulatedPhaseClock.m_phase = 0.0625;
    rig.m_input.m_externalWeights[0] = 0.5f;
    rig.m_input.m_externalWeights[1] = 1.5f;
    rig.m_input.m_trig[0] = true;
    rig.Process(1);

    const float mixed = (0.5f * 0.75f + 1.5f * 0.25f) / 2.0f;
    DOCTEST_CHECK(rig.m_fader.m_rawOutput == mixed);
    DOCTEST_CHECK(rig.m_fader.m_dsp.m_heldValue[0] == mixed);
    DOCTEST_CHECK(rig.m_fader.m_dsp.m_values[0][0] == 0.75f);
    DOCTEST_CHECK(rig.m_fader.m_dsp.m_values[1][0] == 0.25f);

    rig.m_input.m_trig[0] = false;
    rig.m_time.m_unmodulatedPhaseClock.m_phase = 0.0;
    rig.Process(1);
    DOCTEST_CHECK(rig.m_fader.m_rawOutput == 0.0f);
    DOCTEST_CHECK(rig.m_fader.m_dsp.m_heldValue[0] == mixed);
}

DOCTEST_TEST_CASE("PolyXFader: zero-weight components are skipped")
{
    PolyXFaderRig rig;
    rig.m_input.m_slope = 0.0f;
    rig.m_input.m_center = 1.0f;
    rig.Process(1);
    DOCTEST_REQUIRE(rig.m_fader.m_dsp.m_weights[0][0] == 0.0f);
    DOCTEST_CHECK(rig.m_fader.m_dsp.m_values[0][0] == 0.0f);
    DOCTEST_CHECK(rig.m_fader.m_rawOutput == 1.0f);

    rig.m_input.m_center = 0.0f;
    rig.Process(1);
    DOCTEST_CHECK(rig.m_fader.m_dsp.m_values[0][0] == 1.0f);
    DOCTEST_CHECK(rig.m_fader.m_rawOutput == 1.0f);

    rig.m_time.m_unmodulatedPhaseClock.m_phase = 0.0;
    rig.Process(1);
    DOCTEST_CHECK(rig.m_fader.m_dsp.m_values[0][0] == 0.0f);
    DOCTEST_CHECK(rig.m_fader.m_dsp.m_values[1][0] == 1.0f);
    DOCTEST_CHECK(rig.m_fader.m_rawOutput == 0.0f);
}

DOCTEST_TEST_CASE("PolyXFader: time warp receives the current live mix")
{
    TheoryOfTime time;
    TheoryOfTime::Input input;
    input.m_running = true;
    input.m_freq = 1.0 / 48000.0;
    input.m_lfoMult.m_expParam = 2.5f;
    input.m_phaseModLFOInput.m_center = 1.0f;
    input.m_phaseModLFOInput.m_shape = 0.0f;
    input.m_phaseModLFOInput.m_attackFrac = 0.5f;
    time.TheoryOfTimeBase::Process({input, 0.1, 0.0, true, false});
    time.Process(input);

    DOCTEST_CHECK(time.m_runtime->m_core.m_modulator.m_lfo.m_rawOutput == doctest::Approx(0.5f));
}

DOCTEST_TEST_CASE("PolyXFader: each loop limits its own waveform multiplier lane by lane")
{
    using Fader = PolyXFaderGeneric<4>;
    TheoryOfTimeBase time;
    time.m_globalPeriodSamples = SampleTimer::x_sampleRate / Tuning::x_maxTempoHz;
    time.m_sample.m_running = true;
    for (size_t loop = 0; loop < TheoryOfTimeBase::x_globalLoop; ++loop)
    {
        std::get<1>(std::get<0>(time.m_sample.m_loops[loop])) = TheoryOfTimeBase::x_maxTopologyMultiplier;
    }

    InstallTestTopology(time.m_sample);
    const double fastestRatio = static_cast<double>(time.GetCycleRatio(0));
    time.m_phaseClock.m_phase = 0.25 / fastestRatio;
    time.m_phaseClock.m_increment = 1.0;
    auto input = Fader::MakeInput();
    input.m_size = TheoryOfTimeBase::x_numLoops;
    input.m_phaseShift = QuadFloat::Splat(-0.75f);
    input.m_attackFrac = QuadFloat::Splat(0.5f);
    input.m_mult = QuadFloat(0.5f, 1.0f, 4.0f, 16.0f);
    input.m_slope = QuadFloat::Splat(0.65f);
    Fader fader;
    fader.Process(input, time, PhaseDomain::Modulated);

    DOCTEST_CHECK(input.m_waveMultLimits[0] == 1.0f);
    DOCTEST_CHECK(input.m_waveMultLimits[1] == 5.0f);
    const auto expected = QuadFloat(0.25f, 0.5f, 0.5f, 0.5f);
    DOCTEST_CHECK(fader.m_dsp.m_values[0] == expected);
    DOCTEST_CHECK(Fader::ComputePhase(input, time, PhaseDomain::Modulated, 0) == expected);
    DOCTEST_CHECK(input.m_mult[3] == 16.0f);
    const auto slower = fader.m_dsp.m_values[1];
    DOCTEST_CHECK(slower == Fader::ComputePhase(input, time, PhaseDomain::Modulated, 1));
    DOCTEST_CHECK(slower[2] == doctest::Approx(0.4f));
    DOCTEST_CHECK(slower[3] == doctest::Approx(0.5f));

    time.m_globalPeriodSamples *= 0.5;
    fader.Process(input, time, PhaseDomain::Modulated);
    DOCTEST_CHECK(input.m_waveMultLimits[0] == 0.5f);
    DOCTEST_CHECK(fader.m_dsp.m_values[0] == QuadFloat::Splat(0.25f));

    time.m_globalPeriodSamples *= 4;
    fader.Process(input, time, PhaseDomain::Modulated);
    DOCTEST_CHECK(input.m_waveMultLimits[0] == 2.0f);
    DOCTEST_CHECK(fader.m_dsp.m_values[0] == QuadFloat(0.25f, 0.5f, 1.0f, 1.0f));

    time.m_globalPeriodSamples *= 2.0 / 3.0;
    fader.Process(input, time, PhaseDomain::Modulated);
    const double budget = Fader::x_maxWaveCycles * time.m_globalPeriodSamples;
    const float limit = static_cast<float>(budget / fastestRatio);
    DOCTEST_CHECK(input.m_waveMultLimits[0] >= std::nextafter(limit, 0.0f));
    DOCTEST_CHECK(input.m_waveMultLimits[0] <= std::nextafter(limit, 2.0f));

    time.m_globalPeriodSamples = SampleTimer::x_sampleRate / Tuning::x_maxTempoHz;
    std::get<1>(std::get<0>(time.m_sample.m_loops[0])) = 2;
    InstallTestTopology(time.m_sample);
    fader.Process(input, time, PhaseDomain::Modulated);
    DOCTEST_CHECK(input.m_waveMultLimits[0] == 2.5f);
    DOCTEST_CHECK(fader.m_dsp.m_values[1] == slower);

    time.m_globalPeriodSamples *= 8;
    time.m_phaseClock.m_phase = (1.0 / 64.0) / time.GetCycleRatio(0);
    input.m_mult = QuadFloat::Splat(Fader::x_maxMappedMult);
    const auto clock = Fader::MakeClockInput(time, PhaseDomain::Modulated);
    DOCTEST_CHECK(clock.m_minWaveMultLimit == 20.0f);
    DOCTEST_CHECK(clock.m_waveMultLimits[0] == 20.0f);
    fader.Process(input, clock);
    DOCTEST_CHECK(fader.m_dsp.m_values[0] == QuadFloat::Splat(0.5f));

    time.m_globalPeriodSamples *= 0.8;
    const auto endpointClock = Fader::MakeClockInput(time, PhaseDomain::Modulated);
    DOCTEST_REQUIRE(endpointClock.m_minWaveMultLimit == Fader::x_maxMappedMult);
    input.m_mult[3] = std::nextafter(Fader::x_maxMappedMult, 17.0f);
    fader.Process(input, endpointClock);
    DOCTEST_CHECK(fader.m_dsp.m_values[0] == QuadFloat::Splat(0.5f));
}

DOCTEST_TEST_CASE("PolyXFader: 500 Hz slew applies only to S&H before blending and stays warm while dry")
{
    for (float fade : {0.0f, 0.35f, 1.0f})
    {
        PolyXFaderRig rig;
        rig.Process(1);
        DOCTEST_CHECK(rig.m_fader.m_rawOutput == 1.0f);

        rig.m_input.m_shFade = fade;
        rig.m_input.m_trig[0] = true;
        rig.Process(1);
        double held = 1.0 - PolyXFaderRig::DecayHz(500.0, 1);
        DOCTEST_CHECK(rig.m_fader.m_dsp.m_heldValue[0] == 1.0f);
        DOCTEST_CHECK(rig.m_fader.m_rawOutput == doctest::Approx(fade * held + (1.0 - fade)).epsilon(0.0001));

        rig.m_input.m_trig[0] = false;
        rig.m_time.m_unmodulatedPhaseClock.m_phase = 0.0;
        rig.Process(7);
        held = 1.0 - PolyXFaderRig::DecayHz(500.0, 8);
        DOCTEST_CHECK(rig.m_fader.m_dsp.m_heldValue[0] == 1.0f);
        DOCTEST_CHECK(rig.m_fader.m_rawOutput == doctest::Approx(fade * held).epsilon(0.0001));

        rig.m_input.m_shFade = 1.0f;
        rig.Process(1);
        held = 1.0 - PolyXFaderRig::DecayHz(500.0, 9);
        DOCTEST_CHECK(rig.m_fader.m_rawOutput == doctest::Approx(held).epsilon(0.0001));
    }
}
