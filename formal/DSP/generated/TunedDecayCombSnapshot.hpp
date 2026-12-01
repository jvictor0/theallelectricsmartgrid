#pragma once

// Generated from DSP.TunedDecayComb.Runtime.snapshot. Do not edit.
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
struct TunedDecayCombSnapshot
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Output
    {
        struct
        {
            WideVector m_delay;
            WideVector m_a;
            WideVector m_b;
            WideVector m_r;
            WideVector m_delayGain;
            WideVector m_g;
            WideVector m_k;
            WideVector m_h;
            WideVector m_gain;
            WideVector m_sign;
            WideVector m_bypass;
        } m_first;

        struct
        {
            WideVector m_delay;
            WideVector m_a;
            WideVector m_b;
            WideVector m_r;
            WideVector m_delayGain;
            WideVector m_g;
            WideVector m_k;
            WideVector m_h;
            WideVector m_gain;
            WideVector m_sign;
            WideVector m_bypass;
        } m_second;

        WideVector m_mix;
    };

    template<typename State>
    static Output Process(State& state)
    {
        const WideVector v10 = state.m_controller.m_first.m_core.m_coefficients.m_delay;
        const WideVector v11 = state.m_controller.m_first.m_core.m_coefficients.m_a;
        const WideVector v12 = state.m_controller.m_first.m_core.m_coefficients.m_b;
        const WideVector v13 = state.m_controller.m_first.m_core.m_coefficients.m_r;
        const WideVector v14 = state.m_controller.m_first.m_core.m_coefficients.m_delayGain;
        const WideVector v15 = state.m_controller.m_first.m_core.m_coefficients.m_g;
        const WideVector v16 = state.m_controller.m_first.m_core.m_coefficients.m_k;
        const WideVector v17 = state.m_controller.m_first.m_core.m_coefficients.m_h;
        const WideVector v18 = state.m_controller.m_first.m_core.m_coefficients.m_gain;
        const WideVector v19 = state.m_controller.m_first.m_core.m_coefficients.m_sign;
        const WideVector v20 = state.m_controller.m_first.m_core.m_coefficients.m_bypass;
        const WideVector v25 = state.m_controller.m_second.m_core.m_coefficients.m_delay;
        const WideVector v26 = state.m_controller.m_second.m_core.m_coefficients.m_a;
        const WideVector v27 = state.m_controller.m_second.m_core.m_coefficients.m_b;
        const WideVector v28 = state.m_controller.m_second.m_core.m_coefficients.m_r;
        const WideVector v29 = state.m_controller.m_second.m_core.m_coefficients.m_delayGain;
        const WideVector v30 = state.m_controller.m_second.m_core.m_coefficients.m_g;
        const WideVector v31 = state.m_controller.m_second.m_core.m_coefficients.m_k;
        const WideVector v32 = state.m_controller.m_second.m_core.m_coefficients.m_h;
        const WideVector v33 = state.m_controller.m_second.m_core.m_coefficients.m_gain;
        const WideVector v34 = state.m_controller.m_second.m_core.m_coefficients.m_sign;
        const WideVector v35 = state.m_controller.m_second.m_core.m_coefficients.m_bypass;
        const double v40 = state.m_controller.m_mix;
        const WideVector v45 = WideVector::Splat(v40);
        Output output;
        output.m_first.m_delay = v10;
        output.m_first.m_a = v11;
        output.m_first.m_b = v12;
        output.m_first.m_r = v13;
        output.m_first.m_delayGain = v14;
        output.m_first.m_g = v15;
        output.m_first.m_k = v16;
        output.m_first.m_h = v17;
        output.m_first.m_gain = v18;
        output.m_first.m_sign = v19;
        output.m_first.m_bypass = v20;
        output.m_second.m_delay = v25;
        output.m_second.m_a = v26;
        output.m_second.m_b = v27;
        output.m_second.m_r = v28;
        output.m_second.m_delayGain = v29;
        output.m_second.m_g = v30;
        output.m_second.m_k = v31;
        output.m_second.m_h = v32;
        output.m_second.m_gain = v33;
        output.m_second.m_sign = v34;
        output.m_second.m_bypass = v35;
        output.m_mix = v45;
        return output;
    }

};
