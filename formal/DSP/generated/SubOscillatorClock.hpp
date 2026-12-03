#pragma once

// Generated from DSP.SubOscillator.oscillate. Do not edit.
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
struct SubOscillatorClock
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        Vector m_frequency;
    };

    struct Output
    {
        Vector m_sample;
        Vector m_crossed;
        WideVector m_offset;
    };

    template<typename State, typename InputView>
    static Output Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const Vector v0 = state.m_phase;
        const Vector v1 = (v0 + input.m_frequency);
        const Vector v2 = v1.Floor();
        const Vector v3 = (v1 - v2);
        const Vector v4 = Vector::IfLess(v1, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v5 = Vector::IfLess(v1, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1, v3);
        state.m_phase = v5;
        const bool v6 = (v4 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v7 = (v6 == true);
        WideVector v15;
        if (v7)
        {
            const WideVector v8 = v4.template Convert<double>();
            const WideVector v9 = v3.template Convert<double>();
            const WideVector v10 = (-v9);
            const WideVector v11 = input.m_frequency.template Convert<double>();
            const WideVector v12 = WideVector::IfLess(WideVector::Splat(0.0), v8, v10, WideVector::Splat(0.0));
            const WideVector v13 = WideVector::IfLess(WideVector::Splat(0.0), v8, v11, WideVector::Splat(1.0));
            const WideVector v14 = (v12 / v13);
            v15 = v14;
        }
        else
        {
            v15 = WideVector::Splat(0.0);
        }

        const Vector v16 = state.m_phase;
        const Vector v17 = Math4096::Sin2pi(v16);
        Output output;
        output.m_sample = v17;
        output.m_crossed = v4;
        output.m_offset = v15;
        return output;
    }

};
