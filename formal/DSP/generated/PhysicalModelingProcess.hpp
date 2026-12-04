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
        const MultiChannelNumber<std::uint32_t, Size> v0 = (13 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(state.m_exciter.m_noise.m_bits.Load() << 13) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v1 = MultiChannelNumber<std::uint32_t, Size>::FromVector(state.m_exciter.m_noise.m_bits.Load() ^ v0.Load());
        const MultiChannelNumber<std::uint32_t, Size> v2 = (17 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v1.Load() >> 17) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v3 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v1.Load() ^ v2.Load());
        const MultiChannelNumber<std::uint32_t, Size> v4 = (5 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v3.Load() << 5) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v5 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v3.Load() ^ v4.Load());
        const MultiChannelNumber<std::uint32_t, Size> v6 = (13 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v5.Load() << 13) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v7 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v5.Load() ^ v6.Load());
        const MultiChannelNumber<std::uint32_t, Size> v8 = (17 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v7.Load() >> 17) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v9 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v7.Load() ^ v8.Load());
        const MultiChannelNumber<std::uint32_t, Size> v10 = (5 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v9.Load() << 5) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v11 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v9.Load() ^ v10.Load());
        const MultiChannelNumber<std::uint32_t, Size> v12 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(65535));
        const MultiChannelNumber<std::uint32_t, Size> v13 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v5.Load() & v12.Load());
        const Vector v14 = v13.template Convert<Number>();
        const MultiChannelNumber<std::uint32_t, Size> v15 = (16 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v5.Load() >> 16) : MultiChannelNumber<std::uint32_t, Size>());
        const Vector v16 = v15.template Convert<Number>();
        const Vector v17 = (v14 + v16);
        const MultiChannelNumber<std::uint32_t, Size> v18 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(65535));
        const MultiChannelNumber<std::uint32_t, Size> v19 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v11.Load() & v18.Load());
        const Vector v20 = v19.template Convert<Number>();
        const Vector v21 = (v17 + v20);
        const MultiChannelNumber<std::uint32_t, Size> v22 = (16 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v11.Load() >> 16) : MultiChannelNumber<std::uint32_t, Size>());
        const Vector v23 = v22.template Convert<Number>();
        const Vector v24 = (v21 + v23);
        const Vector v28 = (v24 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffff00p-7f : 0x1fffe000000000p-36)));
        const Vector v29 = (v28 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x93cd3ap-40f : 0x1279a74590331cp-69)));
        state.m_exciter.m_noise.m_bits = v11;
        const Vector v30 = Vector::IfLess(input.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), input.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v31 = Vector::IfLess(input.m_morph, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), input.m_morph);
        const Vector v32 = Vector::IfLess(v31, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v31, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const bool v33 = (input.m_resonance != state.m_exciter.m_resonance);
        const bool v34 = (v33 == true);
        Vector v38;
        if (v34)
        {
            const Vector v35 = (input.m_resonance * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xdd6754p-22f : 0x1bacea7c065d42p-51)));
            const Vector v36 = v35.Exp2();
            const Vector v37 = (v36 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            v38 = v37;
        }
        else
        {
            v38 = state.m_exciter.m_q;
        }

        const Vector v39 = Math4096::TanPi(v30);
        const Vector v40 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v38);
        const Vector v45 = (v39 + v40);
        const Vector v46 = Vector::FusedMultiplyAdd(v39, v45, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v47 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v46);
        const Vector v49 = (v39 + v40);
        const Vector v50 = Vector::FusedMultiplyAdd(v39, v49, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v51 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v50);
        const Vector v52 = (v39 * v51);
        const Vector v53 = (v39 + v40);
        const Vector v54 = Vector::FusedMultiplyAdd(v39, v53, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v55 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v54);
        const Vector v56 = (v39 * v55);
        const Vector v57 = (v39 * v56);
        const Vector v67 = (v32 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v68 = (v67 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v69 = (v32 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v70 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v32, v68, v69);
        const Vector v71 = Math4096::Cos2pi(v70);
        const Vector v72 = Math4096::Sin2pi(v70);
        const Vector v73 = (v29 - state.m_exciter.m_svf.m_svf.m_ic2);
        const Vector v74 = (v47 * state.m_exciter.m_svf.m_svf.m_ic1);
        const Vector v75 = Vector::FusedMultiplyAdd(v52, v73, v74);
        const Vector v76 = Vector::FusedMultiplyAdd(v52, state.m_exciter.m_svf.m_svf.m_ic1, state.m_exciter.m_svf.m_svf.m_ic2);
        const Vector v77 = Vector::FusedMultiplyAdd(v57, v73, v76);
        const Vector v78 = (-v40);
        const Vector v79 = Vector::FusedMultiplyAdd(v78, v75, v29);
        const Vector v80 = (v79 - v77);
        const Vector v81 = (-state.m_exciter.m_svf.m_svf.m_ic1);
        const Vector v82 = Vector::FusedMultiplyAdd(v75, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v81);
        const Vector v83 = (-state.m_exciter.m_svf.m_svf.m_ic2);
        const Vector v84 = Vector::FusedMultiplyAdd(v77, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v83);
        const Vector v89 = (v77 * v71);
        const Vector v90 = Vector::FusedMultiplyAdd(v75, v72, v89);
        const Vector v91 = (v75 * v71);
        const Vector v92 = Vector::FusedMultiplyAdd(v80, v72, v91);
        const Vector v93 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v32, v92, v90);
        const Vector v94 = input.m_resonance;
        state.m_exciter.m_svf.m_svf.m_k = v40;
        state.m_exciter.m_svf.m_svf.m_a1 = v47;
        state.m_exciter.m_svf.m_svf.m_a2 = v52;
        state.m_exciter.m_svf.m_svf.m_a3 = v57;
        state.m_exciter.m_svf.m_svf.m_ic1 = v82;
        state.m_exciter.m_svf.m_svf.m_ic2 = v84;
        state.m_exciter.m_svf.m_cosine = v71;
        state.m_exciter.m_svf.m_sine = v72;
        state.m_exciter.m_svf.m_blend = v32;
        state.m_exciter.m_resonance = v94;
        state.m_exciter.m_q = v38;
        const Vector v95 = (input.m_envelope * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd49a78p-22f : 0x1a934f0979a371p-51)));
        const Vector v96 = v95.Exp2();
        const Vector v97 = (v96 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v98 = (v97 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x900000p-20f : 0x12000000000000p-49)));
        const Vector v99 = input.m_rate;
        state.m_exciter.m_reducer.m_freq = v99;
        const Vector v100 = Vector::IfLess(state.m_exciter.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_exciter.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v101 = (state.m_exciter.m_reducer.m_phase + v100);
        const Vector v102 = (v93 * v98);
        const Vector v103 = Vector::IfLess(v101, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_exciter.m_reducer.m_output, v102);
        const Vector v104 = v101.Floor();
        const Vector v105 = (v101 - v104);
        const Vector v106 = Vector::IfLess(v101, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v101, v105);
        const Vector v107 = (v93 * v98);
        const Vector v108 = Vector::IfLess(state.m_exciter.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v103, v107);
        state.m_exciter.m_reducer.m_phase = v106;
        state.m_exciter.m_reducer.m_output = v103;
        const Vector v109 = (v93 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v110 = (v109 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v111 = (v108 - state.m_outputFilter.m_core.m_ic2);
        const Vector v112 = (state.m_outputFilter.m_core.m_a1 * state.m_outputFilter.m_core.m_ic1);
        const Vector v113 = Vector::FusedMultiplyAdd(state.m_outputFilter.m_core.m_a2, v111, v112);
        const Vector v114 = Vector::FusedMultiplyAdd(state.m_outputFilter.m_core.m_a2, state.m_outputFilter.m_core.m_ic1, state.m_outputFilter.m_core.m_ic2);
        const Vector v115 = Vector::FusedMultiplyAdd(state.m_outputFilter.m_core.m_a3, v111, v114);
        const Vector v119 = (-state.m_outputFilter.m_core.m_ic1);
        const Vector v120 = Vector::FusedMultiplyAdd(v113, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v119);
        const Vector v121 = (-state.m_outputFilter.m_core.m_ic2);
        const Vector v122 = Vector::FusedMultiplyAdd(v115, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v121);
        const Vector v127 = (v115 * state.m_outputFilter.m_gain);
        state.m_outputFilter.m_core.m_ic1 = v120;
        state.m_outputFilter.m_core.m_ic2 = v122;
        const bool v171 = state.m_comb.m_controller.m_pending;
        const bool v172 = state.m_comb.m_controller.m_active;
        const bool v173 = (v172 == true);
        bool v176;
        if (v173)
        {
            v176 = true;
        }
        else
        {
            const bool v174 = (v171 == true);
            bool v175;
            if (v174)
            {
                TunedDecayCombStartRetune<Number, Size>::Process(state.m_comb);
                v175 = true;
            }
            else
            {
                v175 = false;
            }

            v176 = v175;
        }

        const MultiChannelNumber<std::uint32_t, Size> v201 = state.m_comb.m_controller.m_first.m_ages;
        [[maybe_unused]] const auto v222 = state.m_comb.m_ring.ReadAgeOffsets(v201, std::array<std::uint64_t, 1>{{static_cast<std::uint64_t>(0ULL)}});
        const WideVector v223 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_first.m_core.m_memory.m_allpass);
        const WideVector v224 = v222[0].template Convert<double>();
        const WideVector v225 = (v224 * state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain);
        const WideVector v226 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_a * v225);
        const WideVector v227 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_b * v223);
        const WideVector v228 = (v226 + v227);
        const WideVector v229 = v222[0].template Convert<double>();
        const WideVector v230 = (v229 * state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain);
        const WideVector v231 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_b * v230);
        const WideVector v232 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_a * v223);
        const WideVector v233 = (v231 - v232);
        const WideVector v234 = v127.template Convert<double>();
        const WideVector v235 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_sign * v228);
        const WideVector v236 = (v234 + v235);
        const WideVector v237 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_first.m_core.m_memory.m_ic1);
        const WideVector v238 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_first.m_core.m_memory.m_ic2);
        const WideVector v239 = (v236 - v238);
        const WideVector v240 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_g * v239);
        const WideVector v241 = (v237 + v240);
        const WideVector v242 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_h * v241);
        const WideVector v243 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_g * v242);
        const WideVector v244 = (v238 + v243);
        const WideVector v245 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v246 = (v242 * WideVector::Splat(0x10000000000000p-51));
        const WideVector v247 = (v246 - v237);
        const WideVector v248 = WideVector::IfLess(state.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v245, v247, WideVector::Splat(0.0));
        const WideVector v249 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v250 = (v244 * WideVector::Splat(0x10000000000000p-51));
        const WideVector v251 = (v250 - v238);
        const WideVector v252 = WideVector::IfLess(state.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v249, v251, WideVector::Splat(0.0));
        const WideVector v253 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v254 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_gain * v244);
        const WideVector v255 = WideVector::IfLess(state.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v253, v254, v236);
        state.m_comb.m_controller.m_first.m_core.m_memory.m_allpass = v233;
        state.m_comb.m_controller.m_first.m_core.m_memory.m_ic1 = v248;
        state.m_comb.m_controller.m_first.m_core.m_memory.m_ic2 = v252;
        const bool v256 = (v176 == true);
        Vector v411;
        if (v256)
        {
            const MultiChannelNumber<std::uint32_t, Size> v296 = state.m_comb.m_controller.m_second.m_ages;
            [[maybe_unused]] const auto v302 = state.m_comb.m_ring.ReadAgeOffsets(v296, std::array<std::uint64_t, 1>{{static_cast<std::uint64_t>(0ULL)}});
            const WideVector v303 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_second.m_core.m_memory.m_allpass);
            const WideVector v304 = v302[0].template Convert<double>();
            const WideVector v305 = (v304 * state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain);
            const WideVector v306 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_a * v305);
            const WideVector v307 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_b * v303);
            const WideVector v308 = (v306 + v307);
            const WideVector v309 = v302[0].template Convert<double>();
            const WideVector v310 = (v309 * state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain);
            const WideVector v311 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_b * v310);
            const WideVector v312 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_a * v303);
            const WideVector v313 = (v311 - v312);
            const WideVector v314 = v127.template Convert<double>();
            const WideVector v315 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_sign * v308);
            const WideVector v316 = (v314 + v315);
            const WideVector v317 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_second.m_core.m_memory.m_ic1);
            const WideVector v318 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_second.m_core.m_memory.m_ic2);
            const WideVector v319 = (v316 - v318);
            const WideVector v320 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_g * v319);
            const WideVector v321 = (v317 + v320);
            const WideVector v322 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_h * v321);
            const WideVector v323 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_g * v322);
            const WideVector v324 = (v318 + v323);
            const WideVector v325 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v326 = (v322 * WideVector::Splat(0x10000000000000p-51));
            const WideVector v327 = (v326 - v317);
            const WideVector v328 = WideVector::IfLess(state.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v325, v327, WideVector::Splat(0.0));
            const WideVector v329 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v330 = (v324 * WideVector::Splat(0x10000000000000p-51));
            const WideVector v331 = (v330 - v318);
            const WideVector v332 = WideVector::IfLess(state.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v329, v331, WideVector::Splat(0.0));
            const WideVector v333 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v334 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_gain * v324);
            const WideVector v335 = WideVector::IfLess(state.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v333, v334, v316);
            state.m_comb.m_controller.m_second.m_core.m_memory.m_allpass = v313;
            state.m_comb.m_controller.m_second.m_core.m_memory.m_ic1 = v328;
            state.m_comb.m_controller.m_second.m_core.m_memory.m_ic2 = v332;
            const double v376 = state.m_comb.m_controller.m_mix;
            const double v377 = state.m_comb.m_controller.m_increment;
            const WideVector v381 = (v335 - v255);
            const WideVector v382 = WideVector::Splat(v376);
            const WideVector v383 = (v381 * v382);
            const WideVector v384 = (v255 + v383);
            const double v385 = (v376 + v377);
            const WideVector v386 = WideVector::Splat(v385);
            const WideVector v387 = WideVector::Splat(1.0);
            const WideVector v388 = WideVector::IfLess(v386, v387, WideVector::Splat(1.0), WideVector::Splat(0.0));
            const bool v389 = (v388 != WideVector::Splat(0.0));
            const bool v390 = !v389;
            const bool v391 = (v390 == true);
            if (v391)
            {
                const WideVector v392 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delay;
                const WideVector v393 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_a;
                const WideVector v394 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_b;
                const WideVector v395 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_r;
                const WideVector v396 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain;
                const WideVector v397 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_g;
                const WideVector v398 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_k;
                const WideVector v399 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_h;
                const WideVector v400 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_gain;
                const WideVector v401 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_sign;
                const WideVector v402 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass;
                const WideVector v403 = state.m_comb.m_controller.m_second.m_core.m_memory.m_allpass;
                const WideVector v404 = state.m_comb.m_controller.m_second.m_core.m_memory.m_ic1;
                const WideVector v405 = state.m_comb.m_controller.m_second.m_core.m_memory.m_ic2;
                const MultiChannelNumber<std::uint32_t, Size> v406 = state.m_comb.m_controller.m_second.m_ages;
                const double v407 = 0.0;
                const bool v408 = false;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delay = v392;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_a = v393;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_b = v394;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_r = v395;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain = v396;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_g = v397;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_k = v398;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_h = v399;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_gain = v400;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_sign = v401;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass = v402;
                state.m_comb.m_controller.m_first.m_core.m_memory.m_allpass = v403;
                state.m_comb.m_controller.m_first.m_core.m_memory.m_ic1 = v404;
                state.m_comb.m_controller.m_first.m_core.m_memory.m_ic2 = v405;
                state.m_comb.m_controller.m_first.m_ages = v406;
                state.m_comb.m_controller.m_mix = v407;
                state.m_comb.m_controller.m_active = v408;
            }
            else
            {
                state.m_comb.m_controller.m_mix = v385;
            }

            const Vector v409 = v384.template Convert<Number>();
            state.m_comb.m_ring.Push(v409);
            v411 = v409;
        }
        else
        {
            const Vector v410 = v255.template Convert<Number>();
            state.m_comb.m_ring.Push(v410);
            v411 = v410;
        }

        Output output;
        output.m_sample = v411;
        output.m_noiseModulation = v110;
        output.m_envelopeModulation = input.m_envelope;
        return output;
    }

};
