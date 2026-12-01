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
        const Vector v10 = (v8 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v11 = Vector::FusedMultiplyAdd(v8, v10, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v12 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v11);
        const Vector v13 = (v8 * v12);
        const Vector v14 = (v8 * v13);
        const Vector v19 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v20 = Math4096::Cos2pi(v19);
        const Vector v21 = Math4096::Sin2pi(v19);
        const Vector v22 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v20);
        const Vector v23 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v20, v21);
        const Vector v24 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v21, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v25 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51));
        const Vector v26 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
        const Vector v27 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51));
        const Vector v28 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v29 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
        const Vector v30 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_exciter.m_svf.m_svf.m_k = v25;
        state.m_exciter.m_svf.m_svf.m_a1 = v12;
        state.m_exciter.m_svf.m_svf.m_a2 = v13;
        state.m_exciter.m_svf.m_svf.m_a3 = v14;
        state.m_exciter.m_svf.m_cosine = v20;
        state.m_exciter.m_svf.m_sine = v21;
        state.m_exciter.m_svf.m_blend = v26;
        state.m_exciter.m_svfSnapshot.m_svf.m_g = v8;
        state.m_exciter.m_svfSnapshot.m_svf.m_k = v27;
        state.m_exciter.m_svfSnapshot.m_low = v22;
        state.m_exciter.m_svfSnapshot.m_band = v23;
        state.m_exciter.m_svfSnapshot.m_high = v24;
        state.m_exciter.m_resonance = v28;
        state.m_exciter.m_q = v29;
        state.m_exciter.m_rate = v30;
        const Vector v31 = Vector::IfLess(input.m_lowPassCutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), input.m_lowPassCutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v32 = Math4096::TanPi(v31);
        const Vector v34 = (v32 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb504f3p-23f : 0x16a09e667f3bcdp-52)));
        const Vector v35 = Vector::FusedMultiplyAdd(v32, v34, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v36 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v35);
        const Vector v37 = (v32 * v36);
        const Vector v38 = (v32 * v37);
        const Vector v39 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb504f3p-23f : 0x16a09e667f3bcdp-52));
        const Vector v40 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb504f3p-23f : 0x16a09e667f3bcdp-52));
        const Vector v41 = input.m_gain;
        state.m_outputFilter.m_core.m_k = v39;
        state.m_outputFilter.m_core.m_a1 = v36;
        state.m_outputFilter.m_core.m_a2 = v37;
        state.m_outputFilter.m_core.m_a3 = v38;
        state.m_outputFilter.m_coefficients.m_g = v32;
        state.m_outputFilter.m_coefficients.m_k = v40;
        state.m_outputFilter.m_gain = v41;
        const WideVector v42 = (WideVector::Splat(0x19000000000000p-46) - WideVector::Splat(1.0));
        const Vector v43 = v42.template Convert<Number>();
        const MultiChannelNumber<std::uint32_t, Size> v44 = v43.template Convert<std::uint32_t>();
        const WideVector v45 = (-WideVector::Splat(1.0));
        const double v46 = (-1.0);
        const WideVector v47 = WideVector::Splat(0.0);
        const WideVector v48 = WideVector::Splat(0.0);
        const WideVector v49 = WideVector::Splat(0.0);
        const WideVector v50 = WideVector::Splat(0.0);
        const WideVector v51 = WideVector::Splat(0.0);
        const WideVector v52 = WideVector::Splat(0.0);
        const WideVector v53 = WideVector::Splat(0x19000000000000p-46);
        const WideVector v54 = WideVector::Splat(0.0);
        const WideVector v55 = WideVector::Splat(1.0);
        const WideVector v56 = WideVector::Splat(0x1ccccccccccccdp-53);
        const WideVector v57 = WideVector::Splat(0.0);
        const WideVector v58 = WideVector::Splat(0x147ae147ae147bp-59);
        const WideVector v59 = WideVector::Splat(0x16a09e667f3bcdp-52);
        const WideVector v60 = WideVector::Splat(1.0);
        const WideVector v61 = WideVector::Splat(1.0);
        const WideVector v62 = WideVector::Splat(0.0);
        const WideVector v63 = WideVector::Splat(1.0);
        const WideVector v64 = WideVector::Splat(0.0);
        const WideVector v65 = WideVector::Splat(0.0);
        const WideVector v66 = WideVector::Splat(0.0);
        const WideVector v67 = WideVector::Splat(0x19000000000000p-46);
        const WideVector v68 = WideVector::Splat(0.0);
        const WideVector v69 = WideVector::Splat(1.0);
        const WideVector v70 = WideVector::Splat(0x1ccccccccccccdp-53);
        const WideVector v71 = WideVector::Splat(0.0);
        const WideVector v72 = WideVector::Splat(0x147ae147ae147bp-59);
        const WideVector v73 = WideVector::Splat(0x16a09e667f3bcdp-52);
        const WideVector v74 = WideVector::Splat(1.0);
        const WideVector v75 = WideVector::Splat(1.0);
        const WideVector v76 = WideVector::Splat(0.0);
        const WideVector v77 = WideVector::Splat(1.0);
        const WideVector v78 = WideVector::Splat(0.0);
        const WideVector v79 = WideVector::Splat(0.0);
        const WideVector v80 = WideVector::Splat(0.0);
        const double v81 = 0.0;
        const double v82 = 1.0;
        const bool v83 = false;
        const bool v84 = false;
        const bool v85 = false;
        state.m_comb.m_controller.m_requested.m_frequency = v45;
        state.m_comb.m_controller.m_requested.m_feedbackSign = v47;
        state.m_comb.m_controller.m_requested.m_log2DecaySeconds = v48;
        state.m_comb.m_controller.m_requested.m_dampOctaves = v49;
        state.m_comb.m_controller.m_requested.m_sampleRate = v46;
        state.m_comb.m_controller.m_accepted.m_frequency = v45;
        state.m_comb.m_controller.m_accepted.m_feedbackSign = v50;
        state.m_comb.m_controller.m_accepted.m_log2DecaySeconds = v51;
        state.m_comb.m_controller.m_accepted.m_dampOctaves = v52;
        state.m_comb.m_controller.m_accepted.m_sampleRate = v46;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delay = v53;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_a = v54;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_b = v55;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_r = v56;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain = v57;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_g = v58;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_k = v59;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_h = v60;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_gain = v61;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_sign = v62;
        state.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass = v63;
        state.m_comb.m_controller.m_first.m_core.m_memory.m_allpass = v64;
        state.m_comb.m_controller.m_first.m_core.m_memory.m_ic1 = v65;
        state.m_comb.m_controller.m_first.m_core.m_memory.m_ic2 = v66;
        state.m_comb.m_controller.m_first.m_ages = v44;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delay = v67;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_a = v68;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_b = v69;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_r = v70;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain = v71;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_g = v72;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_k = v73;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_h = v74;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_gain = v75;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_sign = v76;
        state.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass = v77;
        state.m_comb.m_controller.m_second.m_core.m_memory.m_allpass = v78;
        state.m_comb.m_controller.m_second.m_core.m_memory.m_ic1 = v79;
        state.m_comb.m_controller.m_second.m_core.m_memory.m_ic2 = v80;
        state.m_comb.m_controller.m_second.m_ages = v44;
        state.m_comb.m_controller.m_mix = v81;
        state.m_comb.m_controller.m_increment = v82;
        state.m_comb.m_controller.m_initialized = v83;
        state.m_comb.m_controller.m_pending = v84;
        state.m_comb.m_controller.m_active = v85;
    }

};
