#pragma once

// Generated from PhaseTime.TopologyRuntime.resetCount. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
struct TheoryOfTimeResetCount
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    template<typename Input>
    static size_t Evaluate([[maybe_unused]] const Input& input)
    {
        bool v5;
        size_t v6;
        if (input.m_reset.m_present)
        {
            const size_t v0 = (static_cast<size_t>(input.m_reset.m_value) % static_cast<size_t>(input.m_period));
            const bool v1 = (v0 == 0);
            bool v3;
            size_t v4;
            if (v1)
            {
                const size_t v2 = (static_cast<size_t>(input.m_reset.m_value) / static_cast<size_t>(input.m_period));
                v3 = true;
                v4 = v2;
            }
            else
            {
                v3 = false;
                v4 = size_t{};
            }

            v5 = v3;
            v6 = v4;
        }
        else
        {
            v5 = false;
            v6 = size_t{};
        }

        size_t v7;
        if (v5)
        {
            v7 = v6;
        }
        else
        {
            v7 = 0;
        }

        return v7;
    }

};
