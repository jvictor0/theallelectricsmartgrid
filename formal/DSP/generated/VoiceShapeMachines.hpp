#pragma once

// Generated from SmartGridOne.Shape.processMachines. Do not edit.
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
struct VoiceShapeMachines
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
                Vector m_alpha;
                Vector m_output;
                Vector m_previous;
            } m_processor;

        } m_dc;

        struct
        {
            struct
            {
                struct
                {
                    struct
                    {
                        Vector m_alpha;
                        struct
                        {
                            Vector m_gain;
                            Vector m_tanhGain;
                        } m_saturation;

                        Vector m_stage1;
                        Vector m_stage2;
                        Vector m_stage3;
                        Vector m_stage4;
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
                            } m_stage1;

                            struct
                            {
                                Vector m_k;
                                Vector m_a1;
                                Vector m_a2;
                                Vector m_a3;
                                Vector m_ic1;
                                Vector m_ic2;
                            } m_stage2;

                            Vector m_power;
                            Vector m_powerAlpha;
                        } m_inputEnvelope;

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
                            } m_stage1;

                            struct
                            {
                                Vector m_k;
                                Vector m_a1;
                                Vector m_a2;
                                Vector m_a3;
                                Vector m_ic1;
                                Vector m_ic2;
                            } m_stage2;

                            Vector m_power;
                            Vector m_powerAlpha;
                        } m_feedbackEnvelope;

                        Vector m_baseFeedback;
                        Vector m_referencePowerGain;
                        Vector m_dampingScale;
                        Vector m_cutoff;
                        Vector m_requestedResonance;
                    } m_lowPass;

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
                        } m_stage1;

                        struct
                        {
                            Vector m_k;
                            Vector m_a1;
                            Vector m_a2;
                            Vector m_a3;
                            Vector m_ic1;
                            Vector m_ic2;
                        } m_stage2;

                    } m_highPass;

                    struct
                    {
                        Vector m_phase;
                        Vector m_output;
                        Vector m_freq;
                    } m_reducer;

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

            } m_processor;

        } m_ladder;

        struct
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

        } m_svf;

    };

    template<typename EncoderReader, typename Borrowed1, typename Borrowed2>
    struct Input
    {
        EncoderReader m_encoders;
        struct
        {
            struct
            {
                const Borrowed1& m_value;
            } m_sample;

            Vector m_baseFreq;
            struct
            {
                const Borrowed2& m_value;
            } m_rates;

            size_t m_trio;
            bool m_useLadder;
            bool m_thru;
        } m_live;

    };

    template<typename EncoderReader, typename Borrowed1, typename Borrowed2>
    static Vector Process(State& state, [[maybe_unused]] const Input<EncoderReader, Borrowed1, Borrowed2>& input)
    {
        const Vector v0 = state.m_dc.m_processor.m_alpha;
        const Vector v1 = state.m_dc.m_processor.m_output;
        const Vector v2 = state.m_dc.m_processor.m_previous;
        const Vector v3 = (v1 + input.m_live.m_sample.m_value);
        const Vector v4 = (v3 - v2);
        const Vector v5 = (v0 * v4);
        const Vector v6 = input.m_live.m_sample.m_value;
        state.m_dc.m_processor.m_previous = v6;
        state.m_dc.m_processor.m_output = v5;
        const bool v7 = (input.m_live.m_thru == true);
        Vector v8;
        if (v7)
        {
            v8 = input.m_live.m_rates.m_value[0];
        }
        else
        {
            v8 = input.m_live.m_baseFreq;
        }

        const bool v9 = (input.m_live.m_useLadder == true);
        Vector v2840;
        if (v9)
        {
            const size_t v10 = (static_cast<size_t>(81) + static_cast<size_t>(input.m_live.m_trio));
            const bool v11 = (state.m_ladder.m_processor.m_knobs.m_lowCutoff.m_previous != input.m_encoders.m_getValue[v10]);
            const bool v12 = (v11 == true);
            Vector v22;
            if (v12)
            {
                const size_t v13 = (static_cast<size_t>(81) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v14 = (input.m_encoders.m_getValue[v13] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-20f : 0x18000000000000p-49)));
                const Vector v15 = v14.Exp2();
                const Vector v18 = (v15 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x932226p-24f : 0x126444bba4828ap-53)));
                const size_t v19 = (static_cast<size_t>(81) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v20 = input.m_encoders.m_getValue[v19];
                state.m_ladder.m_processor.m_knobs.m_lowCutoff.m_previous = v20;
                state.m_ladder.m_processor.m_knobs.m_lowCutoff.m_mapped = v18;
                v22 = v18;
            }
            else
            {
                const Vector v21 = state.m_ladder.m_processor.m_knobs.m_lowCutoff.m_mapped;
                v22 = v21;
            }

            const size_t v23 = (static_cast<size_t>(75) + static_cast<size_t>(input.m_live.m_trio));
            const bool v24 = (state.m_ladder.m_processor.m_knobs.m_highCutoff.m_previous != input.m_encoders.m_getValue[v23]);
            const bool v25 = (v24 == true);
            Vector v33;
            if (v25)
            {
                const size_t v26 = (static_cast<size_t>(75) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v27 = (input.m_encoders.m_getValue[v26] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-20f : 0x14000000000000p-49)));
                const Vector v28 = v27.Exp2();
                const Vector v29 = (v28 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                const size_t v30 = (static_cast<size_t>(75) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v31 = input.m_encoders.m_getValue[v30];
                state.m_ladder.m_processor.m_knobs.m_highCutoff.m_previous = v31;
                state.m_ladder.m_processor.m_knobs.m_highCutoff.m_mapped = v29;
                v33 = v29;
            }
            else
            {
                const Vector v32 = state.m_ladder.m_processor.m_knobs.m_highCutoff.m_mapped;
                v33 = v32;
            }

            const size_t v34 = (static_cast<size_t>(84) + static_cast<size_t>(input.m_live.m_trio));
            const bool v35 = (state.m_ladder.m_processor.m_knobs.m_lowResonance.m_previous != input.m_encoders.m_getValue[v34]);
            const bool v36 = (v35 == true);
            Vector v46;
            if (v36)
            {
                const size_t v37 = (static_cast<size_t>(84) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v38 = (input.m_encoders.m_getValue[v37] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb3abb4p-21f : 0x1675767f54042dp-50)));
                const Vector v39 = v38.Exp2();
                const Vector v40 = (v39 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v42 = (v40 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-18f : 0x18000000000000p-47)));
                const size_t v43 = (static_cast<size_t>(84) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v44 = input.m_encoders.m_getValue[v43];
                state.m_ladder.m_processor.m_knobs.m_lowResonance.m_previous = v44;
                state.m_ladder.m_processor.m_knobs.m_lowResonance.m_mapped = v42;
                v46 = v42;
            }
            else
            {
                const Vector v45 = state.m_ladder.m_processor.m_knobs.m_lowResonance.m_mapped;
                v46 = v45;
            }

            const size_t v47 = (static_cast<size_t>(78) + static_cast<size_t>(input.m_live.m_trio));
            const bool v48 = (state.m_ladder.m_processor.m_knobs.m_highResonance.m_previous != input.m_encoders.m_getValue[v47]);
            const bool v49 = (v48 == true);
            Vector v59;
            if (v49)
            {
                const size_t v50 = (static_cast<size_t>(78) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v51 = (input.m_encoders.m_getValue[v50] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb3abb4p-21f : 0x1675767f54042dp-50)));
                const Vector v52 = v51.Exp2();
                const Vector v53 = (v52 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v55 = (v53 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-18f : 0x18000000000000p-47)));
                const size_t v56 = (static_cast<size_t>(78) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v57 = input.m_encoders.m_getValue[v56];
                state.m_ladder.m_processor.m_knobs.m_highResonance.m_previous = v57;
                state.m_ladder.m_processor.m_knobs.m_highResonance.m_mapped = v55;
                v59 = v55;
            }
            else
            {
                const Vector v58 = state.m_ladder.m_processor.m_knobs.m_highResonance.m_mapped;
                v59 = v58;
            }

            const size_t v60 = (static_cast<size_t>(57) + static_cast<size_t>(input.m_live.m_trio));
            const bool v61 = (state.m_ladder.m_processor.m_knobs.m_drive.m_previous != input.m_encoders.m_getValue[v60]);
            const bool v62 = (v61 == true);
            Vector v70;
            if (v62)
            {
                const size_t v63 = (static_cast<size_t>(57) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v64 = (input.m_encoders.m_getValue[v63] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x8a4d3cp-21f : 0x1149a784bcd1b9p-50)));
                const Vector v65 = v64.Exp2();
                const Vector v66 = (v65 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                const size_t v67 = (static_cast<size_t>(57) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v68 = input.m_encoders.m_getValue[v67];
                state.m_ladder.m_processor.m_knobs.m_drive.m_previous = v68;
                state.m_ladder.m_processor.m_knobs.m_drive.m_mapped = v66;
                v70 = v66;
            }
            else
            {
                const Vector v69 = state.m_ladder.m_processor.m_knobs.m_drive.m_mapped;
                v70 = v69;
            }

            const size_t v71 = (static_cast<size_t>(63) + static_cast<size_t>(input.m_live.m_trio));
            const bool v72 = (state.m_ladder.m_processor.m_knobs.m_reducer.m_previous != input.m_encoders.m_getValue[v71]);
            const bool v73 = (v72 == true);
            Vector v81;
            if (v73)
            {
                const size_t v74 = (static_cast<size_t>(63) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v75 = (input.m_encoders.m_getValue[v74] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb00000p-20f : 0x16000000000000p-49)));
                const Vector v76 = v75.Exp2();
                const Vector v77 = (v76 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const size_t v78 = (static_cast<size_t>(63) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v79 = input.m_encoders.m_getValue[v78];
                state.m_ladder.m_processor.m_knobs.m_reducer.m_previous = v79;
                state.m_ladder.m_processor.m_knobs.m_reducer.m_mapped = v77;
                v81 = v77;
            }
            else
            {
                const Vector v80 = state.m_ladder.m_processor.m_knobs.m_reducer.m_mapped;
                v81 = v80;
            }

            const bool v82 = (state.m_ladder.m_processor.m_highQ.m_previous != v59);
            const bool v83 = (v82 == true);
            Vector v88;
            if (v83)
            {
                const Vector v84 = (v59 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xdd6754p-22f : 0x1bacea7c065d42p-51)));
                const Vector v85 = v84.Exp2();
                const Vector v86 = (v85 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                state.m_ladder.m_processor.m_highQ.m_previous = v59;
                state.m_ladder.m_processor.m_highQ.m_mapped = v86;
                v88 = v86;
            }
            else
            {
                const Vector v87 = state.m_ladder.m_processor.m_highQ.m_mapped;
                v88 = v87;
            }

            const Vector v89 = (v8 / input.m_live.m_rates.m_value[1]);
            const Vector v90 = v89.Log2();
            const Vector v91 = (v90 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb4fdf4p-24f : 0x169fbe76c8b439p-53)));
            const Vector v92 = v91.Exp2();
            const Vector v93 = (v92 * input.m_live.m_rates.m_value[1]);
            const Vector v94 = (v93 * v33);
            const Vector v95 = (v94 * v22);
            const Vector v96 = Vector::IfLess(v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v105 = Vector::IfLess(v96, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v96, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v106 = (v8 * v33);
            const Vector v107 = Vector::IfLess(v106, input.m_live.m_rates.m_value[2], v106, input.m_live.m_rates.m_value[2]);
            const Vector v108 = Vector::IfLess(v107, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v107, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
            const Vector v110 = state.m_ladder.m_processor.m_core.m_lowPass.m_saturation.m_gain;
            const Vector v147 = state.m_ladder.m_processor.m_core.m_lowPass.m_cutoff;
            const Vector v148 = state.m_ladder.m_processor.m_core.m_lowPass.m_requestedResonance;
            const bool v149 = (v105 != v147);
            bool v151;
            if (v149)
            {
                v151 = true;
            }
            else
            {
                const bool v150 = (v46 != v148);
                v151 = v150;
            }

            bool v153;
            if (v151)
            {
                v153 = true;
            }
            else
            {
                const bool v152 = (v70 != v110);
                v153 = v152;
            }

            const bool v154 = (v153 == true);
            if (v154)
            {
                const Vector v155 = Vector::IfLess(v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v156 = (v155 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v157 = Math4096::Sin2pi(v156);
                const Vector v158 = (v157 * v157);
                const Vector v159 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v158);
                const Vector v160 = v159.Sqrt();
                const Vector v161 = (v157 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v162 = (v160 - v157);
                const Vector v163 = (v161 * v162);
                const Vector v261 = (v70 * v70);
                const Vector v262 = (v70 * (v261 + Vector::Splat(27)));
                const Vector v263 = Vector::FusedMultiplyAdd(v70 * Vector::Splat(9), v70, Vector::Splat(27));
                const Vector v264 = (v262 / v263);
                const Vector v265 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v264));
                const Vector v535 = Vector::IfLess(v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v536 = (v535 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v537 = Math4096::Sin2pi(v536);
                const Vector v538 = (v537 * v537);
                const Vector v539 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v538);
                const Vector v540 = v539.Sqrt();
                const Vector v544 = (v537 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v545 = (v540 + v537);
                const Vector v546 = (v544 * v545);
                const Vector v555 = (v546 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v556 = (v546 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v557 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v555, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v556);
                const Vector v558 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v557);
                const Vector v559 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v557);
                const Vector v560 = (v558 * v559);
                const Vector v563 = (v557 * v557);
                const Vector v564 = (v563 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
                const Vector v565 = Vector::IfLess(v560, v564, v564, v560);
                const Vector v566 = v565.Sqrt();
                const Vector v567 = (v557 / v566);
                const Vector v588 = (v567 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v589 = Vector::FusedMultiplyAdd(v567, v588, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v590 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v589);
                const Vector v592 = Vector::IfLess(v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v593 = (v592 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v594 = Math4096::Sin2pi(v593);
                const Vector v595 = (v594 * v594);
                const Vector v596 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v595);
                const Vector v597 = v596.Sqrt();
                const Vector v601 = (v594 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v602 = (v597 + v594);
                const Vector v603 = (v601 * v602);
                const Vector v612 = (v603 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v613 = (v603 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v614 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v612, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v613);
                const Vector v615 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v614);
                const Vector v616 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v614);
                const Vector v617 = (v615 * v616);
                const Vector v620 = (v614 * v614);
                const Vector v621 = (v620 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
                const Vector v622 = Vector::IfLess(v617, v621, v621, v617);
                const Vector v623 = v622.Sqrt();
                const Vector v624 = (v614 / v623);
                const Vector v645 = (v624 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v646 = Vector::FusedMultiplyAdd(v624, v645, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v647 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v646);
                const Vector v648 = (v624 * v647);
                const Vector v649 = Vector::IfLess(v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v650 = (v649 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v651 = Math4096::Sin2pi(v650);
                const Vector v652 = (v651 * v651);
                const Vector v653 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v652);
                const Vector v654 = v653.Sqrt();
                const Vector v658 = (v651 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v659 = (v654 + v651);
                const Vector v660 = (v658 * v659);
                const Vector v669 = (v660 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v670 = (v660 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v671 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v669, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v670);
                const Vector v672 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v671);
                const Vector v673 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v671);
                const Vector v674 = (v672 * v673);
                const Vector v677 = (v671 * v671);
                const Vector v678 = (v677 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
                const Vector v679 = Vector::IfLess(v674, v678, v678, v674);
                const Vector v680 = v679.Sqrt();
                const Vector v681 = (v671 / v680);
                const Vector v702 = (v681 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v703 = Vector::FusedMultiplyAdd(v681, v702, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v704 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v703);
                const Vector v705 = (v681 * v704);
                const Vector v706 = (v681 * v705);
                const Vector v878 = Vector::IfLess(v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v879 = (v878 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v880 = Math4096::Sin2pi(v879);
                const Vector v881 = (v880 * v880);
                const Vector v882 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v881);
                const Vector v883 = v882.Sqrt();
                const Vector v887 = (v880 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v888 = (v883 + v880);
                const Vector v889 = (v887 * v888);
                const Vector v898 = (v889 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v899 = (v889 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v900 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v898, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v899);
                const Vector v901 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v900);
                const Vector v902 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v900);
                const Vector v903 = (v901 * v902);
                const Vector v906 = (v900 * v900);
                const Vector v907 = (v906 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
                const Vector v908 = Vector::IfLess(v903, v907, v907, v903);
                const Vector v909 = v908.Sqrt();
                const Vector v910 = (v900 / v909);
                const Vector v931 = (v910 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v932 = Vector::FusedMultiplyAdd(v910, v931, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v933 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v932);
                const Vector v935 = Vector::IfLess(v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v936 = (v935 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v937 = Math4096::Sin2pi(v936);
                const Vector v938 = (v937 * v937);
                const Vector v939 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v938);
                const Vector v940 = v939.Sqrt();
                const Vector v944 = (v937 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v945 = (v940 + v937);
                const Vector v946 = (v944 * v945);
                const Vector v955 = (v946 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v956 = (v946 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v957 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v955, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v956);
                const Vector v958 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v957);
                const Vector v959 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v957);
                const Vector v960 = (v958 * v959);
                const Vector v963 = (v957 * v957);
                const Vector v964 = (v963 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
                const Vector v965 = Vector::IfLess(v960, v964, v964, v960);
                const Vector v966 = v965.Sqrt();
                const Vector v967 = (v957 / v966);
                const Vector v988 = (v967 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v989 = Vector::FusedMultiplyAdd(v967, v988, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v990 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v989);
                const Vector v991 = (v967 * v990);
                const Vector v992 = Vector::IfLess(v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v993 = (v992 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v994 = Math4096::Sin2pi(v993);
                const Vector v995 = (v994 * v994);
                const Vector v996 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v995);
                const Vector v997 = v996.Sqrt();
                const Vector v1001 = (v994 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v1002 = (v997 + v994);
                const Vector v1003 = (v1001 * v1002);
                const Vector v1012 = (v1003 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1013 = (v1003 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1014 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1012, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1013);
                const Vector v1015 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1014);
                const Vector v1016 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1014);
                const Vector v1017 = (v1015 * v1016);
                const Vector v1020 = (v1014 * v1014);
                const Vector v1021 = (v1020 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
                const Vector v1022 = Vector::IfLess(v1017, v1021, v1021, v1017);
                const Vector v1023 = v1022.Sqrt();
                const Vector v1024 = (v1014 / v1023);
                const Vector v1045 = (v1024 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v1046 = Vector::FusedMultiplyAdd(v1024, v1045, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v1047 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1046);
                const Vector v1048 = (v1024 * v1047);
                const Vector v1049 = (v1024 * v1048);
                const Vector v1217 = Vector::IfLess(v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1218 = (v1217 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1219 = Math4096::Sin2pi(v1218);
                const Vector v1251 = (v1219 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x8dc800p-27f : 0x11b9000a2c1cafp-56)));
                const Vector v1327 = Vector::IfLess(v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1328 = (v1327 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1329 = Math4096::Sin2pi(v1328);
                const Vector v1330 = (v1329 * v1329);
                const Vector v1331 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1330);
                const Vector v1332 = v1331.Sqrt();
                const Vector v1336 = (v1329 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v1337 = (v1332 + v1329);
                const Vector v1338 = (v1336 * v1337);
                const Vector v1347 = (v1338 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1348 = (v1338 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1349 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1347, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1348);
                const Vector v1350 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1349);
                const Vector v1351 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1349);
                const Vector v1352 = (v1350 * v1351);
                const Vector v1355 = (v1349 * v1349);
                const Vector v1356 = (v1355 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
                const Vector v1357 = Vector::IfLess(v1352, v1356, v1356, v1352);
                const Vector v1358 = v1357.Sqrt();
                const Vector v1359 = (v1349 / v1358);
                const Vector v1380 = (v1359 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v1381 = Vector::FusedMultiplyAdd(v1359, v1380, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v1382 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1381);
                const Vector v1384 = Vector::IfLess(v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1385 = (v1384 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1386 = Math4096::Sin2pi(v1385);
                const Vector v1387 = (v1386 * v1386);
                const Vector v1388 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1387);
                const Vector v1389 = v1388.Sqrt();
                const Vector v1393 = (v1386 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v1394 = (v1389 + v1386);
                const Vector v1395 = (v1393 * v1394);
                const Vector v1404 = (v1395 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1405 = (v1395 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1406 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1404, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1405);
                const Vector v1407 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1406);
                const Vector v1408 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1406);
                const Vector v1409 = (v1407 * v1408);
                const Vector v1412 = (v1406 * v1406);
                const Vector v1413 = (v1412 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
                const Vector v1414 = Vector::IfLess(v1409, v1413, v1413, v1409);
                const Vector v1415 = v1414.Sqrt();
                const Vector v1416 = (v1406 / v1415);
                const Vector v1437 = (v1416 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v1438 = Vector::FusedMultiplyAdd(v1416, v1437, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v1439 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1438);
                const Vector v1440 = (v1416 * v1439);
                const Vector v1441 = Vector::IfLess(v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1442 = (v1441 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1443 = Math4096::Sin2pi(v1442);
                const Vector v1444 = (v1443 * v1443);
                const Vector v1445 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1444);
                const Vector v1446 = v1445.Sqrt();
                const Vector v1450 = (v1443 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v1451 = (v1446 + v1443);
                const Vector v1452 = (v1450 * v1451);
                const Vector v1461 = (v1452 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1462 = (v1452 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1463 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1461, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1462);
                const Vector v1464 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1463);
                const Vector v1465 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1463);
                const Vector v1466 = (v1464 * v1465);
                const Vector v1469 = (v1463 * v1463);
                const Vector v1470 = (v1469 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
                const Vector v1471 = Vector::IfLess(v1466, v1470, v1470, v1466);
                const Vector v1472 = v1471.Sqrt();
                const Vector v1473 = (v1463 / v1472);
                const Vector v1494 = (v1473 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v1495 = Vector::FusedMultiplyAdd(v1473, v1494, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v1496 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1495);
                const Vector v1497 = (v1473 * v1496);
                const Vector v1498 = (v1473 * v1497);
                const Vector v1670 = Vector::IfLess(v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1671 = (v1670 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1672 = Math4096::Sin2pi(v1671);
                const Vector v1673 = (v1672 * v1672);
                const Vector v1674 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1673);
                const Vector v1675 = v1674.Sqrt();
                const Vector v1679 = (v1672 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v1680 = (v1675 + v1672);
                const Vector v1681 = (v1679 * v1680);
                const Vector v1690 = (v1681 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1691 = (v1681 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1692 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1690, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1691);
                const Vector v1693 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1692);
                const Vector v1694 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1692);
                const Vector v1695 = (v1693 * v1694);
                const Vector v1698 = (v1692 * v1692);
                const Vector v1699 = (v1698 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
                const Vector v1700 = Vector::IfLess(v1695, v1699, v1699, v1695);
                const Vector v1701 = v1700.Sqrt();
                const Vector v1702 = (v1692 / v1701);
                const Vector v1723 = (v1702 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v1724 = Vector::FusedMultiplyAdd(v1702, v1723, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v1725 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1724);
                const Vector v1727 = Vector::IfLess(v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1728 = (v1727 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1729 = Math4096::Sin2pi(v1728);
                const Vector v1730 = (v1729 * v1729);
                const Vector v1731 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1730);
                const Vector v1732 = v1731.Sqrt();
                const Vector v1736 = (v1729 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v1737 = (v1732 + v1729);
                const Vector v1738 = (v1736 * v1737);
                const Vector v1747 = (v1738 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1748 = (v1738 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1749 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1747, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1748);
                const Vector v1750 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1749);
                const Vector v1751 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1749);
                const Vector v1752 = (v1750 * v1751);
                const Vector v1755 = (v1749 * v1749);
                const Vector v1756 = (v1755 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
                const Vector v1757 = Vector::IfLess(v1752, v1756, v1756, v1752);
                const Vector v1758 = v1757.Sqrt();
                const Vector v1759 = (v1749 / v1758);
                const Vector v1780 = (v1759 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v1781 = Vector::FusedMultiplyAdd(v1759, v1780, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v1782 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1781);
                const Vector v1783 = (v1759 * v1782);
                const Vector v1784 = Vector::IfLess(v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1785 = (v1784 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1786 = Math4096::Sin2pi(v1785);
                const Vector v1787 = (v1786 * v1786);
                const Vector v1788 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1787);
                const Vector v1789 = v1788.Sqrt();
                const Vector v1793 = (v1786 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v1794 = (v1789 + v1786);
                const Vector v1795 = (v1793 * v1794);
                const Vector v1804 = (v1795 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1805 = (v1795 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v1806 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1804, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1805);
                const Vector v1807 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1806);
                const Vector v1808 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1806);
                const Vector v1809 = (v1807 * v1808);
                const Vector v1812 = (v1806 * v1806);
                const Vector v1813 = (v1812 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
                const Vector v1814 = Vector::IfLess(v1809, v1813, v1813, v1809);
                const Vector v1815 = v1814.Sqrt();
                const Vector v1816 = (v1806 / v1815);
                const Vector v1837 = (v1816 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v1838 = Vector::FusedMultiplyAdd(v1816, v1837, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v1839 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1838);
                const Vector v1840 = (v1816 * v1839);
                const Vector v1841 = (v1816 * v1840);
                const Vector v2009 = Vector::IfLess(v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v2010 = (v2009 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v2011 = Math4096::Sin2pi(v2010);
                const Vector v2043 = (v2011 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x8dc800p-27f : 0x11b9000a2c1cafp-56)));
                const Vector v2062 = Vector::IfLess(v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v2063 = (v2062 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v2064 = Math4096::Sin2pi(v2063);
                const Vector v2065 = (v2064 * v2064);
                const Vector v2066 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v2065);
                const Vector v2067 = v2066.Sqrt();
                const Vector v2068 = (v2064 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v2069 = (v2067 - v2064);
                const Vector v2070 = (v2068 * v2069);
                const Vector v2097 = (v70 * v70);
                const Vector v2098 = (v70 * (v2097 + Vector::Splat(27)));
                const Vector v2099 = Vector::FusedMultiplyAdd(v70 * Vector::Splat(9), v70, Vector::Splat(27));
                const Vector v2100 = (v2098 / v2099);
                const Vector v2101 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2100));
                const Vector v2102 = (v70 / v2101);
                const Vector v2103 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v2070);
                const Vector v2104 = (v2070 / v2103);
                const Vector v2105 = (v2104 * v2102);
                const Vector v2106 = (v2105 * v2105);
                const Vector v2107 = (v2106 * v2106);
                const Vector v2108 = (v2107 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xabcc77p-50f : 0x15798ee2308c3ap-79)));
                const Vector v2109 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xe66666p-24f : 0x1ccccccccccccdp-53)) / v2108);
                const Vector v2110 = (v46 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
                const Vector v2111 = (v46 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
                const Vector v2112 = Vector::IfLess(v2109, v2110, v2109, v2111);
                const Vector v2115 = Vector::IfLess(v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v2116 = (v2115 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v2117 = Math4096::Sin2pi(v2116);
                const Vector v2118 = (v2117 * v2117);
                const Vector v2119 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v2118);
                const Vector v2120 = v2119.Sqrt();
                const Vector v2121 = (v2117 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v2122 = (v2120 - v2117);
                const Vector v2123 = (v2121 * v2122);
                const Vector v2124 = (v2117 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v2125 = (v2120 + v2117);
                const Vector v2126 = (v2124 * v2125);
                const Vector v2127 = (v2126 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v2128 = Vector::IfLess(v2126, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2126);
                const Vector v2129 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) / v2128);
                const Vector v2130 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v2129);
                const Vector v2131 = (v2130 * v2130);
                const Vector v2132 = (v2127 * v2127);
                const Vector v2133 = (v2131 * v2131);
                const Vector v2134 = Vector::IfLess(v2126, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2132, v2133);
                const Vector v2150 = (v70 * v70);
                const Vector v2151 = (v70 * (v2150 + Vector::Splat(27)));
                const Vector v2152 = Vector::FusedMultiplyAdd(v70 * Vector::Splat(9), v70, Vector::Splat(27));
                const Vector v2153 = (v2151 / v2152);
                const Vector v2154 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2153));
                const Vector v2155 = (v70 / v2154);
                const Vector v2156 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v2123);
                const Vector v2157 = (v2123 / v2156);
                const Vector v2158 = (v2157 * v2155);
                const Vector v2159 = (v2158 * v2158);
                const Vector v2160 = (v2159 * v2159);
                const Vector v2161 = (v2160 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xabcc77p-50f : 0x15798ee2308c3ap-79)));
                const Vector v2162 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xe66666p-24f : 0x1ccccccccccccdp-53)) / v2161);
                const Vector v2163 = (v46 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
                const Vector v2164 = (v46 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
                const Vector v2165 = Vector::IfLess(v2162, v2163, v2162, v2164);
                const Vector v2166 = (v2134 - v2165);
                const Vector v2167 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2166);
                const Vector v2168 = (v2167 * v2167);
                const Vector v2204 = (v70 * v70);
                const Vector v2205 = (v70 * (v2204 + Vector::Splat(27)));
                const Vector v2206 = Vector::FusedMultiplyAdd(v70 * Vector::Splat(9), v70, Vector::Splat(27));
                const Vector v2207 = (v2205 / v2206);
                const Vector v2208 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2207));
                const Vector v2209 = (v70 / v2208);
                const Vector v2222 = (v2209 * v2209);
                const Vector v2223 = (v2222 * v2209);
                const Vector v2224 = (v2223 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd1b717p-37f : 0x1a36e2e0000000p-66)));
                const Vector v2225 = Vector::IfLess(v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v105, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v2331 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
                const Vector v2332 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
                const Vector v2333 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
                const Vector v2334 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
                state.m_ladder.m_processor.m_core.m_lowPass.m_alpha = v163;
                state.m_ladder.m_processor.m_core.m_lowPass.m_saturation.m_gain = v70;
                state.m_ladder.m_processor.m_core.m_lowPass.m_saturation.m_tanhGain = v265;
                state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_k = v2331;
                state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_a1 = v590;
                state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_a2 = v648;
                state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_a3 = v706;
                state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_k = v2332;
                state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_a1 = v933;
                state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_a2 = v991;
                state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_a3 = v1049;
                state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_powerAlpha = v1251;
                state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_k = v2333;
                state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_a1 = v1382;
                state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_a2 = v1440;
                state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_a3 = v1498;
                state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_k = v2334;
                state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_a1 = v1725;
                state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_a2 = v1783;
                state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_a3 = v1841;
                state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_powerAlpha = v2043;
                state.m_ladder.m_processor.m_core.m_lowPass.m_baseFeedback = v2112;
                state.m_ladder.m_processor.m_core.m_lowPass.m_referencePowerGain = v2168;
                state.m_ladder.m_processor.m_core.m_lowPass.m_dampingScale = v2224;
                state.m_ladder.m_processor.m_core.m_lowPass.m_cutoff = v2225;
                state.m_ladder.m_processor.m_core.m_lowPass.m_requestedResonance = v46;
            }
            else
            {
            }

            const Vector v2335 = Math4096::TanPi(v108);
            const Vector v2336 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v88);
            const Vector v2341 = (v2335 + v2336);
            const Vector v2342 = Vector::FusedMultiplyAdd(v2335, v2341, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v2343 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2342);
            const Vector v2345 = (v2335 + v2336);
            const Vector v2346 = Vector::FusedMultiplyAdd(v2335, v2345, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v2347 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2346);
            const Vector v2348 = (v2335 * v2347);
            const Vector v2349 = (v2335 + v2336);
            const Vector v2350 = Vector::FusedMultiplyAdd(v2335, v2349, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v2351 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2350);
            const Vector v2352 = (v2335 * v2351);
            const Vector v2353 = (v2335 * v2352);
            state.m_ladder.m_processor.m_core.m_highPass.m_stage1.m_k = v2336;
            state.m_ladder.m_processor.m_core.m_highPass.m_stage1.m_a1 = v2343;
            state.m_ladder.m_processor.m_core.m_highPass.m_stage1.m_a2 = v2348;
            state.m_ladder.m_processor.m_core.m_highPass.m_stage1.m_a3 = v2353;
            const Vector v2362 = Math4096::TanPi(v108);
            const Vector v2363 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v88);
            const Vector v2368 = (v2362 + v2363);
            const Vector v2369 = Vector::FusedMultiplyAdd(v2362, v2368, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v2370 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2369);
            const Vector v2372 = (v2362 + v2363);
            const Vector v2373 = Vector::FusedMultiplyAdd(v2362, v2372, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v2374 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2373);
            const Vector v2375 = (v2362 * v2374);
            const Vector v2376 = (v2362 + v2363);
            const Vector v2377 = Vector::FusedMultiplyAdd(v2362, v2376, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v2378 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2377);
            const Vector v2379 = (v2362 * v2378);
            const Vector v2380 = (v2362 * v2379);
            state.m_ladder.m_processor.m_core.m_highPass.m_stage2.m_k = v2363;
            state.m_ladder.m_processor.m_core.m_highPass.m_stage2.m_a1 = v2370;
            state.m_ladder.m_processor.m_core.m_highPass.m_stage2.m_a2 = v2375;
            state.m_ladder.m_processor.m_core.m_highPass.m_stage2.m_a3 = v2380;
            const Vector v2389 = (v8 * v81);
            state.m_ladder.m_processor.m_core.m_reducer.m_freq = v2389;
            const Vector v2390 = (state.m_ladder.m_processor.m_core.m_lowPass.m_referencePowerGain * state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_power);
            const Vector v2391 = (state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_power - v2390);
            const Vector v2392 = (state.m_ladder.m_processor.m_core.m_lowPass.m_referencePowerGain * state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_power);
            const Vector v2393 = (state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_power - v2392);
            const Vector v2394 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v2391, v2393, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
            const Vector v2395 = (state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_power + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xabcc76p-50f : 0x15798ec0000000p-79)));
            const Vector v2396 = (v2394 / v2395);
            const Vector v2397 = (state.m_ladder.m_processor.m_core.m_lowPass.m_dampingScale * v2396);
            const Vector v2398 = (v2397 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v2399 = (state.m_ladder.m_processor.m_core.m_lowPass.m_baseFeedback / v2398);
            const Vector v2400 = (v2399 * state.m_ladder.m_processor.m_core.m_lowPass.m_stage4);
            const Vector v2401 = (v5 - v2400);
            const Vector v2402 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - state.m_ladder.m_processor.m_core.m_lowPass.m_alpha);
            const Vector v2403 = (v2402 * state.m_ladder.m_processor.m_core.m_lowPass.m_stage1);
            const Vector v2404 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_lowPass.m_alpha, v2401, v2403);
            const Vector v2405 = (v2404 * state.m_ladder.m_processor.m_core.m_lowPass.m_saturation.m_gain);
            const Vector v2406 = (v2405 * v2405);
            const Vector v2407 = (v2405 * (v2406 + Vector::Splat(27)));
            const Vector v2408 = Vector::FusedMultiplyAdd(v2405 * Vector::Splat(9), v2405, Vector::Splat(27));
            const Vector v2409 = (v2407 / v2408);
            const Vector v2410 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2409));
            const Vector v2411 = (v2410 / state.m_ladder.m_processor.m_core.m_lowPass.m_saturation.m_tanhGain);
            const Vector v2412 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - state.m_ladder.m_processor.m_core.m_lowPass.m_alpha);
            const Vector v2413 = (v2412 * state.m_ladder.m_processor.m_core.m_lowPass.m_stage2);
            const Vector v2414 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_lowPass.m_alpha, v2411, v2413);
            const Vector v2415 = (v2414 * state.m_ladder.m_processor.m_core.m_lowPass.m_saturation.m_gain);
            const Vector v2416 = (v2415 * v2415);
            const Vector v2417 = (v2415 * (v2416 + Vector::Splat(27)));
            const Vector v2418 = Vector::FusedMultiplyAdd(v2415 * Vector::Splat(9), v2415, Vector::Splat(27));
            const Vector v2419 = (v2417 / v2418);
            const Vector v2420 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2419));
            const Vector v2421 = (v2420 / state.m_ladder.m_processor.m_core.m_lowPass.m_saturation.m_tanhGain);
            const Vector v2422 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - state.m_ladder.m_processor.m_core.m_lowPass.m_alpha);
            const Vector v2423 = (v2422 * state.m_ladder.m_processor.m_core.m_lowPass.m_stage3);
            const Vector v2424 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_lowPass.m_alpha, v2421, v2423);
            const Vector v2425 = (v2424 * state.m_ladder.m_processor.m_core.m_lowPass.m_saturation.m_gain);
            const Vector v2426 = (v2425 * v2425);
            const Vector v2427 = (v2425 * (v2426 + Vector::Splat(27)));
            const Vector v2428 = Vector::FusedMultiplyAdd(v2425 * Vector::Splat(9), v2425, Vector::Splat(27));
            const Vector v2429 = (v2427 / v2428);
            const Vector v2430 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2429));
            const Vector v2431 = (v2430 / state.m_ladder.m_processor.m_core.m_lowPass.m_saturation.m_tanhGain);
            const Vector v2432 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - state.m_ladder.m_processor.m_core.m_lowPass.m_alpha);
            const Vector v2433 = (v2432 * state.m_ladder.m_processor.m_core.m_lowPass.m_stage4);
            const Vector v2434 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_lowPass.m_alpha, v2431, v2433);
            const Vector v2435 = (v2434 * state.m_ladder.m_processor.m_core.m_lowPass.m_saturation.m_gain);
            const Vector v2436 = (v2435 * v2435);
            const Vector v2437 = (v2435 * (v2436 + Vector::Splat(27)));
            const Vector v2438 = Vector::FusedMultiplyAdd(v2435 * Vector::Splat(9), v2435, Vector::Splat(27));
            const Vector v2439 = (v2437 / v2438);
            const Vector v2440 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2439));
            const Vector v2441 = (v2440 / state.m_ladder.m_processor.m_core.m_lowPass.m_saturation.m_tanhGain);
            const Vector v2442 = (v2399 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v2443 = (v2441 * v2442);
            const Vector v2444 = (v5 - state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_ic2);
            const Vector v2445 = (state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_a1 * state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_ic1);
            const Vector v2446 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_a2, v2444, v2445);
            const Vector v2447 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_a2, state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_ic1, state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_ic2);
            const Vector v2448 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_a3, v2444, v2447);
            const Vector v2452 = (-state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_ic1);
            const Vector v2453 = Vector::FusedMultiplyAdd(v2446, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2452);
            const Vector v2454 = (-state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_ic2);
            const Vector v2455 = Vector::FusedMultiplyAdd(v2448, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2454);
            const Vector v2460 = (v2446 - state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_ic2);
            const Vector v2461 = (state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_a1 * state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_ic1);
            const Vector v2462 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_a2, v2460, v2461);
            const Vector v2463 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_a2, state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_ic1, state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_ic2);
            const Vector v2464 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_a3, v2460, v2463);
            const Vector v2468 = (-state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_ic1);
            const Vector v2469 = Vector::FusedMultiplyAdd(v2462, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2468);
            const Vector v2470 = (-state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_ic2);
            const Vector v2471 = Vector::FusedMultiplyAdd(v2464, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2470);
            const Vector v2476 = (v2462 * v2462);
            const Vector v2477 = (v2476 - state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_power);
            const Vector v2478 = (state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_powerAlpha * v2477);
            const Vector v2479 = (state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_power + v2478);
            const Vector v2480 = (v2434 - state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic2);
            const Vector v2481 = (state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_a1 * state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic1);
            const Vector v2482 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_a2, v2480, v2481);
            const Vector v2483 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_a2, state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic1, state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic2);
            const Vector v2484 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_a3, v2480, v2483);
            const Vector v2488 = (-state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic1);
            const Vector v2489 = Vector::FusedMultiplyAdd(v2482, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2488);
            const Vector v2490 = (-state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic2);
            const Vector v2491 = Vector::FusedMultiplyAdd(v2484, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2490);
            const Vector v2496 = (v2482 - state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic2);
            const Vector v2497 = (state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_a1 * state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic1);
            const Vector v2498 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_a2, v2496, v2497);
            const Vector v2499 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_a2, state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic1, state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic2);
            const Vector v2500 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_a3, v2496, v2499);
            const Vector v2504 = (-state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic1);
            const Vector v2505 = Vector::FusedMultiplyAdd(v2498, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2504);
            const Vector v2506 = (-state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic2);
            const Vector v2507 = Vector::FusedMultiplyAdd(v2500, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2506);
            const Vector v2512 = (v2498 * v2498);
            const Vector v2513 = (v2512 - state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_power);
            const Vector v2514 = (state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_powerAlpha * v2513);
            const Vector v2515 = (state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_power + v2514);
            state.m_ladder.m_processor.m_core.m_lowPass.m_stage1 = v2404;
            state.m_ladder.m_processor.m_core.m_lowPass.m_stage2 = v2414;
            state.m_ladder.m_processor.m_core.m_lowPass.m_stage3 = v2424;
            state.m_ladder.m_processor.m_core.m_lowPass.m_stage4 = v2434;
            state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_ic1 = v2453;
            state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_ic2 = v2455;
            state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_ic1 = v2469;
            state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_ic2 = v2471;
            state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_power = v2479;
            state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic1 = v2489;
            state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic2 = v2491;
            state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic1 = v2505;
            state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic2 = v2507;
            state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_power = v2515;
            const Vector v2516 = Vector::IfLess(state.m_ladder.m_processor.m_core.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_ladder.m_processor.m_core.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
            const Vector v2517 = (state.m_ladder.m_processor.m_core.m_reducer.m_phase + v2516);
            const Vector v2518 = Vector::IfLess(v2517, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_ladder.m_processor.m_core.m_reducer.m_output, v2443);
            const Vector v2519 = v2517.Floor();
            const Vector v2520 = (v2517 - v2519);
            const Vector v2521 = Vector::IfLess(v2517, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v2517, v2520);
            const Vector v2522 = Vector::IfLess(state.m_ladder.m_processor.m_core.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v2518, v2443);
            state.m_ladder.m_processor.m_core.m_reducer.m_phase = v2521;
            state.m_ladder.m_processor.m_core.m_reducer.m_output = v2518;
            const Vector v2523 = (v2522 - state.m_ladder.m_processor.m_core.m_highPass.m_stage1.m_ic2);
            const Vector v2524 = (state.m_ladder.m_processor.m_core.m_highPass.m_stage1.m_a1 * state.m_ladder.m_processor.m_core.m_highPass.m_stage1.m_ic1);
            const Vector v2525 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_highPass.m_stage1.m_a2, v2523, v2524);
            const Vector v2526 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_highPass.m_stage1.m_a2, state.m_ladder.m_processor.m_core.m_highPass.m_stage1.m_ic1, state.m_ladder.m_processor.m_core.m_highPass.m_stage1.m_ic2);
            const Vector v2527 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_highPass.m_stage1.m_a3, v2523, v2526);
            const Vector v2528 = (-state.m_ladder.m_processor.m_core.m_highPass.m_stage1.m_k);
            const Vector v2529 = Vector::FusedMultiplyAdd(v2528, v2525, v2522);
            const Vector v2530 = (v2529 - v2527);
            const Vector v2531 = (-state.m_ladder.m_processor.m_core.m_highPass.m_stage1.m_ic1);
            const Vector v2532 = Vector::FusedMultiplyAdd(v2525, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2531);
            const Vector v2533 = (-state.m_ladder.m_processor.m_core.m_highPass.m_stage1.m_ic2);
            const Vector v2534 = Vector::FusedMultiplyAdd(v2527, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2533);
            const Vector v2539 = (v2530 - state.m_ladder.m_processor.m_core.m_highPass.m_stage2.m_ic2);
            const Vector v2540 = (state.m_ladder.m_processor.m_core.m_highPass.m_stage2.m_a1 * state.m_ladder.m_processor.m_core.m_highPass.m_stage2.m_ic1);
            const Vector v2541 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_highPass.m_stage2.m_a2, v2539, v2540);
            const Vector v2542 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_highPass.m_stage2.m_a2, state.m_ladder.m_processor.m_core.m_highPass.m_stage2.m_ic1, state.m_ladder.m_processor.m_core.m_highPass.m_stage2.m_ic2);
            const Vector v2543 = Vector::FusedMultiplyAdd(state.m_ladder.m_processor.m_core.m_highPass.m_stage2.m_a3, v2539, v2542);
            const Vector v2544 = (-state.m_ladder.m_processor.m_core.m_highPass.m_stage2.m_k);
            const Vector v2545 = Vector::FusedMultiplyAdd(v2544, v2541, v2530);
            const Vector v2546 = (v2545 - v2543);
            const Vector v2547 = (-state.m_ladder.m_processor.m_core.m_highPass.m_stage2.m_ic1);
            const Vector v2548 = Vector::FusedMultiplyAdd(v2541, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2547);
            const Vector v2549 = (-state.m_ladder.m_processor.m_core.m_highPass.m_stage2.m_ic2);
            const Vector v2550 = Vector::FusedMultiplyAdd(v2543, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2549);
            state.m_ladder.m_processor.m_core.m_highPass.m_stage1.m_ic1 = v2532;
            state.m_ladder.m_processor.m_core.m_highPass.m_stage1.m_ic2 = v2534;
            state.m_ladder.m_processor.m_core.m_highPass.m_stage2.m_ic1 = v2548;
            state.m_ladder.m_processor.m_core.m_highPass.m_stage2.m_ic2 = v2550;
            v2840 = v2546;
        }
        else
        {
            const size_t v2555 = (static_cast<size_t>(81) + static_cast<size_t>(input.m_live.m_trio));
            const bool v2556 = (state.m_svf.m_processor.m_knobs.m_lowCutoff.m_previous != input.m_encoders.m_getValue[v2555]);
            const bool v2557 = (v2556 == true);
            Vector v2565;
            if (v2557)
            {
                const size_t v2558 = (static_cast<size_t>(81) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v2559 = (input.m_encoders.m_getValue[v2558] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-20f : 0x18000000000000p-49)));
                const Vector v2560 = v2559.Exp2();
                const Vector v2561 = (v2560 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                const size_t v2562 = (static_cast<size_t>(81) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v2563 = input.m_encoders.m_getValue[v2562];
                state.m_svf.m_processor.m_knobs.m_lowCutoff.m_previous = v2563;
                state.m_svf.m_processor.m_knobs.m_lowCutoff.m_mapped = v2561;
                v2565 = v2561;
            }
            else
            {
                const Vector v2564 = state.m_svf.m_processor.m_knobs.m_lowCutoff.m_mapped;
                v2565 = v2564;
            }

            const size_t v2566 = (static_cast<size_t>(75) + static_cast<size_t>(input.m_live.m_trio));
            const bool v2567 = (state.m_svf.m_processor.m_knobs.m_highCutoff.m_previous != input.m_encoders.m_getValue[v2566]);
            const bool v2568 = (v2567 == true);
            Vector v2576;
            if (v2568)
            {
                const size_t v2569 = (static_cast<size_t>(75) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v2570 = (input.m_encoders.m_getValue[v2569] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-20f : 0x14000000000000p-49)));
                const Vector v2571 = v2570.Exp2();
                const Vector v2572 = (v2571 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                const size_t v2573 = (static_cast<size_t>(75) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v2574 = input.m_encoders.m_getValue[v2573];
                state.m_svf.m_processor.m_knobs.m_highCutoff.m_previous = v2574;
                state.m_svf.m_processor.m_knobs.m_highCutoff.m_mapped = v2572;
                v2576 = v2572;
            }
            else
            {
                const Vector v2575 = state.m_svf.m_processor.m_knobs.m_highCutoff.m_mapped;
                v2576 = v2575;
            }

            const size_t v2577 = (static_cast<size_t>(84) + static_cast<size_t>(input.m_live.m_trio));
            const bool v2578 = (state.m_svf.m_processor.m_knobs.m_lowResonance.m_previous != input.m_encoders.m_getValue[v2577]);
            const bool v2579 = (v2578 == true);
            Vector v2589;
            if (v2579)
            {
                const size_t v2580 = (static_cast<size_t>(84) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v2581 = (input.m_encoders.m_getValue[v2580] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb3abb4p-21f : 0x1675767f54042dp-50)));
                const Vector v2582 = v2581.Exp2();
                const Vector v2583 = (v2582 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v2585 = (v2583 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-18f : 0x18000000000000p-47)));
                const size_t v2586 = (static_cast<size_t>(84) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v2587 = input.m_encoders.m_getValue[v2586];
                state.m_svf.m_processor.m_knobs.m_lowResonance.m_previous = v2587;
                state.m_svf.m_processor.m_knobs.m_lowResonance.m_mapped = v2585;
                v2589 = v2585;
            }
            else
            {
                const Vector v2588 = state.m_svf.m_processor.m_knobs.m_lowResonance.m_mapped;
                v2589 = v2588;
            }

            const size_t v2590 = (static_cast<size_t>(78) + static_cast<size_t>(input.m_live.m_trio));
            const bool v2591 = (state.m_svf.m_processor.m_knobs.m_highResonance.m_previous != input.m_encoders.m_getValue[v2590]);
            const bool v2592 = (v2591 == true);
            Vector v2602;
            if (v2592)
            {
                const size_t v2593 = (static_cast<size_t>(78) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v2594 = (input.m_encoders.m_getValue[v2593] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb3abb4p-21f : 0x1675767f54042dp-50)));
                const Vector v2595 = v2594.Exp2();
                const Vector v2596 = (v2595 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v2598 = (v2596 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-18f : 0x18000000000000p-47)));
                const size_t v2599 = (static_cast<size_t>(78) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v2600 = input.m_encoders.m_getValue[v2599];
                state.m_svf.m_processor.m_knobs.m_highResonance.m_previous = v2600;
                state.m_svf.m_processor.m_knobs.m_highResonance.m_mapped = v2598;
                v2602 = v2598;
            }
            else
            {
                const Vector v2601 = state.m_svf.m_processor.m_knobs.m_highResonance.m_mapped;
                v2602 = v2601;
            }

            const size_t v2603 = (static_cast<size_t>(57) + static_cast<size_t>(input.m_live.m_trio));
            const bool v2604 = (state.m_svf.m_processor.m_knobs.m_drive.m_previous != input.m_encoders.m_getValue[v2603]);
            const bool v2605 = (v2604 == true);
            Vector v2613;
            if (v2605)
            {
                const size_t v2606 = (static_cast<size_t>(57) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v2607 = (input.m_encoders.m_getValue[v2606] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x8a4d3cp-21f : 0x1149a784bcd1b9p-50)));
                const Vector v2608 = v2607.Exp2();
                const Vector v2609 = (v2608 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                const size_t v2610 = (static_cast<size_t>(57) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v2611 = input.m_encoders.m_getValue[v2610];
                state.m_svf.m_processor.m_knobs.m_drive.m_previous = v2611;
                state.m_svf.m_processor.m_knobs.m_drive.m_mapped = v2609;
                v2613 = v2609;
            }
            else
            {
                const Vector v2612 = state.m_svf.m_processor.m_knobs.m_drive.m_mapped;
                v2613 = v2612;
            }

            const size_t v2614 = (static_cast<size_t>(63) + static_cast<size_t>(input.m_live.m_trio));
            const bool v2615 = (state.m_svf.m_processor.m_knobs.m_reducer.m_previous != input.m_encoders.m_getValue[v2614]);
            const bool v2616 = (v2615 == true);
            Vector v2624;
            if (v2616)
            {
                const size_t v2617 = (static_cast<size_t>(63) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v2618 = (input.m_encoders.m_getValue[v2617] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb00000p-20f : 0x16000000000000p-49)));
                const Vector v2619 = v2618.Exp2();
                const Vector v2620 = (v2619 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const size_t v2621 = (static_cast<size_t>(63) + static_cast<size_t>(input.m_live.m_trio));
                const Vector v2622 = input.m_encoders.m_getValue[v2621];
                state.m_svf.m_processor.m_knobs.m_reducer.m_previous = v2622;
                state.m_svf.m_processor.m_knobs.m_reducer.m_mapped = v2620;
                v2624 = v2620;
            }
            else
            {
                const Vector v2623 = state.m_svf.m_processor.m_knobs.m_reducer.m_mapped;
                v2624 = v2623;
            }

            const bool v2625 = (state.m_svf.m_processor.m_highQ.m_previous != v2602);
            const bool v2626 = (v2625 == true);
            Vector v2631;
            if (v2626)
            {
                const Vector v2627 = (v2602 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xdd6754p-22f : 0x1bacea7c065d42p-51)));
                const Vector v2628 = v2627.Exp2();
                const Vector v2629 = (v2628 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                state.m_svf.m_processor.m_highQ.m_previous = v2602;
                state.m_svf.m_processor.m_highQ.m_mapped = v2629;
                v2631 = v2629;
            }
            else
            {
                const Vector v2630 = state.m_svf.m_processor.m_highQ.m_mapped;
                v2631 = v2630;
            }

            const bool v2632 = (state.m_svf.m_processor.m_lowQ.m_previous != v2589);
            const bool v2633 = (v2632 == true);
            Vector v2638;
            if (v2633)
            {
                const Vector v2634 = (v2589 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xdd6754p-22f : 0x1bacea7c065d42p-51)));
                const Vector v2635 = v2634.Exp2();
                const Vector v2636 = (v2635 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                state.m_svf.m_processor.m_lowQ.m_previous = v2589;
                state.m_svf.m_processor.m_lowQ.m_mapped = v2636;
                v2638 = v2636;
            }
            else
            {
                const Vector v2637 = state.m_svf.m_processor.m_lowQ.m_mapped;
                v2638 = v2637;
            }

            const Vector v2639 = (v8 / input.m_live.m_rates.m_value[1]);
            const Vector v2640 = v2639.Log2();
            const Vector v2641 = (v2640 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb4fdf4p-24f : 0x169fbe76c8b439p-53)));
            const Vector v2642 = v2641.Exp2();
            const Vector v2643 = (v2642 * input.m_live.m_rates.m_value[1]);
            const Vector v2644 = (v2643 * v2576);
            const Vector v2645 = (v2644 * v2565);
            const Vector v2646 = Vector::IfLess(v2645, input.m_live.m_rates.m_value[2], v2645, input.m_live.m_rates.m_value[2]);
            const Vector v2647 = Vector::IfLess(v2646, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v2646, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
            const Vector v2648 = Math4096::TanPi(v2647);
            const Vector v2657 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2638);
            const Vector v2662 = (v2648 + v2657);
            const Vector v2663 = Vector::FusedMultiplyAdd(v2648, v2662, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v2664 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2663);
            const Vector v2666 = (v2648 + v2657);
            const Vector v2667 = Vector::FusedMultiplyAdd(v2648, v2666, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v2668 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2667);
            const Vector v2669 = (v2648 * v2668);
            const Vector v2670 = (v2648 + v2657);
            const Vector v2671 = Vector::FusedMultiplyAdd(v2648, v2670, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v2672 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2671);
            const Vector v2673 = (v2648 * v2672);
            const Vector v2674 = (v2648 * v2673);
            state.m_svf.m_processor.m_core.m_lowPass.m_k = v2657;
            state.m_svf.m_processor.m_core.m_lowPass.m_a1 = v2664;
            state.m_svf.m_processor.m_core.m_lowPass.m_a2 = v2669;
            state.m_svf.m_processor.m_core.m_lowPass.m_a3 = v2674;
            const Vector v2691 = (v8 * v2576);
            const Vector v2692 = Vector::IfLess(v2691, input.m_live.m_rates.m_value[2], v2691, input.m_live.m_rates.m_value[2]);
            const Vector v2693 = Vector::IfLess(v2692, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v2692, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
            const Vector v2694 = Math4096::TanPi(v2693);
            const Vector v2703 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2631);
            const Vector v2708 = (v2694 + v2703);
            const Vector v2709 = Vector::FusedMultiplyAdd(v2694, v2708, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v2710 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2709);
            const Vector v2712 = (v2694 + v2703);
            const Vector v2713 = Vector::FusedMultiplyAdd(v2694, v2712, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v2714 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2713);
            const Vector v2715 = (v2694 * v2714);
            const Vector v2716 = (v2694 + v2703);
            const Vector v2717 = Vector::FusedMultiplyAdd(v2694, v2716, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v2718 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2717);
            const Vector v2719 = (v2694 * v2718);
            const Vector v2720 = (v2694 * v2719);
            state.m_svf.m_processor.m_core.m_highPass.m_k = v2703;
            state.m_svf.m_processor.m_core.m_highPass.m_a1 = v2710;
            state.m_svf.m_processor.m_core.m_highPass.m_a2 = v2715;
            state.m_svf.m_processor.m_core.m_highPass.m_a3 = v2720;
            const Vector v2729 = state.m_svf.m_processor.m_core.m_saturation.m_gain;
            const bool v2739 = (v2613 != v2729);
            const bool v2740 = (v2739 == true);
            if (v2740)
            {
                const Vector v2757 = (v2613 * v2613);
                const Vector v2758 = (v2613 * (v2757 + Vector::Splat(27)));
                const Vector v2759 = Vector::FusedMultiplyAdd(v2613 * Vector::Splat(9), v2613, Vector::Splat(27));
                const Vector v2760 = (v2758 / v2759);
                const Vector v2761 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2760));
                state.m_svf.m_processor.m_core.m_saturation.m_gain = v2613;
                state.m_svf.m_processor.m_core.m_saturation.m_tanhGain = v2761;
            }
            else
            {
            }

            const Vector v2770 = (v8 * v2624);
            state.m_svf.m_processor.m_core.m_reducer.m_freq = v2770;
            const Vector v2771 = state.m_svf.m_processor.m_core.m_saturation.m_gain;
            const Vector v2772 = state.m_svf.m_processor.m_core.m_saturation.m_tanhGain;
            const Vector v2773 = (v5 * v2771);
            const Vector v2774 = (v2773 * v2773);
            const Vector v2775 = (v2773 * (v2774 + Vector::Splat(27)));
            const Vector v2776 = Vector::FusedMultiplyAdd(v2773 * Vector::Splat(9), v2773, Vector::Splat(27));
            const Vector v2777 = (v2775 / v2776);
            const Vector v2778 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2777));
            const Vector v2779 = (v2778 / v2772);
            const Vector v2780 = (v2779 - state.m_svf.m_processor.m_core.m_lowPass.m_ic2);
            const Vector v2781 = (state.m_svf.m_processor.m_core.m_lowPass.m_a1 * state.m_svf.m_processor.m_core.m_lowPass.m_ic1);
            const Vector v2782 = Vector::FusedMultiplyAdd(state.m_svf.m_processor.m_core.m_lowPass.m_a2, v2780, v2781);
            const Vector v2783 = Vector::FusedMultiplyAdd(state.m_svf.m_processor.m_core.m_lowPass.m_a2, state.m_svf.m_processor.m_core.m_lowPass.m_ic1, state.m_svf.m_processor.m_core.m_lowPass.m_ic2);
            const Vector v2784 = Vector::FusedMultiplyAdd(state.m_svf.m_processor.m_core.m_lowPass.m_a3, v2780, v2783);
            const Vector v2788 = (-state.m_svf.m_processor.m_core.m_lowPass.m_ic1);
            const Vector v2789 = Vector::FusedMultiplyAdd(v2782, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2788);
            const Vector v2790 = (-state.m_svf.m_processor.m_core.m_lowPass.m_ic2);
            const Vector v2791 = Vector::FusedMultiplyAdd(v2784, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2790);
            state.m_svf.m_processor.m_core.m_lowPass.m_ic1 = v2789;
            state.m_svf.m_processor.m_core.m_lowPass.m_ic2 = v2791;
            const Vector v2796 = Vector::IfLess(state.m_svf.m_processor.m_core.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_svf.m_processor.m_core.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
            const Vector v2797 = (state.m_svf.m_processor.m_core.m_reducer.m_phase + v2796);
            const Vector v2798 = (v2784 * v2771);
            const Vector v2799 = (v2798 * v2798);
            const Vector v2800 = (v2798 * (v2799 + Vector::Splat(27)));
            const Vector v2801 = Vector::FusedMultiplyAdd(v2798 * Vector::Splat(9), v2798, Vector::Splat(27));
            const Vector v2802 = (v2800 / v2801);
            const Vector v2803 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2802));
            const Vector v2804 = (v2803 / v2772);
            const Vector v2805 = Vector::IfLess(v2797, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_svf.m_processor.m_core.m_reducer.m_output, v2804);
            const Vector v2806 = v2797.Floor();
            const Vector v2807 = (v2797 - v2806);
            const Vector v2808 = Vector::IfLess(v2797, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v2797, v2807);
            const Vector v2809 = (v2784 * v2771);
            const Vector v2810 = (v2809 * v2809);
            const Vector v2811 = (v2809 * (v2810 + Vector::Splat(27)));
            const Vector v2812 = Vector::FusedMultiplyAdd(v2809 * Vector::Splat(9), v2809, Vector::Splat(27));
            const Vector v2813 = (v2811 / v2812);
            const Vector v2814 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2813));
            const Vector v2815 = (v2814 / v2772);
            const Vector v2816 = Vector::IfLess(state.m_svf.m_processor.m_core.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v2805, v2815);
            state.m_svf.m_processor.m_core.m_reducer.m_phase = v2808;
            state.m_svf.m_processor.m_core.m_reducer.m_output = v2805;
            const Vector v2817 = (v2816 - state.m_svf.m_processor.m_core.m_highPass.m_ic2);
            const Vector v2818 = (state.m_svf.m_processor.m_core.m_highPass.m_a1 * state.m_svf.m_processor.m_core.m_highPass.m_ic1);
            const Vector v2819 = Vector::FusedMultiplyAdd(state.m_svf.m_processor.m_core.m_highPass.m_a2, v2817, v2818);
            const Vector v2820 = Vector::FusedMultiplyAdd(state.m_svf.m_processor.m_core.m_highPass.m_a2, state.m_svf.m_processor.m_core.m_highPass.m_ic1, state.m_svf.m_processor.m_core.m_highPass.m_ic2);
            const Vector v2821 = Vector::FusedMultiplyAdd(state.m_svf.m_processor.m_core.m_highPass.m_a3, v2817, v2820);
            const Vector v2822 = (-state.m_svf.m_processor.m_core.m_highPass.m_k);
            const Vector v2823 = Vector::FusedMultiplyAdd(v2822, v2819, v2816);
            const Vector v2824 = (v2823 - v2821);
            const Vector v2825 = (-state.m_svf.m_processor.m_core.m_highPass.m_ic1);
            const Vector v2826 = Vector::FusedMultiplyAdd(v2819, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2825);
            const Vector v2827 = (-state.m_svf.m_processor.m_core.m_highPass.m_ic2);
            const Vector v2828 = Vector::FusedMultiplyAdd(v2821, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2827);
            state.m_svf.m_processor.m_core.m_highPass.m_ic1 = v2826;
            state.m_svf.m_processor.m_core.m_highPass.m_ic2 = v2828;
            const Vector v2833 = (v2824 * v2771);
            const Vector v2834 = (v2833 * v2833);
            const Vector v2835 = (v2833 * (v2834 + Vector::Splat(27)));
            const Vector v2836 = Vector::FusedMultiplyAdd(v2833 * Vector::Splat(9), v2833, Vector::Splat(27));
            const Vector v2837 = (v2835 / v2836);
            const Vector v2838 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2837));
            const Vector v2839 = (v2838 / v2772);
            v2840 = v2839;
        }

        return v2840;
    }

};
