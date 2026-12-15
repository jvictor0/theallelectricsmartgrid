#pragma once

#include "EffectEncoderFixture.hpp"
#include "QuadDelaySend.hpp"
#include "TimeRig.hpp"
#include <memory>

struct LiveDelayRig : EffectEncoderFixture
{
    static constexpr double x_hostPeriod = 32768.0;
    TimeRig m_clock;
    std::unique_ptr<QuadDelaySend> m_delay = std::make_unique<QuadDelaySend>();

    explicit LiveDelayRig(double delaySamples)
    {
        m_clock.SetGlobalPeriodSamples(x_hostPeriod * SampleTimer::x_oversample);
        m_clock.SetRunning(true);
        SetKnob(Param::DelayTimeFactor, QuadFloat::Splat(delaySamples / x_hostPeriod));
        SetKnob(Param::DelayFeedback, {});
        SetKnob(Param::DelayDampBase, {});
        SetKnob(Param::DelayDampWidth, QuadFloat::Splat(1.0f));
        SetKnob(Param::DelayPhaseModulation, {});
        SetSwitch(Param::DelayTime, 0);
        SetSwitch(Param::DelayReadSpeed, 10);
        SetSwitch(Param::DelayRotate, 0);
        SetSwitch(Param::ResynthShiftInterval, 9);
    }

    void SetKnob(Param param, const QuadFloat& value)
    {
        Knob(param) = value;
    }

    using EffectEncoderFixture::SetSwitch;

    void SetSwitch(Param param, int position)
    {
        for (size_t lane = 0; lane < 4; ++lane)
        {
            SetSwitch(param, lane, position);
        }
    }

    QuadFloat Process(const QuadFloat& sample, const QuadFloat& tail)
    {
        m_clock.AdvanceSample();
        return m_delay->Process(sample, tail, m_encoders, *m_clock.Get());
    }
};
