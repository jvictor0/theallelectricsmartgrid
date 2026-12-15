#pragma once

// Generated from SmartGridOne.Shape.svfPrepared. Do not edit.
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
struct SVFShapePrepared
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        Vector m_sample;
        struct
        {
            struct
            {
                Vector m_baseFreq;
                Vector m_trackingPivot;
                Vector m_hostNyquist;
            } m_tracking;

            struct
            {
                Vector m_lowCutoff;
                Vector m_highCutoff;
                Vector m_lowResonance;
                Vector m_highResonance;
                Vector m_drive;
                Vector m_reducer;
            } m_mapped;

        } m_tuning;

    };

    template<typename State>
    [[gnu::always_inline]] static Vector Process(State& state, [[maybe_unused]] const Input& input)
    {
        const bool v0 = (state.m_processor.m_highQ.m_previous != input.m_tuning.m_mapped.m_highResonance);
        const bool v1 = (v0 == true);
        Vector v7;
        if (v1)
        {
            const Vector v2 = (input.m_tuning.m_mapped.m_highResonance * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xdd6754p-22f : 0x1bacea7c065d42p-51)));
            const Vector v3 = v2.Exp2();
            const Vector v4 = (v3 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v5 = input.m_tuning.m_mapped.m_highResonance;
            state.m_processor.m_highQ.m_previous = v5;
            state.m_processor.m_highQ.m_mapped = v4;
            v7 = v4;
        }
        else
        {
            const Vector v6 = state.m_processor.m_highQ.m_mapped;
            v7 = v6;
        }

        const bool v8 = (state.m_processor.m_lowQ.m_previous != input.m_tuning.m_mapped.m_lowResonance);
        const bool v9 = (v8 == true);
        Vector v15;
        if (v9)
        {
            const Vector v10 = (input.m_tuning.m_mapped.m_lowResonance * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xdd6754p-22f : 0x1bacea7c065d42p-51)));
            const Vector v11 = v10.Exp2();
            const Vector v12 = (v11 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v13 = input.m_tuning.m_mapped.m_lowResonance;
            state.m_processor.m_lowQ.m_previous = v13;
            state.m_processor.m_lowQ.m_mapped = v12;
            v15 = v12;
        }
        else
        {
            const Vector v14 = state.m_processor.m_lowQ.m_mapped;
            v15 = v14;
        }

        const Vector v16 = (input.m_tuning.m_tracking.m_baseFreq / input.m_tuning.m_tracking.m_trackingPivot);
        const Vector v17 = v16.Log2();
        const Vector v18 = (v17 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb4fdf4p-24f : 0x169fbe76c8b439p-53)));
        const Vector v19 = v18.Exp2();
        const Vector v20 = (v19 * input.m_tuning.m_tracking.m_trackingPivot);
        const Vector v21 = (v20 * input.m_tuning.m_mapped.m_highCutoff);
        const Vector v22 = (v21 * input.m_tuning.m_mapped.m_lowCutoff);
        const Vector v23 = Vector::IfLess(v22, input.m_tuning.m_tracking.m_hostNyquist, v22, input.m_tuning.m_tracking.m_hostNyquist);
        const Vector v24 = Vector::IfLess(v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v25 = Math4096::TanPi(v24);
        const Vector v34 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v15);
        const Vector v39 = (v25 + v34);
        const Vector v40 = Vector::FusedMultiplyAdd(v25, v39, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v41 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v40);
        const Vector v43 = (v25 + v34);
        const Vector v44 = Vector::FusedMultiplyAdd(v25, v43, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v45 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v44);
        const Vector v46 = (v25 * v45);
        const Vector v47 = (v25 + v34);
        const Vector v48 = Vector::FusedMultiplyAdd(v25, v47, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v49 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v48);
        const Vector v50 = (v25 * v49);
        const Vector v51 = (v25 * v50);
        state.m_processor.m_core.m_lowPass.m_k = v34;
        state.m_processor.m_core.m_lowPass.m_a1 = v41;
        state.m_processor.m_core.m_lowPass.m_a2 = v46;
        state.m_processor.m_core.m_lowPass.m_a3 = v51;
        const Vector v68 = (input.m_tuning.m_tracking.m_baseFreq * input.m_tuning.m_mapped.m_highCutoff);
        const Vector v69 = Vector::IfLess(v68, input.m_tuning.m_tracking.m_hostNyquist, v68, input.m_tuning.m_tracking.m_hostNyquist);
        const Vector v70 = Vector::IfLess(v69, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v69, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v71 = Math4096::TanPi(v70);
        const Vector v80 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v7);
        const Vector v85 = (v71 + v80);
        const Vector v86 = Vector::FusedMultiplyAdd(v71, v85, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v87 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v86);
        const Vector v89 = (v71 + v80);
        const Vector v90 = Vector::FusedMultiplyAdd(v71, v89, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v91 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v90);
        const Vector v92 = (v71 * v91);
        const Vector v93 = (v71 + v80);
        const Vector v94 = Vector::FusedMultiplyAdd(v71, v93, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v95 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v94);
        const Vector v96 = (v71 * v95);
        const Vector v97 = (v71 * v96);
        state.m_processor.m_core.m_highPass.m_k = v80;
        state.m_processor.m_core.m_highPass.m_a1 = v87;
        state.m_processor.m_core.m_highPass.m_a2 = v92;
        state.m_processor.m_core.m_highPass.m_a3 = v97;
        const Vector v106 = state.m_processor.m_core.m_saturation.m_gain;
        const bool v116 = (input.m_tuning.m_mapped.m_drive != v106);
        const bool v117 = (v116 == true);
        if (v117)
        {
            const Vector v134 = (input.m_tuning.m_mapped.m_drive * input.m_tuning.m_mapped.m_drive);
            const Vector v135 = (input.m_tuning.m_mapped.m_drive * (v134 + Vector::Splat(27)));
            const Vector v136 = Vector::FusedMultiplyAdd(input.m_tuning.m_mapped.m_drive * Vector::Splat(9), input.m_tuning.m_mapped.m_drive, Vector::Splat(27));
            const Vector v137 = (v135 / v136);
            const Vector v138 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v137));
            const Vector v139 = input.m_tuning.m_mapped.m_drive;
            state.m_processor.m_core.m_saturation.m_gain = v139;
            state.m_processor.m_core.m_saturation.m_tanhGain = v138;
        }
        else
        {
        }

        const Vector v148 = (input.m_tuning.m_tracking.m_baseFreq * input.m_tuning.m_mapped.m_reducer);
        state.m_processor.m_core.m_reducer.m_freq = v148;
        const Vector v149 = state.m_processor.m_core.m_saturation.m_gain;
        const Vector v150 = state.m_processor.m_core.m_saturation.m_tanhGain;
        const Vector v151 = (input.m_sample * v149);
        const Vector v152 = (v151 * v151);
        const Vector v153 = (v151 * (v152 + Vector::Splat(27)));
        const Vector v154 = Vector::FusedMultiplyAdd(v151 * Vector::Splat(9), v151, Vector::Splat(27));
        const Vector v155 = (v153 / v154);
        const Vector v156 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v155));
        const Vector v157 = (v156 / v150);
        const Vector v158 = (v157 - state.m_processor.m_core.m_lowPass.m_ic2);
        const Vector v159 = (state.m_processor.m_core.m_lowPass.m_a1 * state.m_processor.m_core.m_lowPass.m_ic1);
        const Vector v160 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_a2, v158, v159);
        const Vector v161 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_a2, state.m_processor.m_core.m_lowPass.m_ic1, state.m_processor.m_core.m_lowPass.m_ic2);
        const Vector v162 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_a3, v158, v161);
        const Vector v166 = (-state.m_processor.m_core.m_lowPass.m_ic1);
        const Vector v167 = Vector::FusedMultiplyAdd(v160, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v166);
        const Vector v168 = (-state.m_processor.m_core.m_lowPass.m_ic2);
        const Vector v169 = Vector::FusedMultiplyAdd(v162, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v168);
        state.m_processor.m_core.m_lowPass.m_ic1 = v167;
        state.m_processor.m_core.m_lowPass.m_ic2 = v169;
        const Vector v174 = Vector::IfLess(state.m_processor.m_core.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_processor.m_core.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v175 = (state.m_processor.m_core.m_reducer.m_phase + v174);
        const Vector v176 = (v162 * v149);
        const Vector v177 = (v176 * v176);
        const Vector v178 = (v176 * (v177 + Vector::Splat(27)));
        const Vector v179 = Vector::FusedMultiplyAdd(v176 * Vector::Splat(9), v176, Vector::Splat(27));
        const Vector v180 = (v178 / v179);
        const Vector v181 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v180));
        const Vector v182 = (v181 / v150);
        const Vector v183 = Vector::IfLess(v175, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_processor.m_core.m_reducer.m_output, v182);
        const Vector v184 = v175.Floor();
        const Vector v185 = (v175 - v184);
        const Vector v186 = Vector::IfLess(v175, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v175, v185);
        const Vector v187 = (v162 * v149);
        const Vector v188 = (v187 * v187);
        const Vector v189 = (v187 * (v188 + Vector::Splat(27)));
        const Vector v190 = Vector::FusedMultiplyAdd(v187 * Vector::Splat(9), v187, Vector::Splat(27));
        const Vector v191 = (v189 / v190);
        const Vector v192 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v191));
        const Vector v193 = (v192 / v150);
        const Vector v194 = Vector::IfLess(state.m_processor.m_core.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v183, v193);
        state.m_processor.m_core.m_reducer.m_phase = v186;
        state.m_processor.m_core.m_reducer.m_output = v183;
        const Vector v195 = (v194 - state.m_processor.m_core.m_highPass.m_ic2);
        const Vector v196 = (state.m_processor.m_core.m_highPass.m_a1 * state.m_processor.m_core.m_highPass.m_ic1);
        const Vector v197 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_highPass.m_a2, v195, v196);
        const Vector v198 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_highPass.m_a2, state.m_processor.m_core.m_highPass.m_ic1, state.m_processor.m_core.m_highPass.m_ic2);
        const Vector v199 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_highPass.m_a3, v195, v198);
        const Vector v200 = (-state.m_processor.m_core.m_highPass.m_k);
        const Vector v201 = Vector::FusedMultiplyAdd(v200, v197, v194);
        const Vector v202 = (v201 - v199);
        const Vector v203 = (-state.m_processor.m_core.m_highPass.m_ic1);
        const Vector v204 = Vector::FusedMultiplyAdd(v197, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v203);
        const Vector v205 = (-state.m_processor.m_core.m_highPass.m_ic2);
        const Vector v206 = Vector::FusedMultiplyAdd(v199, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v205);
        state.m_processor.m_core.m_highPass.m_ic1 = v204;
        state.m_processor.m_core.m_highPass.m_ic2 = v206;
        const Vector v211 = (v202 * v149);
        const Vector v212 = (v211 * v211);
        const Vector v213 = (v211 * (v212 + Vector::Splat(27)));
        const Vector v214 = Vector::FusedMultiplyAdd(v211 * Vector::Splat(9), v211, Vector::Splat(27));
        const Vector v215 = (v213 / v214);
        const Vector v216 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v215));
        const Vector v217 = (v216 / v150);
        return v217;
    }

};
