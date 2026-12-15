#pragma once

// Generated from SmartGridOne.Shape.ladder. Do not edit.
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
struct LadderShapeModule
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
        Vector v12;
        if (v2)
        {
            const size_t v3 = (static_cast<size_t>(81) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v4 = (input.m_encoders.m_getValue[v3] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-20f : 0x18000000000000p-49)));
            const Vector v5 = v4.Exp2();
            const Vector v8 = (v5 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x932226p-24f : 0x126444bba4828ap-53)));
            const size_t v9 = (static_cast<size_t>(81) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v10 = input.m_encoders.m_getValue[v9];
            state.m_processor.m_knobs.m_lowCutoff.m_previous = v10;
            state.m_processor.m_knobs.m_lowCutoff.m_mapped = v8;
            v12 = v8;
        }
        else
        {
            const Vector v11 = state.m_processor.m_knobs.m_lowCutoff.m_mapped;
            v12 = v11;
        }

        const size_t v13 = (static_cast<size_t>(75) + static_cast<size_t>(input.m_live.m_trio));
        const bool v14 = (state.m_processor.m_knobs.m_highCutoff.m_previous != input.m_encoders.m_getValue[v13]);
        const bool v15 = (v14 == true);
        Vector v23;
        if (v15)
        {
            const size_t v16 = (static_cast<size_t>(75) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v17 = (input.m_encoders.m_getValue[v16] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-20f : 0x14000000000000p-49)));
            const Vector v18 = v17.Exp2();
            const Vector v19 = (v18 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
            const size_t v20 = (static_cast<size_t>(75) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v21 = input.m_encoders.m_getValue[v20];
            state.m_processor.m_knobs.m_highCutoff.m_previous = v21;
            state.m_processor.m_knobs.m_highCutoff.m_mapped = v19;
            v23 = v19;
        }
        else
        {
            const Vector v22 = state.m_processor.m_knobs.m_highCutoff.m_mapped;
            v23 = v22;
        }

        const size_t v24 = (static_cast<size_t>(84) + static_cast<size_t>(input.m_live.m_trio));
        const bool v25 = (state.m_processor.m_knobs.m_lowResonance.m_previous != input.m_encoders.m_getValue[v24]);
        const bool v26 = (v25 == true);
        Vector v36;
        if (v26)
        {
            const size_t v27 = (static_cast<size_t>(84) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v28 = (input.m_encoders.m_getValue[v27] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb3abb4p-21f : 0x1675767f54042dp-50)));
            const Vector v29 = v28.Exp2();
            const Vector v30 = (v29 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v32 = (v30 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-18f : 0x18000000000000p-47)));
            const size_t v33 = (static_cast<size_t>(84) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v34 = input.m_encoders.m_getValue[v33];
            state.m_processor.m_knobs.m_lowResonance.m_previous = v34;
            state.m_processor.m_knobs.m_lowResonance.m_mapped = v32;
            v36 = v32;
        }
        else
        {
            const Vector v35 = state.m_processor.m_knobs.m_lowResonance.m_mapped;
            v36 = v35;
        }

        const size_t v37 = (static_cast<size_t>(78) + static_cast<size_t>(input.m_live.m_trio));
        const bool v38 = (state.m_processor.m_knobs.m_highResonance.m_previous != input.m_encoders.m_getValue[v37]);
        const bool v39 = (v38 == true);
        Vector v49;
        if (v39)
        {
            const size_t v40 = (static_cast<size_t>(78) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v41 = (input.m_encoders.m_getValue[v40] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb3abb4p-21f : 0x1675767f54042dp-50)));
            const Vector v42 = v41.Exp2();
            const Vector v43 = (v42 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v45 = (v43 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-18f : 0x18000000000000p-47)));
            const size_t v46 = (static_cast<size_t>(78) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v47 = input.m_encoders.m_getValue[v46];
            state.m_processor.m_knobs.m_highResonance.m_previous = v47;
            state.m_processor.m_knobs.m_highResonance.m_mapped = v45;
            v49 = v45;
        }
        else
        {
            const Vector v48 = state.m_processor.m_knobs.m_highResonance.m_mapped;
            v49 = v48;
        }

        const size_t v50 = (static_cast<size_t>(57) + static_cast<size_t>(input.m_live.m_trio));
        const bool v51 = (state.m_processor.m_knobs.m_drive.m_previous != input.m_encoders.m_getValue[v50]);
        const bool v52 = (v51 == true);
        Vector v60;
        if (v52)
        {
            const size_t v53 = (static_cast<size_t>(57) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v54 = (input.m_encoders.m_getValue[v53] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x8a4d3cp-21f : 0x1149a784bcd1b9p-50)));
            const Vector v55 = v54.Exp2();
            const Vector v56 = (v55 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
            const size_t v57 = (static_cast<size_t>(57) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v58 = input.m_encoders.m_getValue[v57];
            state.m_processor.m_knobs.m_drive.m_previous = v58;
            state.m_processor.m_knobs.m_drive.m_mapped = v56;
            v60 = v56;
        }
        else
        {
            const Vector v59 = state.m_processor.m_knobs.m_drive.m_mapped;
            v60 = v59;
        }

        const size_t v61 = (static_cast<size_t>(63) + static_cast<size_t>(input.m_live.m_trio));
        const bool v62 = (state.m_processor.m_knobs.m_reducer.m_previous != input.m_encoders.m_getValue[v61]);
        const bool v63 = (v62 == true);
        Vector v71;
        if (v63)
        {
            const size_t v64 = (static_cast<size_t>(63) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v65 = (input.m_encoders.m_getValue[v64] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb00000p-20f : 0x16000000000000p-49)));
            const Vector v66 = v65.Exp2();
            const Vector v67 = (v66 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const size_t v68 = (static_cast<size_t>(63) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v69 = input.m_encoders.m_getValue[v68];
            state.m_processor.m_knobs.m_reducer.m_previous = v69;
            state.m_processor.m_knobs.m_reducer.m_mapped = v67;
            v71 = v67;
        }
        else
        {
            const Vector v70 = state.m_processor.m_knobs.m_reducer.m_mapped;
            v71 = v70;
        }

        const bool v72 = (state.m_processor.m_highQ.m_previous != v49);
        const bool v73 = (v72 == true);
        Vector v78;
        if (v73)
        {
            const Vector v74 = (v49 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xdd6754p-22f : 0x1bacea7c065d42p-51)));
            const Vector v75 = v74.Exp2();
            const Vector v76 = (v75 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            state.m_processor.m_highQ.m_previous = v49;
            state.m_processor.m_highQ.m_mapped = v76;
            v78 = v76;
        }
        else
        {
            const Vector v77 = state.m_processor.m_highQ.m_mapped;
            v78 = v77;
        }

        const Vector v79 = (input.m_live.m_baseFreq / input.m_live.m_trackingPivot);
        const Vector v80 = v79.Log2();
        const Vector v81 = (v80 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb4fdf4p-24f : 0x169fbe76c8b439p-53)));
        const Vector v82 = v81.Exp2();
        const Vector v83 = (v82 * input.m_live.m_trackingPivot);
        const Vector v84 = (v83 * v23);
        const Vector v85 = (v84 * v12);
        const Vector v86 = Vector::IfLess(v85, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v85, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v95 = Vector::IfLess(v86, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v86, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v96 = (input.m_live.m_baseFreq * v23);
        const Vector v97 = Vector::IfLess(v96, input.m_live.m_hostNyquist, v96, input.m_live.m_hostNyquist);
        const Vector v98 = Vector::IfLess(v97, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v97, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v100 = state.m_processor.m_core.m_lowPass.m_saturation.m_gain;
        const Vector v137 = state.m_processor.m_core.m_lowPass.m_cutoff;
        const Vector v138 = state.m_processor.m_core.m_lowPass.m_requestedResonance;
        const bool v139 = (v95 != v137);
        bool v141;
        if (v139)
        {
            v141 = true;
        }
        else
        {
            const bool v140 = (v36 != v138);
            v141 = v140;
        }

        bool v143;
        if (v141)
        {
            v143 = true;
        }
        else
        {
            const bool v142 = (v60 != v100);
            v143 = v142;
        }

        const bool v144 = (v143 == true);
        if (v144)
        {
            const Vector v145 = Vector::IfLess(v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v146 = (v145 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v147 = Math4096::Sin2pi(v146);
            const Vector v148 = (v147 * v147);
            const Vector v149 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v148);
            const Vector v150 = v149.Sqrt();
            const Vector v151 = (v147 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v152 = (v150 - v147);
            const Vector v153 = (v151 * v152);
            const Vector v251 = (v60 * v60);
            const Vector v252 = (v60 * (v251 + Vector::Splat(27)));
            const Vector v253 = Vector::FusedMultiplyAdd(v60 * Vector::Splat(9), v60, Vector::Splat(27));
            const Vector v254 = (v252 / v253);
            const Vector v255 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v254));
            const Vector v525 = Vector::IfLess(v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v526 = (v525 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v527 = Math4096::Sin2pi(v526);
            const Vector v528 = (v527 * v527);
            const Vector v529 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v528);
            const Vector v530 = v529.Sqrt();
            const Vector v534 = (v527 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v535 = (v530 + v527);
            const Vector v536 = (v534 * v535);
            const Vector v545 = (v536 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v546 = (v536 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v547 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v545, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v546);
            const Vector v548 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v547);
            const Vector v549 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v547);
            const Vector v550 = (v548 * v549);
            const Vector v553 = (v547 * v547);
            const Vector v554 = (v553 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v555 = Vector::IfLess(v550, v554, v554, v550);
            const Vector v556 = v555.Sqrt();
            const Vector v557 = (v547 / v556);
            const Vector v578 = (v557 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v579 = Vector::FusedMultiplyAdd(v557, v578, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v580 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v579);
            const Vector v582 = Vector::IfLess(v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v583 = (v582 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v584 = Math4096::Sin2pi(v583);
            const Vector v585 = (v584 * v584);
            const Vector v586 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v585);
            const Vector v587 = v586.Sqrt();
            const Vector v591 = (v584 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v592 = (v587 + v584);
            const Vector v593 = (v591 * v592);
            const Vector v602 = (v593 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v603 = (v593 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v604 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v602, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v603);
            const Vector v605 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v604);
            const Vector v606 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v604);
            const Vector v607 = (v605 * v606);
            const Vector v610 = (v604 * v604);
            const Vector v611 = (v610 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v612 = Vector::IfLess(v607, v611, v611, v607);
            const Vector v613 = v612.Sqrt();
            const Vector v614 = (v604 / v613);
            const Vector v635 = (v614 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v636 = Vector::FusedMultiplyAdd(v614, v635, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v637 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v636);
            const Vector v638 = (v614 * v637);
            const Vector v639 = Vector::IfLess(v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v640 = (v639 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v641 = Math4096::Sin2pi(v640);
            const Vector v642 = (v641 * v641);
            const Vector v643 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v642);
            const Vector v644 = v643.Sqrt();
            const Vector v648 = (v641 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v649 = (v644 + v641);
            const Vector v650 = (v648 * v649);
            const Vector v659 = (v650 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v660 = (v650 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v661 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v659, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v660);
            const Vector v662 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v661);
            const Vector v663 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v661);
            const Vector v664 = (v662 * v663);
            const Vector v667 = (v661 * v661);
            const Vector v668 = (v667 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v669 = Vector::IfLess(v664, v668, v668, v664);
            const Vector v670 = v669.Sqrt();
            const Vector v671 = (v661 / v670);
            const Vector v692 = (v671 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v693 = Vector::FusedMultiplyAdd(v671, v692, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v694 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v693);
            const Vector v695 = (v671 * v694);
            const Vector v696 = (v671 * v695);
            const Vector v868 = Vector::IfLess(v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v869 = (v868 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v870 = Math4096::Sin2pi(v869);
            const Vector v871 = (v870 * v870);
            const Vector v872 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v871);
            const Vector v873 = v872.Sqrt();
            const Vector v877 = (v870 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v878 = (v873 + v870);
            const Vector v879 = (v877 * v878);
            const Vector v888 = (v879 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v889 = (v879 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v890 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v888, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v889);
            const Vector v891 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v890);
            const Vector v892 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v890);
            const Vector v893 = (v891 * v892);
            const Vector v896 = (v890 * v890);
            const Vector v897 = (v896 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v898 = Vector::IfLess(v893, v897, v897, v893);
            const Vector v899 = v898.Sqrt();
            const Vector v900 = (v890 / v899);
            const Vector v921 = (v900 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v922 = Vector::FusedMultiplyAdd(v900, v921, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v923 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v922);
            const Vector v925 = Vector::IfLess(v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v926 = (v925 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v927 = Math4096::Sin2pi(v926);
            const Vector v928 = (v927 * v927);
            const Vector v929 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v928);
            const Vector v930 = v929.Sqrt();
            const Vector v934 = (v927 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v935 = (v930 + v927);
            const Vector v936 = (v934 * v935);
            const Vector v945 = (v936 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v946 = (v936 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v947 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v945, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v946);
            const Vector v948 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v947);
            const Vector v949 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v947);
            const Vector v950 = (v948 * v949);
            const Vector v953 = (v947 * v947);
            const Vector v954 = (v953 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v955 = Vector::IfLess(v950, v954, v954, v950);
            const Vector v956 = v955.Sqrt();
            const Vector v957 = (v947 / v956);
            const Vector v978 = (v957 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v979 = Vector::FusedMultiplyAdd(v957, v978, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v980 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v979);
            const Vector v981 = (v957 * v980);
            const Vector v982 = Vector::IfLess(v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v983 = (v982 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v984 = Math4096::Sin2pi(v983);
            const Vector v985 = (v984 * v984);
            const Vector v986 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v985);
            const Vector v987 = v986.Sqrt();
            const Vector v991 = (v984 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v992 = (v987 + v984);
            const Vector v993 = (v991 * v992);
            const Vector v1002 = (v993 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1003 = (v993 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1004 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1002, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1003);
            const Vector v1005 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1004);
            const Vector v1006 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1004);
            const Vector v1007 = (v1005 * v1006);
            const Vector v1010 = (v1004 * v1004);
            const Vector v1011 = (v1010 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1012 = Vector::IfLess(v1007, v1011, v1011, v1007);
            const Vector v1013 = v1012.Sqrt();
            const Vector v1014 = (v1004 / v1013);
            const Vector v1035 = (v1014 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1036 = Vector::FusedMultiplyAdd(v1014, v1035, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1037 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1036);
            const Vector v1038 = (v1014 * v1037);
            const Vector v1039 = (v1014 * v1038);
            const Vector v1207 = Vector::IfLess(v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1208 = (v1207 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1209 = Math4096::Sin2pi(v1208);
            const Vector v1241 = (v1209 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x8dc800p-27f : 0x11b9000a2c1cafp-56)));
            const Vector v1317 = Vector::IfLess(v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1318 = (v1317 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1319 = Math4096::Sin2pi(v1318);
            const Vector v1320 = (v1319 * v1319);
            const Vector v1321 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1320);
            const Vector v1322 = v1321.Sqrt();
            const Vector v1326 = (v1319 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1327 = (v1322 + v1319);
            const Vector v1328 = (v1326 * v1327);
            const Vector v1337 = (v1328 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1338 = (v1328 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1339 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1337, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1338);
            const Vector v1340 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1339);
            const Vector v1341 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1339);
            const Vector v1342 = (v1340 * v1341);
            const Vector v1345 = (v1339 * v1339);
            const Vector v1346 = (v1345 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1347 = Vector::IfLess(v1342, v1346, v1346, v1342);
            const Vector v1348 = v1347.Sqrt();
            const Vector v1349 = (v1339 / v1348);
            const Vector v1370 = (v1349 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1371 = Vector::FusedMultiplyAdd(v1349, v1370, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1372 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1371);
            const Vector v1374 = Vector::IfLess(v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1375 = (v1374 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1376 = Math4096::Sin2pi(v1375);
            const Vector v1377 = (v1376 * v1376);
            const Vector v1378 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1377);
            const Vector v1379 = v1378.Sqrt();
            const Vector v1383 = (v1376 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1384 = (v1379 + v1376);
            const Vector v1385 = (v1383 * v1384);
            const Vector v1394 = (v1385 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1395 = (v1385 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1396 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1394, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1395);
            const Vector v1397 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1396);
            const Vector v1398 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1396);
            const Vector v1399 = (v1397 * v1398);
            const Vector v1402 = (v1396 * v1396);
            const Vector v1403 = (v1402 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1404 = Vector::IfLess(v1399, v1403, v1403, v1399);
            const Vector v1405 = v1404.Sqrt();
            const Vector v1406 = (v1396 / v1405);
            const Vector v1427 = (v1406 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1428 = Vector::FusedMultiplyAdd(v1406, v1427, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1429 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1428);
            const Vector v1430 = (v1406 * v1429);
            const Vector v1431 = Vector::IfLess(v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1432 = (v1431 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1433 = Math4096::Sin2pi(v1432);
            const Vector v1434 = (v1433 * v1433);
            const Vector v1435 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1434);
            const Vector v1436 = v1435.Sqrt();
            const Vector v1440 = (v1433 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1441 = (v1436 + v1433);
            const Vector v1442 = (v1440 * v1441);
            const Vector v1451 = (v1442 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1452 = (v1442 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1453 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1451, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1452);
            const Vector v1454 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1453);
            const Vector v1455 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1453);
            const Vector v1456 = (v1454 * v1455);
            const Vector v1459 = (v1453 * v1453);
            const Vector v1460 = (v1459 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1461 = Vector::IfLess(v1456, v1460, v1460, v1456);
            const Vector v1462 = v1461.Sqrt();
            const Vector v1463 = (v1453 / v1462);
            const Vector v1484 = (v1463 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1485 = Vector::FusedMultiplyAdd(v1463, v1484, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1486 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1485);
            const Vector v1487 = (v1463 * v1486);
            const Vector v1488 = (v1463 * v1487);
            const Vector v1660 = Vector::IfLess(v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1661 = (v1660 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1662 = Math4096::Sin2pi(v1661);
            const Vector v1663 = (v1662 * v1662);
            const Vector v1664 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1663);
            const Vector v1665 = v1664.Sqrt();
            const Vector v1669 = (v1662 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1670 = (v1665 + v1662);
            const Vector v1671 = (v1669 * v1670);
            const Vector v1680 = (v1671 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1681 = (v1671 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1682 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1680, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1681);
            const Vector v1683 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1682);
            const Vector v1684 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1682);
            const Vector v1685 = (v1683 * v1684);
            const Vector v1688 = (v1682 * v1682);
            const Vector v1689 = (v1688 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1690 = Vector::IfLess(v1685, v1689, v1689, v1685);
            const Vector v1691 = v1690.Sqrt();
            const Vector v1692 = (v1682 / v1691);
            const Vector v1713 = (v1692 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1714 = Vector::FusedMultiplyAdd(v1692, v1713, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1715 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1714);
            const Vector v1717 = Vector::IfLess(v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1718 = (v1717 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1719 = Math4096::Sin2pi(v1718);
            const Vector v1720 = (v1719 * v1719);
            const Vector v1721 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1720);
            const Vector v1722 = v1721.Sqrt();
            const Vector v1726 = (v1719 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1727 = (v1722 + v1719);
            const Vector v1728 = (v1726 * v1727);
            const Vector v1737 = (v1728 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1738 = (v1728 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1739 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1737, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1738);
            const Vector v1740 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1739);
            const Vector v1741 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1739);
            const Vector v1742 = (v1740 * v1741);
            const Vector v1745 = (v1739 * v1739);
            const Vector v1746 = (v1745 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1747 = Vector::IfLess(v1742, v1746, v1746, v1742);
            const Vector v1748 = v1747.Sqrt();
            const Vector v1749 = (v1739 / v1748);
            const Vector v1770 = (v1749 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1771 = Vector::FusedMultiplyAdd(v1749, v1770, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1772 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1771);
            const Vector v1773 = (v1749 * v1772);
            const Vector v1774 = Vector::IfLess(v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1775 = (v1774 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1776 = Math4096::Sin2pi(v1775);
            const Vector v1777 = (v1776 * v1776);
            const Vector v1778 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1777);
            const Vector v1779 = v1778.Sqrt();
            const Vector v1783 = (v1776 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1784 = (v1779 + v1776);
            const Vector v1785 = (v1783 * v1784);
            const Vector v1794 = (v1785 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1795 = (v1785 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1796 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1794, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1795);
            const Vector v1797 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1796);
            const Vector v1798 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1796);
            const Vector v1799 = (v1797 * v1798);
            const Vector v1802 = (v1796 * v1796);
            const Vector v1803 = (v1802 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1804 = Vector::IfLess(v1799, v1803, v1803, v1799);
            const Vector v1805 = v1804.Sqrt();
            const Vector v1806 = (v1796 / v1805);
            const Vector v1827 = (v1806 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1828 = Vector::FusedMultiplyAdd(v1806, v1827, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1829 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1828);
            const Vector v1830 = (v1806 * v1829);
            const Vector v1831 = (v1806 * v1830);
            const Vector v1999 = Vector::IfLess(v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v2000 = (v1999 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v2001 = Math4096::Sin2pi(v2000);
            const Vector v2033 = (v2001 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x8dc800p-27f : 0x11b9000a2c1cafp-56)));
            const Vector v2052 = Vector::IfLess(v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v2053 = (v2052 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v2054 = Math4096::Sin2pi(v2053);
            const Vector v2055 = (v2054 * v2054);
            const Vector v2056 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v2055);
            const Vector v2057 = v2056.Sqrt();
            const Vector v2058 = (v2054 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v2059 = (v2057 - v2054);
            const Vector v2060 = (v2058 * v2059);
            const Vector v2087 = (v60 * v60);
            const Vector v2088 = (v60 * (v2087 + Vector::Splat(27)));
            const Vector v2089 = Vector::FusedMultiplyAdd(v60 * Vector::Splat(9), v60, Vector::Splat(27));
            const Vector v2090 = (v2088 / v2089);
            const Vector v2091 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2090));
            const Vector v2092 = (v60 / v2091);
            const Vector v2093 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v2060);
            const Vector v2094 = (v2060 / v2093);
            const Vector v2095 = (v2094 * v2092);
            const Vector v2096 = (v2095 * v2095);
            const Vector v2097 = (v2096 * v2096);
            const Vector v2098 = (v2097 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xabcc77p-50f : 0x15798ee2308c3ap-79)));
            const Vector v2099 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xe66666p-24f : 0x1ccccccccccccdp-53)) / v2098);
            const Vector v2100 = (v36 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
            const Vector v2101 = (v36 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
            const Vector v2102 = Vector::IfLess(v2099, v2100, v2099, v2101);
            const Vector v2105 = Vector::IfLess(v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v2106 = (v2105 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v2107 = Math4096::Sin2pi(v2106);
            const Vector v2108 = (v2107 * v2107);
            const Vector v2109 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v2108);
            const Vector v2110 = v2109.Sqrt();
            const Vector v2111 = (v2107 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v2112 = (v2110 - v2107);
            const Vector v2113 = (v2111 * v2112);
            const Vector v2114 = (v2107 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v2115 = (v2110 + v2107);
            const Vector v2116 = (v2114 * v2115);
            const Vector v2117 = (v2116 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v2118 = Vector::IfLess(v2116, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2116);
            const Vector v2119 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) / v2118);
            const Vector v2120 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v2119);
            const Vector v2121 = (v2120 * v2120);
            const Vector v2122 = (v2117 * v2117);
            const Vector v2123 = (v2121 * v2121);
            const Vector v2124 = Vector::IfLess(v2116, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2122, v2123);
            const Vector v2140 = (v60 * v60);
            const Vector v2141 = (v60 * (v2140 + Vector::Splat(27)));
            const Vector v2142 = Vector::FusedMultiplyAdd(v60 * Vector::Splat(9), v60, Vector::Splat(27));
            const Vector v2143 = (v2141 / v2142);
            const Vector v2144 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2143));
            const Vector v2145 = (v60 / v2144);
            const Vector v2146 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v2113);
            const Vector v2147 = (v2113 / v2146);
            const Vector v2148 = (v2147 * v2145);
            const Vector v2149 = (v2148 * v2148);
            const Vector v2150 = (v2149 * v2149);
            const Vector v2151 = (v2150 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xabcc77p-50f : 0x15798ee2308c3ap-79)));
            const Vector v2152 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xe66666p-24f : 0x1ccccccccccccdp-53)) / v2151);
            const Vector v2153 = (v36 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
            const Vector v2154 = (v36 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
            const Vector v2155 = Vector::IfLess(v2152, v2153, v2152, v2154);
            const Vector v2156 = (v2124 - v2155);
            const Vector v2157 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2156);
            const Vector v2158 = (v2157 * v2157);
            const Vector v2194 = (v60 * v60);
            const Vector v2195 = (v60 * (v2194 + Vector::Splat(27)));
            const Vector v2196 = Vector::FusedMultiplyAdd(v60 * Vector::Splat(9), v60, Vector::Splat(27));
            const Vector v2197 = (v2195 / v2196);
            const Vector v2198 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2197));
            const Vector v2199 = (v60 / v2198);
            const Vector v2212 = (v2199 * v2199);
            const Vector v2213 = (v2212 * v2199);
            const Vector v2214 = (v2213 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd1b717p-37f : 0x1a36e2e0000000p-66)));
            const Vector v2215 = Vector::IfLess(v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v2321 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Vector v2322 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Vector v2323 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Vector v2324 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            state.m_processor.m_core.m_lowPass.m_alpha = v153;
            state.m_processor.m_core.m_lowPass.m_saturation.m_gain = v60;
            state.m_processor.m_core.m_lowPass.m_saturation.m_tanhGain = v255;
            state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_k = v2321;
            state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_a1 = v580;
            state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_a2 = v638;
            state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_a3 = v696;
            state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_k = v2322;
            state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_a1 = v923;
            state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_a2 = v981;
            state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_a3 = v1039;
            state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_powerAlpha = v1241;
            state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_k = v2323;
            state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_a1 = v1372;
            state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_a2 = v1430;
            state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_a3 = v1488;
            state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_k = v2324;
            state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_a1 = v1715;
            state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_a2 = v1773;
            state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_a3 = v1831;
            state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_powerAlpha = v2033;
            state.m_processor.m_core.m_lowPass.m_baseFeedback = v2102;
            state.m_processor.m_core.m_lowPass.m_referencePowerGain = v2158;
            state.m_processor.m_core.m_lowPass.m_dampingScale = v2214;
            state.m_processor.m_core.m_lowPass.m_cutoff = v2215;
            state.m_processor.m_core.m_lowPass.m_requestedResonance = v36;
        }
        else
        {
        }

        const Vector v2325 = Math4096::TanPi(v98);
        const Vector v2326 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v78);
        const Vector v2331 = (v2325 + v2326);
        const Vector v2332 = Vector::FusedMultiplyAdd(v2325, v2331, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2333 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2332);
        const Vector v2335 = (v2325 + v2326);
        const Vector v2336 = Vector::FusedMultiplyAdd(v2325, v2335, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2337 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2336);
        const Vector v2338 = (v2325 * v2337);
        const Vector v2339 = (v2325 + v2326);
        const Vector v2340 = Vector::FusedMultiplyAdd(v2325, v2339, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2341 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2340);
        const Vector v2342 = (v2325 * v2341);
        const Vector v2343 = (v2325 * v2342);
        state.m_processor.m_core.m_highPass.m_stage1.m_k = v2326;
        state.m_processor.m_core.m_highPass.m_stage1.m_a1 = v2333;
        state.m_processor.m_core.m_highPass.m_stage1.m_a2 = v2338;
        state.m_processor.m_core.m_highPass.m_stage1.m_a3 = v2343;
        const Vector v2352 = Math4096::TanPi(v98);
        const Vector v2353 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v78);
        const Vector v2358 = (v2352 + v2353);
        const Vector v2359 = Vector::FusedMultiplyAdd(v2352, v2358, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2360 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2359);
        const Vector v2362 = (v2352 + v2353);
        const Vector v2363 = Vector::FusedMultiplyAdd(v2352, v2362, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2364 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2363);
        const Vector v2365 = (v2352 * v2364);
        const Vector v2366 = (v2352 + v2353);
        const Vector v2367 = Vector::FusedMultiplyAdd(v2352, v2366, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2368 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2367);
        const Vector v2369 = (v2352 * v2368);
        const Vector v2370 = (v2352 * v2369);
        state.m_processor.m_core.m_highPass.m_stage2.m_k = v2353;
        state.m_processor.m_core.m_highPass.m_stage2.m_a1 = v2360;
        state.m_processor.m_core.m_highPass.m_stage2.m_a2 = v2365;
        state.m_processor.m_core.m_highPass.m_stage2.m_a3 = v2370;
        const Vector v2379 = (input.m_live.m_baseFreq * v71);
        state.m_processor.m_core.m_reducer.m_freq = v2379;
        const Vector v2380 = (state.m_processor.m_core.m_lowPass.m_referencePowerGain * state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_power);
        const Vector v2381 = (state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_power - v2380);
        const Vector v2382 = (state.m_processor.m_core.m_lowPass.m_referencePowerGain * state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_power);
        const Vector v2383 = (state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_power - v2382);
        const Vector v2384 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v2381, v2383, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v2385 = (state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_power + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xabcc76p-50f : 0x15798ec0000000p-79)));
        const Vector v2386 = (v2384 / v2385);
        const Vector v2387 = (state.m_processor.m_core.m_lowPass.m_dampingScale * v2386);
        const Vector v2388 = (v2387 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2389 = (state.m_processor.m_core.m_lowPass.m_baseFeedback / v2388);
        const Vector v2390 = (v2389 * state.m_processor.m_core.m_lowPass.m_stage4);
        const Vector v2391 = (input.m_live.m_sample - v2390);
        const Vector v2392 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - state.m_processor.m_core.m_lowPass.m_alpha);
        const Vector v2393 = (v2392 * state.m_processor.m_core.m_lowPass.m_stage1);
        const Vector v2394 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_alpha, v2391, v2393);
        const Vector v2395 = (v2394 * state.m_processor.m_core.m_lowPass.m_saturation.m_gain);
        const Vector v2396 = (v2395 * v2395);
        const Vector v2397 = (v2395 * (v2396 + Vector::Splat(27)));
        const Vector v2398 = Vector::FusedMultiplyAdd(v2395 * Vector::Splat(9), v2395, Vector::Splat(27));
        const Vector v2399 = (v2397 / v2398);
        const Vector v2400 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2399));
        const Vector v2401 = (v2400 / state.m_processor.m_core.m_lowPass.m_saturation.m_tanhGain);
        const Vector v2402 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - state.m_processor.m_core.m_lowPass.m_alpha);
        const Vector v2403 = (v2402 * state.m_processor.m_core.m_lowPass.m_stage2);
        const Vector v2404 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_alpha, v2401, v2403);
        const Vector v2405 = (v2404 * state.m_processor.m_core.m_lowPass.m_saturation.m_gain);
        const Vector v2406 = (v2405 * v2405);
        const Vector v2407 = (v2405 * (v2406 + Vector::Splat(27)));
        const Vector v2408 = Vector::FusedMultiplyAdd(v2405 * Vector::Splat(9), v2405, Vector::Splat(27));
        const Vector v2409 = (v2407 / v2408);
        const Vector v2410 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2409));
        const Vector v2411 = (v2410 / state.m_processor.m_core.m_lowPass.m_saturation.m_tanhGain);
        const Vector v2412 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - state.m_processor.m_core.m_lowPass.m_alpha);
        const Vector v2413 = (v2412 * state.m_processor.m_core.m_lowPass.m_stage3);
        const Vector v2414 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_alpha, v2411, v2413);
        const Vector v2415 = (v2414 * state.m_processor.m_core.m_lowPass.m_saturation.m_gain);
        const Vector v2416 = (v2415 * v2415);
        const Vector v2417 = (v2415 * (v2416 + Vector::Splat(27)));
        const Vector v2418 = Vector::FusedMultiplyAdd(v2415 * Vector::Splat(9), v2415, Vector::Splat(27));
        const Vector v2419 = (v2417 / v2418);
        const Vector v2420 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2419));
        const Vector v2421 = (v2420 / state.m_processor.m_core.m_lowPass.m_saturation.m_tanhGain);
        const Vector v2422 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - state.m_processor.m_core.m_lowPass.m_alpha);
        const Vector v2423 = (v2422 * state.m_processor.m_core.m_lowPass.m_stage4);
        const Vector v2424 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_alpha, v2421, v2423);
        const Vector v2425 = (v2424 * state.m_processor.m_core.m_lowPass.m_saturation.m_gain);
        const Vector v2426 = (v2425 * v2425);
        const Vector v2427 = (v2425 * (v2426 + Vector::Splat(27)));
        const Vector v2428 = Vector::FusedMultiplyAdd(v2425 * Vector::Splat(9), v2425, Vector::Splat(27));
        const Vector v2429 = (v2427 / v2428);
        const Vector v2430 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2429));
        const Vector v2431 = (v2430 / state.m_processor.m_core.m_lowPass.m_saturation.m_tanhGain);
        const Vector v2432 = (v2389 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2433 = (v2431 * v2432);
        const Vector v2434 = (input.m_live.m_sample - state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_ic2);
        const Vector v2435 = (state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_a1 * state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_ic1);
        const Vector v2436 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_a2, v2434, v2435);
        const Vector v2437 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_a2, state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_ic1, state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_ic2);
        const Vector v2438 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_a3, v2434, v2437);
        const Vector v2442 = (-state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_ic1);
        const Vector v2443 = Vector::FusedMultiplyAdd(v2436, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2442);
        const Vector v2444 = (-state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_ic2);
        const Vector v2445 = Vector::FusedMultiplyAdd(v2438, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2444);
        const Vector v2450 = (v2436 - state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_ic2);
        const Vector v2451 = (state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_a1 * state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_ic1);
        const Vector v2452 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_a2, v2450, v2451);
        const Vector v2453 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_a2, state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_ic1, state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_ic2);
        const Vector v2454 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_a3, v2450, v2453);
        const Vector v2458 = (-state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_ic1);
        const Vector v2459 = Vector::FusedMultiplyAdd(v2452, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2458);
        const Vector v2460 = (-state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_ic2);
        const Vector v2461 = Vector::FusedMultiplyAdd(v2454, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2460);
        const Vector v2466 = (v2452 * v2452);
        const Vector v2467 = (v2466 - state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_power);
        const Vector v2468 = (state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_powerAlpha * v2467);
        const Vector v2469 = (state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_power + v2468);
        const Vector v2470 = (v2424 - state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic2);
        const Vector v2471 = (state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_a1 * state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic1);
        const Vector v2472 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_a2, v2470, v2471);
        const Vector v2473 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_a2, state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic1, state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic2);
        const Vector v2474 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_a3, v2470, v2473);
        const Vector v2478 = (-state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic1);
        const Vector v2479 = Vector::FusedMultiplyAdd(v2472, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2478);
        const Vector v2480 = (-state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic2);
        const Vector v2481 = Vector::FusedMultiplyAdd(v2474, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2480);
        const Vector v2486 = (v2472 - state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic2);
        const Vector v2487 = (state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_a1 * state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic1);
        const Vector v2488 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_a2, v2486, v2487);
        const Vector v2489 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_a2, state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic1, state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic2);
        const Vector v2490 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_a3, v2486, v2489);
        const Vector v2494 = (-state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic1);
        const Vector v2495 = Vector::FusedMultiplyAdd(v2488, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2494);
        const Vector v2496 = (-state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic2);
        const Vector v2497 = Vector::FusedMultiplyAdd(v2490, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2496);
        const Vector v2502 = (v2488 * v2488);
        const Vector v2503 = (v2502 - state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_power);
        const Vector v2504 = (state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_powerAlpha * v2503);
        const Vector v2505 = (state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_power + v2504);
        state.m_processor.m_core.m_lowPass.m_stage1 = v2394;
        state.m_processor.m_core.m_lowPass.m_stage2 = v2404;
        state.m_processor.m_core.m_lowPass.m_stage3 = v2414;
        state.m_processor.m_core.m_lowPass.m_stage4 = v2424;
        state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_ic1 = v2443;
        state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_ic2 = v2445;
        state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_ic1 = v2459;
        state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_ic2 = v2461;
        state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_power = v2469;
        state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic1 = v2479;
        state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic2 = v2481;
        state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic1 = v2495;
        state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic2 = v2497;
        state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_power = v2505;
        const Vector v2506 = Vector::IfLess(state.m_processor.m_core.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_processor.m_core.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v2507 = (state.m_processor.m_core.m_reducer.m_phase + v2506);
        const Vector v2508 = Vector::IfLess(v2507, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_processor.m_core.m_reducer.m_output, v2433);
        const Vector v2509 = v2507.Floor();
        const Vector v2510 = (v2507 - v2509);
        const Vector v2511 = Vector::IfLess(v2507, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v2507, v2510);
        const Vector v2512 = Vector::IfLess(state.m_processor.m_core.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v2508, v2433);
        state.m_processor.m_core.m_reducer.m_phase = v2511;
        state.m_processor.m_core.m_reducer.m_output = v2508;
        const Vector v2513 = (v2512 - state.m_processor.m_core.m_highPass.m_stage1.m_ic2);
        const Vector v2514 = (state.m_processor.m_core.m_highPass.m_stage1.m_a1 * state.m_processor.m_core.m_highPass.m_stage1.m_ic1);
        const Vector v2515 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_highPass.m_stage1.m_a2, v2513, v2514);
        const Vector v2516 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_highPass.m_stage1.m_a2, state.m_processor.m_core.m_highPass.m_stage1.m_ic1, state.m_processor.m_core.m_highPass.m_stage1.m_ic2);
        const Vector v2517 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_highPass.m_stage1.m_a3, v2513, v2516);
        const Vector v2518 = (-state.m_processor.m_core.m_highPass.m_stage1.m_k);
        const Vector v2519 = Vector::FusedMultiplyAdd(v2518, v2515, v2512);
        const Vector v2520 = (v2519 - v2517);
        const Vector v2521 = (-state.m_processor.m_core.m_highPass.m_stage1.m_ic1);
        const Vector v2522 = Vector::FusedMultiplyAdd(v2515, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2521);
        const Vector v2523 = (-state.m_processor.m_core.m_highPass.m_stage1.m_ic2);
        const Vector v2524 = Vector::FusedMultiplyAdd(v2517, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2523);
        const Vector v2529 = (v2520 - state.m_processor.m_core.m_highPass.m_stage2.m_ic2);
        const Vector v2530 = (state.m_processor.m_core.m_highPass.m_stage2.m_a1 * state.m_processor.m_core.m_highPass.m_stage2.m_ic1);
        const Vector v2531 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_highPass.m_stage2.m_a2, v2529, v2530);
        const Vector v2532 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_highPass.m_stage2.m_a2, state.m_processor.m_core.m_highPass.m_stage2.m_ic1, state.m_processor.m_core.m_highPass.m_stage2.m_ic2);
        const Vector v2533 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_highPass.m_stage2.m_a3, v2529, v2532);
        const Vector v2534 = (-state.m_processor.m_core.m_highPass.m_stage2.m_k);
        const Vector v2535 = Vector::FusedMultiplyAdd(v2534, v2531, v2520);
        const Vector v2536 = (v2535 - v2533);
        const Vector v2537 = (-state.m_processor.m_core.m_highPass.m_stage2.m_ic1);
        const Vector v2538 = Vector::FusedMultiplyAdd(v2531, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2537);
        const Vector v2539 = (-state.m_processor.m_core.m_highPass.m_stage2.m_ic2);
        const Vector v2540 = Vector::FusedMultiplyAdd(v2533, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2539);
        state.m_processor.m_core.m_highPass.m_stage1.m_ic1 = v2522;
        state.m_processor.m_core.m_highPass.m_stage1.m_ic2 = v2524;
        state.m_processor.m_core.m_highPass.m_stage2.m_ic1 = v2538;
        state.m_processor.m_core.m_highPass.m_stage2.m_ic2 = v2540;
        return v2536;
    }

};
