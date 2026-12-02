#pragma once

// Generated from DSP.SpectralModel.DeepVocoder.threshold32. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
struct DeepVocoderThreshold32
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        float m_center;
        float m_frequency;
        float m_slopeUp;
        float m_slopeDown;
        float m_gain;
    };

    template<typename Input>
    static float Evaluate([[maybe_unused]] const Input& input)
    {
        const float v0 = (input.m_frequency / input.m_center);
        const float v1 = (input.m_center / input.m_frequency);
        const bool v2 = (v0 <= v1);
        float v3;
        if (v2)
        {
            v3 = v1;
        }
        else
        {
            v3 = v0;
        }

        const bool v4 = (v1 < v0);
        float v5;
        if (v4)
        {
            v5 = input.m_slopeUp;
        }
        else
        {
            v5 = input.m_slopeDown;
        }

        const double v6 = static_cast<double>(v3);
        const double v7 = std::log(v6);
        const double v8 = static_cast<double>(v5);
        const double v9 = (v7 * v8);
        const double v10 = std::exp(v9);
        const float v11 = static_cast<float>(v10);
        const float v12 = (input.m_gain * v11);
        return v12;
    }

};
