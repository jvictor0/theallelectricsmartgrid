#pragma once

// Generated from PhaseTime.TopologyRuntime.rhythmPosition. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
struct TheoryOfTimeRhythmPosition
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    template<typename Input>
    static std::int64_t Evaluate([[maybe_unused]] const Input& input)
    {
        const std::int64_t v0 = static_cast<std::int64_t>(input.m_period);
        const std::int64_t v1 = CodegenInteger::FloorDiv(input.m_tick, v0);
        bool v7;
        size_t v8;
        if (input.m_reset.m_present)
        {
            const size_t v2 = (static_cast<size_t>(input.m_reset.m_value) % static_cast<size_t>(input.m_period));
            const bool v3 = (v2 == 0);
            bool v5;
            size_t v6;
            if (v3)
            {
                const size_t v4 = (static_cast<size_t>(input.m_reset.m_value) / static_cast<size_t>(input.m_period));
                v5 = true;
                v6 = v4;
            }
            else
            {
                v5 = false;
                v6 = size_t{};
            }

            v7 = v5;
            v8 = v6;
        }
        else
        {
            v7 = false;
            v8 = size_t{};
        }

        std::int64_t v11;
        if (v7)
        {
            const std::int64_t v9 = static_cast<std::int64_t>(v8);
            const std::int64_t v10 = CodegenInteger::FloorMod(v1, v9);
            v11 = v10;
        }
        else
        {
            v11 = v1;
        }

        return v11;
    }

};
