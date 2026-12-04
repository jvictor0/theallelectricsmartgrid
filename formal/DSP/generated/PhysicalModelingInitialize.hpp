#pragma once

// Generated from DSP.PhysicalModeling.init. Do not edit.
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
struct PhysicalModelingInitialize
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        size_t m_seed;
        Vector m_lowPassCutoff;
        Vector m_gain;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const MultiChannelNumber<std::uint32_t, Size> v0 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(1));
        const MultiChannelNumber<std::uint32_t, Size> v1 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(input.m_seed));
        const MultiChannelNumber<std::uint32_t, Size> v2 = MultiChannelNumber<std::uint32_t, Size>::LaneIndices();
        const MultiChannelNumber<std::uint32_t, Size> v3 = (v1 + v2);
        const MultiChannelNumber<std::uint32_t, Size> v4 = (v3 + v0);
        const MultiChannelNumber<std::uint32_t, Size> v5 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(2654435761));
        const MultiChannelNumber<std::uint32_t, Size> v6 = (v4 * v5);
        const MultiChannelNumber<std::uint32_t, Size> v7 = MultiChannelNumber<std::uint32_t, Size>::IfLess(v6, v0, v0, v6);
        state.m_exciter.m_noise.m_bits = v7;
        const Vector v8 = Math4096::TanPi(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-27f : 0x1999999999999ap-56)));
        const Vector v14 = (v8 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v15 = Vector::FusedMultiplyAdd(v8, v14, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v16 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v15);
        const Vector v18 = (v8 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v19 = Vector::FusedMultiplyAdd(v8, v18, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v20 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v19);
        const Vector v21 = (v8 * v20);
        const Vector v22 = (v8 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v23 = Vector::FusedMultiplyAdd(v8, v22, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v24 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v23);
        const Vector v25 = (v8 * v24);
        const Vector v26 = (v8 * v25);
        const Vector v39 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v40 = Math4096::Cos2pi(v39);
        const Vector v41 = Math4096::Sin2pi(v39);
        const Vector v42 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51));
        const Vector v43 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
        const Vector v44 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v45 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
        const Vector v46 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_exciter.m_svf.m_svf.m_k = v42;
        state.m_exciter.m_svf.m_svf.m_a1 = v16;
        state.m_exciter.m_svf.m_svf.m_a2 = v21;
        state.m_exciter.m_svf.m_svf.m_a3 = v26;
        state.m_exciter.m_svf.m_cosine = v40;
        state.m_exciter.m_svf.m_sine = v41;
        state.m_exciter.m_svf.m_blend = v43;
        state.m_exciter.m_resonance = v44;
        state.m_exciter.m_q = v45;
        state.m_exciter.m_reducer.m_freq = v46;
        const Vector v47 = Vector::IfLess(input.m_lowPassCutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), input.m_lowPassCutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v48 = Math4096::TanPi(v47);
        const Vector v54 = (v48 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb504f3p-23f : 0x16a09e667f3bcdp-52)));
        const Vector v55 = Vector::FusedMultiplyAdd(v48, v54, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v56 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v55);
        const Vector v58 = (v48 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb504f3p-23f : 0x16a09e667f3bcdp-52)));
        const Vector v59 = Vector::FusedMultiplyAdd(v48, v58, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v60 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v59);
        const Vector v61 = (v48 * v60);
        const Vector v62 = (v48 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb504f3p-23f : 0x16a09e667f3bcdp-52)));
        const Vector v63 = Vector::FusedMultiplyAdd(v48, v62, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v64 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v63);
        const Vector v65 = (v48 * v64);
        const Vector v66 = (v48 * v65);
        const Vector v75 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb504f3p-23f : 0x16a09e667f3bcdp-52));
        const Vector v76 = input.m_gain;
        state.m_outputFilter.m_core.m_k = v75;
        state.m_outputFilter.m_core.m_a1 = v56;
        state.m_outputFilter.m_core.m_a2 = v61;
        state.m_outputFilter.m_core.m_a3 = v66;
        state.m_outputFilter.m_gain = v76;
        const WideVector v77 = (WideVector::Splat(0x19000000000000p-46) - WideVector::Splat(1.0));
        const Vector v78 = v77.template Convert<Number>();
        const MultiChannelNumber<std::uint32_t, Size> v79 = v78.template Convert<std::uint32_t>();
        const WideVector v80 = (-WideVector::Splat(1.0));
        const double v81 = (-1.0);
        const WideVector v82 = WideVector::Splat(0.0);
        const WideVector v83 = WideVector::Splat(0.0);
        const WideVector v84 = WideVector::Splat(0.0);
        const WideVector v85 = WideVector::Splat(0.0);
        const WideVector v86 = WideVector::Splat(0.0);
        const WideVector v87 = WideVector::Splat(0.0);
        const WideVector v88 = WideVector::Splat(0x19000000000000p-46);
        const WideVector v89 = WideVector::Splat(0.0);
        const WideVector v90 = WideVector::Splat(1.0);
        const WideVector v91 = WideVector::Splat(0x1ccccccccccccdp-53);
        const WideVector v92 = WideVector::Splat(0.0);
        const WideVector v93 = WideVector::Splat(0x147ae147ae147bp-59);
        const WideVector v94 = WideVector::Splat(0x16a09e667f3bcdp-52);
        const WideVector v95 = WideVector::Splat(1.0);
        const WideVector v96 = WideVector::Splat(1.0);
        const WideVector v97 = WideVector::Splat(0.0);
        const WideVector v98 = WideVector::Splat(1.0);
        const WideVector v99 = WideVector::Splat(0.0);
        const WideVector v100 = WideVector::Splat(0.0);
        const WideVector v101 = WideVector::Splat(0.0);
        const WideVector v102 = WideVector::Splat(0x19000000000000p-46);
        const WideVector v103 = WideVector::Splat(0.0);
        const WideVector v104 = WideVector::Splat(1.0);
        const WideVector v105 = WideVector::Splat(0x1ccccccccccccdp-53);
        const WideVector v106 = WideVector::Splat(0.0);
        const WideVector v107 = WideVector::Splat(0x147ae147ae147bp-59);
        const WideVector v108 = WideVector::Splat(0x16a09e667f3bcdp-52);
        const WideVector v109 = WideVector::Splat(1.0);
        const WideVector v110 = WideVector::Splat(1.0);
        const WideVector v111 = WideVector::Splat(0.0);
        const WideVector v112 = WideVector::Splat(1.0);
        const WideVector v113 = WideVector::Splat(0.0);
        const WideVector v114 = WideVector::Splat(0.0);
        const WideVector v115 = WideVector::Splat(0.0);
        const double v116 = 0.0;
        const double v117 = 1.0;
        const bool v118 = false;
        const bool v119 = false;
        const bool v120 = false;
        state.m_comb.m_controller.m_requested.m_frequency = v80;
        state.m_comb.m_controller.m_requested.m_feedbackSign = v82;
        state.m_comb.m_controller.m_requested.m_log2DecaySeconds = v83;
        state.m_comb.m_controller.m_requested.m_dampOctaves = v84;
        state.m_comb.m_controller.m_requested.m_sampleRate = v81;
        state.m_comb.m_controller.m_accepted.m_frequency = v80;
        state.m_comb.m_controller.m_accepted.m_feedbackSign = v85;
        state.m_comb.m_controller.m_accepted.m_log2DecaySeconds = v86;
        state.m_comb.m_controller.m_accepted.m_dampOctaves = v87;
        state.m_comb.m_controller.m_accepted.m_sampleRate = v81;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delay = v88;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_a = v89;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_b = v90;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_r = v91;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain = v92;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_g = v93;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_k = v94;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_h = v95;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_gain = v96;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_sign = v97;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass = v98;
        state.m_comb.m_controller.m_first.m_core.m_memory.m_allpass = v99;
        state.m_comb.m_controller.m_first.m_core.m_memory.m_ic1 = v100;
        state.m_comb.m_controller.m_first.m_core.m_memory.m_ic2 = v101;
        state.m_comb.m_controller.m_first.m_ages = v79;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delay = v102;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_a = v103;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_b = v104;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_r = v105;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain = v106;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_g = v107;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_k = v108;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_h = v109;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_gain = v110;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_sign = v111;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass = v112;
        state.m_comb.m_controller.m_second.m_core.m_memory.m_allpass = v113;
        state.m_comb.m_controller.m_second.m_core.m_memory.m_ic1 = v114;
        state.m_comb.m_controller.m_second.m_core.m_memory.m_ic2 = v115;
        state.m_comb.m_controller.m_second.m_ages = v79;
        state.m_comb.m_controller.m_mix = v116;
        state.m_comb.m_controller.m_increment = v117;
        state.m_comb.m_controller.m_initialized = v118;
        state.m_comb.m_controller.m_pending = v119;
        state.m_comb.m_controller.m_active = v120;
    }

};
