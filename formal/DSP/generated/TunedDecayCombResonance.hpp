#pragma once

// Generated from DSP.TunedDecayComb.Runtime.resonance. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "CircularBuffer.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct TunedDecayCombResonance
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    template<typename State>
    static WideVector Process(State& state)
    {
        const WideVector v5 = state.m_controller.m_accepted.m_frequency;
        const WideVector v6 = state.m_controller.m_accepted.m_feedbackSign;
        const WideVector v45 = WideVector::IfLess(WideVector::Splat(0.0), v6, v5, WideVector::Splat(0.0));
        const WideVector v46 = WideVector::IfLess(v6, WideVector::Splat(0.0), v5, v45);
        return v46;
    }

};
