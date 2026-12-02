#pragma once

// Generated from DSP.GrainManager.oldest. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
struct LiveGrainOldest
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    template<typename Input>
    static double Evaluate([[maybe_unused]] const Input& input)
    {
        const double v0 = (input.m_latest - input.m_capacityMinusOne);
        const bool v1 = (input.m_first < v0);
        double v2;
        if (v1)
        {
            v2 = v0;
        }
        else
        {
            v2 = input.m_first;
        }

        return v2;
    }

};
