#pragma once

// Generated from DSP.NaiveReuppingLadder.Runtime.process. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "Math.hpp"

#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct NaiveReuppingLadderCoreGeneric
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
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
    };

    struct Input
    {
        Vector m_x;
    };

    struct Output
    {
        Vector m_x;
    };

    State m_state;
    Output m_output;

    void Process(Input& input)
    {
        const Vector v0 = (m_state.m_referencePowerGain * m_state.m_inputEnvelope.m_power);
        const Vector v1 = (m_state.m_feedbackEnvelope.m_power - v0);
        const Vector v2 = (m_state.m_referencePowerGain * m_state.m_inputEnvelope.m_power);
        const Vector v3 = (m_state.m_feedbackEnvelope.m_power - v2);
        const Vector v4 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1, v3, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v5 = (m_state.m_inputEnvelope.m_power + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xabcc76p-50f : 0x15798ec0000000p-79)));
        const Vector v6 = (v4 / v5);
        const Vector v7 = (m_state.m_dampingScale * v6);
        const Vector v8 = (v7 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v9 = (m_state.m_baseFeedback / v8);
        const Vector v10 = (v9 * m_state.m_stage4);
        const Vector v11 = (input.m_x - v10);
        const Vector v12 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - m_state.m_alpha);
        const Vector v13 = (v12 * m_state.m_stage1);
        const Vector v14 = Vector::FusedMultiplyAdd(m_state.m_alpha, v11, v13);
        const Vector v15 = (v14 * m_state.m_saturation.m_gain);
        m_state.m_stage1 = v14;
        const Vector v16 = (v15 * v15);
        const Vector v17 = (v15 * (v16 + Vector::Splat(27)));
        const Vector v18 = Vector::FusedMultiplyAdd(v15 * Vector::Splat(9), v15, Vector::Splat(27));
        const Vector v19 = (v17 / v18);
        const Vector v20 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v19));
        const Vector v21 = (v20 / m_state.m_saturation.m_tanhGain);
        const Vector v22 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - m_state.m_alpha);
        const Vector v23 = (v22 * m_state.m_stage2);
        const Vector v24 = Vector::FusedMultiplyAdd(m_state.m_alpha, v21, v23);
        const Vector v25 = (v24 * m_state.m_saturation.m_gain);
        m_state.m_stage2 = v24;
        const Vector v26 = (v25 * v25);
        const Vector v27 = (v25 * (v26 + Vector::Splat(27)));
        const Vector v28 = Vector::FusedMultiplyAdd(v25 * Vector::Splat(9), v25, Vector::Splat(27));
        const Vector v29 = (v27 / v28);
        const Vector v30 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v29));
        const Vector v31 = (v30 / m_state.m_saturation.m_tanhGain);
        const Vector v32 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - m_state.m_alpha);
        const Vector v33 = (v32 * m_state.m_stage3);
        const Vector v34 = Vector::FusedMultiplyAdd(m_state.m_alpha, v31, v33);
        const Vector v35 = (v34 * m_state.m_saturation.m_gain);
        m_state.m_stage3 = v34;
        const Vector v36 = (v35 * v35);
        const Vector v37 = (v35 * (v36 + Vector::Splat(27)));
        const Vector v38 = Vector::FusedMultiplyAdd(v35 * Vector::Splat(9), v35, Vector::Splat(27));
        const Vector v39 = (v37 / v38);
        const Vector v40 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v39));
        const Vector v41 = (v40 / m_state.m_saturation.m_tanhGain);
        const Vector v42 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - m_state.m_alpha);
        const Vector v43 = (v42 * m_state.m_stage4);
        const Vector v44 = Vector::FusedMultiplyAdd(m_state.m_alpha, v41, v43);
        const Vector v45 = (v44 * m_state.m_saturation.m_gain);
        const Vector v46 = (v45 * v45);
        const Vector v47 = (v45 * (v46 + Vector::Splat(27)));
        const Vector v48 = Vector::FusedMultiplyAdd(v45 * Vector::Splat(9), v45, Vector::Splat(27));
        const Vector v49 = (v47 / v48);
        const Vector v50 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v49));
        const Vector v51 = (v50 / m_state.m_saturation.m_tanhGain);
        const Vector v52 = (v9 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v53 = (v51 * v52);
        m_output.m_x = v53;
        const Vector v54 = (input.m_x - m_state.m_inputEnvelope.m_stage1.m_ic2);
        const Vector v55 = (m_state.m_inputEnvelope.m_stage1.m_a1 * m_state.m_inputEnvelope.m_stage1.m_ic1);
        const Vector v56 = Vector::FusedMultiplyAdd(m_state.m_inputEnvelope.m_stage1.m_a2, v54, v55);
        const Vector v57 = Vector::FusedMultiplyAdd(m_state.m_inputEnvelope.m_stage1.m_a2, m_state.m_inputEnvelope.m_stage1.m_ic1, m_state.m_inputEnvelope.m_stage1.m_ic2);
        const Vector v58 = Vector::FusedMultiplyAdd(m_state.m_inputEnvelope.m_stage1.m_a3, v54, v57);
        const Vector v62 = (-m_state.m_inputEnvelope.m_stage1.m_ic1);
        const Vector v63 = Vector::FusedMultiplyAdd(v56, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v62);
        m_state.m_inputEnvelope.m_stage1.m_ic1 = v63;
        const Vector v64 = (-m_state.m_inputEnvelope.m_stage1.m_ic2);
        const Vector v65 = Vector::FusedMultiplyAdd(v58, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v64);
        m_state.m_inputEnvelope.m_stage1.m_ic2 = v65;
        const Vector v70 = (v56 - m_state.m_inputEnvelope.m_stage2.m_ic2);
        const Vector v71 = (m_state.m_inputEnvelope.m_stage2.m_a1 * m_state.m_inputEnvelope.m_stage2.m_ic1);
        const Vector v72 = Vector::FusedMultiplyAdd(m_state.m_inputEnvelope.m_stage2.m_a2, v70, v71);
        const Vector v73 = Vector::FusedMultiplyAdd(m_state.m_inputEnvelope.m_stage2.m_a2, m_state.m_inputEnvelope.m_stage2.m_ic1, m_state.m_inputEnvelope.m_stage2.m_ic2);
        const Vector v74 = Vector::FusedMultiplyAdd(m_state.m_inputEnvelope.m_stage2.m_a3, v70, v73);
        const Vector v78 = (-m_state.m_inputEnvelope.m_stage2.m_ic1);
        const Vector v79 = Vector::FusedMultiplyAdd(v72, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v78);
        m_state.m_inputEnvelope.m_stage2.m_ic1 = v79;
        const Vector v80 = (-m_state.m_inputEnvelope.m_stage2.m_ic2);
        const Vector v81 = Vector::FusedMultiplyAdd(v74, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v80);
        m_state.m_inputEnvelope.m_stage2.m_ic2 = v81;
        const Vector v86 = (v72 * v72);
        const Vector v87 = (v86 - m_state.m_inputEnvelope.m_power);
        const Vector v88 = (m_state.m_inputEnvelope.m_powerAlpha * v87);
        const Vector v89 = (m_state.m_inputEnvelope.m_power + v88);
        m_state.m_inputEnvelope.m_power = v89;
        const Vector v90 = (v44 - m_state.m_feedbackEnvelope.m_stage1.m_ic2);
        m_state.m_stage4 = v44;
        const Vector v91 = (m_state.m_feedbackEnvelope.m_stage1.m_a1 * m_state.m_feedbackEnvelope.m_stage1.m_ic1);
        const Vector v92 = Vector::FusedMultiplyAdd(m_state.m_feedbackEnvelope.m_stage1.m_a2, v90, v91);
        const Vector v93 = Vector::FusedMultiplyAdd(m_state.m_feedbackEnvelope.m_stage1.m_a2, m_state.m_feedbackEnvelope.m_stage1.m_ic1, m_state.m_feedbackEnvelope.m_stage1.m_ic2);
        const Vector v94 = Vector::FusedMultiplyAdd(m_state.m_feedbackEnvelope.m_stage1.m_a3, v90, v93);
        const Vector v98 = (-m_state.m_feedbackEnvelope.m_stage1.m_ic1);
        const Vector v99 = Vector::FusedMultiplyAdd(v92, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v98);
        m_state.m_feedbackEnvelope.m_stage1.m_ic1 = v99;
        const Vector v100 = (-m_state.m_feedbackEnvelope.m_stage1.m_ic2);
        const Vector v101 = Vector::FusedMultiplyAdd(v94, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v100);
        m_state.m_feedbackEnvelope.m_stage1.m_ic2 = v101;
        const Vector v106 = (v92 - m_state.m_feedbackEnvelope.m_stage2.m_ic2);
        const Vector v107 = (m_state.m_feedbackEnvelope.m_stage2.m_a1 * m_state.m_feedbackEnvelope.m_stage2.m_ic1);
        const Vector v108 = Vector::FusedMultiplyAdd(m_state.m_feedbackEnvelope.m_stage2.m_a2, v106, v107);
        const Vector v109 = Vector::FusedMultiplyAdd(m_state.m_feedbackEnvelope.m_stage2.m_a2, m_state.m_feedbackEnvelope.m_stage2.m_ic1, m_state.m_feedbackEnvelope.m_stage2.m_ic2);
        const Vector v110 = Vector::FusedMultiplyAdd(m_state.m_feedbackEnvelope.m_stage2.m_a3, v106, v109);
        const Vector v114 = (-m_state.m_feedbackEnvelope.m_stage2.m_ic1);
        const Vector v115 = Vector::FusedMultiplyAdd(v108, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v114);
        m_state.m_feedbackEnvelope.m_stage2.m_ic1 = v115;
        const Vector v116 = (-m_state.m_feedbackEnvelope.m_stage2.m_ic2);
        const Vector v117 = Vector::FusedMultiplyAdd(v110, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v116);
        m_state.m_feedbackEnvelope.m_stage2.m_ic2 = v117;
        const Vector v122 = (v108 * v108);
        const Vector v123 = (v122 - m_state.m_feedbackEnvelope.m_power);
        const Vector v124 = (m_state.m_feedbackEnvelope.m_powerAlpha * v123);
        const Vector v125 = (m_state.m_feedbackEnvelope.m_power + v124);
        m_state.m_feedbackEnvelope.m_power = v125;
    }

    // Coefficients generated from DSP.NaiveReuppingLadder.Runtime.tuneCertified.
    //

    struct LogicalSpec
    {
        Vector m_cutoff;
        Vector m_resonance;
        Vector m_gain;
    };

    void ComputeCoefficients(const LogicalSpec& spec)
    {
        const Vector v0 = Vector::IfLess(spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1 = (v0 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v2 = Math4096::Sin2pi(v1);
        const Vector v3 = (v2 * v2);
        const Vector v4 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v3);
        const Vector v5 = v4.Sqrt();
        const Vector v6 = (v2 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v7 = (v5 - v2);
        const Vector v8 = (v6 * v7);
        const Vector v106 = (spec.m_gain * spec.m_gain);
        const Vector v107 = (spec.m_gain * (v106 + Vector::Splat(27)));
        const Vector v108 = Vector::FusedMultiplyAdd(spec.m_gain * Vector::Splat(9), spec.m_gain, Vector::Splat(27));
        const Vector v109 = (v107 / v108);
        const Vector v110 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v109));
        const Vector v380 = Vector::IfLess(spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v381 = (v380 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v382 = Math4096::Sin2pi(v381);
        const Vector v383 = (v382 * v382);
        const Vector v384 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v383);
        const Vector v385 = v384.Sqrt();
        const Vector v389 = (v382 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v390 = (v385 + v382);
        const Vector v391 = (v389 * v390);
        const Vector v400 = (v391 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v401 = (v391 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v402 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v400, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v401);
        const Vector v403 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v402);
        const Vector v404 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v402);
        const Vector v405 = (v403 * v404);
        const Vector v406 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)) * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)));
        const Vector v407 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v406);
        const Vector v408 = (v402 * v402);
        const Vector v409 = (v408 * v407);
        const Vector v410 = Vector::IfLess(v405, v409, v409, v405);
        const Vector v411 = v410.Sqrt();
        const Vector v412 = (v402 / v411);
        const Vector v433 = (v412 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v434 = Vector::FusedMultiplyAdd(v412, v433, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v435 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v434);
        const Vector v437 = Vector::IfLess(spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v438 = (v437 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v439 = Math4096::Sin2pi(v438);
        const Vector v440 = (v439 * v439);
        const Vector v441 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v440);
        const Vector v442 = v441.Sqrt();
        const Vector v446 = (v439 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v447 = (v442 + v439);
        const Vector v448 = (v446 * v447);
        const Vector v457 = (v448 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v458 = (v448 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v459 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v457, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v458);
        const Vector v460 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v459);
        const Vector v461 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v459);
        const Vector v462 = (v460 * v461);
        const Vector v463 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)) * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)));
        const Vector v464 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v463);
        const Vector v465 = (v459 * v459);
        const Vector v466 = (v465 * v464);
        const Vector v467 = Vector::IfLess(v462, v466, v466, v462);
        const Vector v468 = v467.Sqrt();
        const Vector v469 = (v459 / v468);
        const Vector v490 = (v469 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v491 = Vector::FusedMultiplyAdd(v469, v490, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v492 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v491);
        const Vector v493 = (v469 * v492);
        const Vector v494 = Vector::IfLess(spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v495 = (v494 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v496 = Math4096::Sin2pi(v495);
        const Vector v497 = (v496 * v496);
        const Vector v498 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v497);
        const Vector v499 = v498.Sqrt();
        const Vector v503 = (v496 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v504 = (v499 + v496);
        const Vector v505 = (v503 * v504);
        const Vector v514 = (v505 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v515 = (v505 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v516 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v514, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v515);
        const Vector v517 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v516);
        const Vector v518 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v516);
        const Vector v519 = (v517 * v518);
        const Vector v520 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)) * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)));
        const Vector v521 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v520);
        const Vector v522 = (v516 * v516);
        const Vector v523 = (v522 * v521);
        const Vector v524 = Vector::IfLess(v519, v523, v523, v519);
        const Vector v525 = v524.Sqrt();
        const Vector v526 = (v516 / v525);
        const Vector v547 = (v526 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v548 = Vector::FusedMultiplyAdd(v526, v547, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v549 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v548);
        const Vector v550 = (v526 * v549);
        const Vector v551 = (v526 * v550);
        const Vector v723 = Vector::IfLess(spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v724 = (v723 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v725 = Math4096::Sin2pi(v724);
        const Vector v726 = (v725 * v725);
        const Vector v727 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v726);
        const Vector v728 = v727.Sqrt();
        const Vector v732 = (v725 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v733 = (v728 + v725);
        const Vector v734 = (v732 * v733);
        const Vector v743 = (v734 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v744 = (v734 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v745 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v743, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v744);
        const Vector v746 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v745);
        const Vector v747 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v745);
        const Vector v748 = (v746 * v747);
        const Vector v749 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)) * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)));
        const Vector v750 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v749);
        const Vector v751 = (v745 * v745);
        const Vector v752 = (v751 * v750);
        const Vector v753 = Vector::IfLess(v748, v752, v752, v748);
        const Vector v754 = v753.Sqrt();
        const Vector v755 = (v745 / v754);
        const Vector v776 = (v755 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v777 = Vector::FusedMultiplyAdd(v755, v776, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v778 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v777);
        const Vector v780 = Vector::IfLess(spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v781 = (v780 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v782 = Math4096::Sin2pi(v781);
        const Vector v783 = (v782 * v782);
        const Vector v784 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v783);
        const Vector v785 = v784.Sqrt();
        const Vector v789 = (v782 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v790 = (v785 + v782);
        const Vector v791 = (v789 * v790);
        const Vector v800 = (v791 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v801 = (v791 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v802 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v800, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v801);
        const Vector v803 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v802);
        const Vector v804 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v802);
        const Vector v805 = (v803 * v804);
        const Vector v806 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)) * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)));
        const Vector v807 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v806);
        const Vector v808 = (v802 * v802);
        const Vector v809 = (v808 * v807);
        const Vector v810 = Vector::IfLess(v805, v809, v809, v805);
        const Vector v811 = v810.Sqrt();
        const Vector v812 = (v802 / v811);
        const Vector v833 = (v812 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v834 = Vector::FusedMultiplyAdd(v812, v833, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v835 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v834);
        const Vector v836 = (v812 * v835);
        const Vector v837 = Vector::IfLess(spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v838 = (v837 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v839 = Math4096::Sin2pi(v838);
        const Vector v840 = (v839 * v839);
        const Vector v841 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v840);
        const Vector v842 = v841.Sqrt();
        const Vector v846 = (v839 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v847 = (v842 + v839);
        const Vector v848 = (v846 * v847);
        const Vector v857 = (v848 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v858 = (v848 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v859 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v857, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v858);
        const Vector v860 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v859);
        const Vector v861 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v859);
        const Vector v862 = (v860 * v861);
        const Vector v863 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)) * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)));
        const Vector v864 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v863);
        const Vector v865 = (v859 * v859);
        const Vector v866 = (v865 * v864);
        const Vector v867 = Vector::IfLess(v862, v866, v866, v862);
        const Vector v868 = v867.Sqrt();
        const Vector v869 = (v859 / v868);
        const Vector v890 = (v869 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v891 = Vector::FusedMultiplyAdd(v869, v890, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v892 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v891);
        const Vector v893 = (v869 * v892);
        const Vector v894 = (v869 * v893);
        const Vector v1062 = Vector::IfLess(spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1063 = (v1062 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1064 = Math4096::Sin2pi(v1063);
        const Vector v1095 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xdeb5a0p-25f : 0x1bd6b403814bc9p-54)) / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-21f : 0x1921fb54442d18p-50)));
        const Vector v1096 = (v1064 * v1095);
        const Vector v1172 = Vector::IfLess(spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1173 = (v1172 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1174 = Math4096::Sin2pi(v1173);
        const Vector v1175 = (v1174 * v1174);
        const Vector v1176 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1175);
        const Vector v1177 = v1176.Sqrt();
        const Vector v1181 = (v1174 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v1182 = (v1177 + v1174);
        const Vector v1183 = (v1181 * v1182);
        const Vector v1192 = (v1183 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1193 = (v1183 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1194 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1192, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1193);
        const Vector v1195 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1194);
        const Vector v1196 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1194);
        const Vector v1197 = (v1195 * v1196);
        const Vector v1198 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)) * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)));
        const Vector v1199 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1198);
        const Vector v1200 = (v1194 * v1194);
        const Vector v1201 = (v1200 * v1199);
        const Vector v1202 = Vector::IfLess(v1197, v1201, v1201, v1197);
        const Vector v1203 = v1202.Sqrt();
        const Vector v1204 = (v1194 / v1203);
        const Vector v1225 = (v1204 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1226 = Vector::FusedMultiplyAdd(v1204, v1225, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1227 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1226);
        const Vector v1229 = Vector::IfLess(spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1230 = (v1229 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1231 = Math4096::Sin2pi(v1230);
        const Vector v1232 = (v1231 * v1231);
        const Vector v1233 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1232);
        const Vector v1234 = v1233.Sqrt();
        const Vector v1238 = (v1231 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v1239 = (v1234 + v1231);
        const Vector v1240 = (v1238 * v1239);
        const Vector v1249 = (v1240 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1250 = (v1240 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1251 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1249, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1250);
        const Vector v1252 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1251);
        const Vector v1253 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1251);
        const Vector v1254 = (v1252 * v1253);
        const Vector v1255 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)) * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)));
        const Vector v1256 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1255);
        const Vector v1257 = (v1251 * v1251);
        const Vector v1258 = (v1257 * v1256);
        const Vector v1259 = Vector::IfLess(v1254, v1258, v1258, v1254);
        const Vector v1260 = v1259.Sqrt();
        const Vector v1261 = (v1251 / v1260);
        const Vector v1282 = (v1261 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1283 = Vector::FusedMultiplyAdd(v1261, v1282, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1284 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1283);
        const Vector v1285 = (v1261 * v1284);
        const Vector v1286 = Vector::IfLess(spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1287 = (v1286 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1288 = Math4096::Sin2pi(v1287);
        const Vector v1289 = (v1288 * v1288);
        const Vector v1290 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1289);
        const Vector v1291 = v1290.Sqrt();
        const Vector v1295 = (v1288 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v1296 = (v1291 + v1288);
        const Vector v1297 = (v1295 * v1296);
        const Vector v1306 = (v1297 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1307 = (v1297 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1308 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1306, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1307);
        const Vector v1309 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1308);
        const Vector v1310 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1308);
        const Vector v1311 = (v1309 * v1310);
        const Vector v1312 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)) * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)));
        const Vector v1313 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1312);
        const Vector v1314 = (v1308 * v1308);
        const Vector v1315 = (v1314 * v1313);
        const Vector v1316 = Vector::IfLess(v1311, v1315, v1315, v1311);
        const Vector v1317 = v1316.Sqrt();
        const Vector v1318 = (v1308 / v1317);
        const Vector v1339 = (v1318 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1340 = Vector::FusedMultiplyAdd(v1318, v1339, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1341 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1340);
        const Vector v1342 = (v1318 * v1341);
        const Vector v1343 = (v1318 * v1342);
        const Vector v1515 = Vector::IfLess(spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1516 = (v1515 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1517 = Math4096::Sin2pi(v1516);
        const Vector v1518 = (v1517 * v1517);
        const Vector v1519 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1518);
        const Vector v1520 = v1519.Sqrt();
        const Vector v1524 = (v1517 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v1525 = (v1520 + v1517);
        const Vector v1526 = (v1524 * v1525);
        const Vector v1535 = (v1526 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1536 = (v1526 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1537 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1535, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1536);
        const Vector v1538 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1537);
        const Vector v1539 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1537);
        const Vector v1540 = (v1538 * v1539);
        const Vector v1541 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)) * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)));
        const Vector v1542 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1541);
        const Vector v1543 = (v1537 * v1537);
        const Vector v1544 = (v1543 * v1542);
        const Vector v1545 = Vector::IfLess(v1540, v1544, v1544, v1540);
        const Vector v1546 = v1545.Sqrt();
        const Vector v1547 = (v1537 / v1546);
        const Vector v1568 = (v1547 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1569 = Vector::FusedMultiplyAdd(v1547, v1568, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1570 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1569);
        const Vector v1572 = Vector::IfLess(spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1573 = (v1572 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1574 = Math4096::Sin2pi(v1573);
        const Vector v1575 = (v1574 * v1574);
        const Vector v1576 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1575);
        const Vector v1577 = v1576.Sqrt();
        const Vector v1581 = (v1574 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v1582 = (v1577 + v1574);
        const Vector v1583 = (v1581 * v1582);
        const Vector v1592 = (v1583 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1593 = (v1583 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1594 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1592, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1593);
        const Vector v1595 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1594);
        const Vector v1596 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1594);
        const Vector v1597 = (v1595 * v1596);
        const Vector v1598 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)) * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)));
        const Vector v1599 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1598);
        const Vector v1600 = (v1594 * v1594);
        const Vector v1601 = (v1600 * v1599);
        const Vector v1602 = Vector::IfLess(v1597, v1601, v1601, v1597);
        const Vector v1603 = v1602.Sqrt();
        const Vector v1604 = (v1594 / v1603);
        const Vector v1625 = (v1604 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1626 = Vector::FusedMultiplyAdd(v1604, v1625, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1627 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1626);
        const Vector v1628 = (v1604 * v1627);
        const Vector v1629 = Vector::IfLess(spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1630 = (v1629 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1631 = Math4096::Sin2pi(v1630);
        const Vector v1632 = (v1631 * v1631);
        const Vector v1633 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1632);
        const Vector v1634 = v1633.Sqrt();
        const Vector v1638 = (v1631 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v1639 = (v1634 + v1631);
        const Vector v1640 = (v1638 * v1639);
        const Vector v1649 = (v1640 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1650 = (v1640 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1651 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1649, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1650);
        const Vector v1652 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1651);
        const Vector v1653 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1651);
        const Vector v1654 = (v1652 * v1653);
        const Vector v1655 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)) * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f2788p-15f : 0x13e4f10125eab4p-44)));
        const Vector v1656 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1655);
        const Vector v1657 = (v1651 * v1651);
        const Vector v1658 = (v1657 * v1656);
        const Vector v1659 = Vector::IfLess(v1654, v1658, v1658, v1654);
        const Vector v1660 = v1659.Sqrt();
        const Vector v1661 = (v1651 / v1660);
        const Vector v1682 = (v1661 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1683 = Vector::FusedMultiplyAdd(v1661, v1682, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1684 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1683);
        const Vector v1685 = (v1661 * v1684);
        const Vector v1686 = (v1661 * v1685);
        const Vector v1854 = Vector::IfLess(spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1855 = (v1854 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1856 = Math4096::Sin2pi(v1855);
        const Vector v1887 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xdeb5a0p-25f : 0x1bd6b403814bc9p-54)) / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-21f : 0x1921fb54442d18p-50)));
        const Vector v1888 = (v1856 * v1887);
        const Vector v1907 = Vector::IfLess(spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1908 = (v1907 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1909 = Math4096::Sin2pi(v1908);
        const Vector v1910 = (v1909 * v1909);
        const Vector v1911 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1910);
        const Vector v1912 = v1911.Sqrt();
        const Vector v1913 = (v1909 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v1914 = (v1912 - v1909);
        const Vector v1915 = (v1913 * v1914);
        const Vector v1942 = (spec.m_gain * spec.m_gain);
        const Vector v1943 = (spec.m_gain * (v1942 + Vector::Splat(27)));
        const Vector v1944 = Vector::FusedMultiplyAdd(spec.m_gain * Vector::Splat(9), spec.m_gain, Vector::Splat(27));
        const Vector v1945 = (v1943 / v1944);
        const Vector v1946 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v1945));
        const Vector v1947 = (spec.m_gain / v1946);
        const Vector v1948 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v1915);
        const Vector v1949 = (v1915 / v1948);
        const Vector v1950 = (v1949 * v1947);
        const Vector v1951 = (v1950 * v1950);
        const Vector v1952 = (v1951 * v1951);
        const Vector v1953 = (v1952 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xabcc77p-50f : 0x15798ee2308c3ap-79)));
        const Vector v1954 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xe66666p-24f : 0x1ccccccccccccdp-53)) / v1953);
        const Vector v1955 = (spec.m_resonance * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
        const Vector v1956 = (spec.m_resonance * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
        const Vector v1957 = Vector::IfLess(v1954, v1955, v1954, v1956);
        const Vector v1960 = Vector::IfLess(spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1961 = (v1960 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1962 = Math4096::Sin2pi(v1961);
        const Vector v1963 = (v1962 * v1962);
        const Vector v1964 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1963);
        const Vector v1965 = v1964.Sqrt();
        const Vector v1966 = (v1962 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v1967 = (v1965 - v1962);
        const Vector v1968 = (v1966 * v1967);
        const Vector v1969 = (v1962 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v1970 = (v1965 + v1962);
        const Vector v1971 = (v1969 * v1970);
        const Vector v1972 = (v1971 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v1973 = Vector::IfLess(v1971, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v1971);
        const Vector v1974 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) / v1973);
        const Vector v1975 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1974);
        const Vector v1976 = (v1975 * v1975);
        const Vector v1977 = (v1972 * v1972);
        const Vector v1978 = (v1976 * v1976);
        const Vector v1979 = Vector::IfLess(v1971, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v1977, v1978);
        const Vector v1995 = (spec.m_gain * spec.m_gain);
        const Vector v1996 = (spec.m_gain * (v1995 + Vector::Splat(27)));
        const Vector v1997 = Vector::FusedMultiplyAdd(spec.m_gain * Vector::Splat(9), spec.m_gain, Vector::Splat(27));
        const Vector v1998 = (v1996 / v1997);
        const Vector v1999 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v1998));
        const Vector v2000 = (spec.m_gain / v1999);
        const Vector v2001 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v1968);
        const Vector v2002 = (v1968 / v2001);
        const Vector v2003 = (v2002 * v2000);
        const Vector v2004 = (v2003 * v2003);
        const Vector v2005 = (v2004 * v2004);
        const Vector v2006 = (v2005 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xabcc77p-50f : 0x15798ee2308c3ap-79)));
        const Vector v2007 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xe66666p-24f : 0x1ccccccccccccdp-53)) / v2006);
        const Vector v2008 = (spec.m_resonance * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
        const Vector v2009 = (spec.m_resonance * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
        const Vector v2010 = Vector::IfLess(v2007, v2008, v2007, v2009);
        const Vector v2011 = (v1979 - v2010);
        const Vector v2012 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2011);
        const Vector v2013 = (v2012 * v2012);
        const Vector v2049 = (spec.m_gain * spec.m_gain);
        const Vector v2050 = (spec.m_gain * (v2049 + Vector::Splat(27)));
        const Vector v2051 = Vector::FusedMultiplyAdd(spec.m_gain * Vector::Splat(9), spec.m_gain, Vector::Splat(27));
        const Vector v2052 = (v2050 / v2051);
        const Vector v2053 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2052));
        const Vector v2054 = (spec.m_gain / v2053);
        const Vector v2067 = (v2054 * v2054);
        const Vector v2068 = (v2067 * v2054);
        const Vector v2069 = (v2068 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd1b717p-37f : 0x1a36e2e0000000p-66)));
        const Vector v2070 = Vector::IfLess(spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), spec.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v2176 = spec.m_gain;
        const Vector v2177 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const Vector v2178 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const Vector v2179 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const Vector v2180 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const Vector v2181 = spec.m_resonance;
        m_state.m_alpha = v8;
        m_state.m_saturation.m_gain = v2176;
        m_state.m_saturation.m_tanhGain = v110;
        m_state.m_inputEnvelope.m_stage1.m_k = v2177;
        m_state.m_inputEnvelope.m_stage1.m_a1 = v435;
        m_state.m_inputEnvelope.m_stage1.m_a2 = v493;
        m_state.m_inputEnvelope.m_stage1.m_a3 = v551;
        m_state.m_inputEnvelope.m_stage2.m_k = v2178;
        m_state.m_inputEnvelope.m_stage2.m_a1 = v778;
        m_state.m_inputEnvelope.m_stage2.m_a2 = v836;
        m_state.m_inputEnvelope.m_stage2.m_a3 = v894;
        m_state.m_inputEnvelope.m_powerAlpha = v1096;
        m_state.m_feedbackEnvelope.m_stage1.m_k = v2179;
        m_state.m_feedbackEnvelope.m_stage1.m_a1 = v1227;
        m_state.m_feedbackEnvelope.m_stage1.m_a2 = v1285;
        m_state.m_feedbackEnvelope.m_stage1.m_a3 = v1343;
        m_state.m_feedbackEnvelope.m_stage2.m_k = v2180;
        m_state.m_feedbackEnvelope.m_stage2.m_a1 = v1570;
        m_state.m_feedbackEnvelope.m_stage2.m_a2 = v1628;
        m_state.m_feedbackEnvelope.m_stage2.m_a3 = v1686;
        m_state.m_feedbackEnvelope.m_powerAlpha = v1888;
        m_state.m_baseFeedback = v1957;
        m_state.m_referencePowerGain = v2013;
        m_state.m_dampingScale = v2069;
        m_state.m_cutoff = v2070;
        m_state.m_requestedResonance = v2181;
    }

    // Snapshot generated from DSP.NaiveReuppingLadder.Runtime.snapshot.
    //

    struct Snapshot
    {
        Vector m_cutoff;
        Vector m_resonance;
        Vector m_gain;
    };

    Snapshot MakeSnapshot() const
    {
        Snapshot result{};
        result.m_cutoff = m_state.m_cutoff;
        result.m_resonance = m_state.m_requestedResonance;
        result.m_gain = m_state.m_saturation.m_gain;
        return result;
    }

    // Reset generated from DSP.NaiveReuppingLadder.Runtime.reset.
    //

    void Reset()
    {
        const Vector v0 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v1 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v2 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v3 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v4 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v5 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v6 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v7 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v8 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v9 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v10 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v11 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v12 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v13 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v14 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        m_state.m_stage1 = v1;
        m_state.m_stage2 = v2;
        m_state.m_stage3 = v3;
        m_state.m_stage4 = v4;
        m_state.m_inputEnvelope.m_stage1.m_ic1 = v5;
        m_state.m_inputEnvelope.m_stage1.m_ic2 = v6;
        m_state.m_inputEnvelope.m_stage2.m_ic1 = v7;
        m_state.m_inputEnvelope.m_stage2.m_ic2 = v8;
        m_state.m_inputEnvelope.m_power = v9;
        m_state.m_feedbackEnvelope.m_stage1.m_ic1 = v10;
        m_state.m_feedbackEnvelope.m_stage1.m_ic2 = v11;
        m_state.m_feedbackEnvelope.m_stage2.m_ic1 = v12;
        m_state.m_feedbackEnvelope.m_stage2.m_ic2 = v13;
        m_state.m_feedbackEnvelope.m_power = v14;
        m_output.m_x = v0;
    }

};
