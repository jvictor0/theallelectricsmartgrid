#include "support/QuadReverbInputSetter.hpp"
#include "../support/PartialMachineFixture.hpp"
#include "doctest.h"
#include "../support/GlobalEnv.hpp"
#include "PartialMachine.hpp"
#include "../support/LiveDelayRig.hpp"
#include "QuadReverb.hpp"
#include <algorithm>
#include <cmath>

// The effect input setters map knobs four lanes at a time. Each lane must
// match the per-channel scalar mapping it replaced, with distinct knobs per
// lane and knobs changing mid-run.
//
namespace
{

float Knob(size_t lane, size_t sample, float offset)
{
    float base = 0.1f + 0.2f * static_cast<float>(lane) + offset;
    float knob = sample < 64 ? base : base + 0.13f;
    return knob - std::floor(knob);
}

QuadFloat QuadKnob(size_t sample, float offset)
{
    QuadFloat knob;
    for (size_t lane = 0; lane < 4; ++lane)
    {
        knob[lane] = Knob(lane, sample, offset);
    }

    return knob;
}

PhaseUtils::ExpParam Widener(size_t lane)
{
    static constexpr double x_widths[4] = {0.978615137775, 1.0, 0.986803398875, 0.989701964951};
    return PhaseUtils::ExpParam(1.0, x_widths[lane]);
}

constexpr float x_tolerance = 0.00001f;

TheoryOfTimeBase::Input FlatClock(double phase)
{
    TheoryOfTimeBase::Input clock;
    clock.m_running = true;
    clock.m_unmodulatedPhase = phase;
    for (size_t i = 0; i < TheoryOfTimeBase::x_globalLoop; ++i)
    {
        clock.m_input[i].m_parentIndex = TheoryOfTimeBase::x_globalLoop;
        clock.m_input[i].m_parentMult = 1;
    }

    return clock;
}

}

DOCTEST_TEST_CASE("QuadReverbInputSetter: four-lane mappings and slews match per-channel scalars")
{
    GlobalEnv::ResetPerTest();
    QuadReverbInputSetter setter;
    QuadReverbInputSetter::Input input;

    PhaseUtils::ExpParam delayTime[4];
    PhaseUtils::ExpParam dampingBase[4];
    PhaseUtils::ExpParam dampingWidth[4];
    PhaseUtils::ExpParam wideners[4];
    PhaseUtils::ZeroedExpParam feedback[4];
    OPLowPassFilter delayTimeFilter[4];
    for (size_t lane = 0; lane < 4; ++lane)
    {
        delayTime[lane] = PhaseUtils::ExpParam(60.0 * SampleTimer::x_oversample, 1024.0 * 60.0 * SampleTimer::x_oversample);
        dampingBase[lane] = PhaseUtils::ExpParam(SampleTimer::HzToCycPerSamp(SampleTimer::CycPerHostSampToHz(1.0 / 2048.0)), SampleTimer::HzToCycPerSamp(SampleTimer::CycPerHostSampToHz(0.5)));
        dampingWidth[lane] = PhaseUtils::ExpParam(1.0, 2048.0);
        wideners[lane] = Widener(lane);
        delayTimeFilter[lane].SetAlphaFromNatFreq(SampleTimer::HzToCycPerSamp(1.0));
        feedback[lane].SetBaseByCenter(0.25);
    }

    input.m_feedbackKnob = QuadFloat(0, 0.5f, 0.75f, 1);
    const auto minimumSat = setter.Process(input);
    input.m_saturatorGainKnob = QuadFloat::Splat(1);
    const auto maximumSat = setter.Process(input);
    for (size_t lane = 0; lane < 4; ++lane)
    {
        const auto loopGain = 1.25 * feedback[lane].Update(input.m_feedbackKnob[lane]);
        DOCTEST_CHECK(minimumSat.m_saturatorGain[lane] == 0.5f);
        DOCTEST_CHECK(minimumSat.m_feedback[lane] == doctest::Approx(loopGain / 0.5).epsilon(x_tolerance));
        DOCTEST_CHECK(maximumSat.m_saturatorGain[lane] == doctest::Approx(4.0).epsilon(x_tolerance));
        DOCTEST_CHECK(maximumSat.m_feedback[lane] * maximumSat.m_saturatorGain[lane]
            == doctest::Approx(loopGain).epsilon(x_tolerance));
    }

    for (size_t sample = 0; sample < 128; ++sample)
    {
        input.m_reverbTimeKnob = QuadKnob(sample, 0.0f);
        input.m_delayOffsetKnob = QuadKnob(sample, 0.1f);
        input.m_feedbackKnob = QuadKnob(sample, 0.15f);
        input.m_dampingBaseKnob = QuadKnob(sample, 0.2f);
        input.m_dampingWidthKnob = QuadKnob(sample, 0.25f);
        input.m_saturatorGainKnob = QuadKnob(sample, 0.35f);
        const auto spec = setter.Process(input);
        for (size_t lane = 0; lane < 4; ++lane)
        {
            DOCTEST_CAPTURE(sample);
            DOCTEST_CAPTURE(lane);
            const float baseDelay = delayTime[lane].Update(delayTimeFilter[lane].Process(input.m_reverbTimeKnob[lane]));
            const float offset = (2.0f * input.m_delayOffsetKnob[lane] - 1.0f) * 200.0f;
            const float delaySamples = baseDelay * wideners[lane].Update(1.0) + offset;
            DOCTEST_CHECK(spec.m_delaySamples[lane] == doctest::Approx(delaySamples).epsilon(x_tolerance));
            DOCTEST_CHECK(spec.m_dampingBase[lane] == doctest::Approx(dampingBase[lane].Update(input.m_dampingBaseKnob[lane])).epsilon(x_tolerance));
            DOCTEST_CHECK(spec.m_dampingWidth[lane] == doctest::Approx(dampingWidth[lane].Update(input.m_dampingWidthKnob[lane])).epsilon(x_tolerance));
            const double saturatorGain = 0.5 * std::pow(8.0, input.m_saturatorGainKnob[lane]);
            const double loopGain = 1.25 * feedback[lane].Update(input.m_feedbackKnob[lane]);
            DOCTEST_CHECK(spec.m_saturatorGain[lane] == doctest::Approx(
                saturatorGain).epsilon(x_tolerance));
            DOCTEST_CHECK(spec.m_feedback[lane] == doctest::Approx(loopGain / saturatorGain).epsilon(x_tolerance));
        }
    }
}

