#pragma once

// Generated from SmartGridOne.PhysicalModeling.source. Do not edit.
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
#include "AHDHistoryPlayback.hpp"
#include "TunedDecayCombAcceptFirst.hpp"
#include "AHDProcess.hpp"
#include "TunedDecayCombStartRetune.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct PhysicalModelingModule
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

                struct
                {
                    struct m_localVoices_Element
                    {
                        struct
                        {
                            size_t m_stage;
                            double m_position;
                            double m_startOutput;
                            double m_rawOutput;
                            double m_holdFactor;
                            double m_idlePhase;
                            bool m_armed;
                        } m_standalone;

                        double m_mutingLevel;
                        struct
                        {
                            size_t m_stage;
                            bool m_changed;
                            bool m_triggered;
                            bool m_voiceCellCrossed;
                            bool m_endBeforeTrigger;
                            bool m_endAfterCrossing;
                            float m_amplitude;
                        } m_observation;

                    };

                    std::array<m_localVoices_Element, 3> m_localVoices;
                    std::array<AHDHistoryPlayback::State, 3> m_historyVoices;
                } m_core;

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
                    const Borrowed1& m_value;
                } m_history;

                struct
                {
                    const Borrowed2& m_value;
                } m_envelopes;

                size_t m_firstVoice;
                std::array<bool, 3> m_mutingGates;
                double m_mutingPhaseDelta;
                bool m_useVoiceGain;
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
        const bool v212 = (input.m_live.m_signal.m_useHistory == true);
        [[maybe_unused]] double v563;
        [[maybe_unused]] bool v564;
        [[maybe_unused]] bool v565;
        [[maybe_unused]] float v566;
        [[maybe_unused]] float v567;
        [[maybe_unused]] float v568;
        [[maybe_unused]] double v569;
        [[maybe_unused]] bool v570;
        [[maybe_unused]] bool v571;
        [[maybe_unused]] float v572;
        [[maybe_unused]] float v573;
        [[maybe_unused]] float v574;
        [[maybe_unused]] double v575;
        [[maybe_unused]] bool v576;
        [[maybe_unused]] bool v577;
        [[maybe_unused]] float v578;
        [[maybe_unused]] float v579;
        [[maybe_unused]] float v580;
        Vector v581;
        if (v212)
        {
            const double v213 = state.m_processor.m_excitation.m_core.m_localVoices[0].m_mutingLevel;
            const float v214 = static_cast<float>(v213);
            const double v215 = state.m_processor.m_excitation.m_core.m_localVoices[1].m_mutingLevel;
            const float v216 = static_cast<float>(v215);
            const double v217 = state.m_processor.m_excitation.m_core.m_localVoices[2].m_mutingLevel;
            const float v218 = static_cast<float>(v217);
            static_assert(Size == 3);
            const float v219 = static_cast<float>(state.m_processor.m_excitation.m_spec.m_attackIncrement[0]);
            static_assert(Size == 3);
            const float v220 = static_cast<float>(state.m_processor.m_excitation.m_spec.m_holdLoops[0]);
            static_assert(Size == 3);
            const float v221 = static_cast<float>(state.m_processor.m_excitation.m_spec.m_decayIncrement[0]);
            static_assert(Size == 3);
            static_assert(Size == 3);
            const float v223 = static_cast<float>(state.m_processor.m_excitation.m_spec.m_amplitude[0]);
            const double v224 = static_cast<double>(v219);
            const double v225 = static_cast<double>(v220);
            const double v226 = static_cast<double>(v221);
            const double v227 = static_cast<double>(input.m_live.m_signal.m_envelopes.m_value[0].m_releaseFactor);
            const size_t v228 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(0));
            const size_t v229 = (static_cast<size_t>(v228) / static_cast<size_t>(3));
            const size_t v230 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(0));
            const size_t v231 = (static_cast<size_t>(v230) % static_cast<size_t>(3));
            bool v232;
            if (input.m_live.m_signal.m_history.m_value.m_change.m_present)
            {
                v232 = input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v229].m_present;
            }
            else
            {
                v232 = false;
            }

            bool v235;
            if (v232)
            {
                const bool v233 = (input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v229].m_value.m_direction == 0u);
                bool v234;
                if (v233)
                {
                    v234 = true;
                }
                else
                {
                    v234 = false;
                }

                v235 = v234;
            }
            else
            {
                v235 = false;
            }

            bool v238;
            if (v232)
            {
                const bool v236 = (input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v229].m_value.m_direction == 1u);
                bool v237;
                if (v236)
                {
                    v237 = true;
                }
                else
                {
                    v237 = false;
                }

                v238 = v237;
            }
            else
            {
                v238 = false;
            }

            bool v240;
            if (v238)
            {
                const size_t v239 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(0));
                v240 = ((((input.m_live.m_signal.m_history.m_value.m_change.m_value.m_noteStarted) >> v239) & 1u) != 0);
            }
            else
            {
                v240 = false;
            }

            bool v241;
            if (input.m_live.m_signal.m_history.m_value.m_change.m_present)
            {
                v241 = input.m_live.m_signal.m_history.m_value.m_change.m_value.m_started;
            }
            else
            {
                v241 = false;
            }

            AHDHistoryPlayback::Output v242;
            {
                AHDHistoryPlayback::Input v243;
                v243.m_settings.m_attackIncrement = v224;
                v243.m_settings.m_holdLoops = v225;
                v243.m_settings.m_decayIncrement = v226;
                v243.m_settings.m_releaseFactor = v227;
                v243.m_deltas.m_deltaPhase = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v229].m_deltas.m_deltaPhase;
                v243.m_deltas.m_releaseDelta = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v229].m_deltas.m_releaseDelta;
                v243.m_holdFactor = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v229].m_events.m_holdFactor;
                v243.m_forwardCrossing = v235;
                v243.m_backwardCrossing = v238;
                v243.m_trigger = ((((input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v229].m_events.m_trigger) >> v231) & 1u) != 0);
                v243.m_reverseTrigger = v240;
                v243.m_releaseRequested = ((((input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v229].m_events.m_release) >> v231) & 1u) != 0);
                v243.m_subsampleTrigger = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v229].m_events.m_subsampleTrigger;
                v243.m_edgePhase = input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v229].m_value.m_phase;
                v243.m_phase = input.m_live.m_signal.m_history.m_value.m_controls.m_phase;
                v243.m_transportRunning = input.m_live.m_signal.m_history.m_value.m_controls.m_transportRunning;
                v243.m_started = v241;
                v243.m_turnaroundPhase.m_present = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v229].m_turnaroundPhase.m_present;
                v243.m_turnaroundPhase.m_value = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v229].m_turnaroundPhase.m_value;
                v242 = AHDHistoryPlayback::Process(state.m_processor.m_excitation.m_core.m_historyVoices[0], v243);
            }
            const double v244 = v242.m_level;
            state.m_processor.m_excitation.m_core.m_localVoices[0].m_standalone.m_rawOutput = v244;
            const double v245 = static_cast<double>(v223);
            const double v246 = (v242.m_level * v245);
            const bool v247 = (v211 == true);
            double v251;
            if (v247)
            {
                v251 = v246;
            }
            else
            {
                const double v248 = static_cast<double>(v223);
                const double v249 = (1.0 - v248);
                const double v250 = (v249 + v246);
                v251 = v250;
            }

            const float v252 = static_cast<float>(v251);
            const size_t v253 = state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_stage;
            const bool v254 = (v242.m_idle == true);
            size_t v257;
            if (v254)
            {
                v257 = 0;
            }
            else
            {
                const bool v255 = (v242.m_releasing == true);
                size_t v256;
                if (v255)
                {
                    v256 = 2;
                }
                else
                {
                    v256 = 1;
                }

                v257 = v256;
            }

            const bool v258 = (v253 == v257);
            bool v259;
            if (v258)
            {
                v259 = true;
            }
            else
            {
                v259 = false;
            }

            const bool v260 = !v259;
            const size_t v261 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(0));
            const size_t v262 = (static_cast<size_t>(v261) % static_cast<size_t>(3));
            const size_t v263 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(0));
            const size_t v264 = (static_cast<size_t>(v263) / static_cast<size_t>(3));
            const size_t v267 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(0));
            const size_t v268 = (static_cast<size_t>(v267) / static_cast<size_t>(3));
            const size_t v271 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(0));
            const size_t v272 = (static_cast<size_t>(v271) / static_cast<size_t>(3));
            bool v273;
            if (input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v272].m_events.m_voiceCellCrossed)
            {
                v273 = v242.m_idle;
            }
            else
            {
                v273 = false;
            }

            const bool v274 = ((((input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v264].m_events.m_trigger) >> v262) & 1u) != 0);
            const bool v275 = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v268].m_events.m_voiceCellCrossed;
            const bool v276 = false;
            state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_stage = v257;
            state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_changed = v260;
            state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_triggered = v274;
            state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_voiceCellCrossed = v275;
            state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_endBeforeTrigger = v276;
            state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_endAfterCrossing = v273;
            state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_amplitude = v223;
            static_assert(Size == 3);
            const float v277 = static_cast<float>(v207[1]);
            static_assert(Size == 3);
            const float v278 = static_cast<float>(v208[1]);
            static_assert(Size == 3);
            const float v279 = static_cast<float>(v209[1]);
            static_assert(Size == 3);
            static_assert(Size == 3);
            const float v281 = static_cast<float>(v210[1]);
            const double v282 = static_cast<double>(v277);
            const double v283 = static_cast<double>(v278);
            const double v284 = static_cast<double>(v279);
            const double v285 = static_cast<double>(input.m_live.m_signal.m_envelopes.m_value[1].m_releaseFactor);
            const size_t v286 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(1));
            const size_t v287 = (static_cast<size_t>(v286) / static_cast<size_t>(3));
            const size_t v288 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(1));
            const size_t v289 = (static_cast<size_t>(v288) % static_cast<size_t>(3));
            bool v290;
            if (input.m_live.m_signal.m_history.m_value.m_change.m_present)
            {
                v290 = input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v287].m_present;
            }
            else
            {
                v290 = false;
            }

            bool v293;
            if (v290)
            {
                const bool v291 = (input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v287].m_value.m_direction == 0u);
                bool v292;
                if (v291)
                {
                    v292 = true;
                }
                else
                {
                    v292 = false;
                }

                v293 = v292;
            }
            else
            {
                v293 = false;
            }

            bool v296;
            if (v290)
            {
                const bool v294 = (input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v287].m_value.m_direction == 1u);
                bool v295;
                if (v294)
                {
                    v295 = true;
                }
                else
                {
                    v295 = false;
                }

                v296 = v295;
            }
            else
            {
                v296 = false;
            }

            bool v298;
            if (v296)
            {
                const size_t v297 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(1));
                v298 = ((((input.m_live.m_signal.m_history.m_value.m_change.m_value.m_noteStarted) >> v297) & 1u) != 0);
            }
            else
            {
                v298 = false;
            }

            bool v299;
            if (input.m_live.m_signal.m_history.m_value.m_change.m_present)
            {
                v299 = input.m_live.m_signal.m_history.m_value.m_change.m_value.m_started;
            }
            else
            {
                v299 = false;
            }

            AHDHistoryPlayback::Output v300;
            {
                AHDHistoryPlayback::Input v301;
                v301.m_settings.m_attackIncrement = v282;
                v301.m_settings.m_holdLoops = v283;
                v301.m_settings.m_decayIncrement = v284;
                v301.m_settings.m_releaseFactor = v285;
                v301.m_deltas.m_deltaPhase = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v287].m_deltas.m_deltaPhase;
                v301.m_deltas.m_releaseDelta = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v287].m_deltas.m_releaseDelta;
                v301.m_holdFactor = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v287].m_events.m_holdFactor;
                v301.m_forwardCrossing = v293;
                v301.m_backwardCrossing = v296;
                v301.m_trigger = ((((input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v287].m_events.m_trigger) >> v289) & 1u) != 0);
                v301.m_reverseTrigger = v298;
                v301.m_releaseRequested = ((((input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v287].m_events.m_release) >> v289) & 1u) != 0);
                v301.m_subsampleTrigger = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v287].m_events.m_subsampleTrigger;
                v301.m_edgePhase = input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v287].m_value.m_phase;
                v301.m_phase = input.m_live.m_signal.m_history.m_value.m_controls.m_phase;
                v301.m_transportRunning = input.m_live.m_signal.m_history.m_value.m_controls.m_transportRunning;
                v301.m_started = v299;
                v301.m_turnaroundPhase.m_present = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v287].m_turnaroundPhase.m_present;
                v301.m_turnaroundPhase.m_value = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v287].m_turnaroundPhase.m_value;
                v300 = AHDHistoryPlayback::Process(state.m_processor.m_excitation.m_core.m_historyVoices[1], v301);
            }
            const double v302 = v300.m_level;
            state.m_processor.m_excitation.m_core.m_localVoices[1].m_standalone.m_rawOutput = v302;
            const double v303 = static_cast<double>(v281);
            const double v304 = (v300.m_level * v303);
            const bool v305 = (v211 == true);
            double v309;
            if (v305)
            {
                v309 = v304;
            }
            else
            {
                const double v306 = static_cast<double>(v281);
                const double v307 = (1.0 - v306);
                const double v308 = (v307 + v304);
                v309 = v308;
            }

            const float v310 = static_cast<float>(v309);
            const size_t v311 = state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_stage;
            const bool v312 = (v300.m_idle == true);
            size_t v315;
            if (v312)
            {
                v315 = 0;
            }
            else
            {
                const bool v313 = (v300.m_releasing == true);
                size_t v314;
                if (v313)
                {
                    v314 = 2;
                }
                else
                {
                    v314 = 1;
                }

                v315 = v314;
            }

            const bool v316 = (v311 == v315);
            bool v317;
            if (v316)
            {
                v317 = true;
            }
            else
            {
                v317 = false;
            }

            const bool v318 = !v317;
            const size_t v319 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(1));
            const size_t v320 = (static_cast<size_t>(v319) % static_cast<size_t>(3));
            const size_t v321 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(1));
            const size_t v322 = (static_cast<size_t>(v321) / static_cast<size_t>(3));
            const size_t v325 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(1));
            const size_t v326 = (static_cast<size_t>(v325) / static_cast<size_t>(3));
            const size_t v329 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(1));
            const size_t v330 = (static_cast<size_t>(v329) / static_cast<size_t>(3));
            bool v331;
            if (input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v330].m_events.m_voiceCellCrossed)
            {
                v331 = v300.m_idle;
            }
            else
            {
                v331 = false;
            }

            const bool v332 = ((((input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v322].m_events.m_trigger) >> v320) & 1u) != 0);
            const bool v333 = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v326].m_events.m_voiceCellCrossed;
            const bool v334 = false;
            state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_stage = v315;
            state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_changed = v318;
            state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_triggered = v332;
            state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_voiceCellCrossed = v333;
            state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_endBeforeTrigger = v334;
            state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_endAfterCrossing = v331;
            state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_amplitude = v281;
            static_assert(Size == 3);
            const float v335 = static_cast<float>(v207[2]);
            static_assert(Size == 3);
            const float v336 = static_cast<float>(v208[2]);
            static_assert(Size == 3);
            const float v337 = static_cast<float>(v209[2]);
            static_assert(Size == 3);
            static_assert(Size == 3);
            const float v339 = static_cast<float>(v210[2]);
            const double v340 = static_cast<double>(v335);
            const double v341 = static_cast<double>(v336);
            const double v342 = static_cast<double>(v337);
            const double v343 = static_cast<double>(input.m_live.m_signal.m_envelopes.m_value[2].m_releaseFactor);
            const size_t v344 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(2));
            const size_t v345 = (static_cast<size_t>(v344) / static_cast<size_t>(3));
            const size_t v346 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(2));
            const size_t v347 = (static_cast<size_t>(v346) % static_cast<size_t>(3));
            bool v348;
            if (input.m_live.m_signal.m_history.m_value.m_change.m_present)
            {
                v348 = input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v345].m_present;
            }
            else
            {
                v348 = false;
            }

            bool v351;
            if (v348)
            {
                const bool v349 = (input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v345].m_value.m_direction == 0u);
                bool v350;
                if (v349)
                {
                    v350 = true;
                }
                else
                {
                    v350 = false;
                }

                v351 = v350;
            }
            else
            {
                v351 = false;
            }

            bool v354;
            if (v348)
            {
                const bool v352 = (input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v345].m_value.m_direction == 1u);
                bool v353;
                if (v352)
                {
                    v353 = true;
                }
                else
                {
                    v353 = false;
                }

                v354 = v353;
            }
            else
            {
                v354 = false;
            }

            bool v356;
            if (v354)
            {
                const size_t v355 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(2));
                v356 = ((((input.m_live.m_signal.m_history.m_value.m_change.m_value.m_noteStarted) >> v355) & 1u) != 0);
            }
            else
            {
                v356 = false;
            }

            bool v357;
            if (input.m_live.m_signal.m_history.m_value.m_change.m_present)
            {
                v357 = input.m_live.m_signal.m_history.m_value.m_change.m_value.m_started;
            }
            else
            {
                v357 = false;
            }

            AHDHistoryPlayback::Output v358;
            {
                AHDHistoryPlayback::Input v359;
                v359.m_settings.m_attackIncrement = v340;
                v359.m_settings.m_holdLoops = v341;
                v359.m_settings.m_decayIncrement = v342;
                v359.m_settings.m_releaseFactor = v343;
                v359.m_deltas.m_deltaPhase = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v345].m_deltas.m_deltaPhase;
                v359.m_deltas.m_releaseDelta = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v345].m_deltas.m_releaseDelta;
                v359.m_holdFactor = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v345].m_events.m_holdFactor;
                v359.m_forwardCrossing = v351;
                v359.m_backwardCrossing = v354;
                v359.m_trigger = ((((input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v345].m_events.m_trigger) >> v347) & 1u) != 0);
                v359.m_reverseTrigger = v356;
                v359.m_releaseRequested = ((((input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v345].m_events.m_release) >> v347) & 1u) != 0);
                v359.m_subsampleTrigger = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v345].m_events.m_subsampleTrigger;
                v359.m_edgePhase = input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v345].m_value.m_phase;
                v359.m_phase = input.m_live.m_signal.m_history.m_value.m_controls.m_phase;
                v359.m_transportRunning = input.m_live.m_signal.m_history.m_value.m_controls.m_transportRunning;
                v359.m_started = v357;
                v359.m_turnaroundPhase.m_present = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v345].m_turnaroundPhase.m_present;
                v359.m_turnaroundPhase.m_value = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v345].m_turnaroundPhase.m_value;
                v358 = AHDHistoryPlayback::Process(state.m_processor.m_excitation.m_core.m_historyVoices[2], v359);
            }
            const double v360 = v358.m_level;
            state.m_processor.m_excitation.m_core.m_localVoices[2].m_standalone.m_rawOutput = v360;
            const double v361 = static_cast<double>(v339);
            const double v362 = (v358.m_level * v361);
            const bool v363 = (v211 == true);
            double v367;
            if (v363)
            {
                v367 = v362;
            }
            else
            {
                const double v364 = static_cast<double>(v339);
                const double v365 = (1.0 - v364);
                const double v366 = (v365 + v362);
                v367 = v366;
            }

            const float v368 = static_cast<float>(v367);
            const size_t v369 = state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_stage;
            const bool v370 = (v358.m_idle == true);
            size_t v373;
            if (v370)
            {
                v373 = 0;
            }
            else
            {
                const bool v371 = (v358.m_releasing == true);
                size_t v372;
                if (v371)
                {
                    v372 = 2;
                }
                else
                {
                    v372 = 1;
                }

                v373 = v372;
            }

            const bool v374 = (v369 == v373);
            bool v375;
            if (v374)
            {
                v375 = true;
            }
            else
            {
                v375 = false;
            }

            const bool v376 = !v375;
            const size_t v377 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(2));
            const size_t v378 = (static_cast<size_t>(v377) % static_cast<size_t>(3));
            const size_t v379 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(2));
            const size_t v380 = (static_cast<size_t>(v379) / static_cast<size_t>(3));
            const size_t v383 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(2));
            const size_t v384 = (static_cast<size_t>(v383) / static_cast<size_t>(3));
            const size_t v387 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(2));
            const size_t v388 = (static_cast<size_t>(v387) / static_cast<size_t>(3));
            bool v389;
            if (input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v388].m_events.m_voiceCellCrossed)
            {
                v389 = v358.m_idle;
            }
            else
            {
                v389 = false;
            }

            const bool v390 = ((((input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v380].m_events.m_trigger) >> v378) & 1u) != 0);
            const bool v391 = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v384].m_events.m_voiceCellCrossed;
            const bool v392 = false;
            state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_stage = v373;
            state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_changed = v376;
            state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_triggered = v390;
            state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_voiceCellCrossed = v391;
            state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_endBeforeTrigger = v392;
            state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_endAfterCrossing = v389;
            state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_amplitude = v339;
            static_assert(Size == 3);
            Vector v393{};
            for (std::size_t v394 = 0; v394 < 3; ++v394)
            {
                const bool v395 = (v394 == 0);
                bool v396;
                if (v395)
                {
                    v396 = true;
                }
                else
                {
                    v396 = false;
                }

                const bool v397 = (v396 == true);
                float v402;
                if (v397)
                {
                    v402 = v252;
                }
                else
                {
                    const bool v398 = (v394 == 1);
                    bool v399;
                    if (v398)
                    {
                        v399 = true;
                    }
                    else
                    {
                        v399 = false;
                    }

                    const bool v400 = (v399 == true);
                    float v401;
                    if (v400)
                    {
                        v401 = v310;
                    }
                    else
                    {
                        v401 = v368;
                    }

                    v402 = v401;
                }

                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                v393[v394] = v402;
            }

            v563 = v242.m_level;
            v564 = v242.m_idle;
            v565 = v242.m_releasing;
            v566 = v252;
            v567 = v223;
            v568 = v214;
            v569 = v300.m_level;
            v570 = v300.m_idle;
            v571 = v300.m_releasing;
            v572 = v310;
            v573 = v281;
            v574 = v216;
            v575 = v358.m_level;
            v576 = v358.m_idle;
            v577 = v358.m_releasing;
            v578 = v368;
            v579 = v339;
            v580 = v218;
            v581 = v393;
        }
        else
        {
            const double v403 = state.m_processor.m_excitation.m_core.m_localVoices[0].m_mutingLevel;
            const float v404 = static_cast<float>(v403);
            const double v405 = state.m_processor.m_excitation.m_core.m_localVoices[1].m_mutingLevel;
            const float v406 = static_cast<float>(v405);
            const double v407 = state.m_processor.m_excitation.m_core.m_localVoices[2].m_mutingLevel;
            const float v408 = static_cast<float>(v407);
            static_assert(Size == 3);
            const float v409 = static_cast<float>(state.m_processor.m_excitation.m_spec.m_attackIncrement[0]);
            static_assert(Size == 3);
            const float v410 = static_cast<float>(state.m_processor.m_excitation.m_spec.m_holdLoops[0]);
            static_assert(Size == 3);
            const float v411 = static_cast<float>(state.m_processor.m_excitation.m_spec.m_decayIncrement[0]);
            static_assert(Size == 3);
            static_assert(Size == 3);
            const float v413 = static_cast<float>(state.m_processor.m_excitation.m_spec.m_amplitude[0]);
            const bool v414 = (state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_stage == 0);
            bool v415;
            if (v414)
            {
                v415 = true;
            }
            else
            {
                v415 = false;
            }

            const bool v416 = !v415;
            const double v420 = state.m_processor.m_excitation.m_core.m_localVoices[0].m_standalone.m_rawOutput;
            const bool v423 = state.m_processor.m_excitation.m_core.m_localVoices[0].m_standalone.m_armed;
            bool v424;
            if (v416)
            {
                v424 = true;
            }
            else
            {
                v424 = v423;
            }

            bool v425;
            if (v424)
            {
                v425 = true;
            }
            else
            {
                v425 = input.m_live.m_signal.m_envelopes.m_value[0].m_trig;
            }

            const bool v426 = (v425 == true);
            double v434;
            bool v435;
            bool v436;
            if (v426)
            {
                const double v427 = static_cast<double>(v409);
                const double v428 = static_cast<double>(v410);
                const double v429 = static_cast<double>(v411);
                const double v430 = static_cast<double>(input.m_live.m_signal.m_envelopes.m_value[0].m_releaseFactor);
                AHDProcess::Input v431;
                v431.m_deltaPhase = input.m_live.m_signal.m_envelopes.m_value[0].m_deltaPhase;
                v431.m_releaseDelta = input.m_live.m_signal.m_envelopes.m_value[0].m_releaseDelta;
                v431.m_holdFactor = input.m_live.m_signal.m_envelopes.m_value[0].m_holdFactor;
                v431.m_attackIncrement = v427;
                v431.m_holdLoops = v428;
                v431.m_decayIncrement = v429;
                v431.m_releaseFactor = v430;
                v431.m_trigger = input.m_live.m_signal.m_envelopes.m_value[0].m_trig;
                v431.m_releaseRequested = input.m_live.m_signal.m_envelopes.m_value[0].m_release;
                [[maybe_unused]] const auto v432 = AHDProcess::Process(state.m_processor.m_excitation.m_core.m_localVoices[0].m_standalone, v431);
                const double v433 = state.m_processor.m_excitation.m_core.m_localVoices[0].m_standalone.m_rawOutput;
                v434 = v433;
                v435 = v432.m_idle;
                v436 = v432.m_releasing;
            }
            else
            {
                v434 = v420;
                v435 = true;
                v436 = false;
            }

            const double v437 = static_cast<double>(v413);
            const double v438 = (v434 * v437);
            const bool v439 = (v211 == true);
            double v443;
            if (v439)
            {
                v443 = v438;
            }
            else
            {
                const double v440 = static_cast<double>(v413);
                const double v441 = (1.0 - v440);
                const double v442 = (v441 + v438);
                v443 = v442;
            }

            const float v444 = static_cast<float>(v443);
            const size_t v445 = state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_stage;
            const bool v446 = (v435 == true);
            size_t v449;
            if (v446)
            {
                v449 = 0;
            }
            else
            {
                const bool v447 = (v436 == true);
                size_t v448;
                if (v447)
                {
                    v448 = 2;
                }
                else
                {
                    v448 = 1;
                }

                v449 = v448;
            }

            const bool v450 = (v445 == v449);
            bool v451;
            if (v450)
            {
                v451 = true;
            }
            else
            {
                v451 = false;
            }

            const bool v452 = !v451;
            bool v453;
            if (input.m_live.m_signal.m_envelopes.m_value[0].m_voiceCellCrossed)
            {
                v453 = v435;
            }
            else
            {
                v453 = false;
            }

            const bool v454 = input.m_live.m_signal.m_envelopes.m_value[0].m_trig;
            const bool v455 = input.m_live.m_signal.m_envelopes.m_value[0].m_voiceCellCrossed;
            const bool v456 = false;
            state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_stage = v449;
            state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_changed = v452;
            state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_triggered = v454;
            state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_voiceCellCrossed = v455;
            state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_endBeforeTrigger = v456;
            state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_endAfterCrossing = v453;
            state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_amplitude = v413;
            static_assert(Size == 3);
            const float v457 = static_cast<float>(v207[1]);
            static_assert(Size == 3);
            const float v458 = static_cast<float>(v208[1]);
            static_assert(Size == 3);
            const float v459 = static_cast<float>(v209[1]);
            static_assert(Size == 3);
            static_assert(Size == 3);
            const float v461 = static_cast<float>(v210[1]);
            const bool v462 = (state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_stage == 0);
            bool v463;
            if (v462)
            {
                v463 = true;
            }
            else
            {
                v463 = false;
            }

            const bool v464 = !v463;
            const double v468 = state.m_processor.m_excitation.m_core.m_localVoices[1].m_standalone.m_rawOutput;
            const bool v471 = state.m_processor.m_excitation.m_core.m_localVoices[1].m_standalone.m_armed;
            bool v472;
            if (v464)
            {
                v472 = true;
            }
            else
            {
                v472 = v471;
            }

            bool v473;
            if (v472)
            {
                v473 = true;
            }
            else
            {
                v473 = input.m_live.m_signal.m_envelopes.m_value[1].m_trig;
            }

            const bool v474 = (v473 == true);
            double v482;
            bool v483;
            bool v484;
            if (v474)
            {
                const double v475 = static_cast<double>(v457);
                const double v476 = static_cast<double>(v458);
                const double v477 = static_cast<double>(v459);
                const double v478 = static_cast<double>(input.m_live.m_signal.m_envelopes.m_value[1].m_releaseFactor);
                AHDProcess::Input v479;
                v479.m_deltaPhase = input.m_live.m_signal.m_envelopes.m_value[1].m_deltaPhase;
                v479.m_releaseDelta = input.m_live.m_signal.m_envelopes.m_value[1].m_releaseDelta;
                v479.m_holdFactor = input.m_live.m_signal.m_envelopes.m_value[1].m_holdFactor;
                v479.m_attackIncrement = v475;
                v479.m_holdLoops = v476;
                v479.m_decayIncrement = v477;
                v479.m_releaseFactor = v478;
                v479.m_trigger = input.m_live.m_signal.m_envelopes.m_value[1].m_trig;
                v479.m_releaseRequested = input.m_live.m_signal.m_envelopes.m_value[1].m_release;
                [[maybe_unused]] const auto v480 = AHDProcess::Process(state.m_processor.m_excitation.m_core.m_localVoices[1].m_standalone, v479);
                const double v481 = state.m_processor.m_excitation.m_core.m_localVoices[1].m_standalone.m_rawOutput;
                v482 = v481;
                v483 = v480.m_idle;
                v484 = v480.m_releasing;
            }
            else
            {
                v482 = v468;
                v483 = true;
                v484 = false;
            }

            const double v485 = static_cast<double>(v461);
            const double v486 = (v482 * v485);
            const bool v487 = (v211 == true);
            double v491;
            if (v487)
            {
                v491 = v486;
            }
            else
            {
                const double v488 = static_cast<double>(v461);
                const double v489 = (1.0 - v488);
                const double v490 = (v489 + v486);
                v491 = v490;
            }

            const float v492 = static_cast<float>(v491);
            const size_t v493 = state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_stage;
            const bool v494 = (v483 == true);
            size_t v497;
            if (v494)
            {
                v497 = 0;
            }
            else
            {
                const bool v495 = (v484 == true);
                size_t v496;
                if (v495)
                {
                    v496 = 2;
                }
                else
                {
                    v496 = 1;
                }

                v497 = v496;
            }

            const bool v498 = (v493 == v497);
            bool v499;
            if (v498)
            {
                v499 = true;
            }
            else
            {
                v499 = false;
            }

            const bool v500 = !v499;
            bool v501;
            if (input.m_live.m_signal.m_envelopes.m_value[1].m_voiceCellCrossed)
            {
                v501 = v483;
            }
            else
            {
                v501 = false;
            }

            const bool v502 = input.m_live.m_signal.m_envelopes.m_value[1].m_trig;
            const bool v503 = input.m_live.m_signal.m_envelopes.m_value[1].m_voiceCellCrossed;
            const bool v504 = false;
            state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_stage = v497;
            state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_changed = v500;
            state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_triggered = v502;
            state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_voiceCellCrossed = v503;
            state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_endBeforeTrigger = v504;
            state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_endAfterCrossing = v501;
            state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_amplitude = v461;
            static_assert(Size == 3);
            const float v505 = static_cast<float>(v207[2]);
            static_assert(Size == 3);
            const float v506 = static_cast<float>(v208[2]);
            static_assert(Size == 3);
            const float v507 = static_cast<float>(v209[2]);
            static_assert(Size == 3);
            static_assert(Size == 3);
            const float v509 = static_cast<float>(v210[2]);
            const bool v510 = (state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_stage == 0);
            bool v511;
            if (v510)
            {
                v511 = true;
            }
            else
            {
                v511 = false;
            }

            const bool v512 = !v511;
            const double v516 = state.m_processor.m_excitation.m_core.m_localVoices[2].m_standalone.m_rawOutput;
            const bool v519 = state.m_processor.m_excitation.m_core.m_localVoices[2].m_standalone.m_armed;
            bool v520;
            if (v512)
            {
                v520 = true;
            }
            else
            {
                v520 = v519;
            }

            bool v521;
            if (v520)
            {
                v521 = true;
            }
            else
            {
                v521 = input.m_live.m_signal.m_envelopes.m_value[2].m_trig;
            }

            const bool v522 = (v521 == true);
            double v530;
            bool v531;
            bool v532;
            if (v522)
            {
                const double v523 = static_cast<double>(v505);
                const double v524 = static_cast<double>(v506);
                const double v525 = static_cast<double>(v507);
                const double v526 = static_cast<double>(input.m_live.m_signal.m_envelopes.m_value[2].m_releaseFactor);
                AHDProcess::Input v527;
                v527.m_deltaPhase = input.m_live.m_signal.m_envelopes.m_value[2].m_deltaPhase;
                v527.m_releaseDelta = input.m_live.m_signal.m_envelopes.m_value[2].m_releaseDelta;
                v527.m_holdFactor = input.m_live.m_signal.m_envelopes.m_value[2].m_holdFactor;
                v527.m_attackIncrement = v523;
                v527.m_holdLoops = v524;
                v527.m_decayIncrement = v525;
                v527.m_releaseFactor = v526;
                v527.m_trigger = input.m_live.m_signal.m_envelopes.m_value[2].m_trig;
                v527.m_releaseRequested = input.m_live.m_signal.m_envelopes.m_value[2].m_release;
                [[maybe_unused]] const auto v528 = AHDProcess::Process(state.m_processor.m_excitation.m_core.m_localVoices[2].m_standalone, v527);
                const double v529 = state.m_processor.m_excitation.m_core.m_localVoices[2].m_standalone.m_rawOutput;
                v530 = v529;
                v531 = v528.m_idle;
                v532 = v528.m_releasing;
            }
            else
            {
                v530 = v516;
                v531 = true;
                v532 = false;
            }

            const double v533 = static_cast<double>(v509);
            const double v534 = (v530 * v533);
            const bool v535 = (v211 == true);
            double v539;
            if (v535)
            {
                v539 = v534;
            }
            else
            {
                const double v536 = static_cast<double>(v509);
                const double v537 = (1.0 - v536);
                const double v538 = (v537 + v534);
                v539 = v538;
            }

            const float v540 = static_cast<float>(v539);
            const size_t v541 = state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_stage;
            const bool v542 = (v531 == true);
            size_t v545;
            if (v542)
            {
                v545 = 0;
            }
            else
            {
                const bool v543 = (v532 == true);
                size_t v544;
                if (v543)
                {
                    v544 = 2;
                }
                else
                {
                    v544 = 1;
                }

                v545 = v544;
            }

            const bool v546 = (v541 == v545);
            bool v547;
            if (v546)
            {
                v547 = true;
            }
            else
            {
                v547 = false;
            }

            const bool v548 = !v547;
            bool v549;
            if (input.m_live.m_signal.m_envelopes.m_value[2].m_voiceCellCrossed)
            {
                v549 = v531;
            }
            else
            {
                v549 = false;
            }

            const bool v550 = input.m_live.m_signal.m_envelopes.m_value[2].m_trig;
            const bool v551 = input.m_live.m_signal.m_envelopes.m_value[2].m_voiceCellCrossed;
            const bool v552 = false;
            state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_stage = v545;
            state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_changed = v548;
            state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_triggered = v550;
            state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_voiceCellCrossed = v551;
            state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_endBeforeTrigger = v552;
            state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_endAfterCrossing = v549;
            state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_amplitude = v509;
            static_assert(Size == 3);
            Vector v553{};
            for (std::size_t v554 = 0; v554 < 3; ++v554)
            {
                const bool v555 = (v554 == 0);
                bool v556;
                if (v555)
                {
                    v556 = true;
                }
                else
                {
                    v556 = false;
                }

                const bool v557 = (v556 == true);
                float v562;
                if (v557)
                {
                    v562 = v444;
                }
                else
                {
                    const bool v558 = (v554 == 1);
                    bool v559;
                    if (v558)
                    {
                        v559 = true;
                    }
                    else
                    {
                        v559 = false;
                    }

                    const bool v560 = (v559 == true);
                    float v561;
                    if (v560)
                    {
                        v561 = v492;
                    }
                    else
                    {
                        v561 = v540;
                    }

                    v562 = v561;
                }

                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                v553[v554] = v562;
            }

            v563 = v434;
            v564 = v435;
            v565 = v436;
            v566 = v444;
            v567 = v413;
            v568 = v404;
            v569 = v482;
            v570 = v483;
            v571 = v484;
            v572 = v492;
            v573 = v461;
            v574 = v406;
            v575 = v530;
            v576 = v531;
            v577 = v532;
            v578 = v540;
            v579 = v509;
            v580 = v408;
            v581 = v553;
        }

        const MultiChannelNumber<std::uint32_t, Size> v582 = (13 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(state.m_processor.m_model.m_core.m_exciter.m_noise.m_bits.Load() << 13) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v583 = MultiChannelNumber<std::uint32_t, Size>::FromVector(state.m_processor.m_model.m_core.m_exciter.m_noise.m_bits.Load() ^ v582.Load());
        const MultiChannelNumber<std::uint32_t, Size> v584 = (17 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v583.Load() >> 17) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v585 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v583.Load() ^ v584.Load());
        const MultiChannelNumber<std::uint32_t, Size> v586 = (5 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v585.Load() << 5) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v587 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v585.Load() ^ v586.Load());
        const MultiChannelNumber<std::uint32_t, Size> v588 = (13 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v587.Load() << 13) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v589 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v587.Load() ^ v588.Load());
        const MultiChannelNumber<std::uint32_t, Size> v590 = (17 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v589.Load() >> 17) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v591 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v589.Load() ^ v590.Load());
        const MultiChannelNumber<std::uint32_t, Size> v592 = (5 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v591.Load() << 5) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v593 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v591.Load() ^ v592.Load());
        const MultiChannelNumber<std::uint32_t, Size> v594 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(65535));
        const MultiChannelNumber<std::uint32_t, Size> v595 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v587.Load() & v594.Load());
        const Vector v596 = v595.template Convert<Number>();
        const MultiChannelNumber<std::uint32_t, Size> v597 = (16 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v587.Load() >> 16) : MultiChannelNumber<std::uint32_t, Size>());
        const Vector v598 = v597.template Convert<Number>();
        const Vector v599 = (v596 + v598);
        const MultiChannelNumber<std::uint32_t, Size> v600 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(65535));
        const MultiChannelNumber<std::uint32_t, Size> v601 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v593.Load() & v600.Load());
        const Vector v602 = v601.template Convert<Number>();
        const Vector v603 = (v599 + v602);
        const MultiChannelNumber<std::uint32_t, Size> v604 = (16 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v593.Load() >> 16) : MultiChannelNumber<std::uint32_t, Size>());
        const Vector v605 = v604.template Convert<Number>();
        const Vector v606 = (v603 + v605);
        const Vector v610 = (v606 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffff00p-7f : 0x1fffe000000000p-36)));
        const Vector v611 = (v610 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x93cd3ap-40f : 0x1279a74590331cp-69)));
        state.m_processor.m_model.m_core.m_exciter.m_noise.m_bits = v593;
        const Vector v612 = (v611 - state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic2);
        const Vector v613 = (state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a1 * state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic1);
        const Vector v614 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a2, v612, v613);
        const Vector v615 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a2, state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic1, state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic2);
        const Vector v616 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a3, v612, v615);
        const Vector v617 = (-state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_k);
        const Vector v618 = Vector::FusedMultiplyAdd(v617, v614, v611);
        const Vector v619 = (v618 - v616);
        const Vector v620 = (-state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic1);
        const Vector v621 = Vector::FusedMultiplyAdd(v614, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v620);
        const Vector v622 = (-state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic2);
        const Vector v623 = Vector::FusedMultiplyAdd(v616, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v622);
        const Vector v628 = (v616 * state.m_processor.m_model.m_core.m_exciter.m_svf.m_cosine);
        const Vector v629 = Vector::FusedMultiplyAdd(v614, state.m_processor.m_model.m_core.m_exciter.m_svf.m_sine, v628);
        const Vector v630 = (v614 * state.m_processor.m_model.m_core.m_exciter.m_svf.m_cosine);
        const Vector v631 = Vector::FusedMultiplyAdd(v619, state.m_processor.m_model.m_core.m_exciter.m_svf.m_sine, v630);
        const Vector v632 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), state.m_processor.m_model.m_core.m_exciter.m_svf.m_blend, v631, v629);
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic1 = v621;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic2 = v623;
        const Vector v633 = (v581 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd49a78p-22f : 0x1a934f0979a371p-51)));
        const Vector v634 = v633.Exp2();
        const Vector v635 = (v634 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v636 = (v635 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x900000p-20f : 0x12000000000000p-49)));
        const Vector v637 = Vector::IfLess(state.m_processor.m_model.m_core.m_exciter.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_processor.m_model.m_core.m_exciter.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v638 = (state.m_processor.m_model.m_core.m_exciter.m_reducer.m_phase + v637);
        const Vector v639 = (v632 * v636);
        const Vector v640 = Vector::IfLess(v638, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_processor.m_model.m_core.m_exciter.m_reducer.m_output, v639);
        const Vector v641 = v638.Floor();
        const Vector v642 = (v638 - v641);
        const Vector v643 = Vector::IfLess(v638, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v638, v642);
        const Vector v644 = (v632 * v636);
        const Vector v645 = Vector::IfLess(state.m_processor.m_model.m_core.m_exciter.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v640, v644);
        state.m_processor.m_model.m_core.m_exciter.m_reducer.m_phase = v643;
        state.m_processor.m_model.m_core.m_exciter.m_reducer.m_output = v640;
        const Vector v646 = (v632 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v647 = (v646 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v648 = (v645 - state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic2);
        const Vector v649 = (state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a1 * state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic1);
        const Vector v650 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a2, v648, v649);
        const Vector v651 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a2, state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic1, state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic2);
        const Vector v652 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a3, v648, v651);
        const Vector v656 = (-state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic1);
        const Vector v657 = Vector::FusedMultiplyAdd(v650, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v656);
        const Vector v658 = (-state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic2);
        const Vector v659 = Vector::FusedMultiplyAdd(v652, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v658);
        const Vector v664 = (v652 * state.m_processor.m_model.m_core.m_outputFilter.m_gain);
        state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic1 = v657;
        state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic2 = v659;
        const bool v708 = state.m_processor.m_model.m_core.m_comb.m_controller.m_pending;
        const bool v709 = state.m_processor.m_model.m_core.m_comb.m_controller.m_active;
        const bool v710 = (v709 == true);
        bool v713;
        if (v710)
        {
            v713 = true;
        }
        else
        {
            const bool v711 = (v708 == true);
            bool v712;
            if (v711)
            {
                TunedDecayCombStartRetune<Number, Size>::Process(state.m_processor.m_model.m_core.m_comb);
                v712 = true;
            }
            else
            {
                v712 = false;
            }

            v713 = v712;
        }

        const MultiChannelNumber<std::uint32_t, Size> v738 = state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_ages;
        [[maybe_unused]] const auto v759 = state.m_processor.m_model.m_core.m_comb.m_ring.ReadAgeOffsets(v738, std::array<std::uint64_t, 1>{{static_cast<std::uint64_t>(0ULL)}});
        const WideVector v760 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_allpass);
        const WideVector v761 = v759[0].template Convert<double>();
        const WideVector v762 = (v761 * state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain);
        const WideVector v763 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_a * v762);
        const WideVector v764 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_b * v760);
        const WideVector v765 = (v763 + v764);
        const WideVector v766 = v759[0].template Convert<double>();
        const WideVector v767 = (v766 * state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain);
        const WideVector v768 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_b * v767);
        const WideVector v769 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_a * v760);
        const WideVector v770 = (v768 - v769);
        const WideVector v771 = v664.template Convert<double>();
        const WideVector v772 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_sign * v765);
        const WideVector v773 = (v771 + v772);
        const WideVector v774 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic1);
        const WideVector v775 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic2);
        const WideVector v776 = (v773 - v775);
        const WideVector v777 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_g * v776);
        const WideVector v778 = (v774 + v777);
        const WideVector v779 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_h * v778);
        const WideVector v780 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_g * v779);
        const WideVector v781 = (v775 + v780);
        const WideVector v782 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v783 = (v779 * WideVector::Splat(0x10000000000000p-51));
        const WideVector v784 = (v783 - v774);
        const WideVector v785 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v782, v784, WideVector::Splat(0.0));
        const WideVector v786 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v787 = (v781 * WideVector::Splat(0x10000000000000p-51));
        const WideVector v788 = (v787 - v775);
        const WideVector v789 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v786, v788, WideVector::Splat(0.0));
        const WideVector v790 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v791 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_gain * v781);
        const WideVector v792 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v790, v791, v773);
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_allpass = v770;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic1 = v785;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic2 = v789;
        const bool v793 = (v713 == true);
        Vector v948;
        if (v793)
        {
            const MultiChannelNumber<std::uint32_t, Size> v833 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_ages;
            [[maybe_unused]] const auto v839 = state.m_processor.m_model.m_core.m_comb.m_ring.ReadAgeOffsets(v833, std::array<std::uint64_t, 1>{{static_cast<std::uint64_t>(0ULL)}});
            const WideVector v840 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_allpass);
            const WideVector v841 = v839[0].template Convert<double>();
            const WideVector v842 = (v841 * state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain);
            const WideVector v843 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_a * v842);
            const WideVector v844 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_b * v840);
            const WideVector v845 = (v843 + v844);
            const WideVector v846 = v839[0].template Convert<double>();
            const WideVector v847 = (v846 * state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain);
            const WideVector v848 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_b * v847);
            const WideVector v849 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_a * v840);
            const WideVector v850 = (v848 - v849);
            const WideVector v851 = v664.template Convert<double>();
            const WideVector v852 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_sign * v845);
            const WideVector v853 = (v851 + v852);
            const WideVector v854 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic1);
            const WideVector v855 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic2);
            const WideVector v856 = (v853 - v855);
            const WideVector v857 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_g * v856);
            const WideVector v858 = (v854 + v857);
            const WideVector v859 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_h * v858);
            const WideVector v860 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_g * v859);
            const WideVector v861 = (v855 + v860);
            const WideVector v862 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v863 = (v859 * WideVector::Splat(0x10000000000000p-51));
            const WideVector v864 = (v863 - v854);
            const WideVector v865 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v862, v864, WideVector::Splat(0.0));
            const WideVector v866 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v867 = (v861 * WideVector::Splat(0x10000000000000p-51));
            const WideVector v868 = (v867 - v855);
            const WideVector v869 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v866, v868, WideVector::Splat(0.0));
            const WideVector v870 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v871 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_gain * v861);
            const WideVector v872 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v870, v871, v853);
            state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_allpass = v850;
            state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic1 = v865;
            state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic2 = v869;
            const double v913 = state.m_processor.m_model.m_core.m_comb.m_controller.m_mix;
            const double v914 = state.m_processor.m_model.m_core.m_comb.m_controller.m_increment;
            const WideVector v918 = (v872 - v792);
            const WideVector v919 = WideVector::Splat(v913);
            const WideVector v920 = (v918 * v919);
            const WideVector v921 = (v792 + v920);
            const double v922 = (v913 + v914);
            const WideVector v923 = WideVector::Splat(v922);
            const WideVector v924 = WideVector::Splat(1.0);
            const WideVector v925 = WideVector::IfLess(v923, v924, WideVector::Splat(1.0), WideVector::Splat(0.0));
            const bool v926 = (v925 != WideVector::Splat(0.0));
            const bool v927 = !v926;
            const bool v928 = (v927 == true);
            if (v928)
            {
                const WideVector v929 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_delay;
                const WideVector v930 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_a;
                const WideVector v931 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_b;
                const WideVector v932 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_r;
                const WideVector v933 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain;
                const WideVector v934 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_g;
                const WideVector v935 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_k;
                const WideVector v936 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_h;
                const WideVector v937 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_gain;
                const WideVector v938 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_sign;
                const WideVector v939 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass;
                const WideVector v940 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_allpass;
                const WideVector v941 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic1;
                const WideVector v942 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic2;
                const MultiChannelNumber<std::uint32_t, Size> v943 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_ages;
                const double v944 = 0.0;
                const bool v945 = false;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_delay = v929;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_a = v930;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_b = v931;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_r = v932;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain = v933;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_g = v934;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_k = v935;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_h = v936;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_gain = v937;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_sign = v938;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass = v939;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_allpass = v940;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic1 = v941;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic2 = v942;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_ages = v943;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_mix = v944;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_active = v945;
            }
            else
            {
                state.m_processor.m_model.m_core.m_comb.m_controller.m_mix = v922;
            }

            const Vector v946 = v921.template Convert<Number>();
            state.m_processor.m_model.m_core.m_comb.m_ring.Push(v946);
            v948 = v946;
        }
        else
        {
            const Vector v947 = v792.template Convert<Number>();
            state.m_processor.m_model.m_core.m_comb.m_ring.Push(v947);
            v948 = v947;
        }

        const WideVector v954 = state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_frequency;
        const WideVector v955 = state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_feedbackSign;
        const WideVector v994 = WideVector::IfLess(WideVector::Splat(0.0), v955, v954, WideVector::Splat(0.0));
        const WideVector v995 = WideVector::IfLess(v955, WideVector::Splat(0.0), v954, v994);
        const WideVector v996 = state.m_processor.m_model.m_resonance.m_phase;
        const WideVector v997 = (v996 + v995);
        const WideVector v998 = v997.Floor();
        const WideVector v999 = (v997 - v998);
        const WideVector v1000 = WideVector::IfLess(v997, WideVector::Splat(1.0), WideVector::Splat(0.0), WideVector::Splat(1.0));
        const WideVector v1001 = WideVector::IfLess(v997, WideVector::Splat(1.0), v997, v999);
        state.m_processor.m_model.m_resonance.m_phase = v1001;
        const bool v1002 = (v1000 != WideVector::Splat(0.0));
        const bool v1003 = (v1002 == true);
        WideVector v1008;
        if (v1003)
        {
            const WideVector v1004 = (-v999);
            const WideVector v1005 = WideVector::IfLess(WideVector::Splat(0.0), v1000, v1004, WideVector::Splat(0.0));
            const WideVector v1006 = WideVector::IfLess(WideVector::Splat(0.0), v1000, v995, WideVector::Splat(1.0));
            const WideVector v1007 = (v1005 / v1006);
            v1008 = v1007;
        }
        else
        {
            v1008 = WideVector::Splat(0.0);
        }

        Output output;
        output.m_audio.m_sample = v948;
        output.m_audio.m_noiseModulation = v647;
        output.m_audio.m_envelopeModulation = v581;
        output.m_top.m_crossed = v1000;
        output.m_top.m_offset = v1008;
        return output;
    }

};
