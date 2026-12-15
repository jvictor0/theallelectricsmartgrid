#pragma once

// Generated from SmartGridOne.Nonagon.externalCommand. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "TimeWarpInverter.hpp"
struct NonagonExternalCommand
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        bool m_playing;
        bool m_restart;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const unsigned v0 = state.m_processor.m_core.m_externalClock.m_processor.m_mode;
        const bool v1 = (input.m_playing == true);
        if (v1)
        {
            bool v4;
            if (input.m_restart)
            {
                v4 = true;
            }
            else
            {
                const bool v2 = (v0 == 0u);
                bool v3;
                if (v2)
                {
                    v3 = true;
                }
                else
                {
                    v3 = false;
                }

                v4 = v3;
            }

            const bool v5 = (v4 == true);
            if (v5)
            {
                const unsigned v6 = 1u;
                state.m_processor.m_core.m_externalClock.m_processor.m_mode = v6;
            }
            else
            {
            }

        }
        else
        {
            const bool v7 = (v0 == 0u);
            bool v8;
            if (v7)
            {
                v8 = true;
            }
            else
            {
                v8 = false;
            }

            const bool v9 = !v8;
            const bool v10 = (v9 == true);
            if (v10)
            {
                const unsigned v11 = 0u;
                state.m_processor.m_core.m_externalClock.m_processor.m_mode = v11;
            }
            else
            {
            }

        }

    }

};
