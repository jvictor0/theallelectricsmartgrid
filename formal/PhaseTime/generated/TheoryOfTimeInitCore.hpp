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
        double m_maxSlewCycles;
        size_t m_slewDoublings;
        double m_slewStepScale;
        double m_controlAlpha;
        float m_holdAlpha;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const double v0 = input.m_engineRate;
        const double v1 = input.m_maxSlewCycles;
        const size_t v2 = input.m_slewDoublings;
        const double v3 = input.m_slewStepScale;
        const double v4 = input.m_controlAlpha;
        const float v5 = input.m_holdAlpha;
        const double v6 = 1.0;
        const double v7 = 0.0;
        state.m_configuration.m_engineRate = v0;
        state.m_configuration.m_maxSlewCycles = v1;
        state.m_configuration.m_slewDoublings = v2;
        state.m_configuration.m_slewStepScale = v3;
        state.m_configuration.m_controlAlpha = v4;
        state.m_configuration.m_holdAlpha = v5;
        state.m_midi.m_divisions = v6;
        state.m_midi.m_lastPhase = v7;
        TheoryOfTimeInitModulator::Input v8;
        v8.m_holdAlpha = input.m_holdAlpha;
        TheoryOfTimeInitModulator::Process(state.m_modulator, v8);
    }

};
