#pragma once

// Generated from SmartGridOne.PhysicalModeling.init. Do not edit.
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
struct PhysicalModelingModuleInit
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
        struct loop_v18_Type
        {
        };

        [[maybe_unused]] loop_v18_Type loop_v18;
        for (std::size_t v19 = 0; v19 < 3; ++v19)
        {
            const size_t v20 = 0;
            const bool v21 = false;
            const bool v22 = false;
            const bool v23 = false;
            const bool v24 = false;
            const bool v25 = false;
            const float v26 = 1.0f;
            state.m_processor.m_excitation.m_core.m_localVoices[v19].m_observation.m_stage = v20;
            state.m_processor.m_excitation.m_core.m_localVoices[v19].m_observation.m_changed = v21;
            state.m_processor.m_excitation.m_core.m_localVoices[v19].m_observation.m_triggered = v22;
            state.m_processor.m_excitation.m_core.m_localVoices[v19].m_observation.m_voiceCellCrossed = v23;
            state.m_processor.m_excitation.m_core.m_localVoices[v19].m_observation.m_endBeforeTrigger = v24;
            state.m_processor.m_excitation.m_core.m_localVoices[v19].m_observation.m_endAfterCrossing = v25;
            state.m_processor.m_excitation.m_core.m_localVoices[v19].m_observation.m_amplitude = v26;
            const double v27 = 1.0;
            state.m_processor.m_excitation.m_core.m_historyVoices[v19].m_voice.m_core.m_holdFactor = v27;
        }

        const WideVector v28 = WideVector::Splat(0.0);
        state.m_processor.m_model.m_resonance.m_phase = v28;
        const MultiChannelNumber<std::uint32_t, Size> v29 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(1));
        const MultiChannelNumber<std::uint32_t, Size> v30 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(input.m_seed));
        const MultiChannelNumber<std::uint32_t, Size> v31 = MultiChannelNumber<std::uint32_t, Size>::LaneIndices();
        const MultiChannelNumber<std::uint32_t, Size> v32 = (v30 + v31);
        const MultiChannelNumber<std::uint32_t, Size> v33 = (v32 + v29);
        const MultiChannelNumber<std::uint32_t, Size> v34 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(2654435761));
        const MultiChannelNumber<std::uint32_t, Size> v35 = (v33 * v34);
        const MultiChannelNumber<std::uint32_t, Size> v36 = MultiChannelNumber<std::uint32_t, Size>::IfLess(v35, v29, v29, v35);
        state.m_processor.m_model.m_core.m_exciter.m_noise.m_bits = v36;
        const Vector v37 = Math4096::TanPi(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-27f : 0x1999999999999ap-56)));
        const Vector v43 = (v37 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v44 = Vector::FusedMultiplyAdd(v37, v43, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v45 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v44);
        const Vector v47 = (v37 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v48 = Vector::FusedMultiplyAdd(v37, v47, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v49 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v48);
        const Vector v50 = (v37 * v49);
        const Vector v51 = (v37 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v52 = Vector::FusedMultiplyAdd(v37, v51, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v53 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v52);
        const Vector v54 = (v37 * v53);
        const Vector v55 = (v37 * v54);
        const Vector v68 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v69 = Math4096::Cos2pi(v68);
        const Vector v70 = Math4096::Sin2pi(v68);
        const Vector v71 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51));
        const Vector v72 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
        const Vector v73 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v74 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
        const Vector v75 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_k = v71;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a1 = v45;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a2 = v50;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a3 = v55;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_cosine = v69;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_sine = v70;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_blend = v72;
        state.m_processor.m_model.m_core.m_exciter.m_q.m_previous = v73;
        state.m_processor.m_model.m_core.m_exciter.m_q.m_mapped = v74;
        state.m_processor.m_model.m_core.m_exciter.m_reducer.m_freq = v75;
        const Vector v76 = Vector::IfLess(input.m_lowPassCutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), input.m_lowPassCutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v77 = Math4096::TanPi(v76);
        const Vector v83 = (v77 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb504f3p-23f : 0x16a09e667f3bcdp-52)));
        const Vector v84 = Vector::FusedMultiplyAdd(v77, v83, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v85 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v84);
        const Vector v87 = (v77 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb504f3p-23f : 0x16a09e667f3bcdp-52)));
        const Vector v88 = Vector::FusedMultiplyAdd(v77, v87, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v89 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v88);
        const Vector v90 = (v77 * v89);
        const Vector v91 = (v77 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb504f3p-23f : 0x16a09e667f3bcdp-52)));
        const Vector v92 = Vector::FusedMultiplyAdd(v77, v91, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v93 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v92);
        const Vector v94 = (v77 * v93);
        const Vector v95 = (v77 * v94);
        const Vector v104 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb504f3p-23f : 0x16a09e667f3bcdp-52));
        const Vector v105 = input.m_gain;
        state.m_processor.m_model.m_core.m_outputFilter.m_core.m_k = v104;
        state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a1 = v85;
        state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a2 = v90;
        state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a3 = v95;
        state.m_processor.m_model.m_core.m_outputFilter.m_gain = v105;
        const WideVector v106 = (WideVector::Splat(0x19000000000000p-46) - WideVector::Splat(1.0));
        const Vector v107 = v106.template Convert<Number>();
        const MultiChannelNumber<std::uint32_t, Size> v108 = v107.template Convert<std::uint32_t>();
        const WideVector v109 = (-WideVector::Splat(1.0));
        const double v110 = (-1.0);
        const WideVector v111 = WideVector::Splat(0.0);
        const WideVector v112 = WideVector::Splat(0.0);
        const WideVector v113 = WideVector::Splat(0.0);
        const WideVector v114 = WideVector::Splat(0.0);
        const WideVector v115 = WideVector::Splat(0.0);
        const WideVector v116 = WideVector::Splat(0.0);
        const WideVector v117 = WideVector::Splat(0x19000000000000p-46);
        const WideVector v118 = WideVector::Splat(0.0);
        const WideVector v119 = WideVector::Splat(1.0);
        const WideVector v120 = WideVector::Splat(0x1ccccccccccccdp-53);
        const WideVector v121 = WideVector::Splat(0.0);
        const WideVector v122 = WideVector::Splat(0x147ae147ae147bp-59);
        const WideVector v123 = WideVector::Splat(0x16a09e667f3bcdp-52);
        const WideVector v124 = WideVector::Splat(1.0);
        const WideVector v125 = WideVector::Splat(1.0);
        const WideVector v126 = WideVector::Splat(0.0);
        const WideVector v127 = WideVector::Splat(1.0);
        const WideVector v128 = WideVector::Splat(0.0);
        const WideVector v129 = WideVector::Splat(0.0);
        const WideVector v130 = WideVector::Splat(0.0);
        const WideVector v131 = WideVector::Splat(0x19000000000000p-46);
        const WideVector v132 = WideVector::Splat(0.0);
        const WideVector v133 = WideVector::Splat(1.0);
        const WideVector v134 = WideVector::Splat(0x1ccccccccccccdp-53);
        const WideVector v135 = WideVector::Splat(0.0);
        const WideVector v136 = WideVector::Splat(0x147ae147ae147bp-59);
        const WideVector v137 = WideVector::Splat(0x16a09e667f3bcdp-52);
        const WideVector v138 = WideVector::Splat(1.0);
        const WideVector v139 = WideVector::Splat(1.0);
        const WideVector v140 = WideVector::Splat(0.0);
        const WideVector v141 = WideVector::Splat(1.0);
        const WideVector v142 = WideVector::Splat(0.0);
        const WideVector v143 = WideVector::Splat(0.0);
        const WideVector v144 = WideVector::Splat(0.0);
        const double v145 = 0.0;
        const double v146 = 1.0;
        const bool v147 = false;
        const bool v148 = false;
        const bool v149 = false;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_requested.m_frequency = v109;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_requested.m_feedbackSign = v111;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_requested.m_log2DecaySeconds = v112;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_requested.m_dampOctaves = v113;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_requested.m_sampleRate = v110;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_frequency = v109;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_feedbackSign = v114;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_log2DecaySeconds = v115;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_dampOctaves = v116;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_sampleRate = v110;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_delay = v117;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_a = v118;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_b = v119;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_r = v120;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain = v121;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_g = v122;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_k = v123;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_h = v124;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_gain = v125;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_sign = v126;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass = v127;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_allpass = v128;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic1 = v129;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic2 = v130;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_ages = v108;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_delay = v131;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_a = v132;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_b = v133;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_r = v134;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain = v135;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_g = v136;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_k = v137;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_h = v138;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_gain = v139;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_sign = v140;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass = v141;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_allpass = v142;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic1 = v143;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic2 = v144;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_ages = v108;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_mix = v145;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_increment = v146;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_initialized = v147;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_pending = v148;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_active = v149;
    }

};
