#pragma once

// Generated from DSP.Random.phaseIncrement. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct ResynthesisPhaseIncrement
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        std::uint64_t m_seed;
    };

    template<typename State>
    static float Process(State& state)
    {
        const std::uint64_t v0 = (state.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
        const std::uint64_t v1 = (v0 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
        const std::uint64_t v2 = (v0 ^ v1);
        const std::uint64_t v3 = (v2 * static_cast<std::uint64_t>(13787848793156543929ULL));
        const std::uint64_t v4 = (v3 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
        const std::uint64_t v5 = (v3 ^ v4);
        const std::uint64_t v6 = (v5 * static_cast<std::uint64_t>(10723151780598845931ULL));
        const std::uint64_t v7 = (v6 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
        const std::uint64_t v8 = (v6 ^ v7);
        const std::uint64_t v9 = (v8 >> (static_cast<std::uint64_t>(40ULL) & 63ULL));
        const double v10 = static_cast<double>(v9);
        const float v11 = static_cast<float>(v10);
        const float v12 = (1.0f / 0x800000p1f);
        const float v13 = (v11 * v12);
        const float v14 = (v13 - 0x800000p-24f);
        state.m_seed = v0;
        return v14;
    }

};
