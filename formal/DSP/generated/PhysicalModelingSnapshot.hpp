#pragma once

// Generated from DSP.PhysicalModeling.snapshot. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "CircularBuffer.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct PhysicalModelingSnapshot
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        struct
        {
            struct
            {
                MultiChannelNumber<std::uint32_t, Size> m_bits;
            } m_noise;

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
                } m_svf;

                Vector m_cosine;
                Vector m_sine;
                Vector m_blend;
            } m_svf;

            struct
            {
                Vector m_previous;
                Vector m_mapped;
            } m_q;

            struct
            {
                Vector m_phase;
                Vector m_output;
                Vector m_freq;
            } m_reducer;

        } m_exciter;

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
            } m_core;

            Vector m_gain;
        } m_outputFilter;

        struct
        {
            CircularBufferGeneric<Number, Size, 16384> m_ring;
            struct
            {
                struct
                {
                    WideVector m_frequency;
                    WideVector m_feedbackSign;
                    WideVector m_log2DecaySeconds;
                    WideVector m_dampOctaves;
                    double m_sampleRate;
                } m_requested;

                struct
                {
                    WideVector m_frequency;
                    WideVector m_feedbackSign;
                    WideVector m_log2DecaySeconds;
                    WideVector m_dampOctaves;
                    double m_sampleRate;
                } m_accepted;

                struct
                {
                    struct
                    {
                        struct
                        {
                            WideVector m_delay;
                            WideVector m_a;
                            WideVector m_b;
                            WideVector m_r;
                            WideVector m_delayGain;
                            WideVector m_g;
                            WideVector m_k;
                            WideVector m_h;
                            WideVector m_gain;
                            WideVector m_sign;
                            WideVector m_bypass;
                        } m_coefficients;

                        struct
                        {
                            WideVector m_allpass;
                            WideVector m_ic1;
                            WideVector m_ic2;
                        } m_memory;

                    } m_core;

                    MultiChannelNumber<std::uint32_t, Size> m_ages;
                } m_first;

                struct
                {
                    struct
                    {
                        struct
                        {
                            WideVector m_delay;
                            WideVector m_a;
                            WideVector m_b;
                            WideVector m_r;
                            WideVector m_delayGain;
                            WideVector m_g;
                            WideVector m_k;
                            WideVector m_h;
                            WideVector m_gain;
                            WideVector m_sign;
                            WideVector m_bypass;
                        } m_coefficients;

                        struct
                        {
                            WideVector m_allpass;
                            WideVector m_ic1;
                            WideVector m_ic2;
                        } m_memory;

                    } m_core;

                    MultiChannelNumber<std::uint32_t, Size> m_ages;
                } m_second;

                double m_mix;
                double m_increment;
                bool m_initialized;
                bool m_pending;
                bool m_active;
            } m_controller;

        } m_comb;

    };

    struct Output
    {
        struct
        {
            struct
            {
                Vector m_k;
                Vector m_a1;
                Vector m_a2;
                Vector m_a3;
            } m_svf;

            Vector m_low;
            Vector m_band;
            Vector m_high;
        } m_exciter;

        struct
        {
            Vector m_k;
            Vector m_a1;
            Vector m_a2;
            Vector m_a3;
        } m_outputFilter;

        struct
        {
            struct
            {
                WideVector m_delay;
                WideVector m_a;
                WideVector m_b;
                WideVector m_r;
                WideVector m_delayGain;
                WideVector m_g;
                WideVector m_k;
                WideVector m_h;
                WideVector m_gain;
                WideVector m_sign;
                WideVector m_bypass;
            } m_first;

            struct
            {
                WideVector m_delay;
                WideVector m_a;
                WideVector m_b;
                WideVector m_r;
                WideVector m_delayGain;
                WideVector m_g;
                WideVector m_k;
                WideVector m_h;
                WideVector m_gain;
                WideVector m_sign;
                WideVector m_bypass;
            } m_second;

            WideVector m_mix;
        } m_comb;

        struct
        {
            Vector m_rate;
        } m_reducer;

        Vector m_excitationGain;
    };

    template<typename State>
    static Output Process(State& state)
    {
        const Vector v1 = state.m_exciter.m_svf.m_svf.m_k;
        const Vector v2 = state.m_exciter.m_svf.m_svf.m_a1;
        const Vector v3 = state.m_exciter.m_svf.m_svf.m_a2;
        const Vector v4 = state.m_exciter.m_svf.m_svf.m_a3;
        const Vector v7 = state.m_exciter.m_svf.m_cosine;
        const Vector v8 = state.m_exciter.m_svf.m_sine;
        const Vector v9 = state.m_exciter.m_svf.m_blend;
        const Vector v14 = state.m_exciter.m_reducer.m_freq;
        const Vector v16 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v9, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v7);
        const Vector v17 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v9, v7, v8);
        const Vector v18 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v9, v8, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v19 = state.m_outputFilter.m_core.m_k;
        const Vector v20 = state.m_outputFilter.m_core.m_a1;
        const Vector v21 = state.m_outputFilter.m_core.m_a2;
        const Vector v22 = state.m_outputFilter.m_core.m_a3;
        const Vector v25 = state.m_outputFilter.m_gain;
        const WideVector v36 = state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delay;
        const WideVector v37 = state.m_comb.m_controller.m_first.m_core.m_coefficients.m_a;
        const WideVector v38 = state.m_comb.m_controller.m_first.m_core.m_coefficients.m_b;
        const WideVector v39 = state.m_comb.m_controller.m_first.m_core.m_coefficients.m_r;
        const WideVector v40 = state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain;
        const WideVector v41 = state.m_comb.m_controller.m_first.m_core.m_coefficients.m_g;
        const WideVector v42 = state.m_comb.m_controller.m_first.m_core.m_coefficients.m_k;
        const WideVector v43 = state.m_comb.m_controller.m_first.m_core.m_coefficients.m_h;
        const WideVector v44 = state.m_comb.m_controller.m_first.m_core.m_coefficients.m_gain;
        const WideVector v45 = state.m_comb.m_controller.m_first.m_core.m_coefficients.m_sign;
        const WideVector v46 = state.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass;
        const WideVector v51 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delay;
        const WideVector v52 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_a;
        const WideVector v53 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_b;
        const WideVector v54 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_r;
        const WideVector v55 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain;
        const WideVector v56 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_g;
        const WideVector v57 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_k;
        const WideVector v58 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_h;
        const WideVector v59 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_gain;
        const WideVector v60 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_sign;
        const WideVector v61 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass;
        const double v66 = state.m_comb.m_controller.m_mix;
        const WideVector v71 = WideVector::Splat(v66);
        Output output;
        output.m_exciter.m_svf.m_k = v1;
        output.m_exciter.m_svf.m_a1 = v2;
        output.m_exciter.m_svf.m_a2 = v3;
        output.m_exciter.m_svf.m_a3 = v4;
        output.m_exciter.m_low = v16;
        output.m_exciter.m_band = v17;
        output.m_exciter.m_high = v18;
        output.m_outputFilter.m_k = v19;
        output.m_outputFilter.m_a1 = v20;
        output.m_outputFilter.m_a2 = v21;
        output.m_outputFilter.m_a3 = v22;
        output.m_comb.m_first.m_delay = v36;
        output.m_comb.m_first.m_a = v37;
        output.m_comb.m_first.m_b = v38;
        output.m_comb.m_first.m_r = v39;
        output.m_comb.m_first.m_delayGain = v40;
        output.m_comb.m_first.m_g = v41;
        output.m_comb.m_first.m_k = v42;
        output.m_comb.m_first.m_h = v43;
        output.m_comb.m_first.m_gain = v44;
        output.m_comb.m_first.m_sign = v45;
        output.m_comb.m_first.m_bypass = v46;
        output.m_comb.m_second.m_delay = v51;
        output.m_comb.m_second.m_a = v52;
        output.m_comb.m_second.m_b = v53;
        output.m_comb.m_second.m_r = v54;
        output.m_comb.m_second.m_delayGain = v55;
        output.m_comb.m_second.m_g = v56;
        output.m_comb.m_second.m_k = v57;
        output.m_comb.m_second.m_h = v58;
        output.m_comb.m_second.m_gain = v59;
        output.m_comb.m_second.m_sign = v60;
        output.m_comb.m_second.m_bypass = v61;
        output.m_comb.m_mix = v71;
        output.m_reducer.m_rate = v14;
        output.m_excitationGain = v25;
        return output;
    }

};
