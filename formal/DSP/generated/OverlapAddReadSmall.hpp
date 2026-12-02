#pragma once

// Generated from DSP.OverlapAdd.readPlainSmall. Do not edit.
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
struct OverlapAddReadSmall
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    template<typename State>
    static Vector Process(State& state)
    {
        const size_t v1 = state.m_index;
        const Vector v2 = state.m_buffer[v1];
        const bool v3 = (v1 < 15);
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

        const size_t v6 = state.m_index;
        const Vector v7 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_buffer[v6] = v7;
        state.m_index = v5;
        return v2;
    }

};
