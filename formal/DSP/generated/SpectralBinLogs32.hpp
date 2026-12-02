#pragma once

// Generated from DSP.SpectralModel.prepareBinLogs. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct SpectralBinLogs32
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        std::array<float, 2048> m_values;
    };

    template<typename State>
    static void Process(State& state)
    {
        for (std::size_t v0 = 0; v0 < 2048; ++v0)
        {
            const bool v1 = (v0 == 0);
            bool v2;
            if (v1)
            {
                v2 = true;
            }
            else
            {
                v2 = false;
            }

            const bool v3 = (v2 == true);
            size_t v4;
            if (v3)
            {
                v4 = 1;
            }
            else
            {
                v4 = v0;
            }

            const float v5 = static_cast<float>(v4);
            const float v6 = (v5 / 0x800000p-11f);
            const double v7 = static_cast<double>(v6);
            const double v8 = std::log2(v7);
            const float v9 = static_cast<float>(v8);
            const float v10 = (v9 + 0xa00000p-20f);
            state.m_values[v0] = v10;
        }

    }

};
