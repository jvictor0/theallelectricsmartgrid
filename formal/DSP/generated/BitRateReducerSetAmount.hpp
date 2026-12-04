#pragma once

// Generated from DSP.BitRateReducer.setAmountCertified. Do not edit.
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
struct BitRateReducerSetAmount
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        Vector m_amount;
        Vector m_steps;
    };

    struct Input
    {
        Vector m_amount;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const Vector v0 = state.m_amount;
        const bool v2 = (input.m_amount != v0);
        const bool v3 = (v2 == true);
        if (v3)
        {
            const Vector v4 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_amount);
            const Vector v5 = (v4 * v4);
            const Vector v6 = (v5 * v4);
            const Vector v7 = v4.Sqrt();
            const Vector v8 = (v6 * v7);
            const Vector v9 = (v8 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x880000p-19f : 0x11000000000000p-48)));
            const Vector v10 = (v9 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v11 = (-v10);
            const Vector v12 = v11.Exp2();
            const Vector v13 = input.m_amount;
            state.m_amount = v13;
            state.m_steps = v12;
        }
        else
        {
        }

    }

};
