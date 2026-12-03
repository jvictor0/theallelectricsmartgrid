#pragma once

// Generated from PhaseTime.InverseRuntime.clearAtomicCell. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "AtomicStorage.hpp"
struct TimeWarpInverseClear
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    template<typename State>
    static void Process(State& state, size_t input_m_slot, double input_m_missing)
    {
        state.m_payload.m_base[input_m_slot].store(input_m_missing);
        state.m_payload.m_fallback[input_m_slot].store(input_m_missing);
        state.m_payload.m_cut[input_m_slot].store(input_m_missing);
        state.m_payload.m_startDelta[input_m_slot].store(0.0f);
        const float v0 = static_cast<float>(input_m_missing);
        state.m_payload.m_endDelta[input_m_slot].store(v0);
    }

};
