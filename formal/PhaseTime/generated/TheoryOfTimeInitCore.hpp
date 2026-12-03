#pragma once

// Generated from PhaseTime.TheoryOfTimeRuntime.initCore. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "TheoryOfTimeInitModulator.hpp"
struct TheoryOfTimeInitCore
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        double m_engineRate;
        double m_maxWaveCycles;
        double m_controlAlpha;
        float m_holdAlpha;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const double v0 = input.m_engineRate;
        const double v1 = input.m_maxWaveCycles;
        const double v2 = input.m_controlAlpha;
        const float v3 = input.m_holdAlpha;
        const double v4 = 1.0;
        const double v5 = 0.0;
        state.m_configuration.m_engineRate = v0;
        state.m_configuration.m_maxWaveCycles = v1;
        state.m_configuration.m_controlAlpha = v2;
        state.m_configuration.m_holdAlpha = v3;
        state.m_midi.m_divisions = v4;
        state.m_midi.m_lastPhase = v5;
        TheoryOfTimeInitModulator::Input v6;
        v6.m_holdAlpha = input.m_holdAlpha;
        TheoryOfTimeInitModulator::Process(state.m_modulator, v6);
    }

};
