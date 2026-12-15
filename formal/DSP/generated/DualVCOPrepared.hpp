#pragma once

// Generated from SmartGridOne.DualVCO.prepared. Do not edit.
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
struct DualVCOPrepared
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    template<typename Borrowed0, typename Borrowed1>
    struct Input
    {
        struct
        {
            struct
            {
                const Borrowed0& m_value;
            } m_baseFreq;

            Vector m_maxFreq;
            Vector m_scalePerFrequency;
            struct
            {
                const Borrowed1& m_value;
            } m_bands;

            double m_period;
            size_t m_count;
        } m_signal;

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
        } m_targets;

    };

    struct Output
    {
        Vector m_sample;
        Vector m_firstModulation;
        Vector m_secondModulation;
    };

    template<typename State, typename Borrowed0, typename Borrowed1>
    static Output Process(State& state, [[maybe_unused]] const Input<Borrowed0, Borrowed1>& input)
    {
        const Vector v0 = input.m_targets.m_vFirst;
        const Vector v1 = input.m_targets.m_vSecond;
        const Vector v2 = input.m_targets.m_dFirst;
        const Vector v3 = input.m_targets.m_dSecond;
        const Vector v4 = input.m_targets.m_harmonicsFirst;
        const Vector v5 = input.m_targets.m_harmonicsSecond;
        const Vector v6 = input.m_targets.m_crossModFirst;
        const Vector v7 = input.m_targets.m_crossModSecond;
        const Vector v8 = input.m_targets.m_fade;
        const Vector v9 = input.m_targets.m_bitCrushAmount;
        const Vector v10 = input.m_targets.m_offsetFreqFactor;
        const Vector v11 = input.m_targets.m_detune;
        state.m_processor.m_spec.m_vFirst = v0;
        state.m_processor.m_spec.m_vSecond = v1;
        state.m_processor.m_spec.m_dFirst = v2;
        state.m_processor.m_spec.m_dSecond = v3;
        state.m_processor.m_spec.m_harmonicsFirst = v4;
        state.m_processor.m_spec.m_harmonicsSecond = v5;
        state.m_processor.m_spec.m_crossModFirst = v6;
        state.m_processor.m_spec.m_crossModSecond = v7;
        state.m_processor.m_spec.m_fade = v8;
        state.m_processor.m_spec.m_bitCrushAmount = v9;
        state.m_processor.m_spec.m_offsetFreqFactor = v10;
        state.m_processor.m_spec.m_detune = v11;
        const double v12 = (0x13333333333333p-54 * 0x18000000000000p-50);
        const double v13 = (0x1999999999999ap-55 / 0x18000000000000p-50);
        const double v14 = (0x18000000000000p-50 / 0x10000000000000p-51);
        const double v15 = (0x13333333333333p-55 * 0x18000000000000p-50);
        const double v16 = (0x1999999999999ap-54 / 0x18000000000000p-50);
        const bool v17 = std::isfinite(input.m_signal.m_period);
        const bool v18 = !v17;
        bool v21;
        if (v18)
        {
            v21 = true;
        }
        else
        {
            const bool v19 = (input.m_signal.m_period <= 0.0);
            bool v20;
            if (v19)
            {
                v20 = true;
            }
            else
            {
                v20 = false;
            }

            v21 = v20;
        }

        const bool v22 = (v21 == true);
        Vector v387;
        if (v22)
        {
            const Vector v31 = state.m_processor.m_core.m_firstMorph.m_playback.m_output;
            v387 = v31;
        }
        else
        {
            const size_t v57 = state.m_processor.m_core.m_firstMorph.m_playback.m_framePosition;
            const bool v62 = (v57 < 32);
            bool v68;
            if (v62)
            {
                const Vector v63 = Vector::Splat(static_cast<Number>(v57));
                const Vector v64 = (v63 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                const size_t v65 = (static_cast<size_t>(v57) + static_cast<size_t>(1));
                const Vector v66 = (state.m_processor.m_core.m_firstMorph.m_playback.m_frameDelta * v64);
                const Vector v67 = (state.m_processor.m_core.m_firstMorph.m_playback.m_frameStart + v66);
                state.m_processor.m_core.m_firstMorph.m_playback.m_output = v67;
                state.m_processor.m_core.m_firstMorph.m_playback.m_framePosition = v65;
                v68 = true;
            }
            else
            {
                v68 = false;
            }

            const bool v69 = (v68 == true);
            Vector v386;
            if (v69)
            {
                const Vector v78 = state.m_processor.m_core.m_firstMorph.m_playback.m_output;
                v386 = v78;
            }
            else
            {
                const Vector v95 = state.m_processor.m_core.m_firstMorph.m_playback.m_source;
                const Vector v96 = state.m_processor.m_core.m_firstMorph.m_playback.m_target;
                const Vector v97 = state.m_processor.m_core.m_firstMorph.m_playback.m_shape;
                const WideVector v98 = state.m_processor.m_core.m_firstMorph.m_playback.m_waitingSamples;
                const WideVector v99 = state.m_processor.m_core.m_firstMorph.m_playback.m_movingIncrement;
                const Vector v101 = state.m_processor.m_core.m_firstMorph.m_playback.m_frameEnd;
                const size_t v105 = state.m_processor.m_core.m_firstMorph.m_playback.m_frameStartSamples;
                const double v106 = state.m_processor.m_core.m_firstMorph.m_playback.m_roundSamples;
                const bool v108 = state.m_processor.m_core.m_firstMorph.m_playback.m_hasRound;
                const size_t v109 = (static_cast<size_t>(v105) + static_cast<size_t>(32));
                const double v110 = (1.0 / input.m_signal.m_period);
                const bool v111 = (v109 < 9007199254740961);
                bool v138;
                if (v111)
                {
                    const bool v112 = (v108 == true);
                    bool v137;
                    if (v112)
                    {
                        const double v113 = static_cast<double>(v109);
                        const bool v114 = (v113 < v106);
                        bool v136;
                        if (v114)
                        {
                            const size_t v115 = (static_cast<size_t>(v109) + static_cast<size_t>(32));
                            const WideVector v116 = WideVector::Splat(static_cast<double>(v115));
                            const WideVector v117 = (v116 - v98);
                            const WideVector v118 = WideVector::IfLess(v117, WideVector::Splat(0.0), WideVector::Splat(0.0), v117);
                            const WideVector v119 = (v118 * v99);
                            const WideVector v120 = WideVector::IfLess(WideVector::Splat(1.0), v119, WideVector::Splat(1.0), v119);
                            const Vector v121 = v120.template Convert<Number>();
                            const Vector v122 = (v121 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            const Vector v123 = Math4096::Cos2pi(v122);
                            const Vector v124 = (v123 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            const Vector v125 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v124);
                            const Vector v126 = (v97 * v125);
                            const Vector v127 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v97);
                            const Vector v128 = (v127 * v121);
                            const Vector v129 = (v126 + v128);
                            const Vector v130 = (v96 * v129);
                            const Vector v131 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v129);
                            const Vector v132 = (v95 * v131);
                            const Vector v133 = (v130 + v132);
                            const Vector v134 = (v133 - v101);
                            const size_t v135 = 0;
                            state.m_processor.m_core.m_firstMorph.m_playback.m_frameStart = v101;
                            state.m_processor.m_core.m_firstMorph.m_playback.m_frameEnd = v133;
                            state.m_processor.m_core.m_firstMorph.m_playback.m_frameDelta = v134;
                            state.m_processor.m_core.m_firstMorph.m_playback.m_framePosition = v135;
                            state.m_processor.m_core.m_firstMorph.m_playback.m_frameStartSamples = v109;
                            state.m_processor.m_core.m_firstMorph.m_playback.m_sampleRate = v110;
                            v136 = false;
                        }
                        else
                        {
                            state.m_processor.m_core.m_firstMorph.m_playback.m_sampleRate = v110;
                            v136 = true;
                        }

                        v137 = v136;
                    }
                    else
                    {
                        state.m_processor.m_core.m_firstMorph.m_playback.m_sampleRate = v110;
                        v137 = true;
                    }

                    v138 = v137;
                }
                else
                {
                    state.m_processor.m_core.m_firstMorph.m_playback.m_sampleRate = v110;
                    v138 = true;
                }

                const bool v139 = (v138 == true);
                Vector v385;
                if (v139)
                {
                    const double v152 = state.m_processor.m_core.m_firstMorph.m_playback.m_sampleRate;
                    const bool v153 = state.m_processor.m_core.m_firstMorph.m_playback.m_hasRound;
                    const bool v165 = !v153;
                    GangedRandomLFORound::Input v166;
                    v166.m_parameters.m_waiting.m_muSeconds = 0x18000000000000p-50;
                    v166.m_parameters.m_waiting.m_sigmaSeconds = v12;
                    v166.m_parameters.m_waiting.m_internalSigmaHz = v13;
                    v166.m_parameters.m_moving.m_muSeconds = v14;
                    v166.m_parameters.m_moving.m_sigmaSeconds = v15;
                    v166.m_parameters.m_moving.m_internalSigmaHz = v16;
                    v166.m_parameters.m_targetInternalSigma = 0xcccccdp-27f;
                    v166.m_sampleRate = v152;
                    v166.m_count = input.m_signal.m_count;
                    v166.m_initial = v165;
                    GangedRandomLFORound::Process(state.m_processor.m_core.m_firstMorph.m_round, v166);
                    const double v189 = state.m_processor.m_core.m_firstMorph.m_round.m_roundSamples;
                    const size_t v190 = state.m_processor.m_core.m_firstMorph.m_round.m_initialFrameStart;
                    const size_t v191 = state.m_processor.m_core.m_firstMorph.m_round.m_initialPosition;
                    Vector v206{};
                    for (std::size_t v207 = 0; v207 < Size; ++v207)
                    {
                        const bool v208 = (v207 < 4);
                        float v210;
                        if (v208)
                        {
                            const float v209 = state.m_processor.m_core.m_firstMorph.m_round.m_source[v207];
                            v210 = v209;
                        }
                        else
                        {
                            v210 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v206[v207] = v210;
                    }

                    Vector v211{};
                    for (std::size_t v212 = 0; v212 < Size; ++v212)
                    {
                        const bool v213 = (v212 < 4);
                        float v215;
                        if (v213)
                        {
                            const float v214 = state.m_processor.m_core.m_firstMorph.m_round.m_target[v212];
                            v215 = v214;
                        }
                        else
                        {
                            v215 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v211[v212] = v215;
                    }

                    Vector v216{};
                    for (std::size_t v217 = 0; v217 < Size; ++v217)
                    {
                        const bool v218 = (v217 < 4);
                        float v220;
                        if (v218)
                        {
                            const float v219 = state.m_processor.m_core.m_firstMorph.m_round.m_shape[v217];
                            v220 = v219;
                        }
                        else
                        {
                            v220 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v216[v217] = v220;
                    }

                    WideVector v221{};
                    for (std::size_t v222 = 0; v222 < Size; ++v222)
                    {
                        const bool v223 = (v222 < 4);
                        double v225;
                        if (v223)
                        {
                            const double v224 = state.m_processor.m_core.m_firstMorph.m_round.m_waitingSamples[v222];
                            v225 = v224;
                        }
                        else
                        {
                            v225 = 0.0;
                        }

                        v221[v222] = v225;
                    }

                    WideVector v226{};
                    for (std::size_t v227 = 0; v227 < Size; ++v227)
                    {
                        const bool v228 = (v227 < 4);
                        double v230;
                        if (v228)
                        {
                            const double v229 = state.m_processor.m_core.m_firstMorph.m_round.m_movingIncrement[v227];
                            v230 = v229;
                        }
                        else
                        {
                            v230 = 0.0;
                        }

                        v226[v227] = v230;
                    }

                    const WideVector v231 = WideVector::Splat(static_cast<double>(v190));
                    const WideVector v232 = (v231 - v221);
                    const WideVector v233 = WideVector::IfLess(v232, WideVector::Splat(0.0), WideVector::Splat(0.0), v232);
                    const WideVector v234 = (v233 * v226);
                    const WideVector v235 = WideVector::IfLess(WideVector::Splat(1.0), v234, WideVector::Splat(1.0), v234);
                    const Vector v236 = v235.template Convert<Number>();
                    const Vector v237 = (v236 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v238 = Math4096::Cos2pi(v237);
                    const Vector v239 = (v238 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v240 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v239);
                    const Vector v241 = (v216 * v240);
                    const Vector v242 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v216);
                    const Vector v243 = (v242 * v236);
                    const Vector v244 = (v241 + v243);
                    const Vector v245 = (v211 * v244);
                    const Vector v246 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v244);
                    const Vector v247 = (v206 * v246);
                    const Vector v248 = (v245 + v247);
                    const size_t v249 = (static_cast<size_t>(v190) + static_cast<size_t>(32));
                    const WideVector v250 = WideVector::Splat(static_cast<double>(v249));
                    const WideVector v251 = (v250 - v221);
                    const WideVector v252 = WideVector::IfLess(v251, WideVector::Splat(0.0), WideVector::Splat(0.0), v251);
                    const WideVector v253 = (v252 * v226);
                    const WideVector v254 = WideVector::IfLess(WideVector::Splat(1.0), v253, WideVector::Splat(1.0), v253);
                    const Vector v255 = v254.template Convert<Number>();
                    const Vector v256 = (v255 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v257 = Math4096::Cos2pi(v256);
                    const Vector v258 = (v257 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v259 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v258);
                    const Vector v260 = (v216 * v259);
                    const Vector v261 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v216);
                    const Vector v262 = (v261 * v255);
                    const Vector v263 = (v260 + v262);
                    const Vector v264 = (v211 * v263);
                    const Vector v265 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v263);
                    const Vector v266 = (v206 * v265);
                    const Vector v267 = (v264 + v266);
                    Vector v268{};
                    for (std::size_t v269 = 0; v269 < Size; ++v269)
                    {
                        const bool v270 = (v269 < 4);
                        float v272;
                        if (v270)
                        {
                            const float v271 = state.m_processor.m_core.m_firstMorph.m_round.m_source[v269];
                            v272 = v271;
                        }
                        else
                        {
                            v272 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v268[v269] = v272;
                    }

                    Vector v273{};
                    for (std::size_t v274 = 0; v274 < Size; ++v274)
                    {
                        const bool v275 = (v274 < 4);
                        float v277;
                        if (v275)
                        {
                            const float v276 = state.m_processor.m_core.m_firstMorph.m_round.m_target[v274];
                            v277 = v276;
                        }
                        else
                        {
                            v277 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v273[v274] = v277;
                    }

                    Vector v278{};
                    for (std::size_t v279 = 0; v279 < Size; ++v279)
                    {
                        const bool v280 = (v279 < 4);
                        float v282;
                        if (v280)
                        {
                            const float v281 = state.m_processor.m_core.m_firstMorph.m_round.m_shape[v279];
                            v282 = v281;
                        }
                        else
                        {
                            v282 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v278[v279] = v282;
                    }

                    WideVector v283{};
                    for (std::size_t v284 = 0; v284 < Size; ++v284)
                    {
                        const bool v285 = (v284 < 4);
                        double v287;
                        if (v285)
                        {
                            const double v286 = state.m_processor.m_core.m_firstMorph.m_round.m_waitingSamples[v284];
                            v287 = v286;
                        }
                        else
                        {
                            v287 = 0.0;
                        }

                        v283[v284] = v287;
                    }

                    WideVector v288{};
                    for (std::size_t v289 = 0; v289 < Size; ++v289)
                    {
                        const bool v290 = (v289 < 4);
                        double v292;
                        if (v290)
                        {
                            const double v291 = state.m_processor.m_core.m_firstMorph.m_round.m_movingIncrement[v289];
                            v292 = v291;
                        }
                        else
                        {
                            v292 = 0.0;
                        }

                        v288[v289] = v292;
                    }

                    const Vector v293 = (v267 - v248);
                    const bool v294 = true;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_source = v268;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_target = v273;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_shape = v278;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_waitingSamples = v283;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_movingIncrement = v288;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_frameStart = v248;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_frameEnd = v267;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_frameDelta = v293;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_output = v248;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_framePosition = v191;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_frameStartSamples = v190;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_roundSamples = v189;
                    state.m_processor.m_core.m_firstMorph.m_playback.m_hasRound = v294;
                    const size_t v304 = state.m_processor.m_core.m_firstMorph.m_playback.m_framePosition;
                    const bool v309 = (v304 < 32);
                    if (v309)
                    {
                        const Vector v310 = Vector::Splat(static_cast<Number>(v304));
                        const Vector v311 = (v310 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                        const size_t v312 = (static_cast<size_t>(v304) + static_cast<size_t>(1));
                        const Vector v313 = (state.m_processor.m_core.m_firstMorph.m_playback.m_frameDelta * v311);
                        const Vector v314 = (state.m_processor.m_core.m_firstMorph.m_playback.m_frameStart + v313);
                        state.m_processor.m_core.m_firstMorph.m_playback.m_output = v314;
                        state.m_processor.m_core.m_firstMorph.m_playback.m_framePosition = v312;
                    }
                    else
                    {
                    }

                    const Vector v323 = state.m_processor.m_core.m_firstMorph.m_playback.m_output;
                    v385 = v323;
                }
                else
                {
                    const size_t v349 = state.m_processor.m_core.m_firstMorph.m_playback.m_framePosition;
                    const bool v354 = (v349 < 32);
                    if (v354)
                    {
                        const Vector v355 = Vector::Splat(static_cast<Number>(v349));
                        const Vector v356 = (v355 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                        const size_t v357 = (static_cast<size_t>(v349) + static_cast<size_t>(1));
                        const Vector v358 = (state.m_processor.m_core.m_firstMorph.m_playback.m_frameDelta * v356);
                        const Vector v359 = (state.m_processor.m_core.m_firstMorph.m_playback.m_frameStart + v358);
                        state.m_processor.m_core.m_firstMorph.m_playback.m_output = v359;
                        state.m_processor.m_core.m_firstMorph.m_playback.m_framePosition = v357;
                    }
                    else
                    {
                    }

                    const Vector v368 = state.m_processor.m_core.m_firstMorph.m_playback.m_output;
                    v385 = v368;
                }

                v386 = v385;
            }

            v387 = v386;
        }

        const bool v388 = std::isfinite(input.m_signal.m_period);
        const bool v389 = !v388;
        bool v392;
        if (v389)
        {
            v392 = true;
        }
        else
        {
            const bool v390 = (input.m_signal.m_period <= 0.0);
            bool v391;
            if (v390)
            {
                v391 = true;
            }
            else
            {
                v391 = false;
            }

            v392 = v391;
        }

        const bool v393 = (v392 == true);
        Vector v758;
        if (v393)
        {
            const Vector v402 = state.m_processor.m_core.m_secondMorph.m_playback.m_output;
            v758 = v402;
        }
        else
        {
            const size_t v428 = state.m_processor.m_core.m_secondMorph.m_playback.m_framePosition;
            const bool v433 = (v428 < 32);
            bool v439;
            if (v433)
            {
                const Vector v434 = Vector::Splat(static_cast<Number>(v428));
                const Vector v435 = (v434 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                const size_t v436 = (static_cast<size_t>(v428) + static_cast<size_t>(1));
                const Vector v437 = (state.m_processor.m_core.m_secondMorph.m_playback.m_frameDelta * v435);
                const Vector v438 = (state.m_processor.m_core.m_secondMorph.m_playback.m_frameStart + v437);
                state.m_processor.m_core.m_secondMorph.m_playback.m_output = v438;
                state.m_processor.m_core.m_secondMorph.m_playback.m_framePosition = v436;
                v439 = true;
            }
            else
            {
                v439 = false;
            }

            const bool v440 = (v439 == true);
            Vector v757;
            if (v440)
            {
                const Vector v449 = state.m_processor.m_core.m_secondMorph.m_playback.m_output;
                v757 = v449;
            }
            else
            {
                const Vector v466 = state.m_processor.m_core.m_secondMorph.m_playback.m_source;
                const Vector v467 = state.m_processor.m_core.m_secondMorph.m_playback.m_target;
                const Vector v468 = state.m_processor.m_core.m_secondMorph.m_playback.m_shape;
                const WideVector v469 = state.m_processor.m_core.m_secondMorph.m_playback.m_waitingSamples;
                const WideVector v470 = state.m_processor.m_core.m_secondMorph.m_playback.m_movingIncrement;
                const Vector v472 = state.m_processor.m_core.m_secondMorph.m_playback.m_frameEnd;
                const size_t v476 = state.m_processor.m_core.m_secondMorph.m_playback.m_frameStartSamples;
                const double v477 = state.m_processor.m_core.m_secondMorph.m_playback.m_roundSamples;
                const bool v479 = state.m_processor.m_core.m_secondMorph.m_playback.m_hasRound;
                const size_t v480 = (static_cast<size_t>(v476) + static_cast<size_t>(32));
                const double v481 = (1.0 / input.m_signal.m_period);
                const bool v482 = (v480 < 9007199254740961);
                bool v509;
                if (v482)
                {
                    const bool v483 = (v479 == true);
                    bool v508;
                    if (v483)
                    {
                        const double v484 = static_cast<double>(v480);
                        const bool v485 = (v484 < v477);
                        bool v507;
                        if (v485)
                        {
                            const size_t v486 = (static_cast<size_t>(v480) + static_cast<size_t>(32));
                            const WideVector v487 = WideVector::Splat(static_cast<double>(v486));
                            const WideVector v488 = (v487 - v469);
                            const WideVector v489 = WideVector::IfLess(v488, WideVector::Splat(0.0), WideVector::Splat(0.0), v488);
                            const WideVector v490 = (v489 * v470);
                            const WideVector v491 = WideVector::IfLess(WideVector::Splat(1.0), v490, WideVector::Splat(1.0), v490);
                            const Vector v492 = v491.template Convert<Number>();
                            const Vector v493 = (v492 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            const Vector v494 = Math4096::Cos2pi(v493);
                            const Vector v495 = (v494 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            const Vector v496 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v495);
                            const Vector v497 = (v468 * v496);
                            const Vector v498 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v468);
                            const Vector v499 = (v498 * v492);
                            const Vector v500 = (v497 + v499);
                            const Vector v501 = (v467 * v500);
                            const Vector v502 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v500);
                            const Vector v503 = (v466 * v502);
                            const Vector v504 = (v501 + v503);
                            const Vector v505 = (v504 - v472);
                            const size_t v506 = 0;
                            state.m_processor.m_core.m_secondMorph.m_playback.m_frameStart = v472;
                            state.m_processor.m_core.m_secondMorph.m_playback.m_frameEnd = v504;
                            state.m_processor.m_core.m_secondMorph.m_playback.m_frameDelta = v505;
                            state.m_processor.m_core.m_secondMorph.m_playback.m_framePosition = v506;
                            state.m_processor.m_core.m_secondMorph.m_playback.m_frameStartSamples = v480;
                            state.m_processor.m_core.m_secondMorph.m_playback.m_sampleRate = v481;
                            v507 = false;
                        }
                        else
                        {
                            state.m_processor.m_core.m_secondMorph.m_playback.m_sampleRate = v481;
                            v507 = true;
                        }

                        v508 = v507;
                    }
                    else
                    {
                        state.m_processor.m_core.m_secondMorph.m_playback.m_sampleRate = v481;
                        v508 = true;
                    }

                    v509 = v508;
                }
                else
                {
                    state.m_processor.m_core.m_secondMorph.m_playback.m_sampleRate = v481;
                    v509 = true;
                }

                const bool v510 = (v509 == true);
                Vector v756;
                if (v510)
                {
                    const double v523 = state.m_processor.m_core.m_secondMorph.m_playback.m_sampleRate;
                    const bool v524 = state.m_processor.m_core.m_secondMorph.m_playback.m_hasRound;
                    const bool v536 = !v524;
                    GangedRandomLFORound::Input v537;
                    v537.m_parameters.m_waiting.m_muSeconds = 0x18000000000000p-50;
                    v537.m_parameters.m_waiting.m_sigmaSeconds = v12;
                    v537.m_parameters.m_waiting.m_internalSigmaHz = v13;
                    v537.m_parameters.m_moving.m_muSeconds = v14;
                    v537.m_parameters.m_moving.m_sigmaSeconds = v15;
                    v537.m_parameters.m_moving.m_internalSigmaHz = v16;
                    v537.m_parameters.m_targetInternalSigma = 0xcccccdp-27f;
                    v537.m_sampleRate = v523;
                    v537.m_count = input.m_signal.m_count;
                    v537.m_initial = v536;
                    GangedRandomLFORound::Process(state.m_processor.m_core.m_secondMorph.m_round, v537);
                    const double v560 = state.m_processor.m_core.m_secondMorph.m_round.m_roundSamples;
                    const size_t v561 = state.m_processor.m_core.m_secondMorph.m_round.m_initialFrameStart;
                    const size_t v562 = state.m_processor.m_core.m_secondMorph.m_round.m_initialPosition;
                    Vector v577{};
                    for (std::size_t v578 = 0; v578 < Size; ++v578)
                    {
                        const bool v579 = (v578 < 4);
                        float v581;
                        if (v579)
                        {
                            const float v580 = state.m_processor.m_core.m_secondMorph.m_round.m_source[v578];
                            v581 = v580;
                        }
                        else
                        {
                            v581 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v577[v578] = v581;
                    }

                    Vector v582{};
                    for (std::size_t v583 = 0; v583 < Size; ++v583)
                    {
                        const bool v584 = (v583 < 4);
                        float v586;
                        if (v584)
                        {
                            const float v585 = state.m_processor.m_core.m_secondMorph.m_round.m_target[v583];
                            v586 = v585;
                        }
                        else
                        {
                            v586 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v582[v583] = v586;
                    }

                    Vector v587{};
                    for (std::size_t v588 = 0; v588 < Size; ++v588)
                    {
                        const bool v589 = (v588 < 4);
                        float v591;
                        if (v589)
                        {
                            const float v590 = state.m_processor.m_core.m_secondMorph.m_round.m_shape[v588];
                            v591 = v590;
                        }
                        else
                        {
                            v591 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v587[v588] = v591;
                    }

                    WideVector v592{};
                    for (std::size_t v593 = 0; v593 < Size; ++v593)
                    {
                        const bool v594 = (v593 < 4);
                        double v596;
                        if (v594)
                        {
                            const double v595 = state.m_processor.m_core.m_secondMorph.m_round.m_waitingSamples[v593];
                            v596 = v595;
                        }
                        else
                        {
                            v596 = 0.0;
                        }

                        v592[v593] = v596;
                    }

                    WideVector v597{};
                    for (std::size_t v598 = 0; v598 < Size; ++v598)
                    {
                        const bool v599 = (v598 < 4);
                        double v601;
                        if (v599)
                        {
                            const double v600 = state.m_processor.m_core.m_secondMorph.m_round.m_movingIncrement[v598];
                            v601 = v600;
                        }
                        else
                        {
                            v601 = 0.0;
                        }

                        v597[v598] = v601;
                    }

                    const WideVector v602 = WideVector::Splat(static_cast<double>(v561));
                    const WideVector v603 = (v602 - v592);
                    const WideVector v604 = WideVector::IfLess(v603, WideVector::Splat(0.0), WideVector::Splat(0.0), v603);
                    const WideVector v605 = (v604 * v597);
                    const WideVector v606 = WideVector::IfLess(WideVector::Splat(1.0), v605, WideVector::Splat(1.0), v605);
                    const Vector v607 = v606.template Convert<Number>();
                    const Vector v608 = (v607 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v609 = Math4096::Cos2pi(v608);
                    const Vector v610 = (v609 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v611 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v610);
                    const Vector v612 = (v587 * v611);
                    const Vector v613 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v587);
                    const Vector v614 = (v613 * v607);
                    const Vector v615 = (v612 + v614);
                    const Vector v616 = (v582 * v615);
                    const Vector v617 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v615);
                    const Vector v618 = (v577 * v617);
                    const Vector v619 = (v616 + v618);
                    const size_t v620 = (static_cast<size_t>(v561) + static_cast<size_t>(32));
                    const WideVector v621 = WideVector::Splat(static_cast<double>(v620));
                    const WideVector v622 = (v621 - v592);
                    const WideVector v623 = WideVector::IfLess(v622, WideVector::Splat(0.0), WideVector::Splat(0.0), v622);
                    const WideVector v624 = (v623 * v597);
                    const WideVector v625 = WideVector::IfLess(WideVector::Splat(1.0), v624, WideVector::Splat(1.0), v624);
                    const Vector v626 = v625.template Convert<Number>();
                    const Vector v627 = (v626 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v628 = Math4096::Cos2pi(v627);
                    const Vector v629 = (v628 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v630 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v629);
                    const Vector v631 = (v587 * v630);
                    const Vector v632 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v587);
                    const Vector v633 = (v632 * v626);
                    const Vector v634 = (v631 + v633);
                    const Vector v635 = (v582 * v634);
                    const Vector v636 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v634);
                    const Vector v637 = (v577 * v636);
                    const Vector v638 = (v635 + v637);
                    Vector v639{};
                    for (std::size_t v640 = 0; v640 < Size; ++v640)
                    {
                        const bool v641 = (v640 < 4);
                        float v643;
                        if (v641)
                        {
                            const float v642 = state.m_processor.m_core.m_secondMorph.m_round.m_source[v640];
                            v643 = v642;
                        }
                        else
                        {
                            v643 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v639[v640] = v643;
                    }

                    Vector v644{};
                    for (std::size_t v645 = 0; v645 < Size; ++v645)
                    {
                        const bool v646 = (v645 < 4);
                        float v648;
                        if (v646)
                        {
                            const float v647 = state.m_processor.m_core.m_secondMorph.m_round.m_target[v645];
                            v648 = v647;
                        }
                        else
                        {
                            v648 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v644[v645] = v648;
                    }

                    Vector v649{};
                    for (std::size_t v650 = 0; v650 < Size; ++v650)
                    {
                        const bool v651 = (v650 < 4);
                        float v653;
                        if (v651)
                        {
                            const float v652 = state.m_processor.m_core.m_secondMorph.m_round.m_shape[v650];
                            v653 = v652;
                        }
                        else
                        {
                            v653 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v649[v650] = v653;
                    }

                    WideVector v654{};
                    for (std::size_t v655 = 0; v655 < Size; ++v655)
                    {
                        const bool v656 = (v655 < 4);
                        double v658;
                        if (v656)
                        {
                            const double v657 = state.m_processor.m_core.m_secondMorph.m_round.m_waitingSamples[v655];
                            v658 = v657;
                        }
                        else
                        {
                            v658 = 0.0;
                        }

                        v654[v655] = v658;
                    }

                    WideVector v659{};
                    for (std::size_t v660 = 0; v660 < Size; ++v660)
                    {
                        const bool v661 = (v660 < 4);
                        double v663;
                        if (v661)
                        {
                            const double v662 = state.m_processor.m_core.m_secondMorph.m_round.m_movingIncrement[v660];
                            v663 = v662;
                        }
                        else
                        {
                            v663 = 0.0;
                        }

                        v659[v660] = v663;
                    }

                    const Vector v664 = (v638 - v619);
                    const bool v665 = true;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_source = v639;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_target = v644;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_shape = v649;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_waitingSamples = v654;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_movingIncrement = v659;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_frameStart = v619;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_frameEnd = v638;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_frameDelta = v664;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_output = v619;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_framePosition = v562;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_frameStartSamples = v561;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_roundSamples = v560;
                    state.m_processor.m_core.m_secondMorph.m_playback.m_hasRound = v665;
                    const size_t v675 = state.m_processor.m_core.m_secondMorph.m_playback.m_framePosition;
                    const bool v680 = (v675 < 32);
                    if (v680)
                    {
                        const Vector v681 = Vector::Splat(static_cast<Number>(v675));
                        const Vector v682 = (v681 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                        const size_t v683 = (static_cast<size_t>(v675) + static_cast<size_t>(1));
                        const Vector v684 = (state.m_processor.m_core.m_secondMorph.m_playback.m_frameDelta * v682);
                        const Vector v685 = (state.m_processor.m_core.m_secondMorph.m_playback.m_frameStart + v684);
                        state.m_processor.m_core.m_secondMorph.m_playback.m_output = v685;
                        state.m_processor.m_core.m_secondMorph.m_playback.m_framePosition = v683;
                    }
                    else
                    {
                    }

                    const Vector v694 = state.m_processor.m_core.m_secondMorph.m_playback.m_output;
                    v756 = v694;
                }
                else
                {
                    const size_t v720 = state.m_processor.m_core.m_secondMorph.m_playback.m_framePosition;
                    const bool v725 = (v720 < 32);
                    if (v725)
                    {
                        const Vector v726 = Vector::Splat(static_cast<Number>(v720));
                        const Vector v727 = (v726 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                        const size_t v728 = (static_cast<size_t>(v720) + static_cast<size_t>(1));
                        const Vector v729 = (state.m_processor.m_core.m_secondMorph.m_playback.m_frameDelta * v727);
                        const Vector v730 = (state.m_processor.m_core.m_secondMorph.m_playback.m_frameStart + v729);
                        state.m_processor.m_core.m_secondMorph.m_playback.m_output = v730;
                        state.m_processor.m_core.m_secondMorph.m_playback.m_framePosition = v728;
                    }
                    else
                    {
                    }

                    const Vector v739 = state.m_processor.m_core.m_secondMorph.m_playback.m_output;
                    v756 = v739;
                }

                v757 = v756;
            }

            v758 = v757;
        }

        const Vector v759 = state.m_processor.m_spec.m_vFirst;
        const Vector v760 = state.m_processor.m_spec.m_vSecond;
        const Vector v761 = state.m_processor.m_spec.m_dFirst;
        const Vector v762 = state.m_processor.m_spec.m_dSecond;
        const Vector v763 = state.m_processor.m_spec.m_harmonicsFirst;
        const Vector v764 = state.m_processor.m_spec.m_harmonicsSecond;
        const Vector v765 = state.m_processor.m_spec.m_crossModFirst;
        const Vector v766 = state.m_processor.m_spec.m_crossModSecond;
        const Vector v767 = state.m_processor.m_spec.m_fade;
        const Vector v768 = state.m_processor.m_spec.m_bitCrushAmount;
        const Vector v769 = state.m_processor.m_spec.m_offsetFreqFactor;
        const Vector v770 = state.m_processor.m_spec.m_detune;
        const Vector v771 = state.m_processor.m_core.m_core.m_first.m_sample;
        const Vector v772 = state.m_processor.m_core.m_core.m_second.m_sample;
        const Vector v773 = (input.m_signal.m_baseFreq.m_value * v770);
        const Vector v774 = (input.m_signal.m_baseFreq.m_value * v769);
        const Vector v775 = (v774 / v770);
        const Vector v776 = (v773 * input.m_signal.m_scalePerFrequency);
        const Vector v777 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v776);
        const Vector v778 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v777, v777, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v779 = state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_dKnob;
        const Vector v781 = state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_vKnob;
        const bool v783 = (v761 != v779);
        const bool v784 = (v783 == true);
        [[maybe_unused]] Vector v799;
        if (v784)
        {
            const Vector v785 = (v761 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v786 = Math4096::Cos2pi(v785);
            const Vector v787 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v786);
            const Vector v788 = (v787 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_dKnob = v761;
            state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_d = v788;
            const bool v789 = (v759 != v781);
            const bool v790 = (v789 == true);
            if (v790)
            {
                const Vector v791 = (v759 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_vKnob = v759;
                state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_v = v791;
            }
            else
            {
            }

            v799 = v788;
        }
        else
        {
            const Vector v793 = state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_d;
            const bool v796 = (v759 != v781);
            const bool v797 = (v796 == true);
            if (v797)
            {
                const Vector v798 = (v759 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_vKnob = v759;
                state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_v = v798;
            }
            else
            {
            }

            v799 = v793;
        }

        const Vector v801 = state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_d;
        const Vector v803 = state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_v;
        const Vector v804 = state.m_processor.m_core.m_core.m_first.m_core.m_clock.m_phase;
        const Vector v805 = (v804 + v773);
        const Vector v806 = v805.Floor();
        const Vector v807 = (v805 - v806);
        const Vector v808 = Vector::IfLess(v805, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v809 = Vector::IfLess(v805, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v805, v807);
        state.m_processor.m_core.m_core.m_first.m_core.m_clock.m_phase = v809;
        const bool v810 = (v808 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v811 = (v810 == true);
        WideVector v819;
        if (v811)
        {
            const WideVector v812 = v808.template Convert<double>();
            const WideVector v813 = v807.template Convert<double>();
            const WideVector v814 = (-v813);
            const WideVector v815 = v773.template Convert<double>();
            const WideVector v816 = WideVector::IfLess(WideVector::Splat(0.0), v812, v814, WideVector::Splat(0.0));
            const WideVector v817 = WideVector::IfLess(WideVector::Splat(0.0), v812, v815, WideVector::Splat(1.0));
            const WideVector v818 = (v816 / v817);
            v819 = v818;
        }
        else
        {
            v819 = WideVector::Splat(0.0);
        }

        state.m_processor.m_core.m_core.m_first.m_core.m_top.m_crossed = v808;
        state.m_processor.m_core.m_core.m_first.m_core.m_top.m_offset = v819;
        state.m_processor.m_core.m_core.m_first.m_core.m_dutyScale = v778;
        const Vector v820 = state.m_processor.m_core.m_core.m_first.m_core.m_clock.m_phase;
        const Vector v821 = (v801 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v822 = (v821 * v778);
        const Vector v823 = (v822 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v824 = (v765 * v772);
        const Vector v825 = (v820 + v824);
        const Vector v826 = v825.Floor();
        const Vector v827 = (v825 - v826);
        const Vector v828 = (v803 / v823);
        const Vector v829 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v803);
        const Vector v830 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v823);
        const Vector v831 = (v829 / v830);
        const Vector v832 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v823);
        const Vector v833 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v823);
        const Vector v834 = Vector::IfLess(v832, v823, v833, v823);
        const Vector v835 = (v834 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v836 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v823);
        const Vector v837 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v823);
        const Vector v838 = Vector::IfLess(v836, v823, v837, v823);
        const Vector v839 = (v838 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v840 = (v823 - v839);
        const Vector v841 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v823);
        const Vector v842 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v823);
        const Vector v843 = Vector::IfLess(v841, v823, v842, v823);
        const Vector v844 = (v843 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v845 = (v823 + v844);
        const Vector v846 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v823);
        const Vector v847 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v823);
        const Vector v848 = Vector::IfLess(v846, v823, v847, v823);
        const Vector v849 = (v848 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v850 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v849);
        const Vector v851 = (v828 * v827);
        const Vector v852 = (v827 - v823);
        const Vector v853 = (v831 * v852);
        const Vector v854 = (v803 + v853);
        const Vector v855 = (v827 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v856 = Vector::IfLess(v845, v827, v855, v827);
        const Vector v857 = (v856 - v823);
        const Vector v858 = Vector::IfLess(v835, v856, v857, v856);
        const Vector v859 = Vector::IfLess(v835, v856, v828, v831);
        const Vector v860 = (v831 - v828);
        const Vector v861 = (-v860);
        const Vector v862 = Vector::IfLess(v835, v856, v860, v861);
        const Vector v863 = Vector::IfLess(v835, v856, v803, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v864 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v823);
        const Vector v865 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v823);
        const Vector v866 = Vector::IfLess(v864, v823, v865, v823);
        const Vector v867 = (v866 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v868 = (v858 + v867);
        const Vector v869 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v823);
        const Vector v870 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v823);
        const Vector v871 = Vector::IfLess(v869, v823, v870, v823);
        const Vector v872 = (v871 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v873 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v823);
        const Vector v874 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v823);
        const Vector v875 = Vector::IfLess(v873, v823, v874, v823);
        const Vector v876 = (v875 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v877 = (v872 + v876);
        const Vector v878 = (v868 / v877);
        const Vector v879 = (v878 * v878);
        const Vector v880 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v823);
        const Vector v881 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v823);
        const Vector v882 = Vector::IfLess(v880, v823, v881, v823);
        const Vector v883 = (v882 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v884 = (v878 * v883);
        const Vector v885 = (v879 * v884);
        const Vector v886 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v878);
        const Vector v887 = (v885 * v886);
        const Vector v888 = Vector::FusedMultiplyAdd(v859, v858, v863);
        const Vector v889 = Vector::FusedMultiplyAdd(v862, v887, v888);
        const Vector v890 = (v889 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v891 = Vector::IfLess(v845, v827, v890, v889);
        const Vector v892 = Vector::IfLess(v827, v850, v854, v891);
        const Vector v893 = Vector::IfLess(v845, v827, v892, v891);
        const Vector v894 = Vector::IfLess(v827, v840, v851, v893);
        const Vector v895 = Vector::IfLess(v835, v827, v894, v891);
        const Vector v896 = v895.Floor();
        const Vector v897 = (v895 - v896);
        const Vector v898 = Vector::IfLess(v897, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v897, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v899 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v773, v773, input.m_signal.m_maxFreq);
        const Vector v900 = (input.m_signal.m_maxFreq / v899);
        const Vector v901 = v900.Log2();
        const Vector v902 = (v763 * v901);
        const Vector v903 = v902.Exp2();
        const Vector v904 = (v903 * v773);
        const Vector v905 = (v898 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-13f : 0x10000000000000p-42)));
        const Vector v906 = v905.Floor();
        const Vector v907 = (v905 - v906);
        const MultiChannelNumber<std::uint32_t, Size> v908 = v906.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v909{};
        for (std::size_t v910 = 0; v910 < Size; ++v910)
        {
            const size_t v911 = (static_cast<size_t>(v908[v910]) % static_cast<size_t>(1024));
            v909[v910] = static_cast<std::uint32_t>(v911);
        }

        const Vector v912 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v773, v773, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v913 = (v904 / v912);
        const Vector v914 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v913, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v913);
        const Vector v915 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v773, v914, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)));
        const Vector v916 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v915, v915, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v917 = Vector::IfLess(v904, v773, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x804000p-14f : 0x10080000000000p-43)), v916);
        const MultiChannelNumber<std::uint32_t, Size> v918 = v917.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v919{};
        MultiChannelNumber<std::uint32_t, Size> v920{};
        MultiChannelNumber<std::uint32_t, Size> v921{};
        MultiChannelNumber<std::uint32_t, Size> v922{};
        MultiChannelNumber<std::uint32_t, Size> v923{};
        for (std::size_t v924 = 0; v924 < Size; ++v924)
        {
            const bool v925 = (v918[v924] < 513);
            size_t v947;
            size_t v948;
            size_t v949;
            size_t v950;
            size_t v951;
            if (v925)
            {
                const bool v926 = (input.m_signal.m_bands.m_value.m_lookup[v918[v924]] < 24);
                size_t v930;
                if (v926)
                {
                    const size_t v927 = (static_cast<size_t>(input.m_signal.m_bands.m_value.m_lookup[v918[v924]]) + static_cast<size_t>(1));
                    const bool v928 = (input.m_signal.m_bands.m_value.m_components[v927] <= v918[v924]);
                    size_t v929;
                    if (v928)
                    {
                        v929 = v927;
                    }
                    else
                    {
                        v929 = input.m_signal.m_bands.m_value.m_lookup[v918[v924]];
                    }

                    v930 = v929;
                }
                else
                {
                    v930 = input.m_signal.m_bands.m_value.m_lookup[v918[v924]];
                }

                const bool v931 = (v930 < 24);
                size_t v943;
                size_t v944;
                size_t v945;
                size_t v946;
                if (v931)
                {
                    const size_t v932 = (static_cast<size_t>(v930) + static_cast<size_t>(1));
                    const bool v933 = (input.m_signal.m_bands.m_value.m_components[v930] <= v918[v924]);
                    size_t v939;
                    size_t v940;
                    size_t v941;
                    size_t v942;
                    if (v933)
                    {
                        const bool v934 = (v918[v924] < input.m_signal.m_bands.m_value.m_components[v932]);
                        size_t v935;
                        size_t v936;
                        size_t v937;
                        size_t v938;
                        if (v934)
                        {
                            v935 = v932;
                            v936 = input.m_signal.m_bands.m_value.m_components[v930];
                            v937 = input.m_signal.m_bands.m_value.m_components[v932];
                            v938 = 1;
                        }
                        else
                        {
                            v935 = 25;
                            v936 = 0;
                            v937 = 1;
                            v938 = 0;
                        }

                        v939 = v935;
                        v940 = v936;
                        v941 = v937;
                        v942 = v938;
                    }
                    else
                    {
                        v939 = 25;
                        v940 = 0;
                        v941 = 1;
                        v942 = 0;
                    }

                    v943 = v939;
                    v944 = v940;
                    v945 = v941;
                    v946 = v942;
                }
                else
                {
                    v943 = 25;
                    v944 = 0;
                    v945 = 1;
                    v946 = 0;
                }

                v947 = v930;
                v948 = v943;
                v949 = v944;
                v950 = v945;
                v951 = v946;
            }
            else
            {
                v947 = 25;
                v948 = 25;
                v949 = 0;
                v950 = 1;
                v951 = 0;
            }

            v919[v924] = static_cast<std::uint32_t>(v947);
            v920[v924] = static_cast<std::uint32_t>(v948);
            v921[v924] = static_cast<std::uint32_t>(v949);
            v922[v924] = static_cast<std::uint32_t>(v950);
            v923[v924] = static_cast<std::uint32_t>(v951);
        }

        const Vector v952 = v921.template Convert<Number>();
        const Vector v953 = v922.template Convert<Number>();
        const Vector v954 = (v916 - v952);
        const Vector v955 = (v953 - v952);
        const Vector v956 = (v954 / v955);
        const Vector v957 = v923.template Convert<Number>();
        const Vector v958 = (v956 * v957);
        const auto* v959 = state.m_processor.m_core.m_core.m_first.m_core.m_banks.m_left.m_bank ? state.m_processor.m_core.m_core.m_first.m_core.m_banks.m_left.m_bank : &x_silenceAdaptiveWaveTableBank<Number, Size>;
        const auto* v960 = state.m_processor.m_core.m_core.m_first.m_core.m_banks.m_right.m_bank ? state.m_processor.m_core.m_core.m_first.m_core.m_banks.m_right.m_bank : &x_silenceAdaptiveWaveTableBank<Number, Size>;
        Vector v961{};
        Vector v962{};
        Vector v963{};
        Vector v964{};
        for (std::size_t v965 = 0; v965 < Size; ++v965)
        {
            const size_t v966 = (static_cast<size_t>(v909[v965]) + static_cast<size_t>(1));
            const size_t v967 = (static_cast<size_t>(v966) % static_cast<size_t>(1024));
            const Number v968 = (*v959).m_levels[v919[v965]].m_table[v909[v965]][v965];
            const Number v969 = (*v959).m_levels[v919[v965]].m_table[v967][v965];
            const Number v970 = (*v959).m_levels[v920[v965]].m_table[v909[v965]][v965];
            const Number v971 = (*v959).m_levels[v920[v965]].m_table[v967][v965];
            v961[v965] = v968;
            v962[v965] = v969;
            v963[v965] = v970;
            v964[v965] = v971;
        }

        const Vector v972 = (v962 - v961);
        const Vector v973 = Vector::FusedMultiplyAdd(v907, v972, v961);
        const Vector v974 = (v964 - v963);
        const Vector v975 = Vector::FusedMultiplyAdd(v907, v974, v963);
        const Vector v976 = (v975 - v973);
        const Vector v977 = Vector::FusedMultiplyAdd(v958, v976, v973);
        Vector v978{};
        Vector v979{};
        Vector v980{};
        Vector v981{};
        for (std::size_t v982 = 0; v982 < Size; ++v982)
        {
            const size_t v983 = (static_cast<size_t>(v909[v982]) + static_cast<size_t>(1));
            const size_t v984 = (static_cast<size_t>(v983) % static_cast<size_t>(1024));
            const Number v985 = (*v960).m_levels[v919[v982]].m_table[v909[v982]][v982];
            const Number v986 = (*v960).m_levels[v919[v982]].m_table[v984][v982];
            const Number v987 = (*v960).m_levels[v920[v982]].m_table[v909[v982]][v982];
            const Number v988 = (*v960).m_levels[v920[v982]].m_table[v984][v982];
            v978[v982] = v985;
            v979[v982] = v986;
            v980[v982] = v987;
            v981[v982] = v988;
        }

        const Vector v989 = (v979 - v978);
        const Vector v990 = Vector::FusedMultiplyAdd(v907, v989, v978);
        const Vector v991 = (v981 - v980);
        const Vector v992 = Vector::FusedMultiplyAdd(v907, v991, v980);
        const Vector v993 = (v992 - v990);
        const Vector v994 = Vector::FusedMultiplyAdd(v958, v993, v990);
        const Vector v995 = (v994 - v977);
        const Vector v996 = Vector::FusedMultiplyAdd(v387, v995, v977);
        const Vector v997 = (-v996);
        const Vector v998 = (v765 * v772);
        state.m_processor.m_core.m_core.m_first.m_sample = v997;
        state.m_processor.m_core.m_core.m_first.m_frequency = v773;
        state.m_processor.m_core.m_core.m_first.m_phaseMod = v998;
        const Vector v999 = (v775 * input.m_signal.m_scalePerFrequency);
        const Vector v1000 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v999);
        const Vector v1001 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1000, v1000, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v1002 = state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_dKnob;
        const Vector v1004 = state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_vKnob;
        const bool v1006 = (v762 != v1002);
        const bool v1007 = (v1006 == true);
        [[maybe_unused]] Vector v1022;
        if (v1007)
        {
            const Vector v1008 = (v762 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1009 = Math4096::Cos2pi(v1008);
            const Vector v1010 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1009);
            const Vector v1011 = (v1010 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_dKnob = v762;
            state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_d = v1011;
            const bool v1012 = (v760 != v1004);
            const bool v1013 = (v1012 == true);
            if (v1013)
            {
                const Vector v1014 = (v760 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_vKnob = v760;
                state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_v = v1014;
            }
            else
            {
            }

            v1022 = v1011;
        }
        else
        {
            const Vector v1016 = state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_d;
            const bool v1019 = (v760 != v1004);
            const bool v1020 = (v1019 == true);
            if (v1020)
            {
                const Vector v1021 = (v760 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_vKnob = v760;
                state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_v = v1021;
            }
            else
            {
            }

            v1022 = v1016;
        }

        const Vector v1024 = state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_d;
        const Vector v1026 = state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_v;
        const Vector v1027 = state.m_processor.m_core.m_core.m_second.m_core.m_clock.m_phase;
        const Vector v1028 = (v1027 + v775);
        const Vector v1029 = v1028.Floor();
        const Vector v1030 = (v1028 - v1029);
        const Vector v1031 = Vector::IfLess(v1028, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1032 = Vector::IfLess(v1028, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1028, v1030);
        state.m_processor.m_core.m_core.m_second.m_core.m_clock.m_phase = v1032;
        const bool v1033 = (v1031 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v1034 = (v1033 == true);
        WideVector v1042;
        if (v1034)
        {
            const WideVector v1035 = v1031.template Convert<double>();
            const WideVector v1036 = v1030.template Convert<double>();
            const WideVector v1037 = (-v1036);
            const WideVector v1038 = v775.template Convert<double>();
            const WideVector v1039 = WideVector::IfLess(WideVector::Splat(0.0), v1035, v1037, WideVector::Splat(0.0));
            const WideVector v1040 = WideVector::IfLess(WideVector::Splat(0.0), v1035, v1038, WideVector::Splat(1.0));
            const WideVector v1041 = (v1039 / v1040);
            v1042 = v1041;
        }
        else
        {
            v1042 = WideVector::Splat(0.0);
        }

        state.m_processor.m_core.m_core.m_second.m_core.m_top.m_crossed = v1031;
        state.m_processor.m_core.m_core.m_second.m_core.m_top.m_offset = v1042;
        state.m_processor.m_core.m_core.m_second.m_core.m_dutyScale = v1001;
        const Vector v1043 = state.m_processor.m_core.m_core.m_second.m_core.m_clock.m_phase;
        const Vector v1044 = (v1024 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1045 = (v1044 * v1001);
        const Vector v1046 = (v1045 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1047 = (v771 * v766);
        const Vector v1048 = (v1043 + v1047);
        const Vector v1049 = v1048.Floor();
        const Vector v1050 = (v1048 - v1049);
        const Vector v1051 = (v1026 / v1046);
        const Vector v1052 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1026);
        const Vector v1053 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1046);
        const Vector v1054 = (v1052 / v1053);
        const Vector v1055 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1046);
        const Vector v1056 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1046);
        const Vector v1057 = Vector::IfLess(v1055, v1046, v1056, v1046);
        const Vector v1058 = (v1057 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1059 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1046);
        const Vector v1060 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1046);
        const Vector v1061 = Vector::IfLess(v1059, v1046, v1060, v1046);
        const Vector v1062 = (v1061 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1063 = (v1046 - v1062);
        const Vector v1064 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1046);
        const Vector v1065 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1046);
        const Vector v1066 = Vector::IfLess(v1064, v1046, v1065, v1046);
        const Vector v1067 = (v1066 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1068 = (v1046 + v1067);
        const Vector v1069 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1046);
        const Vector v1070 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1046);
        const Vector v1071 = Vector::IfLess(v1069, v1046, v1070, v1046);
        const Vector v1072 = (v1071 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1073 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1072);
        const Vector v1074 = (v1051 * v1050);
        const Vector v1075 = (v1050 - v1046);
        const Vector v1076 = (v1054 * v1075);
        const Vector v1077 = (v1026 + v1076);
        const Vector v1078 = (v1050 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1079 = Vector::IfLess(v1068, v1050, v1078, v1050);
        const Vector v1080 = (v1079 - v1046);
        const Vector v1081 = Vector::IfLess(v1058, v1079, v1080, v1079);
        const Vector v1082 = Vector::IfLess(v1058, v1079, v1051, v1054);
        const Vector v1083 = (v1054 - v1051);
        const Vector v1084 = (-v1083);
        const Vector v1085 = Vector::IfLess(v1058, v1079, v1083, v1084);
        const Vector v1086 = Vector::IfLess(v1058, v1079, v1026, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v1087 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1046);
        const Vector v1088 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1046);
        const Vector v1089 = Vector::IfLess(v1087, v1046, v1088, v1046);
        const Vector v1090 = (v1089 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1091 = (v1081 + v1090);
        const Vector v1092 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1046);
        const Vector v1093 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1046);
        const Vector v1094 = Vector::IfLess(v1092, v1046, v1093, v1046);
        const Vector v1095 = (v1094 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1096 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1046);
        const Vector v1097 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1046);
        const Vector v1098 = Vector::IfLess(v1096, v1046, v1097, v1046);
        const Vector v1099 = (v1098 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1100 = (v1095 + v1099);
        const Vector v1101 = (v1091 / v1100);
        const Vector v1102 = (v1101 * v1101);
        const Vector v1103 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1046);
        const Vector v1104 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1046);
        const Vector v1105 = Vector::IfLess(v1103, v1046, v1104, v1046);
        const Vector v1106 = (v1105 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1107 = (v1101 * v1106);
        const Vector v1108 = (v1102 * v1107);
        const Vector v1109 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v1101);
        const Vector v1110 = (v1108 * v1109);
        const Vector v1111 = Vector::FusedMultiplyAdd(v1082, v1081, v1086);
        const Vector v1112 = Vector::FusedMultiplyAdd(v1085, v1110, v1111);
        const Vector v1113 = (v1112 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1114 = Vector::IfLess(v1068, v1050, v1113, v1112);
        const Vector v1115 = Vector::IfLess(v1050, v1073, v1077, v1114);
        const Vector v1116 = Vector::IfLess(v1068, v1050, v1115, v1114);
        const Vector v1117 = Vector::IfLess(v1050, v1063, v1074, v1116);
        const Vector v1118 = Vector::IfLess(v1058, v1050, v1117, v1114);
        const Vector v1119 = v1118.Floor();
        const Vector v1120 = (v1118 - v1119);
        const Vector v1121 = Vector::IfLess(v1120, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1120, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v1122 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v775, v775, input.m_signal.m_maxFreq);
        const Vector v1123 = (input.m_signal.m_maxFreq / v1122);
        const Vector v1124 = v1123.Log2();
        const Vector v1125 = (v764 * v1124);
        const Vector v1126 = v1125.Exp2();
        const Vector v1127 = (v1126 * v775);
        const Vector v1128 = (v1121 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-13f : 0x10000000000000p-42)));
        const Vector v1129 = v1128.Floor();
        const Vector v1130 = (v1128 - v1129);
        const MultiChannelNumber<std::uint32_t, Size> v1131 = v1129.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v1132{};
        for (std::size_t v1133 = 0; v1133 < Size; ++v1133)
        {
            const size_t v1134 = (static_cast<size_t>(v1131[v1133]) % static_cast<size_t>(1024));
            v1132[v1133] = static_cast<std::uint32_t>(v1134);
        }

        const Vector v1135 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v775, v775, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1136 = (v1127 / v1135);
        const Vector v1137 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v1136, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v1136);
        const Vector v1138 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v775, v1137, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)));
        const Vector v1139 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1138, v1138, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v1140 = Vector::IfLess(v1127, v775, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x804000p-14f : 0x10080000000000p-43)), v1139);
        const MultiChannelNumber<std::uint32_t, Size> v1141 = v1140.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v1142{};
        MultiChannelNumber<std::uint32_t, Size> v1143{};
        MultiChannelNumber<std::uint32_t, Size> v1144{};
        MultiChannelNumber<std::uint32_t, Size> v1145{};
        MultiChannelNumber<std::uint32_t, Size> v1146{};
        for (std::size_t v1147 = 0; v1147 < Size; ++v1147)
        {
            const bool v1148 = (v1141[v1147] < 513);
            size_t v1170;
            size_t v1171;
            size_t v1172;
            size_t v1173;
            size_t v1174;
            if (v1148)
            {
                const bool v1149 = (input.m_signal.m_bands.m_value.m_lookup[v1141[v1147]] < 24);
                size_t v1153;
                if (v1149)
                {
                    const size_t v1150 = (static_cast<size_t>(input.m_signal.m_bands.m_value.m_lookup[v1141[v1147]]) + static_cast<size_t>(1));
                    const bool v1151 = (input.m_signal.m_bands.m_value.m_components[v1150] <= v1141[v1147]);
                    size_t v1152;
                    if (v1151)
                    {
                        v1152 = v1150;
                    }
                    else
                    {
                        v1152 = input.m_signal.m_bands.m_value.m_lookup[v1141[v1147]];
                    }

                    v1153 = v1152;
                }
                else
                {
                    v1153 = input.m_signal.m_bands.m_value.m_lookup[v1141[v1147]];
                }

                const bool v1154 = (v1153 < 24);
                size_t v1166;
                size_t v1167;
                size_t v1168;
                size_t v1169;
                if (v1154)
                {
                    const size_t v1155 = (static_cast<size_t>(v1153) + static_cast<size_t>(1));
                    const bool v1156 = (input.m_signal.m_bands.m_value.m_components[v1153] <= v1141[v1147]);
                    size_t v1162;
                    size_t v1163;
                    size_t v1164;
                    size_t v1165;
                    if (v1156)
                    {
                        const bool v1157 = (v1141[v1147] < input.m_signal.m_bands.m_value.m_components[v1155]);
                        size_t v1158;
                        size_t v1159;
                        size_t v1160;
                        size_t v1161;
                        if (v1157)
                        {
                            v1158 = v1155;
                            v1159 = input.m_signal.m_bands.m_value.m_components[v1153];
                            v1160 = input.m_signal.m_bands.m_value.m_components[v1155];
                            v1161 = 1;
                        }
                        else
                        {
                            v1158 = 25;
                            v1159 = 0;
                            v1160 = 1;
                            v1161 = 0;
                        }

                        v1162 = v1158;
                        v1163 = v1159;
                        v1164 = v1160;
                        v1165 = v1161;
                    }
                    else
                    {
                        v1162 = 25;
                        v1163 = 0;
                        v1164 = 1;
                        v1165 = 0;
                    }

                    v1166 = v1162;
                    v1167 = v1163;
                    v1168 = v1164;
                    v1169 = v1165;
                }
                else
                {
                    v1166 = 25;
                    v1167 = 0;
                    v1168 = 1;
                    v1169 = 0;
                }

                v1170 = v1153;
                v1171 = v1166;
                v1172 = v1167;
                v1173 = v1168;
                v1174 = v1169;
            }
            else
            {
                v1170 = 25;
                v1171 = 25;
                v1172 = 0;
                v1173 = 1;
                v1174 = 0;
            }

            v1142[v1147] = static_cast<std::uint32_t>(v1170);
            v1143[v1147] = static_cast<std::uint32_t>(v1171);
            v1144[v1147] = static_cast<std::uint32_t>(v1172);
            v1145[v1147] = static_cast<std::uint32_t>(v1173);
            v1146[v1147] = static_cast<std::uint32_t>(v1174);
        }

        const Vector v1175 = v1144.template Convert<Number>();
        const Vector v1176 = v1145.template Convert<Number>();
        const Vector v1177 = (v1139 - v1175);
        const Vector v1178 = (v1176 - v1175);
        const Vector v1179 = (v1177 / v1178);
        const Vector v1180 = v1146.template Convert<Number>();
        const Vector v1181 = (v1179 * v1180);
        const auto* v1182 = state.m_processor.m_core.m_core.m_second.m_core.m_banks.m_left.m_bank ? state.m_processor.m_core.m_core.m_second.m_core.m_banks.m_left.m_bank : &x_silenceAdaptiveWaveTableBank<Number, Size>;
        const auto* v1183 = state.m_processor.m_core.m_core.m_second.m_core.m_banks.m_right.m_bank ? state.m_processor.m_core.m_core.m_second.m_core.m_banks.m_right.m_bank : &x_silenceAdaptiveWaveTableBank<Number, Size>;
        Vector v1184{};
        Vector v1185{};
        Vector v1186{};
        Vector v1187{};
        for (std::size_t v1188 = 0; v1188 < Size; ++v1188)
        {
            const size_t v1189 = (static_cast<size_t>(v1132[v1188]) + static_cast<size_t>(1));
            const size_t v1190 = (static_cast<size_t>(v1189) % static_cast<size_t>(1024));
            const Number v1191 = (*v1182).m_levels[v1142[v1188]].m_table[v1132[v1188]][v1188];
            const Number v1192 = (*v1182).m_levels[v1142[v1188]].m_table[v1190][v1188];
            const Number v1193 = (*v1182).m_levels[v1143[v1188]].m_table[v1132[v1188]][v1188];
            const Number v1194 = (*v1182).m_levels[v1143[v1188]].m_table[v1190][v1188];
            v1184[v1188] = v1191;
            v1185[v1188] = v1192;
            v1186[v1188] = v1193;
            v1187[v1188] = v1194;
        }

        const Vector v1195 = (v1185 - v1184);
        const Vector v1196 = Vector::FusedMultiplyAdd(v1130, v1195, v1184);
        const Vector v1197 = (v1187 - v1186);
        const Vector v1198 = Vector::FusedMultiplyAdd(v1130, v1197, v1186);
        const Vector v1199 = (v1198 - v1196);
        const Vector v1200 = Vector::FusedMultiplyAdd(v1181, v1199, v1196);
        Vector v1201{};
        Vector v1202{};
        Vector v1203{};
        Vector v1204{};
        for (std::size_t v1205 = 0; v1205 < Size; ++v1205)
        {
            const size_t v1206 = (static_cast<size_t>(v1132[v1205]) + static_cast<size_t>(1));
            const size_t v1207 = (static_cast<size_t>(v1206) % static_cast<size_t>(1024));
            const Number v1208 = (*v1183).m_levels[v1142[v1205]].m_table[v1132[v1205]][v1205];
            const Number v1209 = (*v1183).m_levels[v1142[v1205]].m_table[v1207][v1205];
            const Number v1210 = (*v1183).m_levels[v1143[v1205]].m_table[v1132[v1205]][v1205];
            const Number v1211 = (*v1183).m_levels[v1143[v1205]].m_table[v1207][v1205];
            v1201[v1205] = v1208;
            v1202[v1205] = v1209;
            v1203[v1205] = v1210;
            v1204[v1205] = v1211;
        }

        const Vector v1212 = (v1202 - v1201);
        const Vector v1213 = Vector::FusedMultiplyAdd(v1130, v1212, v1201);
        const Vector v1214 = (v1204 - v1203);
        const Vector v1215 = Vector::FusedMultiplyAdd(v1130, v1214, v1203);
        const Vector v1216 = (v1215 - v1213);
        const Vector v1217 = Vector::FusedMultiplyAdd(v1181, v1216, v1213);
        const Vector v1218 = (v1217 - v1200);
        const Vector v1219 = Vector::FusedMultiplyAdd(v758, v1218, v1200);
        const Vector v1220 = (-v1219);
        const Vector v1221 = (v771 * v766);
        state.m_processor.m_core.m_core.m_second.m_sample = v1220;
        state.m_processor.m_core.m_core.m_second.m_frequency = v775;
        state.m_processor.m_core.m_core.m_second.m_phaseMod = v1221;
        const Vector v1222 = (v767 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1223 = Math4096::Cos2pi(v1222);
        const Vector v1224 = (v997 * v1223);
        const Vector v1225 = (v1222 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-24f : 0x18000000000000p-53)));
        const Vector v1226 = Math4096::Cos2pi(v1225);
        const Vector v1227 = (v1220 * v1226);
        const Vector v1228 = (v1224 + v1227);
        const Vector v1229 = state.m_processor.m_core.m_core.m_reducer.m_amount;
        const bool v1231 = (v768 != v1229);
        const bool v1232 = (v1231 == true);
        if (v1232)
        {
            const Vector v1233 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v768);
            const Vector v1234 = (v1233 * v1233);
            const Vector v1235 = (v1234 * v1233);
            const Vector v1236 = v1233.Sqrt();
            const Vector v1237 = (v1235 * v1236);
            const Vector v1238 = (v1237 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x880000p-19f : 0x11000000000000p-48)));
            const Vector v1239 = (v1238 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1240 = (-v1239);
            const Vector v1241 = v1240.Exp2();
            state.m_processor.m_core.m_core.m_reducer.m_amount = v768;
            state.m_processor.m_core.m_core.m_reducer.m_steps = v1241;
        }
        else
        {
        }

        const Vector v1242 = state.m_processor.m_core.m_core.m_reducer.m_amount;
        const Vector v1243 = state.m_processor.m_core.m_core.m_reducer.m_steps;
        const Vector v1244 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1242, v1243, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1245 = (v1228 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1246 = (v1245 / v1244);
        const Vector v1247 = v1246.Abs();
        const Vector v1248 = v1247.Floor();
        const Vector v1249 = (v1247 - v1248);
        const Vector v1250 = (v1248 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1251 = Vector::IfLess(v1249, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v1248, v1250);
        const Vector v1252 = (v1228 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1253 = (v1252 / v1244);
        const Vector v1254 = (-v1251);
        const Vector v1255 = Vector::IfLess(v1253, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1254, v1251);
        const Vector v1256 = (v1255 * v1244);
        const Vector v1257 = (v1256 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1258 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1242, v1257, v1228);
        const Vector v1259 = (v997 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1260 = (v1259 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1261 = (v1220 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1262 = (v1261 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        Output output;
        output.m_sample = v1258;
        output.m_firstModulation = v1260;
        output.m_secondModulation = v1262;
        return output;
    }

};
