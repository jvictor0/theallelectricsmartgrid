#pragma once

// Generated from SmartGridOne.PhysicalModeling.initMono. Do not edit.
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
#include "AHDVoiceInit.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct PhysicalModelingMonoInit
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
        const Vector v0 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v1 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62));
        const Vector v2 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v3 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v4 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v5 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62));
        state.m_mapping.m_cutoff.m_previous = v0;
        state.m_mapping.m_cutoff.m_mapped = v1;
        state.m_mapping.m_resonance.m_previous = v2;
        state.m_mapping.m_resonance.m_mapped = v3;
        state.m_mapping.m_rate.m_previous = v4;
        state.m_mapping.m_rate.m_mapped = v5;
        const Vector v6 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-23f : 0x199999a0000000p-52));
        const Vector v7 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xe9c116p-20f : 0x1d3822c0000000p-49));
        const Vector v8 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-23f : 0x199999a0000000p-52));
        const Vector v9 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc49a78p-20f : 0x18934f00000000p-49));
        const Vector v10 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9e88c7p-20f : 0x13d118e0000000p-49));
        const Vector v11 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf00000p-14f : 0x1e000000000000p-43));
        const Vector v12 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v13 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-23f : 0x199999a0000000p-52));
        const Vector v14 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v15 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v16 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v17 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-23f : 0x199999a0000000p-52));
        state.m_processor.m_excitation.m_mapping.m_ranges.m_attackMin = v6;
        state.m_processor.m_excitation.m_mapping.m_ranges.m_attackLogRatio = v7;
        state.m_processor.m_excitation.m_mapping.m_ranges.m_decayMin = v8;
        state.m_processor.m_excitation.m_mapping.m_ranges.m_decayLogRatio = v9;
        state.m_processor.m_excitation.m_mapping.m_ranges.m_holdLogBase = v10;
        state.m_processor.m_excitation.m_mapping.m_ranges.m_holdDenominator = v11;
        state.m_processor.m_excitation.m_mapping.m_attack.m_previous = v12;
        state.m_processor.m_excitation.m_mapping.m_attack.m_mapped = v13;
        state.m_processor.m_excitation.m_mapping.m_hold.m_previous = v14;
        state.m_processor.m_excitation.m_mapping.m_hold.m_mapped = v15;
        state.m_processor.m_excitation.m_mapping.m_decay.m_previous = v16;
        state.m_processor.m_excitation.m_mapping.m_decay.m_mapped = v17;
        AHDVoiceInit::Process(state.m_processor.m_excitation.m_core);
        const WideVector v18 = WideVector::Splat(0.0);
        state.m_processor.m_model.m_resonance.m_phase = v18;
        const MultiChannelNumber<std::uint32_t, Size> v19 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(1));
        const MultiChannelNumber<std::uint32_t, Size> v20 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(input.m_seed));
        const MultiChannelNumber<std::uint32_t, Size> v21 = MultiChannelNumber<std::uint32_t, Size>::LaneIndices();
        const MultiChannelNumber<std::uint32_t, Size> v22 = (v20 + v21);
        const MultiChannelNumber<std::uint32_t, Size> v23 = (v22 + v19);
        const MultiChannelNumber<std::uint32_t, Size> v24 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(2654435761));
        const MultiChannelNumber<std::uint32_t, Size> v25 = (v23 * v24);
        const MultiChannelNumber<std::uint32_t, Size> v26 = MultiChannelNumber<std::uint32_t, Size>::IfLess(v25, v19, v19, v25);
        state.m_processor.m_model.m_core.m_exciter.m_noise.m_bits = v26;
        const Vector v27 = Math4096::TanPi(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-27f : 0x1999999999999ap-56)));
        const Vector v33 = (v27 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v34 = Vector::FusedMultiplyAdd(v27, v33, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v35 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v34);
        const Vector v37 = (v27 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v38 = Vector::FusedMultiplyAdd(v27, v37, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v39 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v38);
        const Vector v40 = (v27 * v39);
        const Vector v41 = (v27 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v42 = Vector::FusedMultiplyAdd(v27, v41, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v43 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v42);
        const Vector v44 = (v27 * v43);
        const Vector v45 = (v27 * v44);
        const Vector v58 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v59 = Math4096::Cos2pi(v58);
        const Vector v60 = Math4096::Sin2pi(v58);
        const Vector v61 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51));
        const Vector v62 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
        const Vector v63 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v64 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
        const Vector v65 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_k = v61;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a1 = v35;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a2 = v40;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a3 = v45;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_cosine = v59;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_sine = v60;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_blend = v62;
        state.m_processor.m_model.m_core.m_exciter.m_q.m_previous = v63;
        state.m_processor.m_model.m_core.m_exciter.m_q.m_mapped = v64;
        state.m_processor.m_model.m_core.m_exciter.m_reducer.m_freq = v65;
        const Vector v66 = Vector::IfLess(input.m_lowPassCutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), input.m_lowPassCutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v67 = Math4096::TanPi(v66);
        const Vector v73 = (v67 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb504f3p-23f : 0x16a09e667f3bcdp-52)));
        const Vector v74 = Vector::FusedMultiplyAdd(v67, v73, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v75 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v74);
        const Vector v77 = (v67 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb504f3p-23f : 0x16a09e667f3bcdp-52)));
        const Vector v78 = Vector::FusedMultiplyAdd(v67, v77, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v79 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v78);
        const Vector v80 = (v67 * v79);
        const Vector v81 = (v67 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb504f3p-23f : 0x16a09e667f3bcdp-52)));
        const Vector v82 = Vector::FusedMultiplyAdd(v67, v81, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v83 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v82);
        const Vector v84 = (v67 * v83);
        const Vector v85 = (v67 * v84);
        const Vector v94 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb504f3p-23f : 0x16a09e667f3bcdp-52));
        const Vector v95 = input.m_gain;
        state.m_processor.m_model.m_core.m_outputFilter.m_core.m_k = v94;
        state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a1 = v75;
        state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a2 = v80;
        state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a3 = v85;
        state.m_processor.m_model.m_core.m_outputFilter.m_gain = v95;
        const WideVector v96 = (WideVector::Splat(0x19000000000000p-46) - WideVector::Splat(1.0));
        const Vector v97 = v96.template Convert<Number>();
        const MultiChannelNumber<std::uint32_t, Size> v98 = v97.template Convert<std::uint32_t>();
        const WideVector v99 = (-WideVector::Splat(1.0));
        const double v100 = (-1.0);
        const WideVector v101 = WideVector::Splat(0.0);
        const WideVector v102 = WideVector::Splat(0.0);
        const WideVector v103 = WideVector::Splat(0.0);
        const WideVector v104 = WideVector::Splat(0.0);
        const WideVector v105 = WideVector::Splat(0.0);
        const WideVector v106 = WideVector::Splat(0.0);
        const WideVector v107 = WideVector::Splat(0x19000000000000p-46);
        const WideVector v108 = WideVector::Splat(0.0);
        const WideVector v109 = WideVector::Splat(1.0);
        const WideVector v110 = WideVector::Splat(0x1ccccccccccccdp-53);
        const WideVector v111 = WideVector::Splat(0.0);
        const WideVector v112 = WideVector::Splat(0x147ae147ae147bp-59);
        const WideVector v113 = WideVector::Splat(0x16a09e667f3bcdp-52);
        const WideVector v114 = WideVector::Splat(1.0);
        const WideVector v115 = WideVector::Splat(1.0);
        const WideVector v116 = WideVector::Splat(0.0);
        const WideVector v117 = WideVector::Splat(1.0);
        const WideVector v118 = WideVector::Splat(0.0);
        const WideVector v119 = WideVector::Splat(0.0);
        const WideVector v120 = WideVector::Splat(0.0);
        const WideVector v121 = WideVector::Splat(0x19000000000000p-46);
        const WideVector v122 = WideVector::Splat(0.0);
        const WideVector v123 = WideVector::Splat(1.0);
        const WideVector v124 = WideVector::Splat(0x1ccccccccccccdp-53);
        const WideVector v125 = WideVector::Splat(0.0);
        const WideVector v126 = WideVector::Splat(0x147ae147ae147bp-59);
        const WideVector v127 = WideVector::Splat(0x16a09e667f3bcdp-52);
        const WideVector v128 = WideVector::Splat(1.0);
        const WideVector v129 = WideVector::Splat(1.0);
        const WideVector v130 = WideVector::Splat(0.0);
        const WideVector v131 = WideVector::Splat(1.0);
        const WideVector v132 = WideVector::Splat(0.0);
        const WideVector v133 = WideVector::Splat(0.0);
        const WideVector v134 = WideVector::Splat(0.0);
        const double v135 = 0.0;
        const double v136 = 1.0;
        const bool v137 = false;
        const bool v138 = false;
        const bool v139 = false;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_requested.m_frequency = v99;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_requested.m_feedbackSign = v101;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_requested.m_log2DecaySeconds = v102;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_requested.m_dampOctaves = v103;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_requested.m_sampleRate = v100;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_frequency = v99;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_feedbackSign = v104;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_log2DecaySeconds = v105;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_dampOctaves = v106;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_sampleRate = v100;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_delay = v107;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_a = v108;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_b = v109;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_r = v110;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain = v111;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_g = v112;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_k = v113;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_h = v114;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_gain = v115;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_sign = v116;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass = v117;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_allpass = v118;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic1 = v119;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic2 = v120;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_ages = v98;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_delay = v121;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_a = v122;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_b = v123;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_r = v124;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain = v125;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_g = v126;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_k = v127;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_h = v128;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_gain = v129;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_sign = v130;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass = v131;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_allpass = v132;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic1 = v133;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic2 = v134;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_ages = v98;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_mix = v135;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_increment = v136;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_initialized = v137;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_pending = v138;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_active = v139;
    }

};
