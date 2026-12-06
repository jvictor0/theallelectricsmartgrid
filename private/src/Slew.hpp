#pragma once

#include "Filter.hpp"
#include "PhaseUtils.hpp"
#include "SampleTimer.hpp"

struct Slew
{
    float m_val;

    Slew() : m_val(0)
    {
    }

    Slew(float val) : m_val(val)
    {
    }

    float SlewDown(float dt, float time, float trg)
    {
        if (m_val <= trg || time < dt)
        {
            m_val = trg;
        }
        else
        {
            m_val = std::max<float>(m_val - dt / time, trg);
        }

        return m_val;
    }
    
    static float Process(float src, float trg, float alpha)
    {
        return src + alpha * (trg - src);
    }
};

struct FixedSlew
{
    float m_val;
    float m_maxDistance;

    FixedSlew() : m_val(0), m_maxDistance(1.0/128.0)
    {
    }

    FixedSlew(float maxDistance) : m_val(0), m_maxDistance(maxDistance)
    {
    }

    float Process(float trg)
    {
        if (m_val < trg)
        {
            m_val = std::min<float>(m_val + m_maxDistance, trg);
        }
        else if (m_val > trg)
        {
            m_val = std::max<float>(m_val - m_maxDistance, trg);
        }

        return m_val;
    }
};

struct OPSlew
{
    float m_val;
    float m_alpha;

    OPSlew() : m_val(0), m_alpha(0)
    {
    }

    OPSlew(float alpha) : m_val(0), m_alpha(alpha)
    {
    }

    void SetAlphaFromTime(float tau, float dt)
    {
        m_alpha = dt / (tau + dt);
    }

    float Process(float trg)
    {
        m_val += m_alpha * (trg - m_val);
        return m_val;
    }
};

// The state is double: second-long slews at the engine rate have coefficients
// below float resolution.
//
template <size_t Size>
struct BiDirectionalSlewGeneric
{
    using Vector = MultiChannelNumber<float, Size>;
    using DoubleVector = MultiChannelNumber<double, Size>;

    DoubleVector m_output;
    OPLowPassFilterGeneric<double, Size> m_slewUp;
    OPLowPassFilterGeneric<double, Size> m_slewDown;

    BiDirectionalSlewGeneric()
        : m_output(DoubleVector::Splat(0))
    {
    }

    void SetSlewUp(const Vector& cyclesPerSample)
    {
        m_slewUp.m_alpha = OPLowPassFilterGeneric<float, Size>::AlphaFromNatFreqApprox(cyclesPerSample).template Convert<double>();
    }

    void SetSlewDown(const Vector& cyclesPerSample)
    {
        m_slewDown.m_alpha = OPLowPassFilterGeneric<float, Size>::AlphaFromNatFreqApprox(cyclesPerSample).template Convert<double>();
    }

    static float Process(float src, float trg, float slewUpAlpha, float slewDownAlpha)
    {
        if (src < trg)
        {
            return src + slewUpAlpha * (trg - src);
        }
        else
        {
            return src + slewDownAlpha * (trg - src);
        }
    }

    Vector Process(const Vector& trg)
    {
        DoubleVector target = trg.template Convert<double>();
        DoubleVector alpha = DoubleVector::IfLess(m_output, target, m_slewUp.m_alpha, m_slewDown.m_alpha);
        m_output = m_output + alpha * (target - m_output);
        return m_output.template Convert<float>();
    }
};

using BiDirectionalSlew = BiDirectionalSlewGeneric<1>;
using TrioBiDirectionalSlew = BiDirectionalSlewGeneric<3>;

struct SlewUp
{
    float m_output;
    OPLowPassFilter m_slewUp;

    SlewUp() 
        : m_output(0)
    {
    }

    void SetSlewUp(float cyclesPerSample)
    {
        m_slewUp.SetAlphaFromNatFreqApprox(cyclesPerSample);
    }

    static float Process(float src, float trg, float slewUpAlpha)
    {
        if (src < trg)
        {
            return src + slewUpAlpha * (trg - src);
        }
        else
        {
            return trg;
        }
    }