DOCTEST_TEST_CASE("Quad Delay: four-lane mappings and slews match per-channel scalars")
{
    GlobalEnv::ResetPerTest();
    TheoryOfTime time;
    TheoryOfTimeBase& timeBase = time;
    TheoryOfTimeBase::Input clock = FlatClock(100.0);
    timeBase.Process(clock);
    time.m_globalPeriodSamples = 64.0;
    LiveDelayRig rig(8192);
    const auto& mapped = rig.m_delay->m_state.m_processor.m_spec.m_mapped;
    const auto& grain = rig.m_delay->m_state.m_processor.m_core.m_grain;

    PhaseUtils::ExpParam dampingBase[4];
    PhaseUtils::ExpParam dampingWidth[4];
    PhaseUtils::ZeroedExpParam feedback[4];
    OPLowPassFilter rotateFilter[4];
    PhaseUtils::ExpParam unisonDetune[4];
    PhaseUtils::ZeroedExpParam unisonGain[4];
    PhaseUtils::ExpParam slewUp[4];
    for (size_t lane = 0; lane < 4; ++lane)
    {
        dampingBase[lane] = PhaseUtils::ExpParam(SampleTimer::HzToCycPerSamp(SampleTimer::CycPerHostSampToHz(1.0 / 2048.0)), SampleTimer::HzToCycPerSamp(SampleTimer::CycPerHostSampToHz(0.5)));
        dampingWidth[lane] = PhaseUtils::ExpParam(1.0, 2048.0);
        rotateFilter[lane].SetAlphaFromNatFreq(SampleTimer::HzToCycPerSamp(1.0));
        feedback[lane].SetBaseByCenter(0.25);
        unisonDetune[lane] = PhaseUtils::ExpParam(std::exp2((40.0f + 5.0f * lane) / 1200.0f));
        unisonGain[lane] = PhaseUtils::ZeroedExpParam(20);
        slewUp[lane] = PhaseUtils::ExpParam(0.25 / 1024.0, 0.5);
    }

    for (size_t sample = 0; sample < 128; ++sample)
    {
        SampleTimer::s_instance->m_sample = sample;
        rig.Knob(LiveDelayRig::Param::DelayFeedback) = QuadKnob(sample, 0.15f);
        rig.Knob(LiveDelayRig::Param::DelayDampBase) = QuadKnob(sample, 0.2f);
        rig.Knob(LiveDelayRig::Param::DelayDampWidth) = QuadKnob(sample, 0.25f);
        rig.Knob(LiveDelayRig::Param::ResynthUnison) = QuadKnob(sample, 0.35f) * 0.2f;
        rig.Knob(LiveDelayRig::Param::ResynthSlewUp) = QuadKnob(sample, 0.4f);
        rig.Knob(LiveDelayRig::Param::ResynthShiftFade) = QuadKnob(sample, 0.45f);
        for (size_t lane = 0; lane < 4; ++lane)
        {
            rig.SetSwitch(LiveDelayRig::Param::DelayRotate, lane, (lane + sample / 64) % 4);
        }

        rig.m_delay->Process({}, {}, rig.m_encoders, time);
        for (size_t lane = 0; lane < 4; ++lane)
        {
            DOCTEST_CAPTURE(sample);
            DOCTEST_CAPTURE(lane);
            float rotate = static_cast<float>((lane + sample / 64) % 4) / 4.0f;
            DOCTEST_CHECK(mapped.m_rotation[lane] == doctest::Approx(rotateFilter[lane].Process(rotate)).epsilon(x_tolerance));
            DOCTEST_CHECK(mapped.m_feedback[lane] == doctest::Approx(1.25 * feedback[lane].Update(rig.Knob(LiveDelayRig::Param::DelayFeedback)[lane])).epsilon(x_tolerance));
            DOCTEST_CHECK(mapped.m_base[lane] == doctest::Approx(dampingBase[lane].Update(rig.Knob(LiveDelayRig::Param::DelayDampBase)[lane])).epsilon(x_tolerance));
            DOCTEST_CHECK(mapped.m_width[lane] == doctest::Approx(dampingWidth[lane].Update(rig.Knob(LiveDelayRig::Param::DelayDampWidth)[lane])).epsilon(x_tolerance));

            float unisonKnob = rig.Knob(LiveDelayRig::Param::ResynthUnison)[lane];
            DOCTEST_CHECK(grain.m_unisonDetune[lane] == doctest::Approx(unisonDetune[lane].Update(unisonKnob)).epsilon(x_tolerance));
            DOCTEST_CHECK(grain.m_unisonGain[lane] == doctest::Approx(unisonGain[lane].Update(std::min<float>(1.0, 3 * unisonKnob))).epsilon(x_tolerance));
            float slewUpKnob = rig.Knob(LiveDelayRig::Param::ResynthSlewUp)[lane];
            float expectedSlewUp = slewUpKnob < 0.05f
                ? 0.5f
                : static_cast<float>(slewUp[lane].Update(1.0f - slewUpKnob));
            DOCTEST_CHECK(grain.m_slew[lane] == doctest::Approx(expectedSlewUp).epsilon(x_tolerance));
            DOCTEST_CHECK(grain.m_shiftFade[lane] == rig.Knob(LiveDelayRig::Param::ResynthShiftFade)[lane]);
        }

        clock.m_unmodulatedPhase += 1.0 / 64.0;
        timeBase.Process(clock);
    }
}

