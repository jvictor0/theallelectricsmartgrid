#pragma once

// Generated from PhaseTime.ClockRuntime.record. Do not edit.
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
struct TheoryOfTimeHistory
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        TimeWarpInverter<1048576, 262144> m_modulated;
        TimeWarpInverter<524288, 262144> m_unmodulated;
    };

    struct Input
    {
        double m_modulatedPhase;
        double m_unmodulatedPhase;
        double m_engineSample;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        state.m_modulated.Write(input.m_modulatedPhase, input.m_engineSample);
        state.m_unmodulated.Write(input.m_unmodulatedPhase, input.m_engineSample);
    }

};
