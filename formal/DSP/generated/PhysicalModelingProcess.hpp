#pragma once

// Generated from DSP.PhysicalModeling.processFrame. Do not edit.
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
        const MultiChannelNumber<std::uint32_t, Size> v135 = state.m_comb.m_controller.m_first.m_ages;
        const bool v155 = state.m_comb.m_controller.m_active;
        [[maybe_unused]] const auto v156 = state.m_comb.m_ring.ReadAgeOffsets(v135, std::array<std::uint64_t, 1>{{static_cast<std::uint64_t>(0ULL)}});
        const WideVector v157 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_first.m_core.m_memory.m_allpass);
        const WideVector v158 = v156[0].template Convert<double>();
        const WideVector v159 = (v158 * state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain);
        const WideVector v160 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_a * v159);
        const WideVector v161 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_b * v157);
        const WideVector v162 = (v160 + v161);
        const WideVector v163 = v156[0].template Convert<double>();
        const WideVector v164 = (v163 * state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain);
        const WideVector v165 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_b * v164);
        const WideVector v166 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_a * v157);
        const WideVector v167 = (v165 - v166);
        const WideVector v168 = v110.template Convert<double>();
        const WideVector v169 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_sign * v162);
        const WideVector v170 = (v168 + v169);
        const WideVector v171 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_first.m_core.m_memory.m_ic1);
        const WideVector v172 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_first.m_core.m_memory.m_ic2);
        const WideVector v173 = (v170 - v172);
        const WideVector v174 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_g * v173);
        const WideVector v175 = (v171 + v174);
        const WideVector v176 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_h * v175);
        const WideVector v177 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_g * v176);
        const WideVector v178 = (v172 + v177);
        const WideVector v179 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v180 = (v176 * WideVector::Splat(0x10000000000000p-51));
        const WideVector v181 = (v180 - v171);
        const WideVector v182 = WideVector::IfLess(state.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v179, v181, WideVector::Splat(0.0));
        const WideVector v183 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v184 = (v178 * WideVector::Splat(0x10000000000000p-51));
        const WideVector v185 = (v184 - v172);
        const WideVector v186 = WideVector::IfLess(state.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v183, v185, WideVector::Splat(0.0));
        const WideVector v187 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v188 = (state.m_comb.m_controller.m_first.m_core.m_coefficients.m_gain * v178);
        const WideVector v189 = WideVector::IfLess(state.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v187, v188, v170);
        state.m_comb.m_controller.m_first.m_core.m_memory.m_allpass = v167;
        state.m_comb.m_controller.m_first.m_core.m_memory.m_ic1 = v182;
        state.m_comb.m_controller.m_first.m_core.m_memory.m_ic2 = v186;
        const bool v190 = (v155 == true);
        Vector v345;
        if (v190)
        {
            const MultiChannelNumber<std::uint32_t, Size> v230 = state.m_comb.m_controller.m_second.m_ages;
            [[maybe_unused]] const auto v236 = state.m_comb.m_ring.ReadAgeOffsets(v230, std::array<std::uint64_t, 1>{{static_cast<std::uint64_t>(0ULL)}});
            const WideVector v237 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_second.m_core.m_memory.m_allpass);
            const WideVector v238 = v236[0].template Convert<double>();
            const WideVector v239 = (v238 * state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain);
            const WideVector v240 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_a * v239);
            const WideVector v241 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_b * v237);
            const WideVector v242 = (v240 + v241);
            const WideVector v243 = v236[0].template Convert<double>();
            const WideVector v244 = (v243 * state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain);
            const WideVector v245 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_b * v244);
            const WideVector v246 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_a * v237);
            const WideVector v247 = (v245 - v246);
            const WideVector v248 = v110.template Convert<double>();
            const WideVector v249 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_sign * v242);
            const WideVector v250 = (v248 + v249);
            const WideVector v251 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_second.m_core.m_memory.m_ic1);
            const WideVector v252 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_comb.m_controller.m_second.m_core.m_memory.m_ic2);
            const WideVector v253 = (v250 - v252);
            const WideVector v254 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_g * v253);
            const WideVector v255 = (v251 + v254);
            const WideVector v256 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_h * v255);
            const WideVector v257 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_g * v256);
            const WideVector v258 = (v252 + v257);
            const WideVector v259 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v260 = (v256 * WideVector::Splat(0x10000000000000p-51));
            const WideVector v261 = (v260 - v251);
            const WideVector v262 = WideVector::IfLess(state.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v259, v261, WideVector::Splat(0.0));
            const WideVector v263 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v264 = (v258 * WideVector::Splat(0x10000000000000p-51));
            const WideVector v265 = (v264 - v252);
            const WideVector v266 = WideVector::IfLess(state.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v263, v265, WideVector::Splat(0.0));
            const WideVector v267 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v268 = (state.m_comb.m_controller.m_second.m_core.m_coefficients.m_gain * v258);
            const WideVector v269 = WideVector::IfLess(state.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v267, v268, v250);
            state.m_comb.m_controller.m_second.m_core.m_memory.m_allpass = v247;
            state.m_comb.m_controller.m_second.m_core.m_memory.m_ic1 = v262;
            state.m_comb.m_controller.m_second.m_core.m_memory.m_ic2 = v266;
            const double v310 = state.m_comb.m_controller.m_mix;
            const double v311 = state.m_comb.m_controller.m_increment;
            const WideVector v315 = (v269 - v189);
            const WideVector v316 = WideVector::Splat(v310);
            const WideVector v317 = (v315 * v316);
            const WideVector v318 = (v189 + v317);
            const double v319 = (v310 + v311);
            const WideVector v320 = WideVector::Splat(v319);
            const WideVector v321 = WideVector::Splat(1.0);
            const WideVector v322 = WideVector::IfLess(v320, v321, WideVector::Splat(1.0), WideVector::Splat(0.0));
            const bool v323 = (v322 != WideVector::Splat(0.0));
            const bool v324 = !v323;
            const bool v325 = (v324 == true);
            if (v325)
            {
                const WideVector v326 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delay;
                const WideVector v327 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_a;
                const WideVector v328 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_b;
                const WideVector v329 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_r;
                const WideVector v330 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain;
                const WideVector v331 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_g;
                const WideVector v332 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_k;
                const WideVector v333 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_h;
                const WideVector v334 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_gain;
                const WideVector v335 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_sign;
                const WideVector v336 = state.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass;
                const WideVector v337 = state.m_comb.m_controller.m_second.m_core.m_memory.m_allpass;
                const WideVector v338 = state.m_comb.m_controller.m_second.m_core.m_memory.m_ic1;
                const WideVector v339 = state.m_comb.m_controller.m_second.m_core.m_memory.m_ic2;
                const MultiChannelNumber<std::uint32_t, Size> v340 = state.m_comb.m_controller.m_second.m_ages;
                const double v341 = 0.0;
                const bool v342 = false;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delay = v326;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_a = v327;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_b = v328;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_r = v329;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain = v330;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_g = v331;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_k = v332;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_h = v333;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_gain = v334;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_sign = v335;
                state.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass = v336;
                state.m_comb.m_controller.m_first.m_core.m_memory.m_allpass = v337;
                state.m_comb.m_controller.m_first.m_core.m_memory.m_ic1 = v338;
                state.m_comb.m_controller.m_first.m_core.m_memory.m_ic2 = v339;
                state.m_comb.m_controller.m_first.m_ages = v340;
                state.m_comb.m_controller.m_mix = v341;
                state.m_comb.m_controller.m_active = v342;
            }
            else
            {
                state.m_comb.m_controller.m_mix = v319;
            }

            const Vector v343 = v318.template Convert<Number>();
            state.m_comb.m_ring.Push(v343);
            v345 = v343;
        }
        else
        {
            const Vector v344 = v189.template Convert<Number>();
            state.m_comb.m_ring.Push(v344);
            v345 = v344;
        }

        Output output;
        output.m_sample = v345;
        output.m_noiseModulation = v93;
        output.m_envelopeModulation = input.m_envelope;
        return output;
    }

};
