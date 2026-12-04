#pragma once

// Generated from DSP.LissajousLFO.capturePan. Do not edit.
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
struct VoicePanSnapshot
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Output
    {
        Vector m_x;
        Vector m_y;
    };

    template<typename State>
    static Output Process(State& state)
    {
        const Vector v0 = state.m_position.m_x;
        const Vector v1 = state.m_position.m_y;
        Output output;
        output.m_x = v0;
        output.m_y = v1;
        return output;
    }

};
