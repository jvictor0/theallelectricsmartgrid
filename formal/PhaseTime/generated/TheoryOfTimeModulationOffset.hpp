#pragma once

// Generated from PhaseTime.ClockRuntime.modulationOffset. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
struct TheoryOfTimeModulationOffset
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    template<typename Input>
    static double Evaluate([[maybe_unused]] const Input& input)
    {
        const bool v0 = (input.m_restart == true);
        double v5;
        if (v0)
        {
            v5 = 0.0;
        }
        else
        {
            const float v1 = (-0x800000p-22f);
            const float v2 = (v1 * input.m_depth);
            const float v3 = (v2 * input.m_value);
            const double v4 = static_cast<double>(v3);
            v5 = v4;
        }

        return v5;
    }

};
