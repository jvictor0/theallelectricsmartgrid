#pragma once

#include "SampleTop.hpp"
#include "SubOscillatorClock.hpp"

template <size_t Size>
struct VCOGeneric
{
    using Vector = MultiChannelNumber<float, Size>;

    Vector m_output;
    Vector m_phase;
    SampleTopGeneric<Size> m_top;

    VCOGeneric()
        : m_output(Vector::Splat(0))
        , m_phase(Vector::Splat(0))
    {
    }

    Vector Process(const Vector& freq)
    {
        using Core = SubOscillatorClock<float, Size>;
        const auto result = Core::Process(*this, typename Core::Input{freq});
        m_top.m_triggered = MultiChannelBool<Size>::FromComparison(result.m_crossed.Load() != 0.0f);
        m_top.m_offset = result.m_offset;
        m_output = result.m_sample;
        return m_output;
    }
};

using VCO = VCOGeneric<1>;
using TrioVCO = VCOGeneric<3>;
