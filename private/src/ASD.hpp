#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>

#include "MultiChannelNumber.hpp"

struct ASD
{
    struct ASDControl
    {
        bool m_gate = false;
    };

    struct Input
    {
        double m_deltaPhase = 0.0;
        float m_attackIncrement = 0.0f;
        float m_decayIncrement = 0.0f;
        bool m_gate = false;

        void Set(const ASDControl& control)
        {
            m_gate = control.m_gate;
        }
    };

    double m_rawOutput = 0.0;
    float m_output = 0.0f;

    float Process(const Input& input)
    {
        const double deltaPhase = std::abs(input.m_deltaPhase);
        if (input.m_gate)
        {
            m_rawOutput = std::min(1.0, m_rawOutput + deltaPhase * input.m_attackIncrement);
        }
        else
        {
            m_rawOutput = std::max(0.0, m_rawOutput - deltaPhase * input.m_decayIncrement);
        }

        m_output = static_cast<float>(m_rawOutput);
        return m_output;
    }
};

template <size_t Size>
struct ASDGeneric
{
    using Vector = MultiChannelNumber<float, Size>;

    struct Input
    {
        ASD::Input m_channels[Size];

        void Set(size_t channel, const ASD::ASDControl& control)
        {
            m_channels[channel].Set(control);
        }
    };

    ASD m_channels[Size];
    Vector m_output;

    Vector Process(const Input& input)
    {
        for (size_t i = 0; i < Size; ++i)
        {
            m_output[i] = m_channels[i].Process(input.m_channels[i]);
        }

        return m_output;
    }
};
