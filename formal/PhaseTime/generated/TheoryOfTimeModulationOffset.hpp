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
        const float v0 = (-0x800000p-22f);
        const float v1 = (v0 * input.m_depth);
        const float v2 = (v1 * input.m_value);
        const double v3 = static_cast<double>(v2);
        return v3;
    }

};
