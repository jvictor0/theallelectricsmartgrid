#pragma once

// Generated from SmartGridOne.Shape.blockDC. Do not edit.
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
struct VoiceShapeDCBlocker
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        Vector m_sample;
    };

    template<typename State>
    static Vector Process(State& state, [[maybe_unused]] const Input& input)
    {
        const Vector v0 = state.m_processor.m_alpha;
        const Vector v1 = state.m_processor.m_output;
        const Vector v2 = state.m_processor.m_previous;
        const Vector v3 = (v1 + input.m_sample);
        const Vector v4 = (v3 - v2);
        const Vector v5 = (v0 * v4);
        const Vector v6 = input.m_sample;
        state.m_processor.m_previous = v6;
        state.m_processor.m_output = v5;
        return v5;
    }

};
