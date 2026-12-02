#pragma once

// Generated from PhaseTime.ClockRuntime.advance. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct PhaseClockStep
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        double m_musicalPhase;
        double m_nominalIncrement;
        bool m_running;
        bool m_restart;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        bool v2;
        if (input.m_running)
        {
            bool v1;
            if (input.m_restart)
            {
                v1 = true;
            }
            else
            {
                const bool v0 = !state.m_running;
                v1 = v0;
            }

            v2 = v1;
        }
        else
        {
            v2 = false;
        }

        const bool v3 = !input.m_running;
        const bool v4 = (v3 == true);
        double v11;
        double v12;
        double v13;
        bool v14;
        if (v4)
        {
            const double v5 = (state.m_phase + input.m_nominalIncrement);
            v11 = v5;
            v12 = 0.0;
            v13 = v5;
            v14 = false;
        }
        else
        {
            const bool v6 = (v2 == true);
            double v9;
            double v10;
            if (v6)
            {
                const double v7 = (state.m_phase - input.m_musicalPhase);
                v9 = state.m_phase;
                v10 = v7;
            }
            else
            {
                const double v8 = (input.m_musicalPhase + state.m_offset);
                v9 = v8;
                v10 = state.m_offset;
            }

            v11 = v9;
            v12 = input.m_musicalPhase;
            v13 = v10;
            v14 = true;
        }

        const bool v15 = (v2 == true);
        double v16;
        if (v15)
        {
            v16 = v13;
        }
        else
        {
            v16 = state.m_transportOrigin;
        }

        bool v17;
        if (input.m_running)
        {
            v17 = input.m_restart;
        }
        else
        {
            v17 = false;
        }

        const bool v18 = (v17 == true);
        double v20;
        if (v18)
        {
            v20 = 0.0;
        }
        else
        {
            const double v19 = (v11 - state.m_phase);
            v20 = v19;
        }

        state.m_phase = v11;
        state.m_musicalPhase = v12;
        state.m_offset = v13;
        state.m_transportOrigin = v16;
        state.m_increment = v20;
        state.m_running = v14;
    }

};
