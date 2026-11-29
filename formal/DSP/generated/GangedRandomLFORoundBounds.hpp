#pragma once

// Generated from DSP.GangedRandomLFO.measureRound. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct GangedRandomLFORoundBounds
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        size_t m_count;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const double v0 = 0.0;
        const size_t v1 = 0;
        const size_t v2 = 0;
        state.m_roundSamples = v0;
        state.m_initialFrameStart = v1;
        state.m_initialPosition = v2;
        const size_t v3 = input.m_count;
        struct loop_v4_Type
        {
        };

        [[maybe_unused]] loop_v4_Type loop_v4;
        for (std::size_t v5 = 0; v5 < v3; ++v5)
        {
            const double v6 = (1.0 / state.m_waitingIncrement[v5]);
            const double v7 = std::ceil(v6);
            const double v8 = (1.0 / state.m_movingIncrement[v5]);
            const double v9 = std::ceil(v8);
            const double v10 = (v7 + v9);
            const double v11 = (v10 / 0x10000000000000p-47);
            const double v12 = std::ceil(v11);
            const double v13 = (v12 * 0x10000000000000p-47);
            const double v14 = (v13 - v7);
            const double v15 = (v14 * state.m_movingIncrement[v5]);
            const bool v16 = (v15 < 1.0);
            double v18;
            if (v16)
            {
                const double v17 = (v13 + 0x10000000000000p-47);
                v18 = v17;
            }
            else
            {
                v18 = v13;
            }

            const double v19 = (v18 - 0x10000000000000p-47);
            const double v20 = (v19 - v7);
            const double v21 = (v20 * state.m_movingIncrement[v5]);
            const bool v22 = (1.0 <= v21);
            double v24;
            if (v22)
            {
                const double v23 = (v18 - 0x10000000000000p-47);
                v24 = v23;
            }
            else
            {
                v24 = v18;
            }

            const bool v25 = (state.m_roundSamples < v24);
            double v26;
            if (v25)
            {
                v26 = v24;
            }
            else
            {
                v26 = state.m_roundSamples;
            }

            state.m_waitingSamples[v5] = v7;
            state.m_laneEndSamples[v5] = v24;
            state.m_roundSamples = v26;
        }

    }

};
