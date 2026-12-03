#pragma once

// Generated from PhaseTime.InverseRuntime.initializeAtomic. Do not edit.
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
struct TimeWarpInverseInitialize
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    using Input = double;

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const size_t v0 = State::x_capacity;
        struct loop_v1_Type
        {
        };

        [[maybe_unused]] loop_v1_Type loop_v1;
        for (std::size_t v2 = 0; v2 < v0; ++v2)
        {
            state.m_payload.m_base[v2].store(input);
            state.m_payload.m_fallback[v2].store(input);
            state.m_payload.m_cut[v2].store(input);
            state.m_payload.m_startDelta[v2].store(0.0f);
            const float v3 = static_cast<float>(input);
            state.m_payload.m_endDelta[v2].store(v3);
        }

    }

};