DOCTEST_TEST_CASE("Quad Delay: equal unison knobs produce channel-specific symmetric spreads")
{
    GlobalEnv::ResetPerTest();
    TheoryOfTime time;
    TheoryOfTimeBase::Input clock = FlatClock(0.0);
    static_cast<TheoryOfTimeBase&>(time).Process(clock);
    time.m_globalPeriodSamples = 64.0;
    LiveDelayRig rig(8192);
    const auto& grain = rig.m_delay->m_state.m_processor.m_core.m_grain;

    const double x_maxCents[] = {40.0, 45.0, 50.0, 55.0};
    for (float knob : {0.0f, 0.1f, 1.0f / 6.0f, 1.0f / 3.0f, 0.5f, 1.0f, 0.5f, 0.0f})
    {
        rig.Knob(LiveDelayRig::Param::ResynthUnison) = QuadFloat::Splat(knob);
        rig.m_delay->Process({}, {}, rig.m_encoders, time);
        for (size_t channel = 0; channel < 4; ++channel)
        {
            DOCTEST_CAPTURE(knob);
            DOCTEST_CAPTURE(channel);
            const double cents = 1200.0 * std::log2(grain.m_unisonDetune[channel]);
            DOCTEST_CHECK(std::abs(cents - x_maxCents[channel] * knob) < 0.001);
            const float sideAmount = grain.m_unisonGain[channel];
            if (knob == 0.0f)
            {
                DOCTEST_CHECK(sideAmount == 0.0f);
            }
            else if (knob < 1.0f / 3.0f)
            {
                DOCTEST_CHECK(sideAmount > 0.0f);
                DOCTEST_CHECK(sideAmount < 1.0f);
            }
            else
            {
                DOCTEST_CHECK(sideAmount == doctest::Approx(1.0f).epsilon(x_tolerance));
            }
        }
    }
}

