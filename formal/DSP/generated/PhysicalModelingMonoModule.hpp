#pragma once

// Generated from SmartGridOne.PhysicalModeling.sourceMono. Do not edit.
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
#include "AHDVoiceInit.hpp"
#include "TunedDecayCombAcceptFirst.hpp"
#include "AHDHistoryPlayback.hpp"
#include "AHDProcess.hpp"
#include "TunedDecayCombStartRetune.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct PhysicalModelingMonoModule
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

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

                } m_core;

                struct
                {
                    WideVector m_phase;
                } m_resonance;

            } m_model;

            struct
            {
                struct
                {
                    Vector m_attackIncrement;
                    Vector m_holdLoops;
                    Vector m_decayIncrement;
                    Vector m_amplitude;
                    bool m_positivePolarity;
                } m_spec;

                struct
                {
                    struct
                    {
                        Vector m_attackMin;
                        Vector m_attackLogRatio;
                        Vector m_decayMin;
                        Vector m_decayLogRatio;
                        Vector m_holdLogBase;
                        Vector m_holdDenominator;
                    } m_ranges;

                    struct
                    {
                        Vector m_previous;
                        Vector m_mapped;
                    } m_attack;

                    struct
                    {
                        Vector m_previous;
                        Vector m_mapped;
                    } m_hold;

                    struct
                    {
                        Vector m_previous;
                        Vector m_mapped;
                    } m_decay;

                } m_mapping;

                AHDVoiceInit::State m_core;
            } m_excitation;

        } m_processor;

        struct
        {
            struct
            {
                Vector m_previous;
                Vector m_mapped;
            } m_cutoff;

            struct
            {
                Vector m_previous;
                Vector m_mapped;
            } m_resonance;

            struct
            {
                Vector m_previous;
                Vector m_mapped;
            } m_rate;

        } m_mapping;

    };

    template<typename EncoderReader, typename Borrowed1, typename Borrowed2>
    struct Input
    {
        EncoderReader m_encoders;
        struct
        {
            size_t m_trio;
            Vector m_oversample;
            Vector m_baseFreq;
            double m_sampleRate;
            struct
            {
                bool m_useHistory;
                struct
                {
                    struct
                    {
                        struct
                        {
                            const Borrowed1& m_value;
                        } m_packet;

                        size_t m_voice;
                        double m_releaseFactor;
                    } m_history;

                    struct
                    {
                        const Borrowed2& m_value;
                    } m_standalone;

                    bool m_standaloneCrossed;
                    struct
                    {
                        bool m_enabled;
                        bool m_gate;
                        double m_phaseDelta;
                    } m_muting;

                } m_lane;

            } m_signal;

        } m_live;

    };

    struct Output
    {
        struct
        {
            Vector m_sample;
            Vector m_noiseModulation;
            Vector m_envelopeModulation;
        } m_audio;

        struct
        {
            WideVector m_crossed;
            WideVector m_offset;
        } m_top;

    };

    template<typename EncoderReader, typename Borrowed1, typename Borrowed2>
    static Output Process(State& state, [[maybe_unused]] const Input<EncoderReader, Borrowed1, Borrowed2>& input)
    {
        const size_t v0 = (static_cast<size_t>(39) + static_cast<size_t>(input.m_live.m_trio));
        const Vector v4 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_encoders.m_getValue[v0]);
        const bool v5 = (state.m_processor.m_excitation.m_mapping.m_attack.m_previous != v4);
        const bool v6 = (v5 == true);
        [[maybe_unused]] Vector v13;
        if (v6)
        {
            const Vector v7 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_encoders.m_getValue[v0]);
            const Vector v8 = (v7 * state.m_processor.m_excitation.m_mapping.m_ranges.m_attackLogRatio);
            const Vector v9 = v8.Exp2();
            const Vector v10 = (v9 * state.m_processor.m_excitation.m_mapping.m_ranges.m_attackMin);
            const Vector v11 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_encoders.m_getValue[v0]);
            state.m_processor.m_excitation.m_mapping.m_attack.m_previous = v11;
            state.m_processor.m_excitation.m_mapping.m_attack.m_mapped = v10;
            v13 = v10;
        }
        else
        {
            const Vector v12 = state.m_processor.m_excitation.m_mapping.m_attack.m_mapped;
            v13 = v12;
        }

        const size_t v16 = (static_cast<size_t>(45) + static_cast<size_t>(input.m_live.m_trio));
        const Vector v18 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_encoders.m_getValue[v16]);
        const bool v19 = (state.m_processor.m_excitation.m_mapping.m_decay.m_previous != v18);
        const bool v20 = (v19 == true);
        [[maybe_unused]] Vector v27;
        if (v20)
        {
            const Vector v21 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_encoders.m_getValue[v16]);
            const Vector v22 = (v21 * state.m_processor.m_excitation.m_mapping.m_ranges.m_decayLogRatio);
            const Vector v23 = v22.Exp2();
            const Vector v24 = (v23 * state.m_processor.m_excitation.m_mapping.m_ranges.m_decayMin);
            const Vector v25 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_encoders.m_getValue[v16]);
            state.m_processor.m_excitation.m_mapping.m_decay.m_previous = v25;
            state.m_processor.m_excitation.m_mapping.m_decay.m_mapped = v24;
            v27 = v24;
        }
        else
        {
            const Vector v26 = state.m_processor.m_excitation.m_mapping.m_decay.m_mapped;
            v27 = v26;
        }

        const size_t v29 = (static_cast<size_t>(42) + static_cast<size_t>(input.m_live.m_trio));
        const bool v32 = (state.m_processor.m_excitation.m_mapping.m_hold.m_previous != input.m_encoders.m_getValue[v29]);
        const bool v33 = (v32 == true);
        [[maybe_unused]] Vector v49;
        if (v33)
        {
            const size_t v35 = (static_cast<size_t>(42) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v38 = (input.m_encoders.m_getValue[v35] * state.m_processor.m_excitation.m_mapping.m_ranges.m_holdLogBase);
            const Vector v39 = v38.Exp2();
            const Vector v40 = (v39 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v41 = (v40 / state.m_processor.m_excitation.m_mapping.m_ranges.m_holdDenominator);
            const Vector v42 = (v41 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-19f : 0x10000000000000p-48)));
            const size_t v44 = (static_cast<size_t>(42) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v47 = input.m_encoders.m_getValue[v44];
            state.m_processor.m_excitation.m_mapping.m_hold.m_previous = v47;
            state.m_processor.m_excitation.m_mapping.m_hold.m_mapped = v42;
            v49 = v42;
        }
        else
        {
            const Vector v48 = state.m_processor.m_excitation.m_mapping.m_hold.m_mapped;
            v49 = v48;
        }

        const size_t v53 = (static_cast<size_t>(48) + static_cast<size_t>(input.m_live.m_trio));
        const Vector v64 = state.m_processor.m_excitation.m_mapping.m_attack.m_mapped;
        const Vector v65 = state.m_processor.m_excitation.m_mapping.m_hold.m_mapped;
        const Vector v66 = state.m_processor.m_excitation.m_mapping.m_decay.m_mapped;
        const Vector v67 = input.m_encoders.m_getValue[v53];
        const bool v68 = false;
        const size_t v69 = (static_cast<size_t>(27) + static_cast<size_t>(input.m_live.m_trio));
        const bool v70 = (state.m_mapping.m_cutoff.m_previous != input.m_encoders.m_getValue[v69]);
        const bool v71 = (v70 == true);
        Vector v79;
        if (v71)
        {
            const size_t v72 = (static_cast<size_t>(27) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v73 = (input.m_encoders.m_getValue[v72] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x8f6805p-20f : 0x11ed00ad335417p-49)));
            const Vector v74 = v73.Exp2();
            const Vector v75 = (v74 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62)));
            const size_t v76 = (static_cast<size_t>(27) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v77 = input.m_encoders.m_getValue[v76];
            state.m_mapping.m_cutoff.m_previous = v77;
            state.m_mapping.m_cutoff.m_mapped = v75;
            v79 = v75;
        }
        else
        {
            const Vector v78 = state.m_mapping.m_cutoff.m_mapped;
            v79 = v78;
        }

        const size_t v80 = (static_cast<size_t>(30) + static_cast<size_t>(input.m_live.m_trio));
        const bool v81 = (state.m_mapping.m_resonance.m_previous != input.m_encoders.m_getValue[v80]);
        const bool v82 = (v81 == true);
        Vector v92;
        if (v82)
        {
            const size_t v83 = (static_cast<size_t>(30) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v84 = (input.m_encoders.m_getValue[v83] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb3abb4p-21f : 0x1675767f54042dp-50)));
            const Vector v85 = v84.Exp2();
            const Vector v86 = (v85 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v88 = (v86 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-18f : 0x18000000000000p-47)));
            const size_t v89 = (static_cast<size_t>(30) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v90 = input.m_encoders.m_getValue[v89];
            state.m_mapping.m_resonance.m_previous = v90;
            state.m_mapping.m_resonance.m_mapped = v88;
            v92 = v88;
        }
        else
        {
            const Vector v91 = state.m_mapping.m_resonance.m_mapped;
            v92 = v91;
        }

        const size_t v93 = (static_cast<size_t>(36) + static_cast<size_t>(input.m_live.m_trio));
        const bool v94 = (state.m_mapping.m_rate.m_previous != input.m_encoders.m_getValue[v93]);
        const bool v95 = (v94 == true);
        Vector v103;
        if (v95)
        {
            const size_t v96 = (static_cast<size_t>(36) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v97 = (input.m_encoders.m_getValue[v96] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xbf7400p-20f : 0x17ee80014fc165p-49)));
            const Vector v98 = v97.Exp2();
            const Vector v99 = (v98 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62)));
            const size_t v100 = (static_cast<size_t>(36) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v101 = input.m_encoders.m_getValue[v100];
            state.m_mapping.m_rate.m_previous = v101;
            state.m_mapping.m_rate.m_mapped = v99;
            v103 = v99;
        }
        else
        {
            const Vector v102 = state.m_mapping.m_rate.m_mapped;
            v103 = v102;
        }

        const bool v104 = (state.m_processor.m_model.m_core.m_exciter.m_q.m_previous != v92);
        const bool v105 = (v104 == true);
        Vector v110;
        if (v105)
        {
            const Vector v106 = (v92 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xdd6754p-22f : 0x1bacea7c065d42p-51)));
            const Vector v107 = v106.Exp2();
            const Vector v108 = (v107 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            state.m_processor.m_model.m_core.m_exciter.m_q.m_previous = v92;
            state.m_processor.m_model.m_core.m_exciter.m_q.m_mapped = v108;
            v110 = v108;
        }
        else
        {
            const Vector v109 = state.m_processor.m_model.m_core.m_exciter.m_q.m_mapped;
            v110 = v109;
        }

        const Vector v111 = (v79 / input.m_live.m_oversample);
        const Vector v112 = Vector::IfLess(v111, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v111, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v113 = (v103 / input.m_live.m_oversample);
        const size_t v114 = (static_cast<size_t>(33) + static_cast<size_t>(input.m_live.m_trio));
        const size_t v115 = (static_cast<size_t>(51) + static_cast<size_t>(input.m_live.m_trio));
        const size_t v116 = (static_cast<size_t>(54) + static_cast<size_t>(input.m_live.m_trio));
        state.m_processor.m_excitation.m_spec.m_attackIncrement = v64;
        state.m_processor.m_excitation.m_spec.m_holdLoops = v65;
        state.m_processor.m_excitation.m_spec.m_decayIncrement = v66;
        state.m_processor.m_excitation.m_spec.m_amplitude = v67;
        state.m_processor.m_excitation.m_spec.m_positivePolarity = v68;
        const WideVector v117 = input.m_encoders.m_getValue[v115].template Convert<double>();
        const WideVector v118 = input.m_encoders.m_getValue[v115].template Convert<double>();
        const WideVector v119 = WideVector::IfLess(v117, WideVector::Splat(0.0), WideVector::Splat(0.0), v118);
        const WideVector v120 = input.m_encoders.m_getValue[v115].template Convert<double>();
        const WideVector v121 = input.m_encoders.m_getValue[v115].template Convert<double>();
        const WideVector v122 = WideVector::IfLess(v120, WideVector::Splat(0.0), WideVector::Splat(0.0), v121);
        const WideVector v123 = WideVector::IfLess(WideVector::Splat(1.0), v119, WideVector::Splat(1.0), v122);
        const WideVector v124 = (-WideVector::Splat(1.0));
        const WideVector v125 = WideVector::IfLess(WideVector::Splat(0x10000000000000p-53), v123, WideVector::Splat(1.0), WideVector::Splat(0.0));
        const WideVector v126 = WideVector::IfLess(v123, WideVector::Splat(0x10000000000000p-53), v124, v125);
        const WideVector v127 = WideVector::Splat(static_cast<double>(16383));
        const WideVector v128 = (WideVector::Splat(0x10000000000000p-53) / v127);
        const WideVector v129 = (WideVector::Splat(1.0) / v127);
        const WideVector v130 = WideVector::IfLess(v126, WideVector::Splat(0.0), v128, v129);
        const WideVector v131 = input.m_encoders.m_getValue[v116].template Convert<double>();
        const WideVector v132 = input.m_encoders.m_getValue[v116].template Convert<double>();
        const WideVector v133 = WideVector::IfLess(v131, WideVector::Splat(0.0), WideVector::Splat(0.0), v132);
        const WideVector v134 = input.m_encoders.m_getValue[v116].template Convert<double>();
        const WideVector v135 = input.m_encoders.m_getValue[v116].template Convert<double>();
        const WideVector v136 = WideVector::IfLess(v134, WideVector::Splat(0.0), WideVector::Splat(0.0), v135);
        const WideVector v137 = WideVector::IfLess(WideVector::Splat(1.0), v133, WideVector::Splat(1.0), v136);
        const WideVector v138 = input.m_live.m_baseFreq.template Convert<double>();
        const WideVector v139 = input.m_live.m_baseFreq.template Convert<double>();
        const WideVector v140 = WideVector::IfLess(v138, v130, v130, v139);
        const WideVector v141 = input.m_live.m_baseFreq.template Convert<double>();
        const WideVector v142 = input.m_live.m_baseFreq.template Convert<double>();
        const WideVector v143 = WideVector::IfLess(v141, v130, v130, v142);
        const WideVector v144 = WideVector::IfLess(WideVector::Splat(0x10000000000000p-54), v140, WideVector::Splat(0x10000000000000p-54), v143);
        const WideVector v145 = (v123 * WideVector::Splat(0x10000000000000p-51));
        const WideVector v146 = (v145 - WideVector::Splat(1.0));
        const WideVector v147 = v146.Abs();
        const WideVector v148 = (v147 * WideVector::Splat(0x18934f0979a371p-49));
        const WideVector v149 = (v148 - WideVector::Splat(0x13ee7b471b3a95p-49));
        const WideVector v150 = (v137 * WideVector::Splat(0x18000000000000p-50));
        const WideVector v151 = (v150 + WideVector::Splat(1.0));
        const WideVector v152 = WideVector::Splat(1.0);
        const WideVector v153 = WideVector::Splat(input.m_live.m_sampleRate);
        const WideVector v154 = WideVector::IfLess(v152, v153, WideVector::Splat(1.0), WideVector::Splat(0.0));
        const bool v155 = (v154 != WideVector::Splat(0.0));
        const bool v156 = (v155 == true);
        double v157;
        if (v156)
        {
            v157 = input.m_live.m_sampleRate;
        }
        else
        {
            v157 = 1.0;
        }

        const bool v158 = !state.m_processor.m_model.m_core.m_comb.m_controller.m_initialized;
        bool v170;
        if (state.m_processor.m_model.m_core.m_comb.m_controller.m_initialized)
        {
            const WideVector v159 = WideVector::Splat(v157);
            const WideVector v160 = WideVector::Splat(state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_sampleRate);
            const bool v161 = (v159 != v160);
            bool v163;
            if (v161)
            {
                v163 = true;
            }
            else
            {
                const bool v162 = (v144 != state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_frequency);
                v163 = v162;
            }

            bool v165;
            if (v163)
            {
                v165 = true;
            }
            else
            {
                const bool v164 = (v126 != state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_feedbackSign);
                v165 = v164;
            }

            bool v167;
            if (v165)
            {
                v167 = true;
            }
            else
            {
                const bool v166 = (v149 != state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_log2DecaySeconds);
                v167 = v166;
            }

            bool v169;
            if (v167)
            {
                v169 = true;
            }
            else
            {
                const bool v168 = (v151 != state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_dampOctaves);
                v169 = v168;
            }

            v170 = v169;
        }
        else
        {
            v170 = false;
        }

        state.m_processor.m_model.m_core.m_comb.m_controller.m_requested.m_frequency = v144;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_requested.m_feedbackSign = v126;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_requested.m_log2DecaySeconds = v149;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_requested.m_dampOctaves = v151;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_requested.m_sampleRate = v157;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_pending = v170;
        const bool v171 = (v158 == true);
        if (v171)
        {
            TunedDecayCombAcceptFirst<Number, Size>::Process(state.m_processor.m_model.m_core.m_comb);
        }
        else
        {
        }

        const Vector v172 = Math4096::TanPi(v112);
        const Vector v173 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v110);
        const Vector v178 = (v172 + v173);
        const Vector v179 = Vector::FusedMultiplyAdd(v172, v178, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v180 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v179);
        const Vector v182 = (v172 + v173);
        const Vector v183 = Vector::FusedMultiplyAdd(v172, v182, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v184 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v183);
        const Vector v185 = (v172 * v184);
        const Vector v186 = (v172 + v173);
        const Vector v187 = Vector::FusedMultiplyAdd(v172, v186, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v188 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v187);
        const Vector v189 = (v172 * v188);
        const Vector v190 = (v172 * v189);
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_k = v173;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a1 = v180;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a2 = v185;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a3 = v190;
        const Vector v200 = (input.m_encoders.m_getValue[v114] - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v201 = (v200 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v202 = (input.m_encoders.m_getValue[v114] / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v203 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), input.m_encoders.m_getValue[v114], v201, v202);
        const Vector v204 = Math4096::Cos2pi(v203);
        const Vector v205 = Math4096::Sin2pi(v203);
        const Vector v206 = input.m_encoders.m_getValue[v114];
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_cosine = v204;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_sine = v205;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_blend = v206;
        state.m_processor.m_model.m_core.m_exciter.m_reducer.m_freq = v113;
        const Vector v207 = state.m_processor.m_excitation.m_spec.m_attackIncrement;
        const Vector v208 = state.m_processor.m_excitation.m_spec.m_holdLoops;
        const Vector v209 = state.m_processor.m_excitation.m_spec.m_decayIncrement;
        const Vector v210 = state.m_processor.m_excitation.m_spec.m_amplitude;
        const bool v211 = state.m_processor.m_excitation.m_spec.m_positivePolarity;
        static_assert(Size == 1);
        const float v212 = static_cast<float>(v207[0]);
        static_assert(Size == 1);
        const float v213 = static_cast<float>(v208[0]);
        static_assert(Size == 1);
        const float v214 = static_cast<float>(v209[0]);
        static_assert(Size == 1);
        const float v215 = static_cast<float>(v210[0]);
        const bool v216 = (input.m_live.m_signal.m_useHistory == true);
        [[maybe_unused]] double v306;
        [[maybe_unused]] bool v307;
        [[maybe_unused]] bool v308;
        float v309;
        [[maybe_unused]] float v310;
        if (v216)
        {
            const double v217 = state.m_processor.m_excitation.m_core.m_mutingLevel;
            const float v218 = static_cast<float>(v217);
            const double v219 = static_cast<double>(v212);
            const double v220 = static_cast<double>(v213);
            const double v221 = static_cast<double>(v214);
            const size_t v222 = (static_cast<size_t>(input.m_live.m_signal.m_lane.m_history.m_voice) / static_cast<size_t>(3));
            const size_t v223 = (static_cast<size_t>(input.m_live.m_signal.m_lane.m_history.m_voice) % static_cast<size_t>(3));
            bool v224;
            if (input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_change.m_present)
            {
                v224 = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_change.m_value.m_crossings[v222].m_present;
            }
            else
            {
                v224 = false;
            }

            bool v227;
            if (v224)
            {
                const bool v225 = (input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_change.m_value.m_crossings[v222].m_value.m_direction == 0u);
                bool v226;
                if (v225)
                {
                    v226 = true;
                }
                else
                {
                    v226 = false;
                }

                v227 = v226;
            }
            else
            {
                v227 = false;
            }

            bool v230;
            if (v224)
            {
                const bool v228 = (input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_change.m_value.m_crossings[v222].m_value.m_direction == 1u);
                bool v229;
                if (v228)
                {
                    v229 = true;
                }
                else
                {
                    v229 = false;
                }

                v230 = v229;
            }
            else
            {
                v230 = false;
            }

            bool v231;
            if (v230)
            {
                v231 = ((((input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_change.m_value.m_noteStarted) >> input.m_live.m_signal.m_lane.m_history.m_voice) & 1u) != 0);
            }
            else
            {
                v231 = false;
            }

            bool v232;
            if (input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_change.m_present)
            {
                v232 = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_change.m_value.m_started;
            }
            else
            {
                v232 = false;
            }

            AHDHistoryPlayback::Output v233;
            {
                AHDHistoryPlayback::Input v234;
                v234.m_settings.m_attackIncrement = v219;
                v234.m_settings.m_holdLoops = v220;
                v234.m_settings.m_decayIncrement = v221;
                v234.m_settings.m_releaseFactor = input.m_live.m_signal.m_lane.m_history.m_releaseFactor;
                v234.m_deltas.m_deltaPhase = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v222].m_deltas.m_deltaPhase;
                v234.m_deltas.m_releaseDelta = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v222].m_deltas.m_releaseDelta;
                v234.m_holdFactor = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v222].m_events.m_holdFactor;
                v234.m_forwardCrossing = v227;
                v234.m_backwardCrossing = v230;
                v234.m_trigger = ((((input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v222].m_events.m_trigger) >> v223) & 1u) != 0);
                v234.m_reverseTrigger = v231;
                v234.m_releaseRequested = ((((input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v222].m_events.m_release) >> v223) & 1u) != 0);
                v234.m_subsampleTrigger = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v222].m_events.m_subsampleTrigger;
                v234.m_edgePhase = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_change.m_value.m_crossings[v222].m_value.m_phase;
                v234.m_phase = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_phase;
                v234.m_transportRunning = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_transportRunning;
                v234.m_started = v232;
                v234.m_turnaroundPhase.m_present = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v222].m_turnaroundPhase.m_present;
                v234.m_turnaroundPhase.m_value = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v222].m_turnaroundPhase.m_value;
                v233 = AHDHistoryPlayback::Process(state.m_processor.m_excitation.m_core.m_playback, v234);
            }
            const double v235 = v233.m_level;
            state.m_processor.m_excitation.m_core.m_standalone.m_rawOutput = v235;
            const double v236 = static_cast<double>(v215);
            const double v237 = (v233.m_level * v236);
            const bool v238 = (v211 == true);
            double v242;
            if (v238)
            {
                v242 = v237;
            }
            else
            {
                const double v239 = static_cast<double>(v215);
                const double v240 = (1.0 - v239);
                const double v241 = (v240 + v237);
                v242 = v241;
            }

            const float v243 = static_cast<float>(v242);
            const bool v244 = (input.m_live.m_signal.m_useHistory == true);
            bool v247;
            bool v248;
            if (v244)
            {
                const size_t v245 = (static_cast<size_t>(input.m_live.m_signal.m_lane.m_history.m_voice) % static_cast<size_t>(3));
                const size_t v246 = (static_cast<size_t>(input.m_live.m_signal.m_lane.m_history.m_voice) / static_cast<size_t>(3));
                v247 = ((((input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v246].m_events.m_trigger) >> v245) & 1u) != 0);
                v248 = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v246].m_events.m_voiceCellCrossed;
            }
            else
            {
                v247 = input.m_live.m_signal.m_lane.m_standalone.m_value.m_trigger;
                v248 = input.m_live.m_signal.m_lane.m_standaloneCrossed;
            }

            const size_t v249 = state.m_processor.m_excitation.m_core.m_observation.m_stage;
            const bool v250 = (v233.m_idle == true);
            size_t v253;
            if (v250)
            {
                v253 = 0;
            }
            else
            {
                const bool v251 = (v233.m_releasing == true);
                size_t v252;
                if (v251)
                {
                    v252 = 2;
                }
                else
                {
                    v252 = 1;
                }

                v253 = v252;
            }

            const bool v254 = (v249 == v253);
            bool v255;
            if (v254)
            {
                v255 = true;
            }
            else
            {
                v255 = false;
            }

            const bool v256 = !v255;
            bool v257;
            if (v248)
            {
                v257 = v233.m_idle;
            }
            else
            {
                v257 = false;
            }

            const bool v258 = false;
            state.m_processor.m_excitation.m_core.m_observation.m_stage = v253;
            state.m_processor.m_excitation.m_core.m_observation.m_changed = v256;
            state.m_processor.m_excitation.m_core.m_observation.m_triggered = v247;
            state.m_processor.m_excitation.m_core.m_observation.m_voiceCellCrossed = v248;
            state.m_processor.m_excitation.m_core.m_observation.m_endBeforeTrigger = v258;
            state.m_processor.m_excitation.m_core.m_observation.m_endAfterCrossing = v257;
            state.m_processor.m_excitation.m_core.m_observation.m_amplitude = v215;
            v306 = v233.m_level;
            v307 = v233.m_idle;
            v308 = v233.m_releasing;
            v309 = v243;
            v310 = v218;
        }
        else
        {
            const double v259 = state.m_processor.m_excitation.m_core.m_mutingLevel;
            const float v260 = static_cast<float>(v259);
            const bool v261 = (state.m_processor.m_excitation.m_core.m_observation.m_stage == 0);
            bool v262;
            if (v261)
            {
                v262 = true;
            }
            else
            {
                v262 = false;
            }

            const bool v263 = !v262;
            const double v267 = state.m_processor.m_excitation.m_core.m_standalone.m_rawOutput;
            const bool v270 = state.m_processor.m_excitation.m_core.m_standalone.m_armed;
            bool v271;
            if (v263)
            {
                v271 = true;
            }
            else
            {
                v271 = v270;
            }

            bool v272;
            if (v271)
            {
                v272 = true;
            }
            else
            {
                v272 = input.m_live.m_signal.m_lane.m_standalone.m_value.m_trigger;
            }

            const bool v273 = (v272 == true);
            double v280;
            bool v281;
            bool v282;
            if (v273)
            {
                const double v274 = static_cast<double>(v212);
                const double v275 = static_cast<double>(v213);
                const double v276 = static_cast<double>(v214);
                AHDProcess::Input v277;
                v277.m_deltaPhase = input.m_live.m_signal.m_lane.m_standalone.m_value.m_deltaPhase;
                v277.m_releaseDelta = input.m_live.m_signal.m_lane.m_standalone.m_value.m_releaseDelta;
                v277.m_holdFactor = input.m_live.m_signal.m_lane.m_standalone.m_value.m_holdFactor;
                v277.m_attackIncrement = v274;
                v277.m_holdLoops = v275;
                v277.m_decayIncrement = v276;
                v277.m_releaseFactor = input.m_live.m_signal.m_lane.m_standalone.m_value.m_releaseFactor;
                v277.m_trigger = input.m_live.m_signal.m_lane.m_standalone.m_value.m_trigger;
                v277.m_releaseRequested = input.m_live.m_signal.m_lane.m_standalone.m_value.m_releaseRequested;
                [[maybe_unused]] const auto v278 = AHDProcess::Process(state.m_processor.m_excitation.m_core.m_standalone, v277);
                const double v279 = state.m_processor.m_excitation.m_core.m_standalone.m_rawOutput;
                v280 = v279;
                v281 = v278.m_idle;
                v282 = v278.m_releasing;
            }
            else
            {
                v280 = v267;
                v281 = true;
                v282 = false;
            }

            const double v283 = static_cast<double>(v215);
            const double v284 = (v280 * v283);
            const bool v285 = (v211 == true);
            double v289;
            if (v285)
            {
                v289 = v284;
            }
            else
            {
                const double v286 = static_cast<double>(v215);
                const double v287 = (1.0 - v286);
                const double v288 = (v287 + v284);
                v289 = v288;
            }

            const float v290 = static_cast<float>(v289);
            const bool v291 = (input.m_live.m_signal.m_useHistory == true);
            bool v294;
            bool v295;
            if (v291)
            {
                const size_t v292 = (static_cast<size_t>(input.m_live.m_signal.m_lane.m_history.m_voice) % static_cast<size_t>(3));
                const size_t v293 = (static_cast<size_t>(input.m_live.m_signal.m_lane.m_history.m_voice) / static_cast<size_t>(3));
                v294 = ((((input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v293].m_events.m_trigger) >> v292) & 1u) != 0);
                v295 = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v293].m_events.m_voiceCellCrossed;
            }
            else
            {
                v294 = input.m_live.m_signal.m_lane.m_standalone.m_value.m_trigger;
                v295 = input.m_live.m_signal.m_lane.m_standaloneCrossed;
            }

            const size_t v296 = state.m_processor.m_excitation.m_core.m_observation.m_stage;
            const bool v297 = (v281 == true);
            size_t v300;
            if (v297)
            {
                v300 = 0;
            }
            else
            {
                const bool v298 = (v282 == true);
                size_t v299;
                if (v298)
                {
                    v299 = 2;
                }
                else
                {
                    v299 = 1;
                }

                v300 = v299;
            }

            const bool v301 = (v296 == v300);
            bool v302;
            if (v301)
            {
                v302 = true;
            }
            else
            {
                v302 = false;
            }

            const bool v303 = !v302;
            bool v304;
            if (v295)
            {
                v304 = v281;
            }
            else
            {
                v304 = false;
            }

            const bool v305 = false;
            state.m_processor.m_excitation.m_core.m_observation.m_stage = v300;
            state.m_processor.m_excitation.m_core.m_observation.m_changed = v303;
            state.m_processor.m_excitation.m_core.m_observation.m_triggered = v294;
            state.m_processor.m_excitation.m_core.m_observation.m_voiceCellCrossed = v295;
            state.m_processor.m_excitation.m_core.m_observation.m_endBeforeTrigger = v305;
            state.m_processor.m_excitation.m_core.m_observation.m_endAfterCrossing = v304;
            state.m_processor.m_excitation.m_core.m_observation.m_amplitude = v215;
            v306 = v280;
            v307 = v281;
            v308 = v282;
            v309 = v290;
            v310 = v260;
        }

        static_assert(Size == 1);
        Vector v311{};
        for (std::size_t v312 = 0; v312 < 1; ++v312)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v311[v312] = v309;
        }

        const MultiChannelNumber<std::uint32_t, Size> v313 = (13 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(state.m_processor.m_model.m_core.m_exciter.m_noise.m_bits.Load() << 13) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v314 = MultiChannelNumber<std::uint32_t, Size>::FromVector(state.m_processor.m_model.m_core.m_exciter.m_noise.m_bits.Load() ^ v313.Load());
        const MultiChannelNumber<std::uint32_t, Size> v315 = (17 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v314.Load() >> 17) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v316 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v314.Load() ^ v315.Load());
        const MultiChannelNumber<std::uint32_t, Size> v317 = (5 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v316.Load() << 5) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v318 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v316.Load() ^ v317.Load());
        const MultiChannelNumber<std::uint32_t, Size> v319 = (13 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v318.Load() << 13) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v320 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v318.Load() ^ v319.Load());
        const MultiChannelNumber<std::uint32_t, Size> v321 = (17 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v320.Load() >> 17) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v322 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v320.Load() ^ v321.Load());
        const MultiChannelNumber<std::uint32_t, Size> v323 = (5 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v322.Load() << 5) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v324 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v322.Load() ^ v323.Load());
        const MultiChannelNumber<std::uint32_t, Size> v325 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(65535));
        const MultiChannelNumber<std::uint32_t, Size> v326 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v318.Load() & v325.Load());
        const Vector v327 = v326.template Convert<Number>();
        const MultiChannelNumber<std::uint32_t, Size> v328 = (16 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v318.Load() >> 16) : MultiChannelNumber<std::uint32_t, Size>());
        const Vector v329 = v328.template Convert<Number>();
        const Vector v330 = (v327 + v329);
        const MultiChannelNumber<std::uint32_t, Size> v331 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(65535));
        const MultiChannelNumber<std::uint32_t, Size> v332 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v324.Load() & v331.Load());
        const Vector v333 = v332.template Convert<Number>();
        const Vector v334 = (v330 + v333);
        const MultiChannelNumber<std::uint32_t, Size> v335 = (16 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v324.Load() >> 16) : MultiChannelNumber<std::uint32_t, Size>());
        const Vector v336 = v335.template Convert<Number>();
        const Vector v337 = (v334 + v336);
        const Vector v341 = (v337 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffff00p-7f : 0x1fffe000000000p-36)));
        const Vector v342 = (v341 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x93cd3ap-40f : 0x1279a74590331cp-69)));
        state.m_processor.m_model.m_core.m_exciter.m_noise.m_bits = v324;
        const Vector v343 = (v342 - state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic2);
        const Vector v344 = (state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a1 * state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic1);
        const Vector v345 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a2, v343, v344);
        const Vector v346 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a2, state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic1, state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic2);
        const Vector v347 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a3, v343, v346);
        const Vector v348 = (-state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_k);
        const Vector v349 = Vector::FusedMultiplyAdd(v348, v345, v342);
        const Vector v350 = (v349 - v347);
        const Vector v351 = (-state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic1);
        const Vector v352 = Vector::FusedMultiplyAdd(v345, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v351);
        const Vector v353 = (-state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic2);
        const Vector v354 = Vector::FusedMultiplyAdd(v347, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v353);
        const Vector v359 = (v347 * state.m_processor.m_model.m_core.m_exciter.m_svf.m_cosine);
        const Vector v360 = Vector::FusedMultiplyAdd(v345, state.m_processor.m_model.m_core.m_exciter.m_svf.m_sine, v359);
        const Vector v361 = (v345 * state.m_processor.m_model.m_core.m_exciter.m_svf.m_cosine);
        const Vector v362 = Vector::FusedMultiplyAdd(v350, state.m_processor.m_model.m_core.m_exciter.m_svf.m_sine, v361);
        const Vector v363 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), state.m_processor.m_model.m_core.m_exciter.m_svf.m_blend, v362, v360);
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic1 = v352;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic2 = v354;
        const Vector v364 = (v311 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd49a78p-22f : 0x1a934f0979a371p-51)));
        const Vector v365 = v364.Exp2();
        const Vector v366 = (v365 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v367 = (v366 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x900000p-20f : 0x12000000000000p-49)));
        const Vector v368 = Vector::IfLess(state.m_processor.m_model.m_core.m_exciter.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_processor.m_model.m_core.m_exciter.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v369 = (state.m_processor.m_model.m_core.m_exciter.m_reducer.m_phase + v368);
        const Vector v370 = (v363 * v367);
        const Vector v371 = Vector::IfLess(v369, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_processor.m_model.m_core.m_exciter.m_reducer.m_output, v370);
        const Vector v372 = v369.Floor();
        const Vector v373 = (v369 - v372);
        const Vector v374 = Vector::IfLess(v369, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v369, v373);
        const Vector v375 = (v363 * v367);
        const Vector v376 = Vector::IfLess(state.m_processor.m_model.m_core.m_exciter.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v371, v375);
        state.m_processor.m_model.m_core.m_exciter.m_reducer.m_phase = v374;
        state.m_processor.m_model.m_core.m_exciter.m_reducer.m_output = v371;
        const Vector v377 = (v363 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v378 = (v377 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v379 = (v376 - state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic2);
        const Vector v380 = (state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a1 * state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic1);
        const Vector v381 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a2, v379, v380);
        const Vector v382 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a2, state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic1, state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic2);
        const Vector v383 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a3, v379, v382);
        const Vector v387 = (-state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic1);
        const Vector v388 = Vector::FusedMultiplyAdd(v381, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v387);
        const Vector v389 = (-state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic2);
        const Vector v390 = Vector::FusedMultiplyAdd(v383, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v389);
        const Vector v395 = (v383 * state.m_processor.m_model.m_core.m_outputFilter.m_gain);
        state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic1 = v388;
        state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic2 = v390;
        const bool v439 = state.m_processor.m_model.m_core.m_comb.m_controller.m_pending;
        const bool v440 = state.m_processor.m_model.m_core.m_comb.m_controller.m_active;
        const bool v441 = (v440 == true);
        bool v444;
        if (v441)
        {
            v444 = true;
        }
        else
        {
            const bool v442 = (v439 == true);
            bool v443;
            if (v442)
            {
                TunedDecayCombStartRetune<Number, Size>::Process(state.m_processor.m_model.m_core.m_comb);
                v443 = true;
            }
            else
            {
                v443 = false;
            }

            v444 = v443;
        }

        const MultiChannelNumber<std::uint32_t, Size> v469 = state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_ages;
        [[maybe_unused]] const auto v490 = state.m_processor.m_model.m_core.m_comb.m_ring.ReadAgeOffsets(v469, std::array<std::uint64_t, 1>{{static_cast<std::uint64_t>(0ULL)}});
        const WideVector v491 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_allpass);
        const WideVector v492 = v490[0].template Convert<double>();
        const WideVector v493 = (v492 * state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain);
        const WideVector v494 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_a * v493);
        const WideVector v495 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_b * v491);
        const WideVector v496 = (v494 + v495);
        const WideVector v497 = v490[0].template Convert<double>();
        const WideVector v498 = (v497 * state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain);
        const WideVector v499 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_b * v498);
        const WideVector v500 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_a * v491);
        const WideVector v501 = (v499 - v500);
        const WideVector v502 = v395.template Convert<double>();
        const WideVector v503 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_sign * v496);
        const WideVector v504 = (v502 + v503);
        const WideVector v505 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic1);
        const WideVector v506 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic2);
        const WideVector v507 = (v504 - v506);
        const WideVector v508 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_g * v507);
        const WideVector v509 = (v505 + v508);
        const WideVector v510 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_h * v509);
        const WideVector v511 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_g * v510);
        const WideVector v512 = (v506 + v511);
        const WideVector v513 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v514 = (v510 * WideVector::Splat(0x10000000000000p-51));
        const WideVector v515 = (v514 - v505);
        const WideVector v516 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v513, v515, WideVector::Splat(0.0));
        const WideVector v517 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v518 = (v512 * WideVector::Splat(0x10000000000000p-51));
        const WideVector v519 = (v518 - v506);
        const WideVector v520 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v517, v519, WideVector::Splat(0.0));
        const WideVector v521 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v522 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_gain * v512);
        const WideVector v523 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v521, v522, v504);
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_allpass = v501;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic1 = v516;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic2 = v520;
        const bool v524 = (v444 == true);
        Vector v679;
        if (v524)
        {
            const MultiChannelNumber<std::uint32_t, Size> v564 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_ages;
            [[maybe_unused]] const auto v570 = state.m_processor.m_model.m_core.m_comb.m_ring.ReadAgeOffsets(v564, std::array<std::uint64_t, 1>{{static_cast<std::uint64_t>(0ULL)}});
            const WideVector v571 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_allpass);
            const WideVector v572 = v570[0].template Convert<double>();
            const WideVector v573 = (v572 * state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain);
            const WideVector v574 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_a * v573);
            const WideVector v575 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_b * v571);
            const WideVector v576 = (v574 + v575);
            const WideVector v577 = v570[0].template Convert<double>();
            const WideVector v578 = (v577 * state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain);
            const WideVector v579 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_b * v578);
            const WideVector v580 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_a * v571);
            const WideVector v581 = (v579 - v580);
            const WideVector v582 = v395.template Convert<double>();
            const WideVector v583 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_sign * v576);
            const WideVector v584 = (v582 + v583);
            const WideVector v585 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic1);
            const WideVector v586 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic2);
            const WideVector v587 = (v584 - v586);
            const WideVector v588 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_g * v587);
            const WideVector v589 = (v585 + v588);
            const WideVector v590 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_h * v589);
            const WideVector v591 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_g * v590);
            const WideVector v592 = (v586 + v591);
            const WideVector v593 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v594 = (v590 * WideVector::Splat(0x10000000000000p-51));
            const WideVector v595 = (v594 - v585);
            const WideVector v596 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v593, v595, WideVector::Splat(0.0));
            const WideVector v597 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v598 = (v592 * WideVector::Splat(0x10000000000000p-51));
            const WideVector v599 = (v598 - v586);
            const WideVector v600 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v597, v599, WideVector::Splat(0.0));
            const WideVector v601 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v602 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_gain * v592);
            const WideVector v603 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v601, v602, v584);
            state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_allpass = v581;
            state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic1 = v596;
            state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic2 = v600;
            const double v644 = state.m_processor.m_model.m_core.m_comb.m_controller.m_mix;
            const double v645 = state.m_processor.m_model.m_core.m_comb.m_controller.m_increment;
            const WideVector v649 = (v603 - v523);
            const WideVector v650 = WideVector::Splat(v644);
            const WideVector v651 = (v649 * v650);
            const WideVector v652 = (v523 + v651);
            const double v653 = (v644 + v645);
            const WideVector v654 = WideVector::Splat(v653);
            const WideVector v655 = WideVector::Splat(1.0);
            const WideVector v656 = WideVector::IfLess(v654, v655, WideVector::Splat(1.0), WideVector::Splat(0.0));
            const bool v657 = (v656 != WideVector::Splat(0.0));
            const bool v658 = !v657;
            const bool v659 = (v658 == true);
            if (v659)
            {
                const WideVector v660 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_delay;
                const WideVector v661 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_a;
                const WideVector v662 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_b;
                const WideVector v663 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_r;
                const WideVector v664 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain;
                const WideVector v665 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_g;
                const WideVector v666 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_k;
                const WideVector v667 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_h;
                const WideVector v668 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_gain;
                const WideVector v669 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_sign;
                const WideVector v670 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass;
                const WideVector v671 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_allpass;
                const WideVector v672 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic1;
                const WideVector v673 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic2;
                const MultiChannelNumber<std::uint32_t, Size> v674 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_ages;
                const double v675 = 0.0;
                const bool v676 = false;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_delay = v660;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_a = v661;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_b = v662;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_r = v663;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain = v664;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_g = v665;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_k = v666;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_h = v667;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_gain = v668;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_sign = v669;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass = v670;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_allpass = v671;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic1 = v672;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic2 = v673;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_ages = v674;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_mix = v675;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_active = v676;
            }
            else
            {
                state.m_processor.m_model.m_core.m_comb.m_controller.m_mix = v653;
            }

            const Vector v677 = v652.template Convert<Number>();
            state.m_processor.m_model.m_core.m_comb.m_ring.Push(v677);
            v679 = v677;
        }
        else
        {
            const Vector v678 = v523.template Convert<Number>();
            state.m_processor.m_model.m_core.m_comb.m_ring.Push(v678);
            v679 = v678;
        }

        const WideVector v685 = state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_frequency;
        const WideVector v686 = state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_feedbackSign;
        const WideVector v725 = WideVector::IfLess(WideVector::Splat(0.0), v686, v685, WideVector::Splat(0.0));
        const WideVector v726 = WideVector::IfLess(v686, WideVector::Splat(0.0), v685, v725);
        const WideVector v727 = state.m_processor.m_model.m_resonance.m_phase;
        const WideVector v728 = (v727 + v726);
        const WideVector v729 = v728.Floor();
        const WideVector v730 = (v728 - v729);
        const WideVector v731 = WideVector::IfLess(v728, WideVector::Splat(1.0), WideVector::Splat(0.0), WideVector::Splat(1.0));
        const WideVector v732 = WideVector::IfLess(v728, WideVector::Splat(1.0), v728, v730);
        state.m_processor.m_model.m_resonance.m_phase = v732;
        const bool v733 = (v731 != WideVector::Splat(0.0));
        const bool v734 = (v733 == true);
        WideVector v739;
        if (v734)
        {
            const WideVector v735 = (-v730);
            const WideVector v736 = WideVector::IfLess(WideVector::Splat(0.0), v731, v735, WideVector::Splat(0.0));
            const WideVector v737 = WideVector::IfLess(WideVector::Splat(0.0), v731, v726, WideVector::Splat(1.0));
            const WideVector v738 = (v736 / v737);
            v739 = v738;
        }
        else
        {
            v739 = WideVector::Splat(0.0);
        }

        Output output;
        output.m_audio.m_sample = v679;
        output.m_audio.m_noiseModulation = v378;
        output.m_audio.m_envelopeModulation = v311;
        output.m_top.m_crossed = v731;
        output.m_top.m_offset = v739;
        return output;
    }

};
