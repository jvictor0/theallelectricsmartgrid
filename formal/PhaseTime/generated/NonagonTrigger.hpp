#pragma once

// Generated from SmartGridOne.Nonagon.replaceTrigger. Do not edit.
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
struct NonagonTrigger
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        size_t m_voice;
        bool m_triggered;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const size_t v0 = (static_cast<size_t>(input.m_voice) % static_cast<size_t>(3));
        const size_t v1 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
        const unsigned char v2 = static_cast<unsigned char>(1ULL << v0);
        const unsigned char v3 = static_cast<unsigned char>(input.m_triggered ? state.m_processor.m_core.m_sequencer.m_packet.m_controls.m_ahd[v1].m_events.m_trigger | v2 : state.m_processor.m_core.m_sequencer.m_packet.m_controls.m_ahd[v1].m_events.m_trigger & ~v2);
        state.m_processor.m_core.m_sequencer.m_packet.m_controls.m_ahd[v1].m_events.m_trigger = v3;
    }

};
