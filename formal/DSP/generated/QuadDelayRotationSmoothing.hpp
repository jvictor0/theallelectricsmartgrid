#pragma once

// Generated from DSP.QuadDelay.rotationSmoothing. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include "Math.hpp"
#include "MultiChannelNumber.hpp"

struct QuadDelayRotationSmoothing
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Output
    {
        double m_alpha;
    };

    template<typename Input>
    static Output Evaluate([[maybe_unused]] const Input& input)
    {
        const double v0 = (0x17700000000000p-37 * input.m_ratio);
        const double v1 = (1.0 / v0);
        const double v2 = (v1 * 0x1921fb54442d18p-50);
        const double v3 = (-v2);
        const double v4 = (v3 * 0x171547652b82fep-52);
        const double v5 = MultiChannelNumber<double, 1>::Splat(v4).Exp2()[0];
        const double v6 = (1.0 - v5);
        Output output;
        output.m_alpha = v6;
        return output;
    }

};
