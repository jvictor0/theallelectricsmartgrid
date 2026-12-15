#pragma once

// Generated from DSP.VectorPhaseShaper.setControls. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "Math.hpp"

#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct VectorPhaseControls
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        Vector m_dKnob;
        Vector m_vKnob;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const Vector v0 = state.m_dKnob;
        const Vector v2 = state.m_vKnob;
        const bool v4 = (input.m_dKnob != v0);
        const bool v5 = (v4 == true);
        [[maybe_unused]] Vector v23;
        if (v5)
        {
            const Vector v6 = (input.m_dKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v7 = Math4096::Cos2pi(v6);
            const Vector v8 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v7);
            const Vector v9 = (v8 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v10 = input.m_dKnob;
            state.m_dKnob = v10;
            state.m_d = v9;
            const bool v11 = (input.m_vKnob != v2);
            const bool v12 = (v11 == true);
            if (v12)
            {
                const Vector v13 = (input.m_vKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                const Vector v14 = input.m_vKnob;
                state.m_vKnob = v14;
                state.m_v = v13;
            }
            else
            {
            }

            v23 = v9;
        }
        else
        {
            const Vector v16 = state.m_d;
            const bool v19 = (input.m_vKnob != v2);
            const bool v20 = (v19 == true);
            if (v20)
            {
                const Vector v21 = (input.m_vKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                const Vector v22 = input.m_vKnob;
                state.m_vKnob = v22;
                state.m_v = v21;
            }
            else
            {
            }

            v23 = v16;
        }

    }

};
