#pragma once

// Generated from DSP.TunedDecayComb.Runtime.reset. Do not edit.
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
struct TunedDecayCombReset
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    template<typename State>
    static void Process(State& state)
    {
        state.m_ring.Clear();
        const bool v0 = (state.m_controller.m_pending == true);
        WideVector v65;
        WideVector v66;
        WideVector v67;
        WideVector v68;
        WideVector v69;
        WideVector v70;
        WideVector v71;
        WideVector v72;
        WideVector v73;
        WideVector v74;
        WideVector v75;
        [[maybe_unused]] WideVector v76;
        [[maybe_unused]] WideVector v77;
        [[maybe_unused]] WideVector v78;
        MultiChannelNumber<std::uint32_t, Size> v79;
        if (v0)
        {
            const WideVector v1 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v2 = WideVector::IfLess(state.m_controller.m_requested.m_feedbackSign, WideVector::Splat(0.0), v1, WideVector::Splat(1.0));
            const WideVector v3 = WideVector::IfLess(WideVector::Splat(0.0), state.m_controller.m_requested.m_feedbackSign, WideVector::Splat(0.0), WideVector::Splat(1.0));
            const WideVector v4 = WideVector::IfLess(state.m_controller.m_requested.m_feedbackSign, WideVector::Splat(0.0), WideVector::Splat(0.0), v3);
            const WideVector v5 = state.m_controller.m_requested.m_log2DecaySeconds.Exp2();
            const WideVector v6 = state.m_controller.m_requested.m_dampOctaves.Exp2();
            const WideVector v7 = (state.m_controller.m_requested.m_frequency * v6);
            const WideVector v8 = WideVector::IfLess(v7, WideVector::Splat(0x1f5c28f5c28f5cp-54), v7, WideVector::Splat(0x1f5c28f5c28f5cp-54));
            const WideVector v9 = Math4096::TanPi(state.m_controller.m_requested.m_frequency);
            const WideVector v10 = Math4096::TanPi(v8);
            const WideVector v11 = (v10 / v9);
            const WideVector v12 = (v11 * v11);
            const WideVector v13 = (v12 - WideVector::Splat(1.0));
            const WideVector v14 = (v13 * v13);
            const WideVector v15 = (WideVector::Splat(1.0) + v14);
            const WideVector v16 = v15.Sqrt();
            const WideVector v17 = (WideVector::Splat(1.0) / v16);
            const WideVector v18 = v16.Sqrt();
            const WideVector v19 = (v9 * v18);
            const WideVector v20 = (WideVector::Splat(1.0) - v17);
            const WideVector v21 = (WideVector::Splat(0x10000000000000p-51) * v20);
            const WideVector v22 = v21.Sqrt();
            const WideVector v23 = (WideVector::Splat(1.0) - v17);
            const WideVector v24 = (WideVector::Splat(1.0) + v17);
            const WideVector v25 = (v23 * v24);
            const WideVector v26 = v25.Sqrt();
            const WideVector v27 = (v22 * v19);
            const WideVector v28 = (WideVector::Splat(1.0) + v27);
            const WideVector v29 = (v19 * v19);
            const WideVector v30 = (v28 + v29);
            const WideVector v31 = (WideVector::Splat(1.0) / v30);
            const WideVector v32 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v33 = v17.Sqrt();
            const WideVector v34 = (v22 * v33);
            const WideVector v35 = (WideVector::Splat(1.0) - v17);
            const WideVector v36 = (Math::ATan2(v34, v35) / WideVector::Splat(0x1921FB54442D18p-50));
            const WideVector v37 = (-v36);
            const WideVector v38 = WideVector::IfLess(v4, v32, v37, WideVector::Splat(0.0));
            const WideVector v39 = (v2 + v38);
            const WideVector v40 = (v39 / state.m_controller.m_requested.m_frequency);
            const WideVector v41 = v40.Floor();
            const WideVector v42 = (v41 - WideVector::Splat(1.0));
            const WideVector v43 = WideVector::IfLess(WideVector::Splat(1.0), v42, v42, WideVector::Splat(1.0));
            const WideVector v44 = (v40 - v43);
            const WideVector v45 = (state.m_controller.m_requested.m_frequency * v44);
            const WideVector v46 = Math4096::TanPi(v45);
            const WideVector v47 = (v9 - v46);
            const WideVector v48 = (v9 + v46);
            const WideVector v49 = (v47 / v48);
            const WideVector v50 = (v49 * v49);
            const WideVector v51 = (WideVector::Splat(1.0) - v50);
            const WideVector v52 = WideVector::IfLess(WideVector::Splat(0.0), v51, v51, WideVector::Splat(0.0));
            const WideVector v53 = v52.Sqrt();
            const WideVector v54 = WideVector::Splat(state.m_controller.m_requested.m_sampleRate);
            const WideVector v55 = (v54 * v5);
            const WideVector v56 = (WideVector::Splat(1.0) / v55);
            const WideVector v57 = (-(WideVector::Splat(0x1ba18a998fffa0p-50) * v56));
            const WideVector v58 = v57.Exp();
            const WideVector v59 = (v43 / v55);
            const WideVector v60 = (-(WideVector::Splat(0x1ba18a998fffa0p-50) * v59));
            const WideVector v61 = v60.Exp();
            const WideVector v62 = (v43 - WideVector::Splat(1.0));
            const Vector v63 = v62.template Convert<Number>();
            const MultiChannelNumber<std::uint32_t, Size> v64 = v63.template Convert<std::uint32_t>();
            v65 = v43;
            v66 = v49;
            v67 = v53;
            v68 = v58;
            v69 = v61;
            v70 = v19;
            v71 = v22;
            v72 = v31;
            v73 = v26;
            v74 = state.m_controller.m_requested.m_feedbackSign;
            v75 = v4;
            v76 = state.m_controller.m_first.m_core.m_memory.m_allpass;
            v77 = state.m_controller.m_first.m_core.m_memory.m_ic1;
            v78 = state.m_controller.m_first.m_core.m_memory.m_ic2;
            v79 = v64;
        }
        else
        {
            v65 = state.m_controller.m_second.m_core.m_coefficients.m_delay;
            v66 = state.m_controller.m_second.m_core.m_coefficients.m_a;
            v67 = state.m_controller.m_second.m_core.m_coefficients.m_b;
            v68 = state.m_controller.m_second.m_core.m_coefficients.m_r;
            v69 = state.m_controller.m_second.m_core.m_coefficients.m_delayGain;
            v70 = state.m_controller.m_second.m_core.m_coefficients.m_g;
            v71 = state.m_controller.m_second.m_core.m_coefficients.m_k;
            v72 = state.m_controller.m_second.m_core.m_coefficients.m_h;
            v73 = state.m_controller.m_second.m_core.m_coefficients.m_gain;
            v74 = state.m_controller.m_second.m_core.m_coefficients.m_sign;
            v75 = state.m_controller.m_second.m_core.m_coefficients.m_bypass;
            v76 = state.m_controller.m_second.m_core.m_memory.m_allpass;
            v77 = state.m_controller.m_second.m_core.m_memory.m_ic1;
            v78 = state.m_controller.m_second.m_core.m_memory.m_ic2;
            v79 = state.m_controller.m_second.m_ages;
        }

        const double v80 = (0x147ae147ae147bp-60 * state.m_controller.m_requested.m_sampleRate);
        const WideVector v81 = WideVector::Splat(1.0);
        const WideVector v82 = WideVector::Splat(v80);
        const WideVector v83 = WideVector::IfLess(v81, v82, WideVector::Splat(1.0), WideVector::Splat(0.0));
        const bool v84 = (v83 != WideVector::Splat(0.0));
        const bool v85 = (v84 == true);
        double v86;
        if (v85)
        {
            v86 = v80;
        }
        else
        {
            v86 = 1.0;
        }

        const double v87 = (1.0 / v86);
        const WideVector v88 = state.m_controller.m_requested.m_frequency;
        const WideVector v89 = state.m_controller.m_requested.m_feedbackSign;
        const WideVector v90 = state.m_controller.m_requested.m_log2DecaySeconds;
        const WideVector v91 = state.m_controller.m_requested.m_dampOctaves;
        const double v92 = state.m_controller.m_requested.m_sampleRate;
        const WideVector v93 = WideVector::Splat(0.0);
        const WideVector v94 = WideVector::Splat(0.0);
        const WideVector v95 = WideVector::Splat(0.0);
        const WideVector v96 = WideVector::Splat(0.0);
        const WideVector v97 = WideVector::Splat(0.0);
        const WideVector v98 = WideVector::Splat(0.0);
        const double v99 = 0.0;
        const bool v100 = false;
        const bool v101 = false;
        state.m_controller.m_accepted.m_frequency = v88;
        state.m_controller.m_accepted.m_feedbackSign = v89;
        state.m_controller.m_accepted.m_log2DecaySeconds = v90;
        state.m_controller.m_accepted.m_dampOctaves = v91;
        state.m_controller.m_accepted.m_sampleRate = v92;
        state.m_controller.m_first.m_core.m_coefficients.m_delay = v65;
        state.m_controller.m_first.m_core.m_coefficients.m_a = v66;
        state.m_controller.m_first.m_core.m_coefficients.m_b = v67;
        state.m_controller.m_first.m_core.m_coefficients.m_r = v68;
        state.m_controller.m_first.m_core.m_coefficients.m_delayGain = v69;
        state.m_controller.m_first.m_core.m_coefficients.m_g = v70;
        state.m_controller.m_first.m_core.m_coefficients.m_k = v71;
        state.m_controller.m_first.m_core.m_coefficients.m_h = v72;
        state.m_controller.m_first.m_core.m_coefficients.m_gain = v73;
        state.m_controller.m_first.m_core.m_coefficients.m_sign = v74;
        state.m_controller.m_first.m_core.m_coefficients.m_bypass = v75;
        state.m_controller.m_first.m_core.m_memory.m_allpass = v93;
        state.m_controller.m_first.m_core.m_memory.m_ic1 = v94;
        state.m_controller.m_first.m_core.m_memory.m_ic2 = v95;
        state.m_controller.m_first.m_ages = v79;
        state.m_controller.m_second.m_core.m_coefficients.m_delay = v65;
        state.m_controller.m_second.m_core.m_coefficients.m_a = v66;
        state.m_controller.m_second.m_core.m_coefficients.m_b = v67;
        state.m_controller.m_second.m_core.m_coefficients.m_r = v68;
        state.m_controller.m_second.m_core.m_coefficients.m_delayGain = v69;
        state.m_controller.m_second.m_core.m_coefficients.m_g = v70;
        state.m_controller.m_second.m_core.m_coefficients.m_k = v71;
        state.m_controller.m_second.m_core.m_coefficients.m_h = v72;
        state.m_controller.m_second.m_core.m_coefficients.m_gain = v73;
        state.m_controller.m_second.m_core.m_coefficients.m_sign = v74;
        state.m_controller.m_second.m_core.m_coefficients.m_bypass = v75;
        state.m_controller.m_second.m_core.m_memory.m_allpass = v96;
        state.m_controller.m_second.m_core.m_memory.m_ic1 = v97;
        state.m_controller.m_second.m_core.m_memory.m_ic2 = v98;
        state.m_controller.m_second.m_ages = v79;
        state.m_controller.m_mix = v99;
        state.m_controller.m_increment = v87;
        state.m_controller.m_pending = v100;
        state.m_controller.m_active = v101;
    }

};
