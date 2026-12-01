#pragma once

// Generated from DSP.TunedDecayComb.Runtime.init. Do not edit.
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
struct TunedDecayCombInitialize
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    template<typename State>
    static void Process(State& state)
    {
        const WideVector v0 = (WideVector::Splat(0x19000000000000p-46) - WideVector::Splat(1.0));
        const Vector v1 = v0.template Convert<Number>();
        const MultiChannelNumber<std::uint32_t, Size> v2 = v1.template Convert<std::uint32_t>();
        const WideVector v3 = (-WideVector::Splat(1.0));
        const double v4 = (-1.0);
        const WideVector v5 = WideVector::Splat(0.0);
        const WideVector v6 = WideVector::Splat(0.0);
        const WideVector v7 = WideVector::Splat(0.0);
        const WideVector v8 = WideVector::Splat(0.0);
        const WideVector v9 = WideVector::Splat(0.0);
        const WideVector v10 = WideVector::Splat(0.0);
        const WideVector v11 = WideVector::Splat(0x19000000000000p-46);
        const WideVector v12 = WideVector::Splat(0.0);
        const WideVector v13 = WideVector::Splat(1.0);
        const WideVector v14 = WideVector::Splat(0x1ccccccccccccdp-53);
        const WideVector v15 = WideVector::Splat(0.0);
        const WideVector v16 = WideVector::Splat(0x147ae147ae147bp-59);
        const WideVector v17 = WideVector::Splat(0x16a09e667f3bcdp-52);
        const WideVector v18 = WideVector::Splat(1.0);
        const WideVector v19 = WideVector::Splat(1.0);
        const WideVector v20 = WideVector::Splat(0.0);
        const WideVector v21 = WideVector::Splat(1.0);
        const WideVector v22 = WideVector::Splat(0.0);
        const WideVector v23 = WideVector::Splat(0.0);
        const WideVector v24 = WideVector::Splat(0.0);
        const WideVector v25 = WideVector::Splat(0x19000000000000p-46);
        const WideVector v26 = WideVector::Splat(0.0);
        const WideVector v27 = WideVector::Splat(1.0);
        const WideVector v28 = WideVector::Splat(0x1ccccccccccccdp-53);
        const WideVector v29 = WideVector::Splat(0.0);
        const WideVector v30 = WideVector::Splat(0x147ae147ae147bp-59);
        const WideVector v31 = WideVector::Splat(0x16a09e667f3bcdp-52);
        const WideVector v32 = WideVector::Splat(1.0);
        const WideVector v33 = WideVector::Splat(1.0);
        const WideVector v34 = WideVector::Splat(0.0);
        const WideVector v35 = WideVector::Splat(1.0);
        const WideVector v36 = WideVector::Splat(0.0);
        const WideVector v37 = WideVector::Splat(0.0);
        const WideVector v38 = WideVector::Splat(0.0);
        const double v39 = 0.0;
        const double v40 = 1.0;
        const bool v41 = false;
        const bool v42 = false;
        const bool v43 = false;
        state.m_controller.m_requested.m_frequency = v3;
        state.m_controller.m_requested.m_feedbackSign = v5;
        state.m_controller.m_requested.m_log2DecaySeconds = v6;
        state.m_controller.m_requested.m_dampOctaves = v7;
        state.m_controller.m_requested.m_sampleRate = v4;
        state.m_controller.m_accepted.m_frequency = v3;
        state.m_controller.m_accepted.m_feedbackSign = v8;
        state.m_controller.m_accepted.m_log2DecaySeconds = v9;
        state.m_controller.m_accepted.m_dampOctaves = v10;
        state.m_controller.m_accepted.m_sampleRate = v4;
        state.m_controller.m_first.m_core.m_coefficients.m_delay = v11;
        state.m_controller.m_first.m_core.m_coefficients.m_a = v12;
        state.m_controller.m_first.m_core.m_coefficients.m_b = v13;
        state.m_controller.m_first.m_core.m_coefficients.m_r = v14;
        state.m_controller.m_first.m_core.m_coefficients.m_delayGain = v15;
        state.m_controller.m_first.m_core.m_coefficients.m_g = v16;
        state.m_controller.m_first.m_core.m_coefficients.m_k = v17;
        state.m_controller.m_first.m_core.m_coefficients.m_h = v18;
        state.m_controller.m_first.m_core.m_coefficients.m_gain = v19;
        state.m_controller.m_first.m_core.m_coefficients.m_sign = v20;
        state.m_controller.m_first.m_core.m_coefficients.m_bypass = v21;
        state.m_controller.m_first.m_core.m_memory.m_allpass = v22;
        state.m_controller.m_first.m_core.m_memory.m_ic1 = v23;
        state.m_controller.m_first.m_core.m_memory.m_ic2 = v24;
        state.m_controller.m_first.m_ages = v2;
        state.m_controller.m_second.m_core.m_coefficients.m_delay = v25;
        state.m_controller.m_second.m_core.m_coefficients.m_a = v26;
        state.m_controller.m_second.m_core.m_coefficients.m_b = v27;
        state.m_controller.m_second.m_core.m_coefficients.m_r = v28;
        state.m_controller.m_second.m_core.m_coefficients.m_delayGain = v29;
        state.m_controller.m_second.m_core.m_coefficients.m_g = v30;
        state.m_controller.m_second.m_core.m_coefficients.m_k = v31;
        state.m_controller.m_second.m_core.m_coefficients.m_h = v32;
        state.m_controller.m_second.m_core.m_coefficients.m_gain = v33;
        state.m_controller.m_second.m_core.m_coefficients.m_sign = v34;
        state.m_controller.m_second.m_core.m_coefficients.m_bypass = v35;
        state.m_controller.m_second.m_core.m_memory.m_allpass = v36;
        state.m_controller.m_second.m_core.m_memory.m_ic1 = v37;
        state.m_controller.m_second.m_core.m_memory.m_ic2 = v38;
        state.m_controller.m_second.m_ages = v2;
        state.m_controller.m_mix = v39;
        state.m_controller.m_increment = v40;
        state.m_controller.m_initialized = v41;
        state.m_controller.m_pending = v42;
        state.m_controller.m_active = v43;
    }

};
