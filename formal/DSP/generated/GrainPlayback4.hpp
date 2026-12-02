#pragma once

// Generated from DSP.GrainManager.play4. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct GrainPlayback4
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Output
    {
        Vector m_sample;
        bool m_launch;
    };

    template<typename State>
    static Output Process(State& state)
    {
        const size_t v1 = state.m_ola.m_index;
        const Vector v2 = state.m_ola.m_buffer[v1];
        const bool v3 = (v1 < 16383);
        size_t v5;
        if (v3)
        {
            const size_t v4 = (static_cast<size_t>(v1) + static_cast<size_t>(1));
            v5 = v4;
        }
        else
        {
            v5 = 0;
        }

        const size_t v6 = state.m_ola.m_index;
        const Vector v7 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_ola.m_buffer[v6] = v7;
        state.m_ola.m_index = v5;
        const size_t v8 = state.m_clock.m_remaining;
        const bool v9 = (v8 <= 1);
        bool v12;
        if (v9)
        {
            const size_t v10 = 4096;
            state.m_clock.m_remaining = v10;
            v12 = true;
        }
        else
        {
            const size_t v11 = (static_cast<size_t>(v8) - static_cast<size_t>(1));
            state.m_clock.m_remaining = v11;
            v12 = false;
        }

        const Vector v13 = (v2 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-23f : 0x18000000000000p-52)));
        Output output;
        output.m_sample = v13;
        output.m_launch = v12;
        return output;
    }

};
