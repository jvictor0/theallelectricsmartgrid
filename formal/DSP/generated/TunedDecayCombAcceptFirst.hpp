#pragma once

// Generated from DSP.TunedDecayComb.Runtime.acceptFirst. Do not edit.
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

#include "CircularBuffer.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct TunedDecayCombAcceptFirst
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    template<typename State>
    [[gnu::noinline]] static void Process(State& state)
    {
        const WideVector v0 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v1 = WideVector::IfLess(state.m_controller.m_requested.m_feedbackSign, WideVector::Splat(0.0), v0, WideVector::Splat(1.0));
        const WideVector v2 = WideVector::IfLess(WideVector::Splat(0.0), state.m_controller.m_requested.m_feedbackSign, WideVector::Splat(0.0), WideVector::Splat(1.0));
        const WideVector v3 = WideVector::IfLess(state.m_controller.m_requested.m_feedbackSign, WideVector::Splat(0.0), WideVector::Splat(0.0), v2);
        const WideVector v4 = state.m_controller.m_requested.m_log2DecaySeconds.Exp2();
        const WideVector v5 = state.m_controller.m_requested.m_dampOctaves.Exp2();
        const WideVector v6 = (state.m_controller.m_requested.m_frequency * v5);
        const WideVector v7 = WideVector::IfLess(v6, WideVector::Splat(0x1f5c28f5c28f5cp-54), v6, WideVector::Splat(0x1f5c28f5c28f5cp-54));
        const WideVector v8 = Math4096::TanPi(state.m_controller.m_requested.m_frequency);
        const WideVector v9 = Math4096::TanPi(v7);
        const WideVector v10 = (v9 / v8);
        const WideVector v11 = (v10 * v10);
        const WideVector v12 = (v11 - WideVector::Splat(1.0));
        const WideVector v13 = (v12 * v12);
        const WideVector v14 = (WideVector::Splat(1.0) + v13);
        const WideVector v15 = v14.Sqrt();
        const WideVector v16 = (WideVector::Splat(1.0) / v15);
        const WideVector v17 = v15.Sqrt();
        const WideVector v18 = (v8 * v17);
        const WideVector v19 = (WideVector::Splat(1.0) - v16);
        const WideVector v20 = (WideVector::Splat(0x10000000000000p-51) * v19);
        const WideVector v21 = v20.Sqrt();
        const WideVector v22 = (WideVector::Splat(1.0) - v16);
        const WideVector v23 = (WideVector::Splat(1.0) + v16);
        const WideVector v24 = (v22 * v23);
        const WideVector v25 = v24.Sqrt();
        const WideVector v26 = (v21 * v18);
        const WideVector v27 = (WideVector::Splat(1.0) + v26);
        const WideVector v28 = (v18 * v18);
        const WideVector v29 = (v27 + v28);
        const WideVector v30 = (WideVector::Splat(1.0) / v29);
        const WideVector v31 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v32 = v16.Sqrt();
        const WideVector v33 = (v21 * v32);
        const WideVector v34 = (WideVector::Splat(1.0) - v16);
        const WideVector v35 = (Math::ATan2(v33, v34) / WideVector::Splat(0x1921FB54442D18p-50));
        const WideVector v36 = (-v35);
        const WideVector v37 = WideVector::IfLess(v3, v31, v36, WideVector::Splat(0.0));
        const WideVector v38 = (v1 + v37);
        const WideVector v39 = (v38 / state.m_controller.m_requested.m_frequency);
        const WideVector v40 = v39.Floor();
        const WideVector v41 = (v40 - WideVector::Splat(1.0));
        const WideVector v42 = WideVector::IfLess(WideVector::Splat(1.0), v41, v41, WideVector::Splat(1.0));
        const WideVector v43 = (v39 - v42);
        const WideVector v44 = (state.m_controller.m_requested.m_frequency * v43);
        const WideVector v45 = Math4096::TanPi(v44);
        const WideVector v46 = (v8 - v45);
        const WideVector v47 = (v8 + v45);
        const WideVector v48 = (v46 / v47);
        const WideVector v49 = (v48 * v48);
        const WideVector v50 = (WideVector::Splat(1.0) - v49);
        const WideVector v51 = WideVector::IfLess(WideVector::Splat(0.0), v50, v50, WideVector::Splat(0.0));
        const WideVector v52 = v51.Sqrt();
        const WideVector v53 = WideVector::Splat(state.m_controller.m_requested.m_sampleRate);
        const WideVector v54 = (v53 * v4);
        const WideVector v55 = (WideVector::Splat(1.0) / v54);
        const WideVector v56 = (-(WideVector::Splat(0x1ba18a998fffa0p-50) * v55));
        const WideVector v57 = v56.Exp();
        const WideVector v58 = (v42 / v54);
        const WideVector v59 = (-(WideVector::Splat(0x1ba18a998fffa0p-50) * v58));
        const WideVector v60 = v59.Exp();
        const WideVector v61 = (v42 - WideVector::Splat(1.0));
        const Vector v62 = v61.template Convert<Number>();
        const MultiChannelNumber<std::uint32_t, Size> v63 = v62.template Convert<std::uint32_t>();
        const double v64 = (0x147ae147ae147bp-60 * state.m_controller.m_requested.m_sampleRate);
        const WideVector v65 = WideVector::Splat(1.0);
        const WideVector v66 = WideVector::Splat(v64);
        const WideVector v67 = WideVector::IfLess(v65, v66, WideVector::Splat(1.0), WideVector::Splat(0.0));
        const bool v68 = (v67 != WideVector::Splat(0.0));
        const bool v69 = (v68 == true);
        double v70;
        if (v69)
        {
            v70 = v64;
        }
        else
        {
            v70 = 1.0;
        }

        const double v71 = (1.0 / v70);
        const WideVector v72 = state.m_controller.m_requested.m_frequency;
        const WideVector v73 = state.m_controller.m_requested.m_feedbackSign;
        const WideVector v74 = state.m_controller.m_requested.m_log2DecaySeconds;
        const WideVector v75 = state.m_controller.m_requested.m_dampOctaves;
        const double v76 = state.m_controller.m_requested.m_sampleRate;
        const WideVector v77 = state.m_controller.m_requested.m_feedbackSign;
        const WideVector v78 = state.m_controller.m_requested.m_feedbackSign;
        const WideVector v79 = state.m_controller.m_first.m_core.m_memory.m_allpass;
        const WideVector v80 = state.m_controller.m_first.m_core.m_memory.m_ic1;
        const WideVector v81 = state.m_controller.m_first.m_core.m_memory.m_ic2;
        const bool v82 = true;
        state.m_controller.m_accepted.m_frequency = v72;
        state.m_controller.m_accepted.m_feedbackSign = v73;
        state.m_controller.m_accepted.m_log2DecaySeconds = v74;
        state.m_controller.m_accepted.m_dampOctaves = v75;
        state.m_controller.m_accepted.m_sampleRate = v76;
        state.m_controller.m_first.m_core.m_coefficients.m_delay = v42;
        state.m_controller.m_first.m_core.m_coefficients.m_a = v48;
        state.m_controller.m_first.m_core.m_coefficients.m_b = v52;
        state.m_controller.m_first.m_core.m_coefficients.m_r = v57;
        state.m_controller.m_first.m_core.m_coefficients.m_delayGain = v60;
        state.m_controller.m_first.m_core.m_coefficients.m_g = v18;
        state.m_controller.m_first.m_core.m_coefficients.m_k = v21;
        state.m_controller.m_first.m_core.m_coefficients.m_h = v30;
        state.m_controller.m_first.m_core.m_coefficients.m_gain = v25;
        state.m_controller.m_first.m_core.m_coefficients.m_sign = v77;
        state.m_controller.m_first.m_core.m_coefficients.m_bypass = v3;
        state.m_controller.m_first.m_ages = v63;
        state.m_controller.m_second.m_core.m_coefficients.m_delay = v42;
        state.m_controller.m_second.m_core.m_coefficients.m_a = v48;
        state.m_controller.m_second.m_core.m_coefficients.m_b = v52;
        state.m_controller.m_second.m_core.m_coefficients.m_r = v57;
        state.m_controller.m_second.m_core.m_coefficients.m_delayGain = v60;
        state.m_controller.m_second.m_core.m_coefficients.m_g = v18;
        state.m_controller.m_second.m_core.m_coefficients.m_k = v21;
        state.m_controller.m_second.m_core.m_coefficients.m_h = v30;
        state.m_controller.m_second.m_core.m_coefficients.m_gain = v25;
        state.m_controller.m_second.m_core.m_coefficients.m_sign = v78;
        state.m_controller.m_second.m_core.m_coefficients.m_bypass = v3;
        state.m_controller.m_second.m_core.m_memory.m_allpass = v79;
        state.m_controller.m_second.m_core.m_memory.m_ic1 = v80;
        state.m_controller.m_second.m_core.m_memory.m_ic2 = v81;
        state.m_controller.m_second.m_ages = v63;
        state.m_controller.m_increment = v71;
        state.m_controller.m_initialized = v82;
    }

};
