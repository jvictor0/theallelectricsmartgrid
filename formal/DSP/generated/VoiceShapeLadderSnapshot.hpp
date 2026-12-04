#pragma once

// Generated from DSP.VoiceShape.ladderSnapshot. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct VoiceShapeLadderSnapshot
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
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

    };

    struct Output
    {
        struct
        {
            Vector m_cutoff;
            Vector m_resonance;
            Vector m_gain;
        } m_lowPass;

        struct
        {
            struct
            {
                Vector m_k;
                Vector m_a1;
                Vector m_a2;
                Vector m_a3;
            } m_stage1;

            struct
            {
                Vector m_k;
                Vector m_a1;
                Vector m_a2;
                Vector m_a3;
            } m_stage2;

        } m_highPass;

        struct
        {
            Vector m_rate;
        } m_reducer;

    };

    template<typename State>
    static Output Process(State& state)
    {
        const Vector v1 = state.m_lowPass.m_saturation.m_gain;
        const Vector v38 = state.m_lowPass.m_cutoff;
        const Vector v39 = state.m_lowPass.m_requestedResonance;
        const Vector v40 = state.m_highPass.m_stage1.m_k;
        const Vector v41 = state.m_highPass.m_stage1.m_a1;
        const Vector v42 = state.m_highPass.m_stage1.m_a2;
        const Vector v43 = state.m_highPass.m_stage1.m_a3;
        const Vector v46 = state.m_highPass.m_stage2.m_k;
        const Vector v47 = state.m_highPass.m_stage2.m_a1;
        const Vector v48 = state.m_highPass.m_stage2.m_a2;
        const Vector v49 = state.m_highPass.m_stage2.m_a3;
        const Vector v54 = state.m_reducer.m_freq;
        Output output;
        output.m_lowPass.m_cutoff = v38;
        output.m_lowPass.m_resonance = v39;
        output.m_lowPass.m_gain = v1;
        output.m_highPass.m_stage1.m_k = v40;
        output.m_highPass.m_stage1.m_a1 = v41;
        output.m_highPass.m_stage1.m_a2 = v42;
        output.m_highPass.m_stage1.m_a3 = v43;
        output.m_highPass.m_stage2.m_k = v46;
        output.m_highPass.m_stage2.m_a1 = v47;
        output.m_highPass.m_stage2.m_a2 = v48;
        output.m_highPass.m_stage2.m_a3 = v49;
        output.m_reducer.m_rate = v54;
        return output;
    }

};
