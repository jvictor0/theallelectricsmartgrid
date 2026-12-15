#pragma once

// Generated from SmartGridOne.Envelope.initVoice. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "AHDProcess.hpp"
#include "AHDHistoryPlayback.hpp"
struct AHDVoiceInit
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        AHDProcess::State m_standalone;
        double m_mutingLevel;
        AHDHistoryPlayback::State m_playback;
        struct
        {
            size_t m_stage;
            bool m_changed;
            bool m_triggered;
            bool m_voiceCellCrossed;
            bool m_endBeforeTrigger;
            bool m_endAfterCrossing;
            float m_amplitude;
        } m_observation;

    };

    template<typename State>
    static void Process(State& state)
    {
        const size_t v0 = 0;
        const bool v1 = false;
        const bool v2 = false;
        const bool v3 = false;
        const bool v4 = false;
        const bool v5 = false;
        const float v6 = 1.0f;
        state.m_observation.m_stage = v0;
        state.m_observation.m_changed = v1;
        state.m_observation.m_triggered = v2;
        state.m_observation.m_voiceCellCrossed = v3;
        state.m_observation.m_endBeforeTrigger = v4;
        state.m_observation.m_endAfterCrossing = v5;
        state.m_observation.m_amplitude = v6;
        const double v7 = 1.0;
        state.m_playback.m_voice.m_core.m_holdFactor = v7;
    }

};
