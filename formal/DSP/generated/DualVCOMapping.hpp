#pragma once

// Generated from SmartGridOne.DualVCO.process. Do not edit.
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

#include "AdaptiveWaveTableBank.hpp"
#include "GangedRandomLFORound.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct DualVCOMapping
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
                            struct
                            {
                                Vector m_phase;
                            } m_clock;

                            struct
                            {
                                Vector m_dKnob;
                                Vector m_d;
                                Vector m_vKnob;
                                Vector m_v;
                            } m_controls;

                            struct
                            {
                                Vector m_crossed;
                                WideVector m_offset;
                            } m_top;

                            Vector m_dutyScale;
                            struct
                            {
                                AdaptiveWaveTableSlot<Number, Size> m_left;
                                AdaptiveWaveTableSlot<Number, Size> m_right;
                            } m_banks;

                        } m_core;

                        Vector m_sample;
                        Vector m_frequency;
                        Vector m_phaseMod;
                    } m_first;

                    struct
                    {
                        struct
                        {
                            struct
                            {
                                Vector m_phase;
                            } m_clock;

                            struct
                            {
                                Vector m_dKnob;
                                Vector m_d;
                                Vector m_vKnob;
                                Vector m_v;
                            } m_controls;

                            struct
                            {
                                Vector m_crossed;
                                WideVector m_offset;
                            } m_top;

                            Vector m_dutyScale;
                            struct
                            {
                                AdaptiveWaveTableSlot<Number, Size> m_left;
                                AdaptiveWaveTableSlot<Number, Size> m_right;
                            } m_banks;

                        } m_core;

                        Vector m_sample;
                        Vector m_frequency;
                        Vector m_phaseMod;
                    } m_second;

                    struct
                    {
                        Vector m_amount;
                        Vector m_steps;
                    } m_reducer;

                } m_core;

                struct
                {
                    struct
                    {
                        Vector m_source;
                        Vector m_target;
                        Vector m_shape;
                        WideVector m_waitingSamples;
                        WideVector m_movingIncrement;
                        Vector m_frameStart;
                        Vector m_frameEnd;
                        Vector m_frameDelta;
                        Vector m_output;
                        size_t m_framePosition;
                        size_t m_frameStartSamples;
                        double m_roundSamples;
                        double m_sampleRate;
                        bool m_hasRound;
                    } m_playback;

                    struct
                    {
                        std::uint64_t m_seed;
                        std::array<float, 4> m_source;
                        std::array<float, 4> m_target;
                        std::array<float, 4> m_shape;
                        std::array<double, 4> m_waitingIncrement;
                        std::array<double, 4> m_movingIncrement;
                        std::array<double, 4> m_waitingSamples;
                        std::array<double, 4> m_laneEndSamples;
                        double m_roundSamples;
                        size_t m_initialFrameStart;
                        size_t m_initialPosition;
                    } m_round;

                } m_firstMorph;

                struct
                {
                    struct
                    {
                        Vector m_source;
                        Vector m_target;
                        Vector m_shape;
                        WideVector m_waitingSamples;
                        WideVector m_movingIncrement;
                        Vector m_frameStart;
                        Vector m_frameEnd;
                        Vector m_frameDelta;
                        Vector m_output;
                        size_t m_framePosition;
                        size_t m_frameStartSamples;
                        double m_roundSamples;
                        double m_sampleRate;
                        bool m_hasRound;
                    } m_playback;

                    struct
                    {
                        std::uint64_t m_seed;
                        std::array<float, 4> m_source;
                        std::array<float, 4> m_target;
                        std::array<float, 4> m_shape;
                        std::array<double, 4> m_waitingIncrement;
                        std::array<double, 4> m_movingIncrement;
                        std::array<double, 4> m_waitingSamples;
                        std::array<double, 4> m_laneEndSamples;
                        double m_roundSamples;
                        size_t m_initialFrameStart;
                        size_t m_initialPosition;
                    } m_round;

                } m_secondMorph;

            } m_core;

            struct
            {
                Vector m_vFirst;
                Vector m_vSecond;
                Vector m_dFirst;
                Vector m_dSecond;
                Vector m_harmonicsFirst;
                Vector m_harmonicsSecond;
                Vector m_crossModFirst;
                Vector m_crossModSecond;
                Vector m_fade;
                Vector m_bitCrushAmount;
                Vector m_offsetFreqFactor;
                Vector m_detune;
            } m_spec;

        } m_processor;

        struct
        {
            struct
            {
                Vector m_previous;
                Vector m_mapped;
            } m_offset;

            struct
            {
                Vector m_previous;
                Vector m_mapped;
            } m_detune;

            struct
            {
                Vector m_previous;
                Vector m_mapped;
            } m_crossModFirst;

            struct
            {
                Vector m_previous;
                Vector m_mapped;
            } m_crossModSecond;

        } m_mapping;

    };

    template<typename EncoderReader, typename Borrowed1, typename Borrowed2>
    struct Input
    {
        EncoderReader m_encoders;
        struct
        {
            size_t m_trio;
            struct
            {
                struct
                {
                    const Borrowed1& m_value;
                } m_baseFreq;

                Vector m_maxFreq;
                Vector m_scalePerFrequency;
                struct
                {
                    const Borrowed2& m_value;
                } m_bands;

                double m_period;
                size_t m_count;
            } m_signal;

        } m_live;

    };

    struct Output
    {
        Vector m_sample;
        Vector m_firstModulation;
        Vector m_secondModulation;
    };

    template<typename EncoderReader, typename Borrowed1, typename Borrowed2>
    [[gnu::always_inline]] static Output Process(State& state, [[maybe_unused]] const Input<EncoderReader, Borrowed1, Borrowed2>& input)
    {
        const size_t v0 = (static_cast<size_t>(18) + static_cast<size_t>(input.m_live.m_trio));
        const bool v1 = (state.m_mapping.m_crossModFirst.m_previous != input.m_encoders.m_getValue[v0]);
        const bool v2 = (v1 == true);
        Vector v12;
        if (v2)
        {
            const size_t v3 = (static_cast<size_t>(18) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v4 = (input.m_encoders.m_getValue[v3] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x8a4d3cp-21f : 0x1149a784bcd1b9p-50)));
            const Vector v5 = v4.Exp2();
            const Vector v6 = (v5 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v8 = (v6 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x980000p-19f : 0x13000000000000p-48)));
            const size_t v9 = (static_cast<size_t>(18) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v10 = input.m_encoders.m_getValue[v9];
            state.m_mapping.m_crossModFirst.m_previous = v10;
            state.m_mapping.m_crossModFirst.m_mapped = v8;
            v12 = v8;
        }
        else
        {
            const Vector v11 = state.m_mapping.m_crossModFirst.m_mapped;
            v12 = v11;
        }

        const size_t v13 = (static_cast<size_t>(21) + static_cast<size_t>(input.m_live.m_trio));
        const bool v14 = (state.m_mapping.m_crossModSecond.m_previous != input.m_encoders.m_getValue[v13]);
        const bool v15 = (v14 == true);
        Vector v25;
        if (v15)
        {
            const size_t v16 = (static_cast<size_t>(21) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v17 = (input.m_encoders.m_getValue[v16] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x8a4d3cp-21f : 0x1149a784bcd1b9p-50)));
            const Vector v18 = v17.Exp2();
            const Vector v19 = (v18 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v21 = (v19 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x980000p-19f : 0x13000000000000p-48)));
            const size_t v22 = (static_cast<size_t>(21) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v23 = input.m_encoders.m_getValue[v22];
            state.m_mapping.m_crossModSecond.m_previous = v23;
            state.m_mapping.m_crossModSecond.m_mapped = v21;
            v25 = v21;
        }
        else
        {
            const Vector v24 = state.m_mapping.m_crossModSecond.m_mapped;
            v25 = v24;
        }

        const size_t v26 = (static_cast<size_t>(66) + static_cast<size_t>(input.m_live.m_trio));
        const bool v27 = (state.m_mapping.m_offset.m_previous != input.m_encoders.m_getValue[v26]);
        const bool v28 = (v27 == true);
        Vector v36;
        if (v28)
        {
            const size_t v29 = (static_cast<size_t>(66) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v30 = (input.m_encoders.m_getValue[v29] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v31 = v30.Exp2();
            const Vector v32 = (v31 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const size_t v33 = (static_cast<size_t>(66) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v34 = input.m_encoders.m_getValue[v33];
            state.m_mapping.m_offset.m_previous = v34;
            state.m_mapping.m_offset.m_mapped = v32;
            v36 = v32;
        }
        else
        {
            const Vector v35 = state.m_mapping.m_offset.m_mapped;
            v36 = v35;
        }

        const size_t v37 = (static_cast<size_t>(69) + static_cast<size_t>(input.m_live.m_trio));
        const bool v38 = (state.m_mapping.m_detune.m_previous != input.m_encoders.m_getValue[v37]);
        const bool v39 = (v38 == true);
        Vector v47;
        if (v39)
        {
            const size_t v40 = (static_cast<size_t>(69) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v41 = (input.m_encoders.m_getValue[v40] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xaeabc9p-28f : 0x15d5792cd40b40p-57)));
            const Vector v42 = v41.Exp2();
            const Vector v43 = (v42 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const size_t v44 = (static_cast<size_t>(69) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v45 = input.m_encoders.m_getValue[v44];
            state.m_mapping.m_detune.m_previous = v45;
            state.m_mapping.m_detune.m_mapped = v43;
            v47 = v43;
        }
        else
        {
            const Vector v46 = state.m_mapping.m_detune.m_mapped;
            v47 = v46;
        }

        const size_t v48 = (static_cast<size_t>(60) + static_cast<size_t>(input.m_live.m_trio));
        const size_t v49 = (static_cast<size_t>(6) + static_cast<size_t>(input.m_live.m_trio));
        const size_t v50 = (static_cast<size_t>(9) + static_cast<size_t>(input.m_live.m_trio));
        const size_t v51 = (static_cast<size_t>(12) + static_cast<size_t>(input.m_live.m_trio));
        const size_t v52 = (static_cast<size_t>(15) + static_cast<size_t>(input.m_live.m_trio));
        const size_t v53 = (static_cast<size_t>(0) + static_cast<size_t>(input.m_live.m_trio));
        const size_t v54 = (static_cast<size_t>(3) + static_cast<size_t>(input.m_live.m_trio));
        const size_t v55 = (static_cast<size_t>(24) + static_cast<size_t>(input.m_live.m_trio));
        const Vector v56 = input.m_encoders.m_getValue[v49];
        const Vector v57 = input.m_encoders.m_getValue[v50];
        const Vector v58 = input.m_encoders.m_getValue[v51];
        const Vector v59 = input.m_encoders.m_getValue[v52];
        const Vector v60 = input.m_encoders.m_getValue[v53];
        const Vector v61 = input.m_encoders.m_getValue[v54];
        const Vector v62 = input.m_encoders.m_getValue[v55];
        const Vector v63 = input.m_encoders.m_getValue[v48];
        state.m_processor.m_spec.m_vFirst = v56;
        state.m_processor.m_spec.m_vSecond = v57;
        state.m_processor.m_spec.m_dFirst = v58;
        state.m_processor.m_spec.m_dSecond = v59;
        state.m_processor.m_spec.m_harmonicsFirst = v60;
        state.m_processor.m_spec.m_harmonicsSecond = v61;
        state.m_processor.m_spec.m_crossModFirst = v12;
        state.m_processor.m_spec.m_crossModSecond = v25;
        state.m_processor.m_spec.m_fade = v62;
        state.m_processor.m_spec.m_bitCrushAmount = v63;
        state.m_processor.m_spec.m_offsetFreqFactor = v36;
        state.m_processor.m_spec.m_detune = v47;
        const double v64 = (0x13333333333333p-54 * 0x18000000000000p-50);
        const double v65 = (0x1999999999999ap-55 / 0x18000000000000p-50);
        const double v66 = (0x18000000000000p-50 / 0x10000000000000p-51);
        const double v67 = (0x13333333333333p-55 * 0x18000000000000p-50);
        const double v68 = (0x1999999999999ap-54 / 0x18000000000000p-50);
        const bool v69 = std::isfinite(input.m_live.m_signal.m_period);
        const bool v70 = !v69;
        bool v73;
        if (v70)
        {
            v73 = true;
        }
        else
        {
            const bool v71 = (input.m_live.m_signal.m_period <= 0.0);
            bool v72;
            if (v71)
            {
                v72 = true;
            }
            else
            {
                v72 = false;
            }

            v73 = v72;
        }

        const bool v74 = (v73 == true);
        Vector v439;
        if (v74)
        {
            const Vector v83 = state.m_processor.m_core.m_firstMorph.m_playback.m_output;
            v439 = v83;
        }
        else
        {
            const size_t v109 = state.m_processor.m_core.m_firstMorph.m_playback.m_framePosition;
            const bool v114 = (v109 < 32);
            bool v120;
            if (v114)
            {
                const Vector v115 = Vector::Splat(static_cast<Number>(v109));
                const Vector v116 = (v115 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                const size_t v117 = (static_cast<size_t>(v109) + static_cast<size_t>(1));
                const Vector v118 = (state.m_processor.m_core.m_firstMorph.m_playback.m_frameDelta * v116);
                const Vector v119 = (state.m_processor.m_core.m_firstMorph.m_playback.m_frameStart + v118);
                state.m_processor.m_core.m_firstMorph.m_playback.m_output = v119;
                state.m_processor.m_core.m_firstMorph.m_playback.m_framePosition = v117;
                v120 = true;
            }
            else
            {
                v120 = false;
            }

            const bool v121 = (v120 == true);
            Vector v438;
            if (v121)
            {
                const Vector v130 = state.m_processor.m_core.m_firstMorph.m_playback.m_output;
                v438 = v130;
            }
            else
            {
                const Vector v147 = state.m_processor.m_core.m_firstMorph.m_playback.m_source;
                const Vector v148 = state.m_processor.m_core.m_firstMorph.m_playback.m_target;
                const Vector v149 = state.m_processor.m_core.m_firstMorph.m_playback.m_shape;
                const WideVector v150 = state.m_processor.m_core.m_firstMorph.m_playback.m_waitingSamples;
                const WideVector v151 = state.m_processor.m_core.m_firstMorph.m_playback.m_movingIncrement;
                const Vector v153 = state.m_processor.m_core.m_firstMorph.m_playback.m_frameEnd;
                const size_t v157 = state.m_processor.m_core.m_firstMorph.m_playback.m_frameStartSamples;
                const double v158 = state.m_processor.m_core.m_firstMorph.m_playback.m_roundSamples;
                const bool v160 = state.m_processor.m_core.m_firstMorph.m_playback.m_hasRound;
                const size_t v161 = (static_cast<size_t>(v157) + static_cast<size_t>(32));
                const double v162 = (1.0 / input.m_live.m_signal.m_period);
                const bool v163 = (v161 < 9007199254740961);
                bool v190;
                if (v163)
                {
                    const bool v164 = (v160 == true);
                    bool v189;
                    if (v164)
                    {
                        const double v165 = static_cast<double>(v161);
                        const bool v166 = (v165 < v158);
                        bool v188;
                        if (v166)
                        {
                            const size_t v167 = (static_cast<size_t>(v161) + static_cast<size_t>(32));
                            const WideVector v168 = WideVector::Splat(static_cast<double>(v167));
                            const WideVector v169 = (v168 - v150);
                            const WideVector v170 = WideVector::IfLess(v169, WideVector::Splat(0.0), WideVector::Splat(0.0), v169);
                            const WideVector v171 = (v170 * v151);
                            const WideVector v172 = WideVector::IfLess(WideVector::Splat(1.0), v171, WideVector::Splat(1.0), v171);
                            const Vector v173 = v172.template Convert<Number>();
                            const Vector v174 = (v173 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            const Vector v175 = Math4096::Cos2pi(v174);
                            const Vector v176 = (v175 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            const Vector v177 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v176);
                            const Vector v178 = (v149 * v177);
                            const Vector v179 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v149);
                            const Vector v180 = (v179 * v173);
                            const Vector v181 = (v178 + v180);
                            const Vector v182 = (v148 * v181);
                            const Vector v183 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v181);
                            const Vector v184 = (v147 * v183);
                            const Vector v185 = (v182 + v184);
                            const Vector v186 = (v185 - v153);
                            const size_t v187 = 0;
                            state.m_processor.m_core.m_firstMorph.m_playback.m_frameStart = v153;
                            state.m_processor.m_core.m_firstMorph.m_playback.m_frameEnd = v185;
                            state.m_processor.m_core.m_firstMorph.m_playback.m_frameDelta = v186;
                            state.m_processor.m_core.m_firstMorph.m_playback.m_framePosition = v187;
                            state.m_processor.m_core.m_firstMorph.m_playback.m_frameStartSamples = v161;
                            state.m_processor.m_core.m_firstMorph.m_playback.m_sampleRate = v162;
                            v188 = false;
                        }
                        else
                        {
                            state.m_processor.m_core.m_firstMorph.m_playback.m_sampleRate = v162;
                            v188 = true;
                        }

                        v189 = v188;
                    }
                    else
                    {
                        state.m_processor.m_core.m_firstMorph.m_playback.m_sampleRate = v162;
                        v189 = true;
                    }

                    v190 = v189;
                }
                else
                {
                    state.m_processor.m_core.m_firstMorph.m_playback.m_sampleRate = v162;
                    v190 = true;
                }

                const bool v191 = (v190 == true);
                Vector v437;
                if (v191)
                {
                    const double v204 = state.m_processor.m_core.m_firstMorph.m_playback.m_sampleRate;
                    const bool v205 = state.m_processor.m_core.m_firstMorph.m_playback.m_hasRound;
                    const bool v217 = !v205;
                    GangedRandomLFORound::Input v218;
                    v218.m_parameters.m_waiting.m_muSeconds = 0x18000000000000p-50;
                    v218.m_parameters.m_waiting.m_sigmaSeconds = v64;
                    v218.m_parameters.m_waiting.m_internalSigmaHz = v65;
                    v218.m_parameters.m_moving.m_muSeconds = v66;
                    v218.m_parameters.m_moving.m_sigmaSeconds = v67;
                    v218.m_parameters.m_moving.m_internalSigmaHz = v68;
                    v218.m_parameters.m_targetInternalSigma = 0xcccccdp-27f;
                    v218.m_sampleRate = v204;
                    v218.m_count = input.m_live.m_signal.m_count;
                    v218.m_initial = v217;
                    GangedRandomLFORound::Process(state.m_processor.m_core.m_firstMorph.m_round, v218);
                    const double v241 = state.m_processor.m_core.m_firstMorph.m_round.m_roundSamples;
                    const size_t v242 = state.m_processor.m_core.m_firstMorph.m_round.m_initialFrameStart;
                    const size_t v243 = state.m_processor.m_core.m_firstMorph.m_round.m_initialPosition;
                    Vector v258{};
                    for (std::size_t v259 = 0; v259 < Size; ++v259)
                    {
                        const bool v260 = (v259 < 4);
                        float v262;
                        if (v260)
                        {
                            const float v261 = state.m_processor.m_core.m_firstMorph.m_round.m_source[v259];
                            v262 = v261;
                        }
                        else
                        {
                            v262 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v258[v259] = v262;
                    }

                    Vector v263{};
                    for (std::size_t v264 = 0; v264 < Size; ++v264)
                    {
                        const bool v265 = (v264 < 4);
                        float v267;
                        if (v265)
                        {
                            const float v266 = state.m_processor.m_core.m_firstMorph.m_round.m_target[v264];
                            v267 = v266;
                        }
                        else
                        {
                            v267 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v263[v264] = v267;
                    }

                    Vector v268{};
                    for (std::size_t v269 = 0; v269 < Size; ++v269)
                    {
                        const bool v270 = (v269 < 4);
                        float v272;
                        if (v270)
                        {
                            const float v271 = state.m_processor.m_core.m_firstMorph.m_round.m_shape[v269];
                            v272 = v271;
                        }
                        else
                        {
                            v272 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v268[v269] = v272;
                    }

                    WideVector v273{};
                    for (std::size_t v274 = 0; v274 < Size; ++v274)
                    {
                        const bool v275 = (v274 < 4);
                        double v277;
                        if (v275)
                        {
                            const double v276 = state.m_processor.m_core.m_firstMorph.m_round.m_waitingSamples[v274];
                            v277 = v276;
                        }
                        else
                        {
                            v277 = 0.0;
                        }

                        v273[v274] = v277;
                    }

                    WideVector v278{};
                    for (std::size_t v279 = 0; v279 < Size; ++v279)
                    {
                        const bool v280 = (v279 < 4);
                        double v282;
                        if (v280)
                        {
                            const double v281 = state.m_processor.m_core.m_firstMorph.m_round.m_movingIncrement[v279];
                            v282 = v281;
                        }
                        else
                        {
                            v282 = 0.0;
                        }

                        v278[v279] = v282;
                    }

                    const WideVector v283 = WideVector::Splat(static_cast<double>(v242));
                    const WideVector v284 = (v283 - v273);
                    const WideVector v285 = WideVector::IfLess(v284, WideVector::Splat(0.0), WideVector::Splat(0.0), v284);
                    const WideVector v286 = (v285 * v278);
                    const WideVector v287 = WideVector::IfLess(WideVector::Splat(1.0), v286, WideVector::Splat(1.0), v286);
                    const Vector v288 = v287.template Convert<Number>();
                    const Vector v289 = (v288 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v290 = Math4096::Cos2pi(v289);
                    const Vector v291 = (v290 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v292 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v291);
                    const Vector v293 = (v268 * v292);
                    const Vector v294 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v268);
                    const Vector v295 = (v294 * v288);
                    const Vector v296 = (v293 + v295);
                    const Vector v297 = (v263 * v296);
                    const Vector v298 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v296);
                    const Vector v299 = (v258 * v298);
                    const Vector v300 = (v297 + v299);
                    const size_t v301 = (static_cast<size_t>(v242) + static_cast<size_t>(32));
                    const WideVector v302 = WideVector::Splat(static_cast<double>(v301));
                    const WideVector v303 = (v302 - v273);
                    const WideVector v304 = WideVector::IfLess(v303, WideVector::Splat(0.0), WideVector::Splat(0.0), v303);
                    const WideVector v305 = (v304 * v278);
                    const WideVector v306 = WideVector::IfLess(WideVector::Splat(1.0), v305, WideVector::Splat(1.0), v305);
                    const Vector v307 = v306.template Convert<Number>();
                    const Vector v308 = (v307 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v309 = Math4096::Cos2pi(v308);
                    const Vector v310 = (v309 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v311 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v310);
                    const Vector v312 = (v268 * v311);
                    const Vector v313 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v268);
                    const Vector v314 = (v313 * v307);
                    const Vector v315 = (v312 + v314);
                    const Vector v316 = (v263 * v315);
                    const Vector v317 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v315);
                    const Vector v318 = (v258 * v317);
                    const Vector v319 = (v316 + v318);
                    Vector v320{};
                    for (std::size_t v321 = 0; v321 < Size; ++v321)
                    {
                        const bool v322 = (v321 < 4);
                        float v324;
                        if (v322)
                        {
                            const float v323 = state.m_processor.m_core.m_firstMorph.m_round.m_source[v321];
                            v324 = v323;
                        }
                        else
                        {
                            v324 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v320[v321] = v324;
                    }

                    Vector v325{};
                    for (std::size_t v326 = 0; v326 < Size; ++v326)
                    {
                        const bool v327 = (v326 < 4);
                        float v329;
                        if (v327)
                        {
                            const float v328 = state.m_processor.m_core.m_firstMorph.m_round.m_target[v326];
                            v329 = v328;
                        }
                        else
                        {
                            v329 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v325[v326] = v329;
                    }

                    Vector v330{};
                    for (std::size_t v331 = 0; v331 < Size; ++v331)
                    {
                        const bool v332 = (v331 < 4);
                        float v334;
                        if (v332)
                        {
                            const float v333 = state.m_processor.m_core.m_firstMorph.m_round.m_shape[v331];
                            v334 = v333;
                        }
                        else
                        {
                            v334 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v330[v331] = v334;
                    }

                    WideVector v335{};
                    for (std::size_t v336 = 0; v336 < Size; ++v336)
                    {
                        const bool v337 = (v336 < 4);
                        double v339;
                        if (v337)
                        {
                            const double v338 = state.m_processor.m_core.m_firstMorph.m_round.m_waitingSamples[v336];
                            v339 = v338;
                        }
                        else
                        {
                            v339 = 0.0;
                        }

                        v335[v336] = v339;
                    }

                    WideVector v340{};
                    for (std::size_t v341 = 0; v341 < Size; ++v341)
                    {
                        const bool v342 = (v341 < 4);
                        double v344;
                        if (v342)
                        {
                            const double v343 = state.m_processor.m_core.m_firstMorph.m_round.m_movingIncrement[v341];
                            v344 = v343;
                        }
                        else
                        {
                            v344 = 0.0;
                        }

                        v340[v341] = v344;
                    }

                    const Vector v345 = (v319 - v300);
                    const bool v346 = true;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_source = v320;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_target = v325;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_shape = v330;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_waitingSamples = v335;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_movingIncrement = v340;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_frameStart = v300;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_frameEnd = v319;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_frameDelta = v345;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_output = v300;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_framePosition = v243;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_frameStartSamples = v242;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_roundSamples = v241;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_hasRound = v346;
                    const size_t v356 = state.m_processor.m_core.m_firstMorph.m_playback.m_framePosition;
                    const bool v361 = (v356 < 32);
                    if (v361)
                    {
                        const Vector v362 = Vector::Splat(static_cast<Number>(v356));
                        const Vector v363 = (v362 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                        const size_t v364 = (static_cast<size_t>(v356) + static_cast<size_t>(1));
                        const Vector v365 = (state.m_processor.m_core.m_firstMorph.m_playback.m_frameDelta * v363);
                        const Vector v366 = (state.m_processor.m_core.m_firstMorph.m_playback.m_frameStart + v365);
                        state.m_processor.m_core.m_firstMorph.m_playback.m_output = v366;
                        state.m_processor.m_core.m_firstMorph.m_playback.m_framePosition = v364;
                    }
                    else
                    {
                    }

                    const Vector v375 = state.m_processor.m_core.m_firstMorph.m_playback.m_output;
                    v437 = v375;
                }
                else
                {
                    const size_t v401 = state.m_processor.m_core.m_firstMorph.m_playback.m_framePosition;
                    const bool v406 = (v401 < 32);
                    if (v406)
                    {
                        const Vector v407 = Vector::Splat(static_cast<Number>(v401));
                        const Vector v408 = (v407 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                        const size_t v409 = (static_cast<size_t>(v401) + static_cast<size_t>(1));
                        const Vector v410 = (state.m_processor.m_core.m_firstMorph.m_playback.m_frameDelta * v408);
                        const Vector v411 = (state.m_processor.m_core.m_firstMorph.m_playback.m_frameStart + v410);
                        state.m_processor.m_core.m_firstMorph.m_playback.m_output = v411;
                        state.m_processor.m_core.m_firstMorph.m_playback.m_framePosition = v409;
                    }
                    else
                    {
                    }

                    const Vector v420 = state.m_processor.m_core.m_firstMorph.m_playback.m_output;
                    v437 = v420;
                }

                v438 = v437;
            }

            v439 = v438;
        }

        const bool v440 = std::isfinite(input.m_live.m_signal.m_period);
        const bool v441 = !v440;
        bool v444;
        if (v441)
        {
            v444 = true;
        }
        else
        {
            const bool v442 = (input.m_live.m_signal.m_period <= 0.0);
            bool v443;
            if (v442)
            {
                v443 = true;
            }
            else
            {
                v443 = false;
            }

            v444 = v443;
        }

        const bool v445 = (v444 == true);
        Vector v810;
        if (v445)
        {
            const Vector v454 = state.m_processor.m_core.m_secondMorph.m_playback.m_output;
            v810 = v454;
        }
        else
        {
            const size_t v480 = state.m_processor.m_core.m_secondMorph.m_playback.m_framePosition;
            const bool v485 = (v480 < 32);
            bool v491;
            if (v485)
            {
                const Vector v486 = Vector::Splat(static_cast<Number>(v480));
                const Vector v487 = (v486 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                const size_t v488 = (static_cast<size_t>(v480) + static_cast<size_t>(1));
                const Vector v489 = (state.m_processor.m_core.m_secondMorph.m_playback.m_frameDelta * v487);
                const Vector v490 = (state.m_processor.m_core.m_secondMorph.m_playback.m_frameStart + v489);
                state.m_processor.m_core.m_secondMorph.m_playback.m_output = v490;
                state.m_processor.m_core.m_secondMorph.m_playback.m_framePosition = v488;
                v491 = true;
            }
            else
            {
                v491 = false;
            }

            const bool v492 = (v491 == true);
            Vector v809;
            if (v492)
            {
                const Vector v501 = state.m_processor.m_core.m_secondMorph.m_playback.m_output;
                v809 = v501;
            }
            else
            {
                const Vector v518 = state.m_processor.m_core.m_secondMorph.m_playback.m_source;
                const Vector v519 = state.m_processor.m_core.m_secondMorph.m_playback.m_target;
                const Vector v520 = state.m_processor.m_core.m_secondMorph.m_playback.m_shape;
                const WideVector v521 = state.m_processor.m_core.m_secondMorph.m_playback.m_waitingSamples;
                const WideVector v522 = state.m_processor.m_core.m_secondMorph.m_playback.m_movingIncrement;
                const Vector v524 = state.m_processor.m_core.m_secondMorph.m_playback.m_frameEnd;
                const size_t v528 = state.m_processor.m_core.m_secondMorph.m_playback.m_frameStartSamples;
                const double v529 = state.m_processor.m_core.m_secondMorph.m_playback.m_roundSamples;
                const bool v531 = state.m_processor.m_core.m_secondMorph.m_playback.m_hasRound;
                const size_t v532 = (static_cast<size_t>(v528) + static_cast<size_t>(32));
                const double v533 = (1.0 / input.m_live.m_signal.m_period);
                const bool v534 = (v532 < 9007199254740961);
                bool v561;
                if (v534)
                {
                    const bool v535 = (v531 == true);
                    bool v560;
                    if (v535)
                    {
                        const double v536 = static_cast<double>(v532);
                        const bool v537 = (v536 < v529);
                        bool v559;
                        if (v537)
                        {
                            const size_t v538 = (static_cast<size_t>(v532) + static_cast<size_t>(32));
                            const WideVector v539 = WideVector::Splat(static_cast<double>(v538));
                            const WideVector v540 = (v539 - v521);
                            const WideVector v541 = WideVector::IfLess(v540, WideVector::Splat(0.0), WideVector::Splat(0.0), v540);
                            const WideVector v542 = (v541 * v522);
                            const WideVector v543 = WideVector::IfLess(WideVector::Splat(1.0), v542, WideVector::Splat(1.0), v542);
                            const Vector v544 = v543.template Convert<Number>();
                            const Vector v545 = (v544 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            const Vector v546 = Math4096::Cos2pi(v545);
                            const Vector v547 = (v546 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            const Vector v548 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v547);
                            const Vector v549 = (v520 * v548);
                            const Vector v550 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v520);
                            const Vector v551 = (v550 * v544);
                            const Vector v552 = (v549 + v551);
                            const Vector v553 = (v519 * v552);
                            const Vector v554 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v552);
                            const Vector v555 = (v518 * v554);
                            const Vector v556 = (v553 + v555);
                            const Vector v557 = (v556 - v524);
                            const size_t v558 = 0;
                            state.m_processor.m_core.m_secondMorph.m_playback.m_frameStart = v524;
                            state.m_processor.m_core.m_secondMorph.m_playback.m_frameEnd = v556;
                            state.m_processor.m_core.m_secondMorph.m_playback.m_frameDelta = v557;
                            state.m_processor.m_core.m_secondMorph.m_playback.m_framePosition = v558;
                            state.m_processor.m_core.m_secondMorph.m_playback.m_frameStartSamples = v532;
                            state.m_processor.m_core.m_secondMorph.m_playback.m_sampleRate = v533;
                            v559 = false;
                        }
                        else
                        {
                            state.m_processor.m_core.m_secondMorph.m_playback.m_sampleRate = v533;
                            v559 = true;
                        }

                        v560 = v559;
                    }
                    else
                    {
                        state.m_processor.m_core.m_secondMorph.m_playback.m_sampleRate = v533;
                        v560 = true;
                    }

                    v561 = v560;
                }
                else
                {
                    state.m_processor.m_core.m_secondMorph.m_playback.m_sampleRate = v533;
                    v561 = true;
                }

                const bool v562 = (v561 == true);
                Vector v808;
                if (v562)
                {
                    const double v575 = state.m_processor.m_core.m_secondMorph.m_playback.m_sampleRate;
                    const bool v576 = state.m_processor.m_core.m_secondMorph.m_playback.m_hasRound;
                    const bool v588 = !v576;
                    GangedRandomLFORound::Input v589;
                    v589.m_parameters.m_waiting.m_muSeconds = 0x18000000000000p-50;
                    v589.m_parameters.m_waiting.m_sigmaSeconds = v64;
                    v589.m_parameters.m_waiting.m_internalSigmaHz = v65;
                    v589.m_parameters.m_moving.m_muSeconds = v66;
                    v589.m_parameters.m_moving.m_sigmaSeconds = v67;
                    v589.m_parameters.m_moving.m_internalSigmaHz = v68;
                    v589.m_parameters.m_targetInternalSigma = 0xcccccdp-27f;
                    v589.m_sampleRate = v575;
                    v589.m_count = input.m_live.m_signal.m_count;
                    v589.m_initial = v588;
                    GangedRandomLFORound::Process(state.m_processor.m_core.m_secondMorph.m_round, v589);
                    const double v612 = state.m_processor.m_core.m_secondMorph.m_round.m_roundSamples;
                    const size_t v613 = state.m_processor.m_core.m_secondMorph.m_round.m_initialFrameStart;
                    const size_t v614 = state.m_processor.m_core.m_secondMorph.m_round.m_initialPosition;
                    Vector v629{};
                    for (std::size_t v630 = 0; v630 < Size; ++v630)
                    {
                        const bool v631 = (v630 < 4);
                        float v633;
                        if (v631)
                        {
                            const float v632 = state.m_processor.m_core.m_secondMorph.m_round.m_source[v630];
                            v633 = v632;
                        }
                        else
                        {
                            v633 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v629[v630] = v633;
                    }

                    Vector v634{};
                    for (std::size_t v635 = 0; v635 < Size; ++v635)
                    {
                        const bool v636 = (v635 < 4);
                        float v638;
                        if (v636)
                        {
                            const float v637 = state.m_processor.m_core.m_secondMorph.m_round.m_target[v635];
                            v638 = v637;
                        }
                        else
                        {
                            v638 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v634[v635] = v638;
                    }

                    Vector v639{};
                    for (std::size_t v640 = 0; v640 < Size; ++v640)
                    {
                        const bool v641 = (v640 < 4);
                        float v643;
                        if (v641)
                        {
                            const float v642 = state.m_processor.m_core.m_secondMorph.m_round.m_shape[v640];
                            v643 = v642;
                        }
                        else
                        {
                            v643 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v639[v640] = v643;
                    }

                    WideVector v644{};
                    for (std::size_t v645 = 0; v645 < Size; ++v645)
                    {
                        const bool v646 = (v645 < 4);
                        double v648;
                        if (v646)
                        {
                            const double v647 = state.m_processor.m_core.m_secondMorph.m_round.m_waitingSamples[v645];
                            v648 = v647;
                        }
                        else
                        {
                            v648 = 0.0;
                        }

                        v644[v645] = v648;
                    }

                    WideVector v649{};
                    for (std::size_t v650 = 0; v650 < Size; ++v650)
                    {
                        const bool v651 = (v650 < 4);
                        double v653;
                        if (v651)
                        {
                            const double v652 = state.m_processor.m_core.m_secondMorph.m_round.m_movingIncrement[v650];
                            v653 = v652;
                        }
                        else
                        {
                            v653 = 0.0;
                        }

                        v649[v650] = v653;
                    }

                    const WideVector v654 = WideVector::Splat(static_cast<double>(v613));
                    const WideVector v655 = (v654 - v644);
                    const WideVector v656 = WideVector::IfLess(v655, WideVector::Splat(0.0), WideVector::Splat(0.0), v655);
                    const WideVector v657 = (v656 * v649);
                    const WideVector v658 = WideVector::IfLess(WideVector::Splat(1.0), v657, WideVector::Splat(1.0), v657);
                    const Vector v659 = v658.template Convert<Number>();
                    const Vector v660 = (v659 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v661 = Math4096::Cos2pi(v660);
                    const Vector v662 = (v661 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v663 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v662);
                    const Vector v664 = (v639 * v663);
                    const Vector v665 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v639);
                    const Vector v666 = (v665 * v659);
                    const Vector v667 = (v664 + v666);
                    const Vector v668 = (v634 * v667);
                    const Vector v669 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v667);
                    const Vector v670 = (v629 * v669);
                    const Vector v671 = (v668 + v670);
                    const size_t v672 = (static_cast<size_t>(v613) + static_cast<size_t>(32));
                    const WideVector v673 = WideVector::Splat(static_cast<double>(v672));
                    const WideVector v674 = (v673 - v644);
                    const WideVector v675 = WideVector::IfLess(v674, WideVector::Splat(0.0), WideVector::Splat(0.0), v674);
                    const WideVector v676 = (v675 * v649);
                    const WideVector v677 = WideVector::IfLess(WideVector::Splat(1.0), v676, WideVector::Splat(1.0), v676);
                    const Vector v678 = v677.template Convert<Number>();
                    const Vector v679 = (v678 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v680 = Math4096::Cos2pi(v679);
                    const Vector v681 = (v680 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v682 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v681);
                    const Vector v683 = (v639 * v682);
                    const Vector v684 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v639);
                    const Vector v685 = (v684 * v678);
                    const Vector v686 = (v683 + v685);
                    const Vector v687 = (v634 * v686);
                    const Vector v688 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v686);
                    const Vector v689 = (v629 * v688);
                    const Vector v690 = (v687 + v689);
                    Vector v691{};
                    for (std::size_t v692 = 0; v692 < Size; ++v692)
                    {
                        const bool v693 = (v692 < 4);
                        float v695;
                        if (v693)
                        {
                            const float v694 = state.m_processor.m_core.m_secondMorph.m_round.m_source[v692];
                            v695 = v694;
                        }
                        else
                        {
                            v695 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v691[v692] = v695;
                    }

                    Vector v696{};
                    for (std::size_t v697 = 0; v697 < Size; ++v697)
                    {
                        const bool v698 = (v697 < 4);
                        float v700;
                        if (v698)
                        {
                            const float v699 = state.m_processor.m_core.m_secondMorph.m_round.m_target[v697];
                            v700 = v699;
                        }
                        else
                        {
                            v700 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v696[v697] = v700;
                    }

                    Vector v701{};
                    for (std::size_t v702 = 0; v702 < Size; ++v702)
                    {
                        const bool v703 = (v702 < 4);
                        float v705;
                        if (v703)
                        {
                            const float v704 = state.m_processor.m_core.m_secondMorph.m_round.m_shape[v702];
                            v705 = v704;
                        }
                        else
                        {
                            v705 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v701[v702] = v705;
                    }

                    WideVector v706{};
                    for (std::size_t v707 = 0; v707 < Size; ++v707)
                    {
                        const bool v708 = (v707 < 4);
                        double v710;
                        if (v708)
                        {
                            const double v709 = state.m_processor.m_core.m_secondMorph.m_round.m_waitingSamples[v707];
                            v710 = v709;
                        }
                        else
                        {
                            v710 = 0.0;
                        }

                        v706[v707] = v710;
                    }

                    WideVector v711{};
                    for (std::size_t v712 = 0; v712 < Size; ++v712)
                    {
                        const bool v713 = (v712 < 4);
                        double v715;
                        if (v713)
                        {
                            const double v714 = state.m_processor.m_core.m_secondMorph.m_round.m_movingIncrement[v712];
                            v715 = v714;
                        }
                        else
                        {
                            v715 = 0.0;
                        }

                        v711[v712] = v715;
                    }

                    const Vector v716 = (v690 - v671);
                    const bool v717 = true;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_source = v691;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_target = v696;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_shape = v701;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_waitingSamples = v706;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_movingIncrement = v711;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_frameStart = v671;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_frameEnd = v690;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_frameDelta = v716;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_output = v671;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_framePosition = v614;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_frameStartSamples = v613;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_roundSamples = v612;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_hasRound = v717;
                    const size_t v727 = state.m_processor.m_core.m_secondMorph.m_playback.m_framePosition;
                    const bool v732 = (v727 < 32);
                    if (v732)
                    {
                        const Vector v733 = Vector::Splat(static_cast<Number>(v727));
                        const Vector v734 = (v733 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                        const size_t v735 = (static_cast<size_t>(v727) + static_cast<size_t>(1));
                        const Vector v736 = (state.m_processor.m_core.m_secondMorph.m_playback.m_frameDelta * v734);
                        const Vector v737 = (state.m_processor.m_core.m_secondMorph.m_playback.m_frameStart + v736);
                        state.m_processor.m_core.m_secondMorph.m_playback.m_output = v737;
                        state.m_processor.m_core.m_secondMorph.m_playback.m_framePosition = v735;
                    }
                    else
                    {
                    }

                    const Vector v746 = state.m_processor.m_core.m_secondMorph.m_playback.m_output;
                    v808 = v746;
                }
                else
                {
                    const size_t v772 = state.m_processor.m_core.m_secondMorph.m_playback.m_framePosition;
                    const bool v777 = (v772 < 32);
                    if (v777)
                    {
                        const Vector v778 = Vector::Splat(static_cast<Number>(v772));
                        const Vector v779 = (v778 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                        const size_t v780 = (static_cast<size_t>(v772) + static_cast<size_t>(1));
                        const Vector v781 = (state.m_processor.m_core.m_secondMorph.m_playback.m_frameDelta * v779);
                        const Vector v782 = (state.m_processor.m_core.m_secondMorph.m_playback.m_frameStart + v781);
                        state.m_processor.m_core.m_secondMorph.m_playback.m_output = v782;
                        state.m_processor.m_core.m_secondMorph.m_playback.m_framePosition = v780;
                    }
                    else
                    {
                    }

                    const Vector v791 = state.m_processor.m_core.m_secondMorph.m_playback.m_output;
                    v808 = v791;
                }

                v809 = v808;
            }

            v810 = v809;
        }

        const Vector v811 = state.m_processor.m_spec.m_vFirst;
        const Vector v812 = state.m_processor.m_spec.m_vSecond;
        const Vector v813 = state.m_processor.m_spec.m_dFirst;
        const Vector v814 = state.m_processor.m_spec.m_dSecond;
        const Vector v815 = state.m_processor.m_spec.m_harmonicsFirst;
        const Vector v816 = state.m_processor.m_spec.m_harmonicsSecond;
        const Vector v817 = state.m_processor.m_spec.m_crossModFirst;
        const Vector v818 = state.m_processor.m_spec.m_crossModSecond;
        const Vector v819 = state.m_processor.m_spec.m_fade;
        const Vector v820 = state.m_processor.m_spec.m_bitCrushAmount;
        const Vector v821 = state.m_processor.m_spec.m_offsetFreqFactor;
        const Vector v822 = state.m_processor.m_spec.m_detune;
        const Vector v823 = state.m_processor.m_core.m_core.m_first.m_sample;
        const Vector v824 = state.m_processor.m_core.m_core.m_second.m_sample;
        const Vector v825 = (input.m_live.m_signal.m_baseFreq.m_value * v822);
        const Vector v826 = (input.m_live.m_signal.m_baseFreq.m_value * v821);
        const Vector v827 = (v826 / v822);
        const Vector v828 = (v825 * input.m_live.m_signal.m_scalePerFrequency);
        const Vector v829 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v828);
        const Vector v830 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v829, v829, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v831 = state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_dKnob;
        const Vector v833 = state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_vKnob;
        const bool v835 = (v813 != v831);
        const bool v836 = (v835 == true);
        [[maybe_unused]] Vector v851;
        if (v836)
        {
            const Vector v837 = (v813 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v838 = Math4096::Cos2pi(v837);
            const Vector v839 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v838);
            const Vector v840 = (v839 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_dKnob = v813;
            state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_d = v840;
            const bool v841 = (v811 != v833);
            const bool v842 = (v841 == true);
            if (v842)
            {
                const Vector v843 = (v811 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_vKnob = v811;
                state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_v = v843;
            }
            else
            {
            }

            v851 = v840;
        }
        else
        {
            const Vector v845 = state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_d;
            const bool v848 = (v811 != v833);
            const bool v849 = (v848 == true);
            if (v849)
            {
                const Vector v850 = (v811 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_vKnob = v811;
                state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_v = v850;
            }
            else
            {
            }

            v851 = v845;
        }

        const Vector v853 = state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_d;
        const Vector v855 = state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_v;
        const Vector v856 = state.m_processor.m_core.m_core.m_first.m_core.m_clock.m_phase;
        const Vector v857 = (v856 + v825);
        const Vector v858 = v857.Floor();
        const Vector v859 = (v857 - v858);
        const Vector v860 = Vector::IfLess(v857, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v861 = Vector::IfLess(v857, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v857, v859);
        state.m_processor.m_core.m_core.m_first.m_core.m_clock.m_phase = v861;
        const bool v862 = (v860 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v863 = (v862 == true);
        WideVector v871;
        if (v863)
        {
            const WideVector v864 = v860.template Convert<double>();
            const WideVector v865 = v859.template Convert<double>();
            const WideVector v866 = (-v865);
            const WideVector v867 = v825.template Convert<double>();
            const WideVector v868 = WideVector::IfLess(WideVector::Splat(0.0), v864, v866, WideVector::Splat(0.0));
            const WideVector v869 = WideVector::IfLess(WideVector::Splat(0.0), v864, v867, WideVector::Splat(1.0));
            const WideVector v870 = (v868 / v869);
            v871 = v870;
        }
        else
        {
            v871 = WideVector::Splat(0.0);
        }

        state.m_processor.m_core.m_core.m_first.m_core.m_top.m_crossed = v860;
        state.m_processor.m_core.m_core.m_first.m_core.m_top.m_offset = v871;
        state.m_processor.m_core.m_core.m_first.m_core.m_dutyScale = v830;
        const Vector v872 = state.m_processor.m_core.m_core.m_first.m_core.m_clock.m_phase;
        const Vector v873 = (v853 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v874 = (v873 * v830);
        const Vector v875 = (v874 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v876 = (v817 * v824);
        const Vector v877 = (v872 + v876);
        const Vector v878 = v877.Floor();
        const Vector v879 = (v877 - v878);
        const Vector v880 = (v855 / v875);
        const Vector v881 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v855);
        const Vector v882 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v875);
        const Vector v883 = (v881 / v882);
        const Vector v884 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v875);
        const Vector v885 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v875);
        const Vector v886 = Vector::IfLess(v884, v875, v885, v875);
        const Vector v887 = (v886 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v888 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v875);
        const Vector v889 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v875);
        const Vector v890 = Vector::IfLess(v888, v875, v889, v875);
        const Vector v891 = (v890 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v892 = (v875 - v891);
        const Vector v893 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v875);
        const Vector v894 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v875);
        const Vector v895 = Vector::IfLess(v893, v875, v894, v875);
        const Vector v896 = (v895 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v897 = (v875 + v896);
        const Vector v898 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v875);
        const Vector v899 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v875);
        const Vector v900 = Vector::IfLess(v898, v875, v899, v875);
        const Vector v901 = (v900 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v902 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v901);
        const Vector v903 = (v880 * v879);
        const Vector v904 = (v879 - v875);
        const Vector v905 = (v883 * v904);
        const Vector v906 = (v855 + v905);
        const Vector v907 = (v879 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v908 = Vector::IfLess(v897, v879, v907, v879);
        const Vector v909 = (v908 - v875);
        const Vector v910 = Vector::IfLess(v887, v908, v909, v908);
        const Vector v911 = Vector::IfLess(v887, v908, v880, v883);
        const Vector v912 = (v883 - v880);
        const Vector v913 = (-v912);
        const Vector v914 = Vector::IfLess(v887, v908, v912, v913);
        const Vector v915 = Vector::IfLess(v887, v908, v855, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v916 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v875);
        const Vector v917 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v875);
        const Vector v918 = Vector::IfLess(v916, v875, v917, v875);
        const Vector v919 = (v918 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v920 = (v910 + v919);
        const Vector v921 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v875);
        const Vector v922 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v875);
        const Vector v923 = Vector::IfLess(v921, v875, v922, v875);
        const Vector v924 = (v923 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v925 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v875);
        const Vector v926 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v875);
        const Vector v927 = Vector::IfLess(v925, v875, v926, v875);
        const Vector v928 = (v927 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v929 = (v924 + v928);
        const Vector v930 = (v920 / v929);
        const Vector v931 = (v930 * v930);
        const Vector v932 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v875);
        const Vector v933 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v875);
        const Vector v934 = Vector::IfLess(v932, v875, v933, v875);
        const Vector v935 = (v934 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v936 = (v930 * v935);
        const Vector v937 = (v931 * v936);
        const Vector v938 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v930);
        const Vector v939 = (v937 * v938);
        const Vector v940 = Vector::FusedMultiplyAdd(v911, v910, v915);
        const Vector v941 = Vector::FusedMultiplyAdd(v914, v939, v940);
        const Vector v942 = (v941 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v943 = Vector::IfLess(v897, v879, v942, v941);
        const Vector v944 = Vector::IfLess(v879, v902, v906, v943);
        const Vector v945 = Vector::IfLess(v897, v879, v944, v943);
        const Vector v946 = Vector::IfLess(v879, v892, v903, v945);
        const Vector v947 = Vector::IfLess(v887, v879, v946, v943);
        const Vector v948 = v947.Floor();
        const Vector v949 = (v947 - v948);
        const Vector v950 = Vector::IfLess(v949, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v949, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v951 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v825, v825, input.m_live.m_signal.m_maxFreq);
        const Vector v952 = (input.m_live.m_signal.m_maxFreq / v951);
        const Vector v953 = v952.Log2();
        const Vector v954 = (v815 * v953);
        const Vector v955 = v954.Exp2();
        const Vector v956 = (v955 * v825);
        const Vector v957 = (v950 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-13f : 0x10000000000000p-42)));
        const Vector v958 = v957.Floor();
        const Vector v959 = (v957 - v958);
        const MultiChannelNumber<std::uint32_t, Size> v960 = v958.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v961{};
        for (std::size_t v962 = 0; v962 < Size; ++v962)
        {
            const size_t v963 = (static_cast<size_t>(v960[v962]) % static_cast<size_t>(1024));
            v961[v962] = static_cast<std::uint32_t>(v963);
        }

        const Vector v964 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v825, v825, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v965 = (v956 / v964);
        const Vector v966 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v965, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v965);
        const Vector v967 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v825, v966, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)));
        const Vector v968 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v967, v967, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v969 = Vector::IfLess(v956, v825, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x804000p-14f : 0x10080000000000p-43)), v968);
        const MultiChannelNumber<std::uint32_t, Size> v970 = v969.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v971{};
        MultiChannelNumber<std::uint32_t, Size> v972{};
        MultiChannelNumber<std::uint32_t, Size> v973{};
        MultiChannelNumber<std::uint32_t, Size> v974{};
        MultiChannelNumber<std::uint32_t, Size> v975{};
        for (std::size_t v976 = 0; v976 < Size; ++v976)
        {
            const bool v977 = (v970[v976] < 513);
            size_t v999;
            size_t v1000;
            size_t v1001;
            size_t v1002;
            size_t v1003;
            if (v977)
            {
                const bool v978 = (input.m_live.m_signal.m_bands.m_value.m_lookup[v970[v976]] < 24);
                size_t v982;
                if (v978)
                {
                    const size_t v979 = (static_cast<size_t>(input.m_live.m_signal.m_bands.m_value.m_lookup[v970[v976]]) + static_cast<size_t>(1));
                    const bool v980 = (input.m_live.m_signal.m_bands.m_value.m_components[v979] <= v970[v976]);
                    size_t v981;
                    if (v980)
                    {
                        v981 = v979;
                    }
                    else
                    {
                        v981 = input.m_live.m_signal.m_bands.m_value.m_lookup[v970[v976]];
                    }

                    v982 = v981;
                }
                else
                {
                    v982 = input.m_live.m_signal.m_bands.m_value.m_lookup[v970[v976]];
                }

                const bool v983 = (v982 < 24);
                size_t v995;
                size_t v996;
                size_t v997;
                size_t v998;
                if (v983)
                {
                    const size_t v984 = (static_cast<size_t>(v982) + static_cast<size_t>(1));
                    const bool v985 = (input.m_live.m_signal.m_bands.m_value.m_components[v982] <= v970[v976]);
                    size_t v991;
                    size_t v992;
                    size_t v993;
                    size_t v994;
                    if (v985)
                    {
                        const bool v986 = (v970[v976] < input.m_live.m_signal.m_bands.m_value.m_components[v984]);
                        size_t v987;
                        size_t v988;
                        size_t v989;
                        size_t v990;
                        if (v986)
                        {
                            v987 = v984;
                            v988 = input.m_live.m_signal.m_bands.m_value.m_components[v982];
                            v989 = input.m_live.m_signal.m_bands.m_value.m_components[v984];
                            v990 = 1;
                        }
                        else
                        {
                            v987 = 25;
                            v988 = 0;
                            v989 = 1;
                            v990 = 0;
                        }

                        v991 = v987;
                        v992 = v988;
                        v993 = v989;
                        v994 = v990;
                    }
                    else
                    {
                        v991 = 25;
                        v992 = 0;
                        v993 = 1;
                        v994 = 0;
                    }

                    v995 = v991;
                    v996 = v992;
                    v997 = v993;
                    v998 = v994;
                }
                else
                {
                    v995 = 25;
                    v996 = 0;
                    v997 = 1;
                    v998 = 0;
                }

                v999 = v982;
                v1000 = v995;
                v1001 = v996;
                v1002 = v997;
                v1003 = v998;
            }
            else
            {
                v999 = 25;
                v1000 = 25;
                v1001 = 0;
                v1002 = 1;
                v1003 = 0;
            }

            v971[v976] = static_cast<std::uint32_t>(v999);
            v972[v976] = static_cast<std::uint32_t>(v1000);
            v973[v976] = static_cast<std::uint32_t>(v1001);
            v974[v976] = static_cast<std::uint32_t>(v1002);
            v975[v976] = static_cast<std::uint32_t>(v1003);
        }

        const Vector v1004 = v973.template Convert<Number>();
        const Vector v1005 = v974.template Convert<Number>();
        const Vector v1006 = (v968 - v1004);
        const Vector v1007 = (v1005 - v1004);
        const Vector v1008 = (v1006 / v1007);
        const Vector v1009 = v975.template Convert<Number>();
        const Vector v1010 = (v1008 * v1009);
        const auto* v1011 = state.m_processor.m_core.m_core.m_first.m_core.m_banks.m_left.m_bank ? state.m_processor.m_core.m_core.m_first.m_core.m_banks.m_left.m_bank : &x_silenceAdaptiveWaveTableBank<Number, Size>;
        const auto* v1012 = state.m_processor.m_core.m_core.m_first.m_core.m_banks.m_right.m_bank ? state.m_processor.m_core.m_core.m_first.m_core.m_banks.m_right.m_bank : &x_silenceAdaptiveWaveTableBank<Number, Size>;
        Vector v1013{};
        Vector v1014{};
        Vector v1015{};
        Vector v1016{};
        for (std::size_t v1017 = 0; v1017 < Size; ++v1017)
        {
            const size_t v1018 = (static_cast<size_t>(v961[v1017]) + static_cast<size_t>(1));
            const size_t v1019 = (static_cast<size_t>(v1018) % static_cast<size_t>(1024));
            const Number v1020 = (*v1011).m_levels[v971[v1017]].m_table[v961[v1017]][v1017];
            const Number v1021 = (*v1011).m_levels[v971[v1017]].m_table[v1019][v1017];
            const Number v1022 = (*v1011).m_levels[v972[v1017]].m_table[v961[v1017]][v1017];
            const Number v1023 = (*v1011).m_levels[v972[v1017]].m_table[v1019][v1017];
            v1013[v1017] = v1020;
            v1014[v1017] = v1021;
            v1015[v1017] = v1022;
            v1016[v1017] = v1023;
        }

        const Vector v1024 = (v1014 - v1013);
        const Vector v1025 = Vector::FusedMultiplyAdd(v959, v1024, v1013);
        const Vector v1026 = (v1016 - v1015);
        const Vector v1027 = Vector::FusedMultiplyAdd(v959, v1026, v1015);
        const Vector v1028 = (v1027 - v1025);
        const Vector v1029 = Vector::FusedMultiplyAdd(v1010, v1028, v1025);
        Vector v1030{};
        Vector v1031{};
        Vector v1032{};
        Vector v1033{};
        for (std::size_t v1034 = 0; v1034 < Size; ++v1034)
        {
            const size_t v1035 = (static_cast<size_t>(v961[v1034]) + static_cast<size_t>(1));
            const size_t v1036 = (static_cast<size_t>(v1035) % static_cast<size_t>(1024));
            const Number v1037 = (*v1012).m_levels[v971[v1034]].m_table[v961[v1034]][v1034];
            const Number v1038 = (*v1012).m_levels[v971[v1034]].m_table[v1036][v1034];
            const Number v1039 = (*v1012).m_levels[v972[v1034]].m_table[v961[v1034]][v1034];
            const Number v1040 = (*v1012).m_levels[v972[v1034]].m_table[v1036][v1034];
            v1030[v1034] = v1037;
            v1031[v1034] = v1038;
            v1032[v1034] = v1039;
            v1033[v1034] = v1040;
        }

        const Vector v1041 = (v1031 - v1030);
        const Vector v1042 = Vector::FusedMultiplyAdd(v959, v1041, v1030);
        const Vector v1043 = (v1033 - v1032);
        const Vector v1044 = Vector::FusedMultiplyAdd(v959, v1043, v1032);
        const Vector v1045 = (v1044 - v1042);
        const Vector v1046 = Vector::FusedMultiplyAdd(v1010, v1045, v1042);
        const Vector v1047 = (v1046 - v1029);
        const Vector v1048 = Vector::FusedMultiplyAdd(v439, v1047, v1029);
        const Vector v1049 = (-v1048);
        const Vector v1050 = (v817 * v824);
        state.m_processor.m_core.m_core.m_first.m_sample = v1049;
        state.m_processor.m_core.m_core.m_first.m_frequency = v825;
        state.m_processor.m_core.m_core.m_first.m_phaseMod = v1050;
        const Vector v1051 = (v827 * input.m_live.m_signal.m_scalePerFrequency);
        const Vector v1052 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1051);
        const Vector v1053 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1052, v1052, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v1054 = state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_dKnob;
        const Vector v1056 = state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_vKnob;
        const bool v1058 = (v814 != v1054);
        const bool v1059 = (v1058 == true);
        [[maybe_unused]] Vector v1074;
        if (v1059)
        {
            const Vector v1060 = (v814 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1061 = Math4096::Cos2pi(v1060);
            const Vector v1062 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1061);
            const Vector v1063 = (v1062 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_dKnob = v814;
            state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_d = v1063;
            const bool v1064 = (v812 != v1056);
            const bool v1065 = (v1064 == true);
            if (v1065)
            {
                const Vector v1066 = (v812 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_vKnob = v812;
                state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_v = v1066;
            }
            else
            {
            }

            v1074 = v1063;
        }
        else
        {
            const Vector v1068 = state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_d;
            const bool v1071 = (v812 != v1056);
            const bool v1072 = (v1071 == true);
            if (v1072)
            {
                const Vector v1073 = (v812 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_vKnob = v812;
                state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_v = v1073;
            }
            else
            {
            }

            v1074 = v1068;
        }

        const Vector v1076 = state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_d;
        const Vector v1078 = state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_v;
        const Vector v1079 = state.m_processor.m_core.m_core.m_second.m_core.m_clock.m_phase;
        const Vector v1080 = (v1079 + v827);
        const Vector v1081 = v1080.Floor();
        const Vector v1082 = (v1080 - v1081);
        const Vector v1083 = Vector::IfLess(v1080, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1084 = Vector::IfLess(v1080, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1080, v1082);
        state.m_processor.m_core.m_core.m_second.m_core.m_clock.m_phase = v1084;
        const bool v1085 = (v1083 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v1086 = (v1085 == true);
        WideVector v1094;
        if (v1086)
        {
            const WideVector v1087 = v1083.template Convert<double>();
            const WideVector v1088 = v1082.template Convert<double>();
            const WideVector v1089 = (-v1088);
            const WideVector v1090 = v827.template Convert<double>();
            const WideVector v1091 = WideVector::IfLess(WideVector::Splat(0.0), v1087, v1089, WideVector::Splat(0.0));
            const WideVector v1092 = WideVector::IfLess(WideVector::Splat(0.0), v1087, v1090, WideVector::Splat(1.0));
            const WideVector v1093 = (v1091 / v1092);
            v1094 = v1093;
        }
        else
        {
            v1094 = WideVector::Splat(0.0);
        }

        state.m_processor.m_core.m_core.m_second.m_core.m_top.m_crossed = v1083;
        state.m_processor.m_core.m_core.m_second.m_core.m_top.m_offset = v1094;
        state.m_processor.m_core.m_core.m_second.m_core.m_dutyScale = v1053;
        const Vector v1095 = state.m_processor.m_core.m_core.m_second.m_core.m_clock.m_phase;
        const Vector v1096 = (v1076 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1097 = (v1096 * v1053);
        const Vector v1098 = (v1097 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1099 = (v823 * v818);
        const Vector v1100 = (v1095 + v1099);
        const Vector v1101 = v1100.Floor();
        const Vector v1102 = (v1100 - v1101);
        const Vector v1103 = (v1078 / v1098);
        const Vector v1104 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1078);
        const Vector v1105 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1098);
        const Vector v1106 = (v1104 / v1105);
        const Vector v1107 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1098);
        const Vector v1108 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1098);
        const Vector v1109 = Vector::IfLess(v1107, v1098, v1108, v1098);
        const Vector v1110 = (v1109 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1111 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1098);
        const Vector v1112 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1098);
        const Vector v1113 = Vector::IfLess(v1111, v1098, v1112, v1098);
        const Vector v1114 = (v1113 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1115 = (v1098 - v1114);
        const Vector v1116 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1098);
        const Vector v1117 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1098);
        const Vector v1118 = Vector::IfLess(v1116, v1098, v1117, v1098);
        const Vector v1119 = (v1118 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1120 = (v1098 + v1119);
        const Vector v1121 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1098);
        const Vector v1122 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1098);
        const Vector v1123 = Vector::IfLess(v1121, v1098, v1122, v1098);
        const Vector v1124 = (v1123 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1125 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1124);
        const Vector v1126 = (v1103 * v1102);
        const Vector v1127 = (v1102 - v1098);
        const Vector v1128 = (v1106 * v1127);
        const Vector v1129 = (v1078 + v1128);
        const Vector v1130 = (v1102 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1131 = Vector::IfLess(v1120, v1102, v1130, v1102);
        const Vector v1132 = (v1131 - v1098);
        const Vector v1133 = Vector::IfLess(v1110, v1131, v1132, v1131);
        const Vector v1134 = Vector::IfLess(v1110, v1131, v1103, v1106);
        const Vector v1135 = (v1106 - v1103);
        const Vector v1136 = (-v1135);
        const Vector v1137 = Vector::IfLess(v1110, v1131, v1135, v1136);
        const Vector v1138 = Vector::IfLess(v1110, v1131, v1078, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v1139 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1098);
        const Vector v1140 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1098);
        const Vector v1141 = Vector::IfLess(v1139, v1098, v1140, v1098);
        const Vector v1142 = (v1141 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1143 = (v1133 + v1142);
        const Vector v1144 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1098);
        const Vector v1145 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1098);
        const Vector v1146 = Vector::IfLess(v1144, v1098, v1145, v1098);
        const Vector v1147 = (v1146 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1148 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1098);
        const Vector v1149 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1098);
        const Vector v1150 = Vector::IfLess(v1148, v1098, v1149, v1098);
        const Vector v1151 = (v1150 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1152 = (v1147 + v1151);
        const Vector v1153 = (v1143 / v1152);
        const Vector v1154 = (v1153 * v1153);
        const Vector v1155 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1098);
        const Vector v1156 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1098);
        const Vector v1157 = Vector::IfLess(v1155, v1098, v1156, v1098);
        const Vector v1158 = (v1157 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1159 = (v1153 * v1158);
        const Vector v1160 = (v1154 * v1159);
        const Vector v1161 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v1153);
        const Vector v1162 = (v1160 * v1161);
        const Vector v1163 = Vector::FusedMultiplyAdd(v1134, v1133, v1138);
        const Vector v1164 = Vector::FusedMultiplyAdd(v1137, v1162, v1163);
        const Vector v1165 = (v1164 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1166 = Vector::IfLess(v1120, v1102, v1165, v1164);
        const Vector v1167 = Vector::IfLess(v1102, v1125, v1129, v1166);
        const Vector v1168 = Vector::IfLess(v1120, v1102, v1167, v1166);
        const Vector v1169 = Vector::IfLess(v1102, v1115, v1126, v1168);
        const Vector v1170 = Vector::IfLess(v1110, v1102, v1169, v1166);
        const Vector v1171 = v1170.Floor();
        const Vector v1172 = (v1170 - v1171);
        const Vector v1173 = Vector::IfLess(v1172, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1172, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v1174 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v827, v827, input.m_live.m_signal.m_maxFreq);
        const Vector v1175 = (input.m_live.m_signal.m_maxFreq / v1174);
        const Vector v1176 = v1175.Log2();
        const Vector v1177 = (v816 * v1176);
        const Vector v1178 = v1177.Exp2();
        const Vector v1179 = (v1178 * v827);
        const Vector v1180 = (v1173 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-13f : 0x10000000000000p-42)));
        const Vector v1181 = v1180.Floor();
        const Vector v1182 = (v1180 - v1181);
        const MultiChannelNumber<std::uint32_t, Size> v1183 = v1181.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v1184{};
        for (std::size_t v1185 = 0; v1185 < Size; ++v1185)
        {
            const size_t v1186 = (static_cast<size_t>(v1183[v1185]) % static_cast<size_t>(1024));
            v1184[v1185] = static_cast<std::uint32_t>(v1186);
        }

        const Vector v1187 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v827, v827, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1188 = (v1179 / v1187);
        const Vector v1189 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v1188, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v1188);
        const Vector v1190 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v827, v1189, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)));
        const Vector v1191 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1190, v1190, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v1192 = Vector::IfLess(v1179, v827, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x804000p-14f : 0x10080000000000p-43)), v1191);
        const MultiChannelNumber<std::uint32_t, Size> v1193 = v1192.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v1194{};
        MultiChannelNumber<std::uint32_t, Size> v1195{};
        MultiChannelNumber<std::uint32_t, Size> v1196{};
        MultiChannelNumber<std::uint32_t, Size> v1197{};
        MultiChannelNumber<std::uint32_t, Size> v1198{};
        for (std::size_t v1199 = 0; v1199 < Size; ++v1199)
        {
            const bool v1200 = (v1193[v1199] < 513);
            size_t v1222;
            size_t v1223;
            size_t v1224;
            size_t v1225;
            size_t v1226;
            if (v1200)
            {
                const bool v1201 = (input.m_live.m_signal.m_bands.m_value.m_lookup[v1193[v1199]] < 24);
                size_t v1205;
                if (v1201)
                {
                    const size_t v1202 = (static_cast<size_t>(input.m_live.m_signal.m_bands.m_value.m_lookup[v1193[v1199]]) + static_cast<size_t>(1));
                    const bool v1203 = (input.m_live.m_signal.m_bands.m_value.m_components[v1202] <= v1193[v1199]);
                    size_t v1204;
                    if (v1203)
                    {
                        v1204 = v1202;
                    }
                    else
                    {
                        v1204 = input.m_live.m_signal.m_bands.m_value.m_lookup[v1193[v1199]];
                    }

                    v1205 = v1204;
                }
                else
                {
                    v1205 = input.m_live.m_signal.m_bands.m_value.m_lookup[v1193[v1199]];
                }

                const bool v1206 = (v1205 < 24);
                size_t v1218;
                size_t v1219;
                size_t v1220;
                size_t v1221;
                if (v1206)
                {
                    const size_t v1207 = (static_cast<size_t>(v1205) + static_cast<size_t>(1));
                    const bool v1208 = (input.m_live.m_signal.m_bands.m_value.m_components[v1205] <= v1193[v1199]);
                    size_t v1214;
                    size_t v1215;
                    size_t v1216;
                    size_t v1217;
                    if (v1208)
                    {
                        const bool v1209 = (v1193[v1199] < input.m_live.m_signal.m_bands.m_value.m_components[v1207]);
                        size_t v1210;
                        size_t v1211;
                        size_t v1212;
                        size_t v1213;
                        if (v1209)
                        {
                            v1210 = v1207;
                            v1211 = input.m_live.m_signal.m_bands.m_value.m_components[v1205];
                            v1212 = input.m_live.m_signal.m_bands.m_value.m_components[v1207];
                            v1213 = 1;
                        }
                        else
                        {
                            v1210 = 25;
                            v1211 = 0;
                            v1212 = 1;
                            v1213 = 0;
                        }

                        v1214 = v1210;
                        v1215 = v1211;
                        v1216 = v1212;
                        v1217 = v1213;
                    }
                    else
                    {
                        v1214 = 25;
                        v1215 = 0;
                        v1216 = 1;
                        v1217 = 0;
                    }

                    v1218 = v1214;
                    v1219 = v1215;
                    v1220 = v1216;
                    v1221 = v1217;
                }
                else
                {
                    v1218 = 25;
                    v1219 = 0;
                    v1220 = 1;
                    v1221 = 0;
                }

                v1222 = v1205;
                v1223 = v1218;
                v1224 = v1219;
                v1225 = v1220;
                v1226 = v1221;
            }
            else
            {
                v1222 = 25;
                v1223 = 25;
                v1224 = 0;
                v1225 = 1;
                v1226 = 0;
            }

            v1194[v1199] = static_cast<std::uint32_t>(v1222);
            v1195[v1199] = static_cast<std::uint32_t>(v1223);
            v1196[v1199] = static_cast<std::uint32_t>(v1224);
            v1197[v1199] = static_cast<std::uint32_t>(v1225);
            v1198[v1199] = static_cast<std::uint32_t>(v1226);
        }

        const Vector v1227 = v1196.template Convert<Number>();
        const Vector v1228 = v1197.template Convert<Number>();
        const Vector v1229 = (v1191 - v1227);
        const Vector v1230 = (v1228 - v1227);
        const Vector v1231 = (v1229 / v1230);
        const Vector v1232 = v1198.template Convert<Number>();
        const Vector v1233 = (v1231 * v1232);
        const auto* v1234 = state.m_processor.m_core.m_core.m_second.m_core.m_banks.m_left.m_bank ? state.m_processor.m_core.m_core.m_second.m_core.m_banks.m_left.m_bank : &x_silenceAdaptiveWaveTableBank<Number, Size>;
        const auto* v1235 = state.m_processor.m_core.m_core.m_second.m_core.m_banks.m_right.m_bank ? state.m_processor.m_core.m_core.m_second.m_core.m_banks.m_right.m_bank : &x_silenceAdaptiveWaveTableBank<Number, Size>;
        Vector v1236{};
        Vector v1237{};
        Vector v1238{};
        Vector v1239{};
        for (std::size_t v1240 = 0; v1240 < Size; ++v1240)
        {
            const size_t v1241 = (static_cast<size_t>(v1184[v1240]) + static_cast<size_t>(1));
            const size_t v1242 = (static_cast<size_t>(v1241) % static_cast<size_t>(1024));
            const Number v1243 = (*v1234).m_levels[v1194[v1240]].m_table[v1184[v1240]][v1240];
            const Number v1244 = (*v1234).m_levels[v1194[v1240]].m_table[v1242][v1240];
            const Number v1245 = (*v1234).m_levels[v1195[v1240]].m_table[v1184[v1240]][v1240];
            const Number v1246 = (*v1234).m_levels[v1195[v1240]].m_table[v1242][v1240];
            v1236[v1240] = v1243;
            v1237[v1240] = v1244;
            v1238[v1240] = v1245;
            v1239[v1240] = v1246;
        }

        const Vector v1247 = (v1237 - v1236);
        const Vector v1248 = Vector::FusedMultiplyAdd(v1182, v1247, v1236);
        const Vector v1249 = (v1239 - v1238);
        const Vector v1250 = Vector::FusedMultiplyAdd(v1182, v1249, v1238);
        const Vector v1251 = (v1250 - v1248);
        const Vector v1252 = Vector::FusedMultiplyAdd(v1233, v1251, v1248);
        Vector v1253{};
        Vector v1254{};
        Vector v1255{};
        Vector v1256{};
        for (std::size_t v1257 = 0; v1257 < Size; ++v1257)
        {
            const size_t v1258 = (static_cast<size_t>(v1184[v1257]) + static_cast<size_t>(1));
            const size_t v1259 = (static_cast<size_t>(v1258) % static_cast<size_t>(1024));
            const Number v1260 = (*v1235).m_levels[v1194[v1257]].m_table[v1184[v1257]][v1257];
            const Number v1261 = (*v1235).m_levels[v1194[v1257]].m_table[v1259][v1257];
            const Number v1262 = (*v1235).m_levels[v1195[v1257]].m_table[v1184[v1257]][v1257];
            const Number v1263 = (*v1235).m_levels[v1195[v1257]].m_table[v1259][v1257];
            v1253[v1257] = v1260;
            v1254[v1257] = v1261;
            v1255[v1257] = v1262;
            v1256[v1257] = v1263;
        }

        const Vector v1264 = (v1254 - v1253);
        const Vector v1265 = Vector::FusedMultiplyAdd(v1182, v1264, v1253);
        const Vector v1266 = (v1256 - v1255);
        const Vector v1267 = Vector::FusedMultiplyAdd(v1182, v1266, v1255);
        const Vector v1268 = (v1267 - v1265);
        const Vector v1269 = Vector::FusedMultiplyAdd(v1233, v1268, v1265);
        const Vector v1270 = (v1269 - v1252);
        const Vector v1271 = Vector::FusedMultiplyAdd(v810, v1270, v1252);
        const Vector v1272 = (-v1271);
        const Vector v1273 = (v823 * v818);
        state.m_processor.m_core.m_core.m_second.m_sample = v1272;
        state.m_processor.m_core.m_core.m_second.m_frequency = v827;
        state.m_processor.m_core.m_core.m_second.m_phaseMod = v1273;
        const Vector v1274 = (v819 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1275 = Math4096::Cos2pi(v1274);
        const Vector v1276 = (v1049 * v1275);
        const Vector v1277 = (v1274 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-24f : 0x18000000000000p-53)));
        const Vector v1278 = Math4096::Cos2pi(v1277);
        const Vector v1279 = (v1272 * v1278);
        const Vector v1280 = (v1276 + v1279);
        const Vector v1281 = state.m_processor.m_core.m_core.m_reducer.m_amount;
        const bool v1283 = (v820 != v1281);
        const bool v1284 = (v1283 == true);
        if (v1284)
        {
            const Vector v1285 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v820);
            const Vector v1286 = (v1285 * v1285);
            const Vector v1287 = (v1286 * v1285);
            const Vector v1288 = v1285.Sqrt();
            const Vector v1289 = (v1287 * v1288);
            const Vector v1290 = (v1289 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x880000p-19f : 0x11000000000000p-48)));
            const Vector v1291 = (v1290 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1292 = (-v1291);
            const Vector v1293 = v1292.Exp2();
            state.m_processor.m_core.m_core.m_reducer.m_amount = v820;
            state.m_processor.m_core.m_core.m_reducer.m_steps = v1293;
        }
        else
        {
        }

        const Vector v1294 = state.m_processor.m_core.m_core.m_reducer.m_amount;
        const Vector v1295 = state.m_processor.m_core.m_core.m_reducer.m_steps;
        const Vector v1296 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1294, v1295, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1297 = (v1280 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1298 = (v1297 / v1296);
        const Vector v1299 = v1298.Abs();
        const Vector v1300 = v1299.Floor();
        const Vector v1301 = (v1299 - v1300);
        const Vector v1302 = (v1300 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1303 = Vector::IfLess(v1301, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v1300, v1302);
        const Vector v1304 = (v1280 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1305 = (v1304 / v1296);
        const Vector v1306 = (-v1303);
        const Vector v1307 = Vector::IfLess(v1305, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1306, v1303);
        const Vector v1308 = (v1307 * v1296);
        const Vector v1309 = (v1308 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1310 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1294, v1309, v1280);
        const Vector v1311 = (v1049 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1312 = (v1311 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1313 = (v1272 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1314 = (v1313 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        Output output;
        output.m_sample = v1310;
        output.m_firstModulation = v1312;
        output.m_secondModulation = v1314;
        return output;
    }

};
