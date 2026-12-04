#pragma once

// Generated from DSP.PhysicalModeling.process. Do not edit.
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
#include "TunedDecayCombStartRetune.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct PhysicalModelingProcess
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

            Vector m_resonance;
            Vector m_q;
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

    struct Input
    {
        Vector m_cutoff;
        Vector m_resonance;
        Vector m_morph;
        Vector m_envelope;
        Vector m_rate;
    };

    struct Output
    {
        Vector m_sample;
        Vector m_noiseModulation;
        Vector m_envelopeModulation;
    };

    template<typename State, typename InputView>
    static Output Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const Vector v0 = Vector::IfLess(input.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), input.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v1 = Vector::IfLess(input.m_morph, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), input.m_morph);
        const Vector v2 = Vector::IfLess(v1, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v3 = state.m_exciter.m_resonance;
        const bool v4 = (input.m_resonance != v3);
        const bool v5 = (v4 == true);
        Vector v10;
        if (v5)
        {
            const Vector v6 = (input.m_resonance * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xdd6754p-22f : 0x1bacea7c065d42p-51)));
            const Vector v7 = v6.Exp2();
            const Vector v8 = (v7 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            v10 = v8;
        }
        else
        {
            const Vector v9 = state.m_exciter.m_q;
            v10 = v9;
        }

        const MultiChannelNumber<std::uint32_t, Size> v11 = (13 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(state.m_exciter.m_noise.m_bits.Load() << 13) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v12 = MultiChannelNumber<std::uint32_t, Size>::FromVector(state.m_exciter.m_noise.m_bits.Load() ^ v11.Load());
        const MultiChannelNumber<std::uint32_t, Size> v13 = (17 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v12.Load() >> 17) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v14 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v12.Load() ^ v13.Load());
        const MultiChannelNumber<std::uint32_t, Size> v15 = (5 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v14.Load() << 5) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v16 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v14.Load() ^ v15.Load());
        const MultiChannelNumber<std::uint32_t, Size> v17 = (13 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v16.Load() << 13) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v18 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v16.Load() ^ v17.Load());
        const MultiChannelNumber<std::uint32_t, Size> v19 = (17 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v18.Load() >> 17) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v20 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v18.Load() ^ v19.Load());
        const MultiChannelNumber<std::uint32_t, Size> v21 = (5 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v20.Load() << 5) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v22 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v20.Load() ^ v21.Load());
        const MultiChannelNumber<std::uint32_t, Size> v23 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(65535));
        const MultiChannelNumber<std::uint32_t, Size> v24 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v16.Load() & v23.Load());
        const Vector v25 = v24.template Convert<Number>();
        const MultiChannelNumber<std::uint32_t, Size> v26 = (16 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v16.Load() >> 16) : MultiChannelNumber<std::uint32_t, Size>());
        const Vector v27 = v26.template Convert<Number>();
        const Vector v28 = (v25 + v27);
        const MultiChannelNumber<std::uint32_t, Size> v29 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(65535));
        const MultiChannelNumber<std::uint32_t, Size> v30 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v22.Load() & v29.Load());
        const Vector v31 = v30.template Convert<Number>();
        const Vector v32 = (v28 + v31);
        const MultiChannelNumber<std::uint32_t, Size> v33 = (16 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v22.Load() >> 16) : MultiChannelNumber<std::uint32_t, Size>());
        const Vector v34 = v33.template Convert<Number>();
        const Vector v35 = (v32 + v34);
        const Vector v39 = (v35 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffff00p-7f : 0x1fffe000000000p-36)));
        const Vector v40 = (v39 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x93cd3ap-40f : 0x1279a74590331cp-69)));
        state.m_exciter.m_noise.m_bits = v22;
        const Vector v41 = Math4096::TanPi(v0);
        const Vector v42 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v10);
        const Vector v47 = (v41 + v42);
        const Vector v48 = Vector::FusedMultiplyAdd(v41, v47, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v49 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v48);
        const Vector v51 = (v41 + v42);
        const Vector v52 = Vector::FusedMultiplyAdd(v41, v51, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v53 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v52);
        const Vector v54 = (v41 * v53);
        const Vector v55 = (v41 + v42);
        const Vector v56 = Vector::FusedMultiplyAdd(v41, v55, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v57 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v56);
        const Vector v58 = (v41 * v57);
        const Vector v59 = (v41 * v58);
        state.m_exciter.m_svf.m_svf.m_k = v42;
        state.m_exciter.m_svf.m_svf.m_a1 = v49;
        state.m_exciter.m_svf.m_svf.m_a2 = v54;
        state.m_exciter.m_svf.m_svf.m_a3 = v59;
        const Vector v69 = (v2 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v70 = (v69 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v71 = (v2 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v72 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v2, v70, v71);
        const Vector v73 = Math4096::Cos2pi(v72);
        const Vector v74 = Math4096::Sin2pi(v72);
        state.m_exciter.m_svf.m_cosine = v73;
        state.m_exciter.m_svf.m_sine = v74;
        state.m_exciter.m_svf.m_blend = v2;
        const Vector v75 = (v40 - state.m_exciter.m_svf.m_svf.m_ic2);
        const Vector v76 = (state.m_exciter.m_svf.m_svf.m_a1 * state.m_exciter.m_svf.m_svf.m_ic1);
        const Vector v77 = Vector::FusedMultiplyAdd(state.m_exciter.m_svf.m_svf.m_a2, v75, v76);
        const Vector v78 = Vector::FusedMultiplyAdd(state.m_exciter.m_svf.m_svf.m_a2, state.m_exciter.m_svf.m_svf.m_ic1, state.m_exciter.m_svf.m_svf.m_ic2);
        const Vector v79 = Vector::FusedMultiplyAdd(state.m_exciter.m_svf.m_svf.m_a3, v75, v78);
        const Vector v80 = (-state.m_exciter.m_svf.m_svf.m_k);
        const Vector v81 = Vector::FusedMultiplyAdd(v80, v77, v40);
        const Vector v82 = (v81 - v79);
        const Vector v83 = (-state.m_exciter.m_svf.m_svf.m_ic1);
        const Vector v84 = Vector::FusedMultiplyAdd(v77, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v83);
        const Vector v85 = (-state.m_exciter.m_svf.m_svf.m_ic2);
        const Vector v86 = Vector::FusedMultiplyAdd(v79, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v85);
        const Vector v91 = (v79 * state.m_exciter.m_svf.m_cosine);
        const Vector v92 = Vector::FusedMultiplyAdd(v77, state.m_exciter.m_svf.m_sine, v91);
        const Vector v93 = (v77 * state.m_exciter.m_svf.m_cosine);
        const Vector v94 = Vector::FusedMultiplyAdd(v82, state.m_exciter.m_svf.m_sine, v93);
        const Vector v95 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), state.m_exciter.m_svf.m_blend, v94, v92);
        state.m_exciter.m_svf.m_svf.m_ic1 = v84;
        state.m_exciter.m_svf.m_svf.m_ic2 = v86;
        const Vector v96 = input.m_resonance;
        state.m_exciter.m_resonance = v96;
        state.m_exciter.m_q = v10;
        const Vector v97 = (input.m_envelope * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd49a78p-22f : 0x1a934f0979a371p-51)));
        const Vector v98 = v97.Exp2();
        const Vector v99 = (v98 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v100 = (v99 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x900000p-20f : 0x12000000000000p-49)));
        const Vector v101 = input.m_rate;
        state.m_exciter.m_reducer.m_freq = v101;
        const Vector v102 = Vector::IfLess(state.m_exciter.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_exciter.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v103 = (state.m_exciter.m_reducer.m_phase + v102);
        const Vector v104 = (v95 * v100);
        const Vector v105 = Vector::IfLess(v103, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_exciter.m_reducer.m_output, v104);
        const Vector v106 = v103.Floor();
        const Vector v107 = (v103 - v106);
        const Vector v108 = Vector::IfLess(v103, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v103, v107);
        const Vector v109 = (v95 * v100);
        const Vector v110 = Vector::IfLess(state.m_exciter.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v105, v109);
        state.m_exciter.m_reducer.m_phase = v108;
        state.m_exciter.m_reducer.m_output = v105;
        const Vector v111 = (v95 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v112 = (v111 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v113 = (v110 - state.m_outputFilter.m_core.m_ic2);
        const Vector v114 = (state.m_outputFilter.m_core.m_a1 * state.m_outputFilter.m_core.m_ic1);
        const Vector v115 = Vector::FusedMultiplyAdd(state.m_outputFilter.m_core.m_a2, v113, v114);
        const Vector v116 = Vector::FusedMultiplyAdd(state.m_outputFilter.m_core.m_a2, state.m_outputFilter.m_core.m_ic1, state.m_outputFilter.m_core.m_ic2);
        const Vector v117 = Vector::FusedMultiplyAdd(state.m_outputFilter.m_core.m_a3, v113, v116);
        const Vector v121 = (-state.m_outputFilter.m_core.m_ic1);
        const Vector v122 = Vector::FusedMultiplyAdd(v115, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v121);
        const Vector v123 = (-state.m_outputFilter.m_core.m_ic2);
        const Vector v124 = Vector::FusedMultiplyAdd(v117, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v123);
        const Vector v129 = (v117 * state.m_outputFilter.m_gain);
        state.m_outputFilter.m_core.m_ic1 = v122;
        state.m_outputFilter.m_core.m_ic2 = v124;
        const bool v173 = state.m_comb.m_controller.m_pending;
        const bool v174 = state.m_comb.m_controller.m_active;
        const bool v175 = (v174 == true);
        bool v178;
        if (v175)
        {
            v178 = true;
        }
        else
        {
            const bool v176 = (v173 == true);
            bool v177;
            if (v176)
            {
                TunedDecayCombStartRetune<Number, Size>::Process(state.m_comb);
                v177 = true;
            }
            else
            {
                v177 = false;
            }

            v178 = v177;
        }

        const MultiChannelNumber<std::uint32_t, Size> v203 = state.m_comb.m_controller.m_first.m_ages;
        [[maybe_unused]] const auto v224 = state.m_comb.m_ring.ReadAgeOffsets(v203, std::array<std::uint64_t, 1>{{static_cast<std::uint64_t>(0ULL)}});
        const WideVector v225 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_first.m_core.m_memory.m_allpass);
        const WideVector v226 = v224[0].template Convert<double>();
        const WideVector v227 = (v226 * state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain);
        const WideVector v228 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_a * v227);
        const WideVector v229 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_b * v225);
        const WideVector v230 = (v228 + v229);
        const WideVector v231 = v224[0].template Convert<double>();
        const WideVector v232 = (v231 * state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain);
        const WideVector v233 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_b * v232);
        const WideVector v234 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_a * v225);
        const WideVector v235 = (v233 - v234);
        const WideVector v236 = v129.template Convert<double>();
        const WideVector v237 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_sign * v230);
        const WideVector v238 = (v236 + v237);
        const WideVector v239 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_first.m_core.m_memory.m_ic1);
        const WideVector v240 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_first.m_core.m_memory.m_ic2);
        const WideVector v241 = (v238 - v240);
        const WideVector v242 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_g * v241);
        const WideVector v243 = (v239 + v242);
        const WideVector v244 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_h * v243);
        const WideVector v245 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_g * v244);
        const WideVector v246 = (v240 + v245);
        const WideVector v247 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v248 = (v244 * WideVector::Splat(0x10000000000000p-51));
        const WideVector v249 = (v248 - v239);
        const WideVector v250 = WideVector::IfLess(state.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v247, v249, WideVector::Splat(0.0));
        const WideVector v251 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v252 = (v246 * WideVector::Splat(0x10000000000000p-51));
        const WideVector v253 = (v252 - v240);
        const WideVector v254 = WideVector::IfLess(state.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v251, v253, WideVector::Splat(0.0));
        const WideVector v255 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v256 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_gain * v246);
        const WideVector v257 = WideVector::IfLess(state.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v255, v256, v238);
        state.m_comb.m_controller.m_first.m_core.m_memory.m_allpass = v235;
        state.m_comb.m_controller.m_first.m_core.m_memory.m_ic1 = v250;
        state.m_comb.m_controller.m_first.m_core.m_memory.m_ic2 = v254;
        const bool v258 = (v178 == true);
        Vector v413;
        if (v258)
        {
            const MultiChannelNumber<std::uint32_t, Size> v298 = state.m_comb.m_controller.m_second.m_ages;
            [[maybe_unused]] const auto v304 = state.m_comb.m_ring.ReadAgeOffsets(v298, std::array<std::uint64_t, 1>{{static_cast<std::uint64_t>(0ULL)}});
            const WideVector v305 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_second.m_core.m_memory.m_allpass);
            const WideVector v306 = v304[0].template Convert<double>();
            const WideVector v307 = (v306 * state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain);
            const WideVector v308 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_a * v307);
            const WideVector v309 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_b * v305);
            const WideVector v310 = (v308 + v309);
            const WideVector v311 = v304[0].template Convert<double>();
            const WideVector v312 = (v311 * state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain);
            const WideVector v313 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_b * v312);
            const WideVector v314 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_a * v305);
            const WideVector v315 = (v313 - v314);
            const WideVector v316 = v129.template Convert<double>();
            const WideVector v317 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_sign * v310);
            const WideVector v318 = (v316 + v317);
            const WideVector v319 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_second.m_core.m_memory.m_ic1);
            const WideVector v320 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_second.m_core.m_memory.m_ic2);
            const WideVector v321 = (v318 - v320);
            const WideVector v322 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_g * v321);
            const WideVector v323 = (v319 + v322);
            const WideVector v324 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_h * v323);
            const WideVector v325 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_g * v324);
            const WideVector v326 = (v320 + v325);
            const WideVector v327 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v328 = (v324 * WideVector::Splat(0x10000000000000p-51));
            const WideVector v329 = (v328 - v319);
            const WideVector v330 = WideVector::IfLess(state.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v327, v329, WideVector::Splat(0.0));
            const WideVector v331 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v332 = (v326 * WideVector::Splat(0x10000000000000p-51));
            const WideVector v333 = (v332 - v320);
            const WideVector v334 = WideVector::IfLess(state.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v331, v333, WideVector::Splat(0.0));
            const WideVector v335 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v336 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_gain * v326);
            const WideVector v337 = WideVector::IfLess(state.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v335, v336, v318);
            state.m_comb.m_controller.m_second.m_core.m_memory.m_allpass = v315;
            state.m_comb.m_controller.m_second.m_core.m_memory.m_ic1 = v330;
            state.m_comb.m_controller.m_second.m_core.m_memory.m_ic2 = v334;
            const double v378 = state.m_comb.m_controller.m_mix;
            const double v379 = state.m_comb.m_controller.m_increment;
            const WideVector v383 = (v337 - v257);
            const WideVector v384 = WideVector::Splat(v378);
            const WideVector v385 = (v383 * v384);
            const WideVector v386 = (v257 + v385);
            const double v387 = (v378 + v379);
            const WideVector v388 = WideVector::Splat(v387);
            const WideVector v389 = WideVector::Splat(1.0);
            const WideVector v390 = WideVector::IfLess(v388, v389, WideVector::Splat(1.0), WideVector::Splat(0.0));
            const bool v391 = (v390 != WideVector::Splat(0.0));
            const bool v392 = !v391;
            const bool v393 = (v392 == true);
            if (v393)
            {
                const WideVector v394 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delay;
                const WideVector v395 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_a;
                const WideVector v396 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_b;
                const WideVector v397 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_r;
                const WideVector v398 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain;
                const WideVector v399 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_g;
                const WideVector v400 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_k;
                const WideVector v401 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_h;
                const WideVector v402 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_gain;
                const WideVector v403 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_sign;
                const WideVector v404 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass;
                const WideVector v405 = state.m_comb.m_controller.m_second.m_core.m_memory.m_allpass;
                const WideVector v406 = state.m_comb.m_controller.m_second.m_core.m_memory.m_ic1;
                const WideVector v407 = state.m_comb.m_controller.m_second.m_core.m_memory.m_ic2;
                const MultiChannelNumber<std::uint32_t, Size> v408 = state.m_comb.m_controller.m_second.m_ages;
                const double v409 = 0.0;
                const bool v410 = false;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delay = v394;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_a = v395;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_b = v396;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_r = v397;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain = v398;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_g = v399;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_k = v400;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_h = v401;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_gain = v402;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_sign = v403;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass = v404;
                state.m_comb.m_controller.m_first.m_core.m_memory.m_allpass = v405;
                state.m_comb.m_controller.m_first.m_core.m_memory.m_ic1 = v406;
                state.m_comb.m_controller.m_first.m_core.m_memory.m_ic2 = v407;
                state.m_comb.m_controller.m_first.m_ages = v408;
                state.m_comb.m_controller.m_mix = v409;
                state.m_comb.m_controller.m_active = v410;
            }
            else
            {
                state.m_comb.m_controller.m_mix = v387;
            }

            const Vector v411 = v386.template Convert<Number>();
            state.m_comb.m_ring.Push(v411);
            v413 = v411;
        }
        else
        {
            const Vector v412 = v257.template Convert<Number>();
            state.m_comb.m_ring.Push(v412);
            v413 = v412;
        }

        Output output;
        output.m_sample = v413;
        output.m_noiseModulation = v112;
        output.m_envelopeModulation = input.m_envelope;
        return output;
    }

};
