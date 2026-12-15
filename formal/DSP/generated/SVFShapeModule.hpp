#pragma once

// Generated from SmartGridOne.Shape.svf. Do not edit.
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
struct SVFShapeModule
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct State
    {
        struct
        {
            struct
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

            } m_core;

            struct
            {
                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_lowCutoff;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_highCutoff;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_lowResonance;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_highResonance;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_drive;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_reducer;

            } m_knobs;

            struct
            {
                Vector m_previous;
                Vector m_mapped;
            } m_highQ;

            struct
            {
                Vector m_previous;
                Vector m_mapped;
            } m_lowQ;

        } m_processor;

    };

    template<typename EncoderReader>
    struct Input
    {
        EncoderReader m_encoders;
        struct
        {
            Vector m_sample;
            Vector m_baseFreq;
            Vector m_trackingPivot;
            Vector m_hostNyquist;
            size_t m_trio;
        } m_live;

    };

    template<typename EncoderReader>
    static Vector Process(State& state, [[maybe_unused]] const Input<EncoderReader>& input)
    {
        const size_t v0 = (static_cast<size_t>(81) + static_cast<size_t>(input.m_live.m_trio));
        const bool v1 = (state.m_processor.m_knobs.m_lowCutoff.m_previous != input.m_encoders.m_getValue[v0]);
        const bool v2 = (v1 == true);
        Vector v10;
        if (v2)
        {
            const size_t v3 = (static_cast<size_t>(81) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v4 = (input.m_encoders.m_getValue[v3] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-20f : 0x18000000000000p-49)));
            const Vector v5 = v4.Exp2();
            const Vector v6 = (v5 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
            const size_t v7 = (static_cast<size_t>(81) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v8 = input.m_encoders.m_getValue[v7];
            state.m_processor.m_knobs.m_lowCutoff.m_previous = v8;
            state.m_processor.m_knobs.m_lowCutoff.m_mapped = v6;
            v10 = v6;
        }
        else
        {
            const Vector v9 = state.m_processor.m_knobs.m_lowCutoff.m_mapped;
            v10 = v9;
        }

        const size_t v11 = (static_cast<size_t>(75) + static_cast<size_t>(input.m_live.m_trio));
        const bool v12 = (state.m_processor.m_knobs.m_highCutoff.m_previous != input.m_encoders.m_getValue[v11]);
        const bool v13 = (v12 == true);
        Vector v21;
        if (v13)
        {
            const size_t v14 = (static_cast<size_t>(75) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v15 = (input.m_encoders.m_getValue[v14] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-20f : 0x14000000000000p-49)));
            const Vector v16 = v15.Exp2();
            const Vector v17 = (v16 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
            const size_t v18 = (static_cast<size_t>(75) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v19 = input.m_encoders.m_getValue[v18];
            state.m_processor.m_knobs.m_highCutoff.m_previous = v19;
            state.m_processor.m_knobs.m_highCutoff.m_mapped = v17;
            v21 = v17;
        }
        else
        {
            const Vector v20 = state.m_processor.m_knobs.m_highCutoff.m_mapped;
            v21 = v20;
        }

        const size_t v22 = (static_cast<size_t>(84) + static_cast<size_t>(input.m_live.m_trio));
        const bool v23 = (state.m_processor.m_knobs.m_lowResonance.m_previous != input.m_encoders.m_getValue[v22]);
        const bool v24 = (v23 == true);
        Vector v34;
        if (v24)
        {
            const size_t v25 = (static_cast<size_t>(84) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v26 = (input.m_encoders.m_getValue[v25] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb3abb4p-21f : 0x1675767f54042dp-50)));
            const Vector v27 = v26.Exp2();
            const Vector v28 = (v27 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v30 = (v28 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-18f : 0x18000000000000p-47)));
            const size_t v31 = (static_cast<size_t>(84) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v32 = input.m_encoders.m_getValue[v31];
            state.m_processor.m_knobs.m_lowResonance.m_previous = v32;
            state.m_processor.m_knobs.m_lowResonance.m_mapped = v30;
            v34 = v30;
        }
        else
        {
            const Vector v33 = state.m_processor.m_knobs.m_lowResonance.m_mapped;
            v34 = v33;
        }

        const size_t v35 = (static_cast<size_t>(78) + static_cast<size_t>(input.m_live.m_trio));
        const bool v36 = (state.m_processor.m_knobs.m_highResonance.m_previous != input.m_encoders.m_getValue[v35]);
        const bool v37 = (v36 == true);
        Vector v47;
        if (v37)
        {
            const size_t v38 = (static_cast<size_t>(78) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v39 = (input.m_encoders.m_getValue[v38] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb3abb4p-21f : 0x1675767f54042dp-50)));
            const Vector v40 = v39.Exp2();
            const Vector v41 = (v40 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v43 = (v41 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-18f : 0x18000000000000p-47)));
            const size_t v44 = (static_cast<size_t>(78) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v45 = input.m_encoders.m_getValue[v44];
            state.m_processor.m_knobs.m_highResonance.m_previous = v45;
            state.m_processor.m_knobs.m_highResonance.m_mapped = v43;
            v47 = v43;
        }
        else
        {
            const Vector v46 = state.m_processor.m_knobs.m_highResonance.m_mapped;
            v47 = v46;
        }

        const size_t v48 = (static_cast<size_t>(57) + static_cast<size_t>(input.m_live.m_trio));
        const bool v49 = (state.m_processor.m_knobs.m_drive.m_previous != input.m_encoders.m_getValue[v48]);
        const bool v50 = (v49 == true);
        Vector v58;
        if (v50)
        {
            const size_t v51 = (static_cast<size_t>(57) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v52 = (input.m_encoders.m_getValue[v51] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x8a4d3cp-21f : 0x1149a784bcd1b9p-50)));
            const Vector v53 = v52.Exp2();
            const Vector v54 = (v53 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
            const size_t v55 = (static_cast<size_t>(57) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v56 = input.m_encoders.m_getValue[v55];
            state.m_processor.m_knobs.m_drive.m_previous = v56;
            state.m_processor.m_knobs.m_drive.m_mapped = v54;
            v58 = v54;
        }
        else
        {
            const Vector v57 = state.m_processor.m_knobs.m_drive.m_mapped;
            v58 = v57;
        }

        const size_t v59 = (static_cast<size_t>(63) + static_cast<size_t>(input.m_live.m_trio));
        const bool v60 = (state.m_processor.m_knobs.m_reducer.m_previous != input.m_encoders.m_getValue[v59]);
        const bool v61 = (v60 == true);
        Vector v69;
        if (v61)
        {
            const size_t v62 = (static_cast<size_t>(63) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v63 = (input.m_encoders.m_getValue[v62] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb00000p-20f : 0x16000000000000p-49)));
            const Vector v64 = v63.Exp2();
            const Vector v65 = (v64 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const size_t v66 = (static_cast<size_t>(63) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v67 = input.m_encoders.m_getValue[v66];
            state.m_processor.m_knobs.m_reducer.m_previous = v67;
            state.m_processor.m_knobs.m_reducer.m_mapped = v65;
            v69 = v65;
        }
        else
        {
            const Vector v68 = state.m_processor.m_knobs.m_reducer.m_mapped;
            v69 = v68;
        }

        const bool v70 = (state.m_processor.m_highQ.m_previous != v47);
        const bool v71 = (v70 == true);
        Vector v76;
        if (v71)
        {
            const Vector v72 = (v47 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xdd6754p-22f : 0x1bacea7c065d42p-51)));
            const Vector v73 = v72.Exp2();
            const Vector v74 = (v73 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            state.m_processor.m_highQ.m_previous = v47;
            state.m_processor.m_highQ.m_mapped = v74;
            v76 = v74;
        }
        else
        {
            const Vector v75 = state.m_processor.m_highQ.m_mapped;
            v76 = v75;
        }

        const bool v77 = (state.m_processor.m_lowQ.m_previous != v34);
        const bool v78 = (v77 == true);
        Vector v83;
        if (v78)
        {
            const Vector v79 = (v34 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xdd6754p-22f : 0x1bacea7c065d42p-51)));
            const Vector v80 = v79.Exp2();
            const Vector v81 = (v80 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            state.m_processor.m_lowQ.m_previous = v34;
            state.m_processor.m_lowQ.m_mapped = v81;
            v83 = v81;
        }
        else
        {
            const Vector v82 = state.m_processor.m_lowQ.m_mapped;
            v83 = v82;
        }

        const Vector v84 = (input.m_live.m_baseFreq / input.m_live.m_trackingPivot);
        const Vector v85 = v84.Log2();
        const Vector v86 = (v85 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb4fdf4p-24f : 0x169fbe76c8b439p-53)));
        const Vector v87 = v86.Exp2();
        const Vector v88 = (v87 * input.m_live.m_trackingPivot);
        const Vector v89 = (v88 * v21);
        const Vector v90 = (v89 * v10);
        const Vector v91 = Vector::IfLess(v90, input.m_live.m_hostNyquist, v90, input.m_live.m_hostNyquist);
        const Vector v92 = Vector::IfLess(v91, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v91, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v93 = Math4096::TanPi(v92);
        const Vector v102 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v83);
        const Vector v107 = (v93 + v102);
        const Vector v108 = Vector::FusedMultiplyAdd(v93, v107, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v109 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v108);
        const Vector v111 = (v93 + v102);
        const Vector v112 = Vector::FusedMultiplyAdd(v93, v111, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v113 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v112);
        const Vector v114 = (v93 * v113);
        const Vector v115 = (v93 + v102);
        const Vector v116 = Vector::FusedMultiplyAdd(v93, v115, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v117 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v116);
        const Vector v118 = (v93 * v117);
        const Vector v119 = (v93 * v118);
        state.m_processor.m_core.m_lowPass.m_k = v102;
        state.m_processor.m_core.m_lowPass.m_a1 = v109;
        state.m_processor.m_core.m_lowPass.m_a2 = v114;
        state.m_processor.m_core.m_lowPass.m_a3 = v119;
        const Vector v136 = (input.m_live.m_baseFreq * v21);
        const Vector v137 = Vector::IfLess(v136, input.m_live.m_hostNyquist, v136, input.m_live.m_hostNyquist);
        const Vector v138 = Vector::IfLess(v137, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v137, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v139 = Math4096::TanPi(v138);
        const Vector v148 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v76);
        const Vector v153 = (v139 + v148);
        const Vector v154 = Vector::FusedMultiplyAdd(v139, v153, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v155 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v154);
        const Vector v157 = (v139 + v148);
        const Vector v158 = Vector::FusedMultiplyAdd(v139, v157, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v159 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v158);
        const Vector v160 = (v139 * v159);
        const Vector v161 = (v139 + v148);
        const Vector v162 = Vector::FusedMultiplyAdd(v139, v161, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v163 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v162);
        const Vector v164 = (v139 * v163);
        const Vector v165 = (v139 * v164);
        state.m_processor.m_core.m_highPass.m_k = v148;
        state.m_processor.m_core.m_highPass.m_a1 = v155;
        state.m_processor.m_core.m_highPass.m_a2 = v160;
        state.m_processor.m_core.m_highPass.m_a3 = v165;
        const Vector v174 = state.m_processor.m_core.m_saturation.m_gain;
        const bool v184 = (v58 != v174);
        const bool v185 = (v184 == true);
        if (v185)
        {
            const Vector v202 = (v58 * v58);
            const Vector v203 = (v58 * (v202 + Vector::Splat(27)));
            const Vector v204 = Vector::FusedMultiplyAdd(v58 * Vector::Splat(9), v58, Vector::Splat(27));
            const Vector v205 = (v203 / v204);
            const Vector v206 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v205));
            state.m_processor.m_core.m_saturation.m_gain = v58;
            state.m_processor.m_core.m_saturation.m_tanhGain = v206;
        }
        else
        {
        }

        const Vector v215 = (input.m_live.m_baseFreq * v69);
        state.m_processor.m_core.m_reducer.m_freq = v215;
        const Vector v216 = state.m_processor.m_core.m_saturation.m_gain;
        const Vector v217 = state.m_processor.m_core.m_saturation.m_tanhGain;
        const Vector v218 = (input.m_live.m_sample * v216);
        const Vector v219 = (v218 * v218);
        const Vector v220 = (v218 * (v219 + Vector::Splat(27)));
        const Vector v221 = Vector::FusedMultiplyAdd(v218 * Vector::Splat(9), v218, Vector::Splat(27));
        const Vector v222 = (v220 / v221);
        const Vector v223 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v222));
        const Vector v224 = (v223 / v217);
        const Vector v225 = (v224 - state.m_processor.m_core.m_lowPass.m_ic2);
        const Vector v226 = (state.m_processor.m_core.m_lowPass.m_a1 * state.m_processor.m_core.m_lowPass.m_ic1);
        const Vector v227 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_a2, v225, v226);
        const Vector v228 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_a2, state.m_processor.m_core.m_lowPass.m_ic1, state.m_processor.m_core.m_lowPass.m_ic2);
        const Vector v229 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_a3, v225, v228);
        const Vector v233 = (-state.m_processor.m_core.m_lowPass.m_ic1);
        const Vector v234 = Vector::FusedMultiplyAdd(v227, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v233);
        const Vector v235 = (-state.m_processor.m_core.m_lowPass.m_ic2);
        const Vector v236 = Vector::FusedMultiplyAdd(v229, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v235);
        state.m_processor.m_core.m_lowPass.m_ic1 = v234;
        state.m_processor.m_core.m_lowPass.m_ic2 = v236;
        const Vector v241 = Vector::IfLess(state.m_processor.m_core.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_processor.m_core.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v242 = (state.m_processor.m_core.m_reducer.m_phase + v241);
        const Vector v243 = (v229 * v216);
        const Vector v244 = (v243 * v243);
        const Vector v245 = (v243 * (v244 + Vector::Splat(27)));
        const Vector v246 = Vector::FusedMultiplyAdd(v243 * Vector::Splat(9), v243, Vector::Splat(27));
        const Vector v247 = (v245 / v246);
        const Vector v248 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v247));
        const Vector v249 = (v248 / v217);
        const Vector v250 = Vector::IfLess(v242, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_processor.m_core.m_reducer.m_output, v249);
        const Vector v251 = v242.Floor();
        const Vector v252 = (v242 - v251);
        const Vector v253 = Vector::IfLess(v242, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v242, v252);
        const Vector v254 = (v229 * v216);
        const Vector v255 = (v254 * v254);
        const Vector v256 = (v254 * (v255 + Vector::Splat(27)));
        const Vector v257 = Vector::FusedMultiplyAdd(v254 * Vector::Splat(9), v254, Vector::Splat(27));
        const Vector v258 = (v256 / v257);
        const Vector v259 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v258));
        const Vector v260 = (v259 / v217);
        const Vector v261 = Vector::IfLess(state.m_processor.m_core.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v250, v260);
        state.m_processor.m_core.m_reducer.m_phase = v253;
        state.m_processor.m_core.m_reducer.m_output = v250;
        const Vector v262 = (v261 - state.m_processor.m_core.m_highPass.m_ic2);
        const Vector v263 = (state.m_processor.m_core.m_highPass.m_a1 * state.m_processor.m_core.m_highPass.m_ic1);
        const Vector v264 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_highPass.m_a2, v262, v263);
        const Vector v265 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_highPass.m_a2, state.m_processor.m_core.m_highPass.m_ic1, state.m_processor.m_core.m_highPass.m_ic2);
        const Vector v266 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_highPass.m_a3, v262, v265);
        const Vector v267 = (-state.m_processor.m_core.m_highPass.m_k);
        const Vector v268 = Vector::FusedMultiplyAdd(v267, v264, v261);
        const Vector v269 = (v268 - v266);
        const Vector v270 = (-state.m_processor.m_core.m_highPass.m_ic1);
        const Vector v271 = Vector::FusedMultiplyAdd(v264, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v270);
        const Vector v272 = (-state.m_processor.m_core.m_highPass.m_ic2);
        const Vector v273 = Vector::FusedMultiplyAdd(v266, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v272);
        state.m_processor.m_core.m_highPass.m_ic1 = v271;
        state.m_processor.m_core.m_highPass.m_ic2 = v273;
        const Vector v278 = (v269 * v216);
        const Vector v279 = (v278 * v278);
        const Vector v280 = (v278 * (v279 + Vector::Splat(27)));
        const Vector v281 = Vector::FusedMultiplyAdd(v278 * Vector::Splat(9), v278, Vector::Splat(27));
        const Vector v282 = (v280 / v281);
        const Vector v283 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v282));
        const Vector v284 = (v283 / v217);
        return v284;
    }

};