DOCTEST_TEST_CASE("ExpParamGeneric: vector bases and subsequent scalar range updates match powers")
{
    using Param = PhaseUtils::ExpParamGeneric<float, 4>;
    QuadFloat bases(2.0f, 3.0f, 4.0f, 8.0f);
    QuadFloat values(0.25f, 0.5f, 0.75f, 1.0f);
    Param param(bases);
    for (size_t pass = 0; pass < 2; ++pass)
    {
        QuadFloat actual = param.Update(values);
        for (size_t channel = 0; channel < 4; ++channel)
        {
            DOCTEST_CHECK(actual[channel] == doctest::Approx(std::pow(bases[channel], values[channel])).epsilon(1e-6));
        }
    }

    for (float minimum : {1.0f, 0.5f})
    {
        QuadFloat actual = param.Update(minimum, 8.0f, values);
        for (size_t channel = 0; channel < 4; ++channel)
        {
            double expected = minimum * std::pow(8.0 / minimum, values[channel]);
            DOCTEST_CHECK(actual[channel] == doctest::Approx(expected).epsilon(1e-6));
        }
    }
}

DOCTEST_TEST_CASE("Partial Machine: anchor mappings match per-anchor scalars")
{
    GlobalEnv::ResetPerTest();
    PartialMachineFixture rig;
    const auto& spec = rig.m_machine.m_state.m_processor.m_spec;
    PhaseUtils::ExpParam attack(0.01, 2.0);
    PhaseUtils::ExpParam decay(0.01, 10.0);
    PhaseUtils::ExpParam portamento(0.01, 2.0);
    PhaseUtils::ExpParam linearFrequency(1.0f / 10.0f, 100.0f);
    PhaseUtils::ExpParam density(1.0f / 1200.0f, 1.0f);
    PhaseUtils::ExpParam bwBase(1.0f / 2048.0f, 0.5f);
    PhaseUtils::ExpParam bwWidth(1.0f, 2048.0f);
    PhaseUtils::ExpParam bassCutoff(1.0f / 2048.0f, 0.5f);
    PhaseUtils::ExpParam azimuth(1.0f / 32.0f, 1.0f);
    PhaseUtils::ExpParam pitchShiftDepth(1.0f, 2.0f);
    for (size_t sample = 0; sample < 128; sample += 63)
    {
        rig.Knob(PartialMachineFixture::Param::PartialMachineAttack) = QuadKnob(sample, 0.0f);
        rig.Knob(PartialMachineFixture::Param::PartialMachineDecay) = QuadKnob(sample, 0.05f);
        rig.Knob(PartialMachineFixture::Param::PartialMachinePortamento) = QuadKnob(sample, 0.1f);
        rig.Knob(PartialMachineFixture::Param::PartialMachineLinearFrequency) = QuadKnob(sample, 0.15f);
        rig.Knob(PartialMachineFixture::Param::PartialMachineDensity) = QuadKnob(sample, 0.2f);
        rig.Knob(PartialMachineFixture::Param::PartialMachineBWBase) = QuadKnob(sample, 0.25f);
        rig.Knob(PartialMachineFixture::Param::PartialMachineBWWidth) = QuadKnob(sample, 0.3f);
        rig.Knob(PartialMachineFixture::Param::PartialMachineBassCutoff) = QuadKnob(sample, 0.35f);
        rig.Knob(PartialMachineFixture::Param::PartialMachineAzimuthFactor) = QuadKnob(sample, 0.4f);
        rig.Knob(PartialMachineFixture::Param::PartialMachineReductionFeedback) = QuadKnob(sample, 0.45f);
        rig.Knob(PartialMachineFixture::Param::PartialMachineUnison) = QuadKnob(sample, 0.5f);
        rig.Knob(PartialMachineFixture::Param::PartialMachinePitchShiftDepth) = QuadKnob(sample, 0.55f);
        rig.Knob(PartialMachineFixture::Param::PartialMachinePitchShift) = QuadKnob(sample, 0.6f);
        rig.AdvanceHop();
        for (int i = 0; i < FrequencyDependentParameter::x_numParameters; ++i)
        {
            DOCTEST_CAPTURE(sample);
            DOCTEST_CAPTURE(i);
            const auto alpha = [](double seconds) { return 1.0 - std::exp(-1024.0 / (48000.0 * seconds)); };
            DOCTEST_CHECK(spec.m_model.m_tracking.m_linearFrequency[i] == doctest::Approx(linearFrequency.Update(rig.Knob(PartialMachineFixture::Param::PartialMachineLinearFrequency)[i])).epsilon(x_tolerance));
            DOCTEST_CHECK(spec.m_model.m_tracking.m_attack[i] == doctest::Approx(alpha(attack.Update(rig.Knob(PartialMachineFixture::Param::PartialMachineAttack)[i]))).epsilon(x_tolerance));
            DOCTEST_CHECK(spec.m_model.m_tracking.m_decay[i] == doctest::Approx(alpha(decay.Update(rig.Knob(PartialMachineFixture::Param::PartialMachineDecay)[i]))).epsilon(x_tolerance));
            DOCTEST_CHECK(spec.m_model.m_tracking.m_portamento[i] == doctest::Approx(alpha(portamento.Update(rig.Knob(PartialMachineFixture::Param::PartialMachinePortamento)[i]))).epsilon(x_tolerance));
            DOCTEST_CHECK(spec.m_model.m_tracking.m_density[i] == doctest::Approx(density.Update(1.0f - rig.Knob(PartialMachineFixture::Param::PartialMachineDensity)[i])).epsilon(x_tolerance));
            DOCTEST_CHECK(spec.m_synthesis.m_controls.m_base[i] == doctest::Approx(bwBase.Update(rig.Knob(PartialMachineFixture::Param::PartialMachineBWBase)[i])).epsilon(x_tolerance));
            DOCTEST_CHECK(spec.m_synthesis.m_controls.m_width[i] == doctest::Approx(bwWidth.Update(rig.Knob(PartialMachineFixture::Param::PartialMachineBWWidth)[i])).epsilon(x_tolerance));
            DOCTEST_CHECK(spec.m_synthesis.m_controls.m_volume[i] == 1.0f);
            DOCTEST_CHECK(spec.m_synthesis.m_controls.m_bassCutoff[i] == doctest::Approx(bassCutoff.Update(rig.Knob(PartialMachineFixture::Param::PartialMachineBassCutoff)[i])).epsilon(x_tolerance));
            DOCTEST_CHECK(spec.m_synthesis.m_controls.m_azimuthFactor[i] == doctest::Approx(azimuth.Update(rig.Knob(PartialMachineFixture::Param::PartialMachineAzimuthFactor)[i])).epsilon(x_tolerance));
            DOCTEST_CHECK(spec.m_synthesis.m_controls.m_feedback[i] == rig.Knob(PartialMachineFixture::Param::PartialMachineReductionFeedback)[i]);
            DOCTEST_CHECK(spec.m_synthesis.m_controls.m_unison[i] == rig.Knob(PartialMachineFixture::Param::PartialMachineUnison)[i]);
            DOCTEST_CHECK(spec.m_synthesis.m_controls.m_pitchDepth[i] == doctest::Approx(pitchShiftDepth.Update(rig.Knob(PartialMachineFixture::Param::PartialMachinePitchShiftDepth)[i])).epsilon(x_tolerance));
            DOCTEST_CHECK(spec.m_synthesis.m_controls.m_pitch[i] == doctest::Approx(2.0f * rig.Knob(PartialMachineFixture::Param::PartialMachinePitchShift)[i] - 1.0f).epsilon(x_tolerance));
        }
    }
}
