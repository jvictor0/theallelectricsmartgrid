#pragma once

// Generated from DSP.VoiceShape.svf. Do not edit.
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
struct VoiceShapeSVF
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        struct
        {
            Vector m_k;
            Vector m_a1;
            Vector m_a2;
            Vector m_a3;
            Vector m_ic1;
            Vector m_ic2;
        } m_lowPass;

        struct
        {
            Vector m_k;
            Vector m_a1;
            Vector m_a2;
            Vector m_a3;
            Vector m_ic1;
            Vector m_ic2;
        } m_highPass;

        struct
        {
            Vector m_phase;
            Vector m_output;
            Vector m_freq;
        } m_reducer;

        struct
        {
            Vector m_gain;
            Vector m_tanhGain;
        } m_saturation;

    };

    struct Input
    {
        struct
        {
            struct
            {
                Vector m_cutoff;
                Vector m_q;
            } m_lowPass;

            struct
            {
                Vector m_cutoff;
                Vector m_q;
            } m_highPass;

            Vector m_rate;
            Vector m_gain;
        } m_controls;

        Vector m_sample;
    };

    template<typename State, typename InputView>
    static Vector Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const Vector v0 = Math4096::TanPi(input.m_controls.m_lowPass.m_cutoff);
        const Vector v1 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / input.m_controls.m_lowPass.m_q);
        const Vector v6 = (v0 + v1);
        const Vector v7 = Vector::FusedMultiplyAdd(v0, v6, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v8 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v7);
        const Vector v10 = (v0 + v1);
        const Vector v11 = Vector::FusedMultiplyAdd(v0, v10, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v12 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v11);
        const Vector v13 = (v0 * v12);
        const Vector v14 = (v0 + v1);
        const Vector v15 = Vector::FusedMultiplyAdd(v0, v14, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v16 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v15);
        const Vector v17 = (v0 * v16);
        const Vector v18 = (v0 * v17);
        state.m_lowPass.m_k = v1;
        state.m_lowPass.m_a1 = v8;
        state.m_lowPass.m_a2 = v13;
        state.m_lowPass.m_a3 = v18;
        const Vector v27 = Math4096::TanPi(input.m_controls.m_highPass.m_cutoff);
        const Vector v28 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / input.m_controls.m_highPass.m_q);
        const Vector v33 = (v27 + v28);
        const Vector v34 = Vector::FusedMultiplyAdd(v27, v33, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v35 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v34);
        const Vector v37 = (v27 + v28);
        const Vector v38 = Vector::FusedMultiplyAdd(v27, v37, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v39 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v38);
        const Vector v40 = (v27 * v39);
        const Vector v41 = (v27 + v28);
        const Vector v42 = Vector::FusedMultiplyAdd(v27, v41, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v43 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v42);
        const Vector v44 = (v27 * v43);
        const Vector v45 = (v27 * v44);
        state.m_highPass.m_k = v28;
        state.m_highPass.m_a1 = v35;
        state.m_highPass.m_a2 = v40;
        state.m_highPass.m_a3 = v45;
        const Vector v54 = state.m_saturation.m_gain;
        const bool v56 = (input.m_controls.m_gain != v54);
        const bool v57 = (v56 == true);
        if (v57)
        {
            const Vector v58 = (input.m_controls.m_gain * input.m_controls.m_gain);
            const Vector v59 = (input.m_controls.m_gain * (v58 + Vector::Splat(27)));
            const Vector v60 = Vector::FusedMultiplyAdd(input.m_controls.m_gain * Vector::Splat(9), input.m_controls.m_gain, Vector::Splat(27));
            const Vector v61 = (v59 / v60);
            const Vector v62 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v61));
            const Vector v63 = input.m_controls.m_gain;
            state.m_saturation.m_gain = v63;
            state.m_saturation.m_tanhGain = v62;
        }
        else
        {
        }

        const Vector v64 = input.m_controls.m_rate;
        state.m_reducer.m_freq = v64;
        const Vector v65 = state.m_saturation.m_gain;
        const Vector v66 = state.m_saturation.m_tanhGain;
        const Vector v67 = (input.m_sample * v65);
        const Vector v68 = (v67 * v67);
        const Vector v69 = (v67 * (v68 + Vector::Splat(27)));
        const Vector v70 = Vector::FusedMultiplyAdd(v67 * Vector::Splat(9), v67, Vector::Splat(27));
        const Vector v71 = (v69 / v70);
        const Vector v72 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v71));
        const Vector v73 = (v72 / v66);
        const Vector v74 = (v73 - state.m_lowPass.m_ic2);
        const Vector v75 = (state.m_lowPass.m_a1 * state.m_lowPass.m_ic1);
        const Vector v76 = Vector::FusedMultiplyAdd(state.m_lowPass.m_a2, v74, v75);
        const Vector v77 = Vector::FusedMultiplyAdd(state.m_lowPass.m_a2, state.m_lowPass.m_ic1, state.m_lowPass.m_ic2);
        const Vector v78 = Vector::FusedMultiplyAdd(state.m_lowPass.m_a3, v74, v77);
        const Vector v82 = (-state.m_lowPass.m_ic1);
        const Vector v83 = Vector::FusedMultiplyAdd(v76, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v82);
        const Vector v84 = (-state.m_lowPass.m_ic2);
        const Vector v85 = Vector::FusedMultiplyAdd(v78, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v84);
        state.m_lowPass.m_ic1 = v83;
        state.m_lowPass.m_ic2 = v85;
        const Vector v90 = Vector::IfLess(state.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v91 = (state.m_reducer.m_phase + v90);
        const Vector v92 = (v78 * v65);
        const Vector v93 = (v92 * v92);
        const Vector v94 = (v92 * (v93 + Vector::Splat(27)));
        const Vector v95 = Vector::FusedMultiplyAdd(v92 * Vector::Splat(9), v92, Vector::Splat(27));
        const Vector v96 = (v94 / v95);
        const Vector v97 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v96));
        const Vector v98 = (v97 / v66);
        const Vector v99 = Vector::IfLess(v91, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_reducer.m_output, v98);
        const Vector v100 = v91.Floor();
        const Vector v101 = (v91 - v100);
        const Vector v102 = Vector::IfLess(v91, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v91, v101);
        const Vector v103 = (v78 * v65);
        const Vector v104 = (v103 * v103);
        const Vector v105 = (v103 * (v104 + Vector::Splat(27)));
        const Vector v106 = Vector::FusedMultiplyAdd(v103 * Vector::Splat(9), v103, Vector::Splat(27));
        const Vector v107 = (v105 / v106);
        const Vector v108 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v107));
        const Vector v109 = (v108 / v66);
        const Vector v110 = Vector::IfLess(state.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v99, v109);
        state.m_reducer.m_phase = v102;
        state.m_reducer.m_output = v99;
        const Vector v111 = (v110 - state.m_highPass.m_ic2);
        const Vector v112 = (state.m_highPass.m_a1 * state.m_highPass.m_ic1);
        const Vector v113 = Vector::FusedMultiplyAdd(state.m_highPass.m_a2, v111, v112);
        const Vector v114 = Vector::FusedMultiplyAdd(state.m_highPass.m_a2, state.m_highPass.m_ic1, state.m_highPass.m_ic2);
        const Vector v115 = Vector::FusedMultiplyAdd(state.m_highPass.m_a3, v111, v114);
        const Vector v116 = (-state.m_highPass.m_k);
        const Vector v117 = Vector::FusedMultiplyAdd(v116, v113, v110);
        const Vector v118 = (v117 - v115);
        const Vector v119 = (-state.m_highPass.m_ic1);
        const Vector v120 = Vector::FusedMultiplyAdd(v113, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v119);
        const Vector v121 = (-state.m_highPass.m_ic2);
        const Vector v122 = Vector::FusedMultiplyAdd(v115, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v121);
        state.m_highPass.m_ic1 = v120;
        state.m_highPass.m_ic2 = v122;
        const Vector v127 = (v118 * v65);
        const Vector v128 = (v127 * v127);
        const Vector v129 = (v127 * (v128 + Vector::Splat(27)));
        const Vector v130 = Vector::FusedMultiplyAdd(v127 * Vector::Splat(9), v127, Vector::Splat(27));
        const Vector v131 = (v129 / v130);
        const Vector v132 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v131));
        const Vector v133 = (v132 / v66);
        return v133;
    }

};
