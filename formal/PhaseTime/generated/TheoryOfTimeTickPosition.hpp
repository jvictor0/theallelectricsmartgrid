#pragma once

// Generated from PhaseTime.ClockRuntime.setTick. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct TheoryOfTimeTickPosition
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        std::int64_t m_position;
    };

    struct Input
    {
        double m_phase;
        std::int64_t m_period;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const double v0 = static_cast<double>(input.m_period);
        const double v1 = (input.m_phase * v0);
        const double v2 = std::floor(v1);
        const double v3 = (-0x10000000000000p11);
        const bool v4 = (v2 == v3);
        const bool v5 = (v4 == true);
        std::int64_t v10;
        if (v5)
        {
            v10 = std::numeric_limits<std::int64_t>::min();
        }
        else
        {
            const double v6 = static_cast<double>(input.m_period);
            const double v7 = (input.m_phase * v6);
            const double v8 = std::floor(v7);
            const std::int64_t v9 = static_cast<std::int64_t>(v8);
            v10 = v9;
        }

        state.m_position = v10;
    }

};
