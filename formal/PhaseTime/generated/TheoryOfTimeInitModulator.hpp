#pragma once

// Generated from PhaseTime.TheoryOfTimeRuntime.initModulator. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct TheoryOfTimeInitModulator
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        float m_holdAlpha;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const double v0 = 0.0;
        const double v1 = 0.0;
        const double v2 = 0.0;
        const double v3 = 0.0;
        const double v4 = 0.0;
        const double v5 = 0.0;
        const float v6 = 0.0f;
        const float v7 = 1.0f;
        const float v8 = 0.0f;
        const float v9 = 0.0f;
        const size_t v10 = 0;
        const float v11 = 0.0f;
        const float v12 = 0.0f;
        const float v13 = 0.0f;
        std::array<float, 6> v14;
        for (std::size_t v15 = 0; v15 < 6; ++v15)
        {
            v14[v15] = 0.0f;
        }

        const double v16 = 0.0;
        const float v17 = input.m_holdAlpha;
        const float v18 = 0.0f;
        const float v19 = 0.0f;
        const float v20 = 0.0f;
        const float v21 = 0.0f;
        for (std::size_t v22 = 0; v22 < 6; ++v22)
        {
            state.m_lfo.m_weights[v22] = 0.0f;
        }

        state.m_lfo.m_size = v10;
        state.m_lfo.m_slope = v11;
        state.m_lfo.m_center = v12;
        state.m_lfo.m_totalWeight = v13;
        state.m_lfo.m_values = v14;
        state.m_lfo.m_mixOutput = v16;
        state.m_lfo.m_holdAlpha = v17;
        state.m_lfo.m_heldValue = v18;
        state.m_lfo.m_heldOutput = v19;
        state.m_lfo.m_rawOutput = v20;
        state.m_lfo.m_output = v21;
        state.m_memory.m_smooth.m_skew = v0;
        state.m_memory.m_smooth.m_mult = v1;
        state.m_memory.m_smooth.m_shape = v2;
        state.m_memory.m_smooth.m_center = v3;
        state.m_memory.m_smooth.m_slope = v4;
        state.m_memory.m_smooth.m_depth = v5;
        state.m_memory.m_multBase = v6;
        state.m_memory.m_mappedMult = v7;
        state.m_memory.m_depthBase = v8;
        state.m_memory.m_mappedDepth = v9;
    }

};
