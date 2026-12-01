#pragma once

// Generated from DSP.TunedDecayComb.Runtime.needsRetune. Do not edit.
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
struct TunedDecayCombNeedsRetune
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    template<typename State>
    static bool Process(State& state)
    {
        const bool v43 = state.m_controller.m_pending;
        const bool v44 = state.m_controller.m_active;
        const bool v45 = !v44;
        bool v46;
        if (v45)
        {
            v46 = v43;
        }
        else
        {
            v46 = false;
        }

        return v46;
    }

};
