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

            struct
            {
                struct
                {
                    Vector m_g;
                    Vector m_k;
                } m_svf;

                Vector m_low;
                Vector m_band;
                Vector m_high;
            } m_svfSnapshot;

            Vector m_resonance;
            Vector m_q;
            struct
            {
                Vector m_phase;
                Vector m_output;
            } m_reducer;

            Vector m_rate;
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

            struct
            {
                Vector m_g;
                Vector m_k;
            } m_coefficients;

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
        const Vector v41 = (v39 + v40);
        const Vector v42 = Vector::FusedMultiplyAdd(v39, v41, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v43 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v42);
        const Vector v44 = (v39 * v43);
        const Vector v45 = (v39 * v44);
        const Vector v47 = (v32 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v48 = (v47 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v49 = (v32 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v50 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v32, v48, v49);
        const Vector v51 = Math4096::Cos2pi(v50);
        const Vector v52 = Math4096::Sin2pi(v50);
        const Vector v53 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v32, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v51);
        const Vector v54 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v32, v51, v52);
        const Vector v55 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v32, v52, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v56 = (v29 - state.m_exciter.m_svf.m_svf.m_ic2);
        const Vector v57 = (v43 * state.m_exciter.m_svf.m_svf.m_ic1);
        const Vector v58 = Vector::FusedMultiplyAdd(v44, v56, v57);
        const Vector v59 = Vector::FusedMultiplyAdd(v44, state.m_exciter.m_svf.m_svf.m_ic1, state.m_exciter.m_svf.m_svf.m_ic2);
        const Vector v60 = Vector::FusedMultiplyAdd(v45, v56, v59);
        const Vector v61 = (-v40);
        const Vector v62 = Vector::FusedMultiplyAdd(v61, v58, v29);
        const Vector v63 = (v62 - v60);
        const Vector v64 = (-state.m_exciter.m_svf.m_svf.m_ic1);
        const Vector v65 = Vector::FusedMultiplyAdd(v58, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v64);
        const Vector v66 = (-state.m_exciter.m_svf.m_svf.m_ic2);
        const Vector v67 = Vector::FusedMultiplyAdd(v60, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v66);
        const Vector v72 = (v60 * v51);
        const Vector v73 = Vector::FusedMultiplyAdd(v58, v52, v72);
        const Vector v74 = (v58 * v51);
        const Vector v75 = Vector::FusedMultiplyAdd(v63, v52, v74);
        const Vector v76 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v32, v75, v73);
        const Vector v77 = input.m_resonance;
        const Vector v78 = input.m_rate;
        state.m_exciter.m_svf.m_svf.m_k = v40;
        state.m_exciter.m_svf.m_svf.m_a1 = v43;
        state.m_exciter.m_svf.m_svf.m_a2 = v44;
        state.m_exciter.m_svf.m_svf.m_a3 = v45;
        state.m_exciter.m_svf.m_svf.m_ic1 = v65;
        state.m_exciter.m_svf.m_svf.m_ic2 = v67;
        state.m_exciter.m_svf.m_cosine = v51;
        state.m_exciter.m_svf.m_sine = v52;
        state.m_exciter.m_svf.m_blend = v32;
        state.m_exciter.m_svfSnapshot.m_svf.m_g = v39;
        state.m_exciter.m_svfSnapshot.m_svf.m_k = v40;
        state.m_exciter.m_svfSnapshot.m_low = v53;
        state.m_exciter.m_svfSnapshot.m_band = v54;
        state.m_exciter.m_svfSnapshot.m_high = v55;
        state.m_exciter.m_resonance = v77;
        state.m_exciter.m_q = v38;
        state.m_exciter.m_rate = v78;
        const Vector v79 = (input.m_envelope * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd49a78p-22f : 0x1a934f0979a371p-51)));
        const Vector v80 = v79.Exp2();
        const Vector v81 = (v80 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v82 = (v81 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x900000p-20f : 0x12000000000000p-49)));
        const Vector v83 = Vector::IfLess(input.m_rate, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), input.m_rate, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v84 = (state.m_exciter.m_reducer.m_phase + v83);
        const Vector v85 = (v76 * v82);
        const Vector v86 = Vector::IfLess(v84, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_exciter.m_reducer.m_output, v85);
        const Vector v87 = v84.Floor();
        const Vector v88 = (v84 - v87);
        const Vector v89 = Vector::IfLess(v84, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v84, v88);
        const Vector v90 = (v76 * v82);
        const Vector v91 = Vector::IfLess(input.m_rate, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v86, v90);
        state.m_exciter.m_reducer.m_phase = v89;
        state.m_exciter.m_reducer.m_output = v86;
        const Vector v92 = (v76 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v93 = (v92 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v94 = (v91 - state.m_outputFilter.m_core.m_ic2);
        const Vector v95 = (state.m_outputFilter.m_core.m_a1 * state.m_outputFilter.m_core.m_ic1);
        const Vector v96 = Vector::FusedMultiplyAdd(state.m_outputFilter.m_core.m_a2, v94, v95);
        const Vector v97 = Vector::FusedMultiplyAdd(state.m_outputFilter.m_core.m_a2, state.m_outputFilter.m_core.m_ic1, state.m_outputFilter.m_core.m_ic2);
        const Vector v98 = Vector::FusedMultiplyAdd(state.m_outputFilter.m_core.m_a3, v94, v97);
        const Vector v102 = (-state.m_outputFilter.m_core.m_ic1);
        const Vector v103 = Vector::FusedMultiplyAdd(v96, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v102);
        const Vector v104 = (-state.m_outputFilter.m_core.m_ic2);
        const Vector v105 = Vector::FusedMultiplyAdd(v98, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v104);
        const Vector v110 = (v98 * state.m_outputFilter.m_gain);
        state.m_outputFilter.m_core.m_ic1 = v103;
        state.m_outputFilter.m_core.m_ic2 = v105;
        const bool v154 = state.m_comb.m_controller.m_pending;
        const bool v155 = state.m_comb.m_controller.m_active;
        const bool v156 = (v155 == true);
        bool v159;
        if (v156)
        {
            v159 = true;
        }
        else
        {
            const bool v157 = (v154 == true);
            bool v158;
            if (v157)
            {
                TunedDecayCombStartRetune<Number, Size>::Process(state.m_comb);
                v158 = true;
            }
            else
            {
                v158 = false;
            }

            v159 = v158;
        }

        const MultiChannelNumber<std::uint32_t, Size> v184 = state.m_comb.m_controller.m_first.m_ages;
        [[maybe_unused]] const auto v205 = state.m_comb.m_ring.ReadAgeOffsets(v184, std::array<std::uint64_t, 1>{{static_cast<std::uint64_t>(0ULL)}});
        const WideVector v206 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_first.m_core.m_memory.m_allpass);
        const WideVector v207 = v205[0].template Convert<double>();
        const WideVector v208 = (v207 * state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain);
        const WideVector v209 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_a * v208);
        const WideVector v210 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_b * v206);
        const WideVector v211 = (v209 + v210);
        const WideVector v212 = v205[0].template Convert<double>();
        const WideVector v213 = (v212 * state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain);
        const WideVector v214 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_b * v213);
        const WideVector v215 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_a * v206);
        const WideVector v216 = (v214 - v215);
        const WideVector v217 = v110.template Convert<double>();
        const WideVector v218 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_sign * v211);
        const WideVector v219 = (v217 + v218);
        const WideVector v220 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_first.m_core.m_memory.m_ic1);
        const WideVector v221 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_first.m_core.m_memory.m_ic2);
        const WideVector v222 = (v219 - v221);
        const WideVector v223 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_g * v222);
        const WideVector v224 = (v220 + v223);
        const WideVector v225 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_h * v224);
        const WideVector v226 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_g * v225);
        const WideVector v227 = (v221 + v226);
        const WideVector v228 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v229 = (v225 * WideVector::Splat(0x10000000000000p-51));
        const WideVector v230 = (v229 - v220);
        const WideVector v231 = WideVector::IfLess(state.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v228, v230, WideVector::Splat(0.0));
        const WideVector v232 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v233 = (v227 * WideVector::Splat(0x10000000000000p-51));
        const WideVector v234 = (v233 - v221);
        const WideVector v235 = WideVector::IfLess(state.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v232, v234, WideVector::Splat(0.0));
        const WideVector v236 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v237 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_gain * v227);
        const WideVector v238 = WideVector::IfLess(state.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v236, v237, v219);
        state.m_comb.m_controller.m_first.m_core.m_memory.m_allpass = v216;
        state.m_comb.m_controller.m_first.m_core.m_memory.m_ic1 = v231;
        state.m_comb.m_controller.m_first.m_core.m_memory.m_ic2 = v235;
        const bool v239 = (v159 == true);
        Vector v394;
        if (v239)
        {
            const MultiChannelNumber<std::uint32_t, Size> v279 = state.m_comb.m_controller.m_second.m_ages;
            [[maybe_unused]] const auto v285 = state.m_comb.m_ring.ReadAgeOffsets(v279, std::array<std::uint64_t, 1>{{static_cast<std::uint64_t>(0ULL)}});
            const WideVector v286 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_second.m_core.m_memory.m_allpass);
            const WideVector v287 = v285[0].template Convert<double>();
            const WideVector v288 = (v287 * state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain);
            const WideVector v289 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_a * v288);
            const WideVector v290 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_b * v286);
            const WideVector v291 = (v289 + v290);
            const WideVector v292 = v285[0].template Convert<double>();
            const WideVector v293 = (v292 * state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain);
            const WideVector v294 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_b * v293);
            const WideVector v295 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_a * v286);
            const WideVector v296 = (v294 - v295);
            const WideVector v297 = v110.template Convert<double>();
            const WideVector v298 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_sign * v291);
            const WideVector v299 = (v297 + v298);
            const WideVector v300 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_second.m_core.m_memory.m_ic1);
            const WideVector v301 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_second.m_core.m_memory.m_ic2);
            const WideVector v302 = (v299 - v301);
            const WideVector v303 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_g * v302);
            const WideVector v304 = (v300 + v303);
            const WideVector v305 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_h * v304);
            const WideVector v306 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_g * v305);
            const WideVector v307 = (v301 + v306);
            const WideVector v308 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v309 = (v305 * WideVector::Splat(0x10000000000000p-51));
            const WideVector v310 = (v309 - v300);
            const WideVector v311 = WideVector::IfLess(state.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v308, v310, WideVector::Splat(0.0));
            const WideVector v312 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v313 = (v307 * WideVector::Splat(0x10000000000000p-51));
            const WideVector v314 = (v313 - v301);
            const WideVector v315 = WideVector::IfLess(state.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v312, v314, WideVector::Splat(0.0));
            const WideVector v316 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v317 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_gain * v307);
            const WideVector v318 = WideVector::IfLess(state.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v316, v317, v299);
            state.m_comb.m_controller.m_second.m_core.m_memory.m_allpass = v296;
            state.m_comb.m_controller.m_second.m_core.m_memory.m_ic1 = v311;
            state.m_comb.m_controller.m_second.m_core.m_memory.m_ic2 = v315;
            const double v359 = state.m_comb.m_controller.m_mix;
            const double v360 = state.m_comb.m_controller.m_increment;
            const WideVector v364 = (v318 - v238);
            const WideVector v365 = WideVector::Splat(v359);
            const WideVector v366 = (v364 * v365);
            const WideVector v367 = (v238 + v366);
            const double v368 = (v359 + v360);
            const WideVector v369 = WideVector::Splat(v368);
            const WideVector v370 = WideVector::Splat(1.0);
            const WideVector v371 = WideVector::IfLess(v369, v370, WideVector::Splat(1.0), WideVector::Splat(0.0));
            const bool v372 = (v371 != WideVector::Splat(0.0));
            const bool v373 = !v372;
            const bool v374 = (v373 == true);
            if (v374)
            {
                const WideVector v375 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delay;
                const WideVector v376 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_a;
                const WideVector v377 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_b;
                const WideVector v378 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_r;
                const WideVector v379 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain;
                const WideVector v380 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_g;
                const WideVector v381 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_k;
                const WideVector v382 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_h;
                const WideVector v383 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_gain;
                const WideVector v384 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_sign;
                const WideVector v385 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass;
                const WideVector v386 = state.m_comb.m_controller.m_second.m_core.m_memory.m_allpass;
                const WideVector v387 = state.m_comb.m_controller.m_second.m_core.m_memory.m_ic1;
                const WideVector v388 = state.m_comb.m_controller.m_second.m_core.m_memory.m_ic2;
                const MultiChannelNumber<std::uint32_t, Size> v389 = state.m_comb.m_controller.m_second.m_ages;
                const double v390 = 0.0;
                const bool v391 = false;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delay = v375;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_a = v376;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_b = v377;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_r = v378;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain = v379;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_g = v380;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_k = v381;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_h = v382;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_gain = v383;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_sign = v384;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass = v385;
                state.m_comb.m_controller.m_first.m_core.m_memory.m_allpass = v386;
                state.m_comb.m_controller.m_first.m_core.m_memory.m_ic1 = v387;
                state.m_comb.m_controller.m_first.m_core.m_memory.m_ic2 = v388;
                state.m_comb.m_controller.m_first.m_ages = v389;
                state.m_comb.m_controller.m_mix = v390;
                state.m_comb.m_controller.m_active = v391;
            }
            else
            {
                state.m_comb.m_controller.m_mix = v368;
            }

            const Vector v392 = v367.template Convert<Number>();
            state.m_comb.m_ring.Push(v392);
            v394 = v392;
        }
        else
        {
            const Vector v393 = v238.template Convert<Number>();
            state.m_comb.m_ring.Push(v393);
            v394 = v393;
        }

        Output output;
        output.m_sample = v394;
        output.m_noiseModulation = v93;
        output.m_envelopeModulation = input.m_envelope;
        return output;
    }

};