    float Process(float trg)
    {
        m_output = Process(m_output, trg, m_slewUp.m_alpha);
        return m_output;
    }
};

struct ParamSlew
{
    OPLowPassFilter m_filter;
    float m_target;

    ParamSlew()
        : ParamSlew(1.0f)
    {
    }

    ParamSlew(float relativeSampleRate)
        : m_target(0.0f)
    {
        m_filter.SetAlphaFromNatFreq(SampleTimer::HzToCycPerSamp(1000.0) / relativeSampleRate);
    }

    void Update(float value)
    {
        m_target = value;
    }

    float Process()
    {
        return m_filter.Process(m_target);
    }
};

// One-pole slew that lands exactly on its target when it gets close enough or
// the float update rounds back to the previous output.
//
struct SettlingSlew
{
    static constexpr float x_settleDistance = 1.0e-6f;

    OPLowPassFilter m_filter;
    float m_target;

    SettlingSlew()
        : m_target(0.0f)
    {
    }

    void SetAlphaFromNatFreq(float cyclesPerSample)
    {
        m_filter.SetAlphaFromNatFreq(cyclesPerSample);
    }

    void SetTarget(float current, float target)
    {
        m_filter.m_output = current;
        m_target = target;
    }

    void Snap(float value)
    {
        m_filter.m_output = value;
        m_target = value;
    }

    bool IsSettled() const
    {
        return m_filter.m_output == m_target;
    }

    float Process()
    {
        const float previous = m_filter.m_output;
        const float next = m_filter.Process(m_target);
        if (next == previous || std::abs(m_target - next) < x_settleDistance)
        {
            m_filter.m_output = m_target;
        }

        return m_filter.m_output;
    }
};

struct ParamSlewDouble
{
    OPLowPassFilterDouble m_filter;
    double m_target;

    ParamSlewDouble()
        : ParamSlewDouble(1.0)
    {
    }

    ParamSlewDouble(double relativeSampleRate)
        : m_target(0.0)
    {
        m_filter.SetAlphaFromNatFreq(SampleTimer::HzToCycPerSamp(1000.0) / relativeSampleRate);
    }

    void Update(double value)
    {
        m_target = value;
    }

    double Process()
    {
        return m_filter.Process(m_target);
    }
};

struct ExpParamSlew
{
    OPLowPassFilter m_filter;
    PhaseUtils::ExpParam m_expParam;

    ExpParamSlew()
        : ExpParamSlew(1.0f, 2.0f)
    {
    }

    ExpParamSlew(float relativeSampleRate, float base)
        : m_expParam(base)
    {
        m_filter.SetAlphaFromNatFreq(SampleTimer::HzToCycPerSamp(1000.0) / relativeSampleRate);
    }

    ExpParamSlew(float relativeSampleRate, float min, float max)
        : m_expParam(min, max)
    {
        m_filter.SetAlphaFromNatFreq(SampleTimer::HzToCycPerSamp(1000.0) / relativeSampleRate);
    }

    void Update(float value)
    {
        m_expParam.Update(value);
    }

    float Process()
    {
        return m_filter.Process(m_expParam.m_expParam);
    }
};

struct ZeroedExpParamSlew
{
    OPLowPassFilter m_filter;
    PhaseUtils::ZeroedExpParam m_expParam;

    ZeroedExpParamSlew()
        : ZeroedExpParamSlew(1.0f, 20.0f)
    {
    }

    ZeroedExpParamSlew(float relativeSampleRate, float base)
        : m_expParam(base)
    {
        m_filter.SetAlphaFromNatFreq(SampleTimer::HzToCycPerSamp(1000.0) / relativeSampleRate);
    }

    void SetBaseByCenter(float center)
    {
        m_expParam.SetBaseByCenter(center);
    }

    void Update(float value)
    {
        m_expParam.Update(value);
    }

    float Process()
    {
        return m_filter.Process(m_expParam.m_expParam);
    }
};
