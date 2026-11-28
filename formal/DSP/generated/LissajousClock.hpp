#pragma once

// Generated from DSP.LissajousLFO.advance64. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct LissajousClock
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    using Input = double;

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const double v0 = state.m_phase;
        const double v1 = (v0 + input);
        const bool v2 = (1.0 <= v1);
        double v4;
        if (v2)
        {
            const double v3 = (v1 - 1.0);
            v4 = v3;
        }
        else
        {
            v4 = v1;
        }

        state.m_phase = v4;
    }

};
