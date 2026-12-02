#pragma once

// Generated from PhaseTime.TheoryOfTimeRuntime.setSettings. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct TheoryOfTimeSetSettings
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        std::array<std::tuple<size_t, size_t>, 5> m_edges;
        std::array<std::tuple<std::int64_t, std::int64_t, std::array<bool, 16>>, 6> m_rhythms;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const std::array<std::tuple<size_t, size_t>, 5> v0 = input.m_edges;
        const std::array<std::tuple<std::int64_t, std::int64_t, std::array<bool, 16>>, 6> v1 = input.m_rhythms;
        state.m_requested.m_edges = v0;
        state.m_requested.m_rhythms = v1;
    }

};
