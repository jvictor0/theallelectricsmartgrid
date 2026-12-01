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
        bool v0;
        if (input.m_running)
        {
            v0 = input.m_restart;
        }
        else
        {
            v0 = false;
        }

        const bool v1 = !input.m_running;
        const bool v2 = (v1 == true);
        double v11;
        double v12;
        double v13;
        bool v14;
        if (v2)
        {
            const double v3 = (state.m_phase + input.m_nominalIncrement);
            v11 = v3;
            v12 = 0.0;
            v13 = v3;
            v14 = false;
        }
        else
        {
            bool v5;
            if (v0)
            {
                v5 = true;
            }
            else
            {
                const bool v4 = !state.m_running;
                v5 = v4;
            }

            const bool v6 = (v5 == true);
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

        const bool v15 = (v0 == true);
        double v17;
        if (v15)
        {
            v17 = 0.0;
        }
        else
        {
            const double v16 = (v11 - state.m_phase);
            v17 = v16;
        }

        state.m_phase = v11;
        state.m_musicalPhase = v12;
        state.m_offset = v13;
        state.m_increment = v17;
        state.m_running = v14;
    }

};
