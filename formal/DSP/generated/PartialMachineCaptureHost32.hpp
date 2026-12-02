#pragma once

// Generated from DSP.SpectralModel.capture1. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct PartialMachineCaptureHost32
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        float m_filtered;
    };

    template<typename State>
    static bool Process(State& state, [[maybe_unused]] const Input& input)
    {
        const size_t v0 = state.m_clock.m_hostIndex;
        const size_t v1 = state.m_clock.m_subSample;
        const bool v3 = (v1 < 0);
        bool v13;
        if (v3)
        {
            const size_t v4 = (static_cast<size_t>(v1) + static_cast<size_t>(1));
            state.m_clock.m_subSample = v4;
            v13 = false;
        }
        else
        {
            const bool v5 = (v0 < 4095);
            size_t v7;
            if (v5)
            {
                const size_t v6 = (static_cast<size_t>(v0) + static_cast<size_t>(1));
                v7 = v6;
            }
            else
            {
                v7 = 0;
            }

            const size_t v8 = 0;
            const float v9 = input.m_filtered;
            state.m_history[v0] = v9;
            state.m_clock.m_hostIndex = v7;
            state.m_clock.m_subSample = v8;
            const size_t v10 = (static_cast<size_t>(v7) % static_cast<size_t>(1024));
            const bool v11 = (v10 == 0);
            bool v12;
            if (v11)
            {
                v12 = true;
            }
            else
            {
                v12 = false;
            }

            v13 = v12;
        }

        return v13;
    }

};
