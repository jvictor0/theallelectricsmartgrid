#pragma once

// Generated from DSP.DualWaveShapingVCO.process. Do not edit.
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

#include "GangedRandomLFORound.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct DualWaveShapingVCOStep
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        struct
        {
            struct
            {
                Vector m_dKnob;
                Vector m_vKnob;
            } m_knobs;

            Vector m_harmonics;
            Vector m_crossModIndex;
        } m_first;

        struct
        {
            struct
            {
                Vector m_dKnob;
                Vector m_vKnob;
            } m_knobs;

            Vector m_harmonics;
            Vector m_crossModIndex;
        } m_second;

        Vector m_baseFreq;
        Vector m_offsetFreqFactor;
        Vector m_detune;
        Vector m_fade;
        Vector m_bitCrushAmount;
        Vector m_maxFreq;
        Vector m_scalePerFrequency;
        struct
        {
            std::array<size_t, 25> m_components;
            std::array<size_t, 513> m_lookup;
        } m_bands;

        double m_period;
        size_t m_count;
    };

    struct Output
    {
        Vector m_sample;
        Vector m_firstModulation;
        Vector m_secondModulation;
    };

    template<typename State, typename InputView>
    static Output Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const double v0 = (0x13333333333333p-54 * 0x18000000000000p-50);
        const double v1 = (0x1999999999999ap-55 / 0x18000000000000p-50);
        const double v2 = (0x18000000000000p-50 / 0x10000000000000p-51);
        const double v3 = (0x13333333333333p-55 * 0x18000000000000p-50);
        const double v4 = (0x1999999999999ap-54 / 0x18000000000000p-50);
        const bool v5 = std::isfinite(input.m_period);
        const bool v6 = !v5;
        bool v9;
        if (v6)
        {
            v9 = true;
        }
        else
        {
            const bool v7 = (input.m_period <= 0.0);
            bool v8;
            if (v7)
            {
                v8 = true;
            }
            else
            {
                v8 = false;
            }

            v9 = v8;
        }

        const bool v10 = (v9 == true);
        Vector v375;
        if (v10)
        {
            const Vector v19 = state.m_firstMorph.m_playback.m_output;
            v375 = v19;
        }
        else
        {
            const size_t v45 = state.m_firstMorph.m_playback.m_framePosition;
            const bool v50 = (v45 < 32);
            bool v56;
            if (v50)
            {
                const Vector v51 = Vector::Splat(static_cast<Number>(v45));
                const Vector v52 = (v51 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                const size_t v53 = (static_cast<size_t>(v45) + static_cast<size_t>(1));
                const Vector v54 = (state.m_firstMorph.m_playback.m_frameDelta * v52);
                const Vector v55 = (state.m_firstMorph.m_playback.m_frameStart + v54);
                state.m_firstMorph.m_playback.m_output = v55;
                state.m_firstMorph.m_playback.m_framePosition = v53;
                v56 = true;
            }
            else
            {
                v56 = false;
            }

            const bool v57 = (v56 == true);
            Vector v374;
            if (v57)
            {
                const Vector v66 = state.m_firstMorph.m_playback.m_output;
                v374 = v66;
            }
            else
            {
                const Vector v83 = state.m_firstMorph.m_playback.m_source;
                const Vector v84 = state.m_firstMorph.m_playback.m_target;
                const Vector v85 = state.m_firstMorph.m_playback.m_shape;
                const WideVector v86 = state.m_firstMorph.m_playback.m_waitingSamples;
                const WideVector v87 = state.m_firstMorph.m_playback.m_movingIncrement;
                const Vector v89 = state.m_firstMorph.m_playback.m_frameEnd;
                const size_t v93 = state.m_firstMorph.m_playback.m_frameStartSamples;
                const double v94 = state.m_firstMorph.m_playback.m_roundSamples;
                const bool v96 = state.m_firstMorph.m_playback.m_hasRound;
                const size_t v97 = (static_cast<size_t>(v93) + static_cast<size_t>(32));
                const double v98 = (1.0 / input.m_period);
                const bool v99 = (v97 < 9007199254740961);
                bool v126;
                if (v99)
                {
                    const bool v100 = (v96 == true);
                    bool v125;
                    if (v100)
                    {
                        const double v101 = static_cast<double>(v97);
                        const bool v102 = (v101 < v94);
                        bool v124;
                        if (v102)
                        {
                            const size_t v103 = (static_cast<size_t>(v97) + static_cast<size_t>(32));
                            const WideVector v104 = WideVector::Splat(static_cast<double>(v103));
                            const WideVector v105 = (v104 - v86);
                            const WideVector v106 = WideVector::IfLess(v105, WideVector::Splat(0.0), WideVector::Splat(0.0), v105);
                            const WideVector v107 = (v106 * v87);
                            const WideVector v108 = WideVector::IfLess(WideVector::Splat(1.0), v107, WideVector::Splat(1.0), v107);
                            const Vector v109 = v108.template Convert<Number>();
                            const Vector v110 = (v109 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            const Vector v111 = Math4096::Cos2pi(v110);
                            const Vector v112 = (v111 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            const Vector v113 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v112);
                            const Vector v114 = (v85 * v113);
                            const Vector v115 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v85);
                            const Vector v116 = (v115 * v109);
                            const Vector v117 = (v114 + v116);
                            const Vector v118 = (v84 * v117);
                            const Vector v119 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v117);
                            const Vector v120 = (v83 * v119);
                            const Vector v121 = (v118 + v120);
                            const Vector v122 = (v121 - v89);
                            const size_t v123 = 0;
                            state.m_firstMorph.m_playback.m_frameStart = v89;
                            state.m_firstMorph.m_playback.m_frameEnd = v121;
                            state.m_firstMorph.m_playback.m_frameDelta = v122;
                            state.m_firstMorph.m_playback.m_framePosition = v123;
                            state.m_firstMorph.m_playback.m_frameStartSamples = v97;
                            state.m_firstMorph.m_playback.m_sampleRate = v98;
                            v124 = false;
                        }
                        else
                        {
                            state.m_firstMorph.m_playback.m_sampleRate = v98;
                            v124 = true;
                        }

                        v125 = v124;
                    }
                    else
                    {
                        state.m_firstMorph.m_playback.m_sampleRate = v98;
                        v125 = true;
                    }

                    v126 = v125;
                }
                else
                {
                    state.m_firstMorph.m_playback.m_sampleRate = v98;
                    v126 = true;
                }

                const bool v127 = (v126 == true);
                Vector v373;
                if (v127)
                {
                    const double v140 = state.m_firstMorph.m_playback.m_sampleRate;
                    const bool v141 = state.m_firstMorph.m_playback.m_hasRound;
                    const bool v153 = !v141;
                    GangedRandomLFORound::Input v154;
                    v154.m_parameters.m_waiting.m_muSeconds = 0x18000000000000p-50;
                    v154.m_parameters.m_waiting.m_sigmaSeconds = v0;
                    v154.m_parameters.m_waiting.m_internalSigmaHz = v1;
                    v154.m_parameters.m_moving.m_muSeconds = v2;
                    v154.m_parameters.m_moving.m_sigmaSeconds = v3;
                    v154.m_parameters.m_moving.m_internalSigmaHz = v4;
                    v154.m_parameters.m_targetInternalSigma = 0xcccccdp-27f;
                    v154.m_sampleRate = v140;
                    v154.m_count = input.m_count;
                    v154.m_initial = v153;
                    GangedRandomLFORound::Process(state.m_firstMorph.m_round, v154);
                    const double v177 = state.m_firstMorph.m_round.m_roundSamples;
                    const size_t v178 = state.m_firstMorph.m_round.m_initialFrameStart;
                    const size_t v179 = state.m_firstMorph.m_round.m_initialPosition;
                    Vector v194{};
                    for (std::size_t v195 = 0; v195 < Size; ++v195)
                    {
                        const bool v196 = (v195 < 4);
                        float v198;
                        if (v196)
                        {
                            const float v197 = state.m_firstMorph.m_round.m_source[v195];
                            v198 = v197;
                        }
                        else
                        {
                            v198 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v194[v195] = v198;
                    }

                    Vector v199{};
                    for (std::size_t v200 = 0; v200 < Size; ++v200)
                    {
                        const bool v201 = (v200 < 4);
                        float v203;
                        if (v201)
                        {
                            const float v202 = state.m_firstMorph.m_round.m_target[v200];
                            v203 = v202;
                        }
                        else
                        {
                            v203 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v199[v200] = v203;
                    }

                    Vector v204{};
                    for (std::size_t v205 = 0; v205 < Size; ++v205)
                    {
                        const bool v206 = (v205 < 4);
                        float v208;
                        if (v206)
                        {
                            const float v207 = state.m_firstMorph.m_round.m_shape[v205];
                            v208 = v207;
                        }
                        else
                        {
                            v208 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v204[v205] = v208;
                    }

                    WideVector v209{};
                    for (std::size_t v210 = 0; v210 < Size; ++v210)
                    {
                        const bool v211 = (v210 < 4);
                        double v213;
                        if (v211)
                        {
                            const double v212 = state.m_firstMorph.m_round.m_waitingSamples[v210];
                            v213 = v212;
                        }
                        else
                        {
                            v213 = 0.0;
                        }

                        v209[v210] = v213;
                    }

                    WideVector v214{};
                    for (std::size_t v215 = 0; v215 < Size; ++v215)
                    {
                        const bool v216 = (v215 < 4);
                        double v218;
                        if (v216)
                        {
                            const double v217 = state.m_firstMorph.m_round.m_movingIncrement[v215];
                            v218 = v217;
                        }
                        else
                        {
                            v218 = 0.0;
                        }

                        v214[v215] = v218;
                    }

                    const WideVector v219 = WideVector::Splat(static_cast<double>(v178));
                    const WideVector v220 = (v219 - v209);
                    const WideVector v221 = WideVector::IfLess(v220, WideVector::Splat(0.0), WideVector::Splat(0.0), v220);
                    const WideVector v222 = (v221 * v214);
                    const WideVector v223 = WideVector::IfLess(WideVector::Splat(1.0), v222, WideVector::Splat(1.0), v222);
                    const Vector v224 = v223.template Convert<Number>();
                    const Vector v225 = (v224 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v226 = Math4096::Cos2pi(v225);
                    const Vector v227 = (v226 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v228 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v227);
                    const Vector v229 = (v204 * v228);
                    const Vector v230 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v204);
                    const Vector v231 = (v230 * v224);
                    const Vector v232 = (v229 + v231);
                    const Vector v233 = (v199 * v232);
                    const Vector v234 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v232);
                    const Vector v235 = (v194 * v234);
                    const Vector v236 = (v233 + v235);
                    const size_t v237 = (static_cast<size_t>(v178) + static_cast<size_t>(32));
                    const WideVector v238 = WideVector::Splat(static_cast<double>(v237));
                    const WideVector v239 = (v238 - v209);
                    const WideVector v240 = WideVector::IfLess(v239, WideVector::Splat(0.0), WideVector::Splat(0.0), v239);
                    const WideVector v241 = (v240 * v214);
                    const WideVector v242 = WideVector::IfLess(WideVector::Splat(1.0), v241, WideVector::Splat(1.0), v241);
                    const Vector v243 = v242.template Convert<Number>();
                    const Vector v244 = (v243 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v245 = Math4096::Cos2pi(v244);
                    const Vector v246 = (v245 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v247 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v246);
                    const Vector v248 = (v204 * v247);
                    const Vector v249 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v204);
                    const Vector v250 = (v249 * v243);
                    const Vector v251 = (v248 + v250);
                    const Vector v252 = (v199 * v251);
                    const Vector v253 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v251);
                    const Vector v254 = (v194 * v253);
                    const Vector v255 = (v252 + v254);
                    Vector v256{};
                    for (std::size_t v257 = 0; v257 < Size; ++v257)
                    {
                        const bool v258 = (v257 < 4);
                        float v260;
                        if (v258)
                        {
                            const float v259 = state.m_firstMorph.m_round.m_source[v257];
                            v260 = v259;
                        }
                        else
                        {
                            v260 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v256[v257] = v260;
                    }

                    Vector v261{};
                    for (std::size_t v262 = 0; v262 < Size; ++v262)
                    {
                        const bool v263 = (v262 < 4);
                        float v265;
                        if (v263)
                        {
                            const float v264 = state.m_firstMorph.m_round.m_target[v262];
                            v265 = v264;
                        }
                        else
                        {
                            v265 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v261[v262] = v265;
                    }

                    Vector v266{};
                    for (std::size_t v267 = 0; v267 < Size; ++v267)
                    {
                        const bool v268 = (v267 < 4);
                        float v270;
                        if (v268)
                        {
                            const float v269 = state.m_firstMorph.m_round.m_shape[v267];
                            v270 = v269;
                        }
                        else
                        {
                            v270 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v266[v267] = v270;
                    }

                    WideVector v271{};
                    for (std::size_t v272 = 0; v272 < Size; ++v272)
                    {
                        const bool v273 = (v272 < 4);
                        double v275;
                        if (v273)
                        {
                            const double v274 = state.m_firstMorph.m_round.m_waitingSamples[v272];
                            v275 = v274;
                        }
                        else
                        {
                            v275 = 0.0;
                        }

                        v271[v272] = v275;
                    }

                    WideVector v276{};
                    for (std::size_t v277 = 0; v277 < Size; ++v277)
                    {
                        const bool v278 = (v277 < 4);
                        double v280;
                        if (v278)
                        {
                            const double v279 = state.m_firstMorph.m_round.m_movingIncrement[v277];
                            v280 = v279;
                        }
                        else
                        {
                            v280 = 0.0;
                        }

                        v276[v277] = v280;
                    }

                    const Vector v281 = (v255 - v236);
                    const bool v282 = true;
                    state.m_firstMorph.m_playback.m_source = v256;
                    state.m_firstMorph.m_playback.m_target = v261;
                    state.m_firstMorph.m_playback.m_shape = v266;
                    state.m_firstMorph.m_playback.m_waitingSamples = v271;
                    state.m_firstMorph.m_playback.m_movingIncrement = v276;
                    state.m_firstMorph.m_playback.m_frameStart = v236;
                    state.m_firstMorph.m_playback.m_frameEnd = v255;
                    state.m_firstMorph.m_playback.m_frameDelta = v281;
                    state.m_firstMorph.m_playback.m_output = v236;
                    state.m_firstMorph.m_playback.m_framePosition = v179;
                    state.m_firstMorph.m_playback.m_frameStartSamples = v178;
                    state.m_firstMorph.m_playback.m_roundSamples = v177;
                    state.m_firstMorph.m_playback.m_hasRound = v282;
                    const size_t v292 = state.m_firstMorph.m_playback.m_framePosition;
                    const bool v297 = (v292 < 32);
                    if (v297)
                    {
                        const Vector v298 = Vector::Splat(static_cast<Number>(v292));
                        const Vector v299 = (v298 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                        const size_t v300 = (static_cast<size_t>(v292) + static_cast<size_t>(1));
                        const Vector v301 = (state.m_firstMorph.m_playback.m_frameDelta * v299);
                        const Vector v302 = (state.m_firstMorph.m_playback.m_frameStart + v301);
                        state.m_firstMorph.m_playback.m_output = v302;
                        state.m_firstMorph.m_playback.m_framePosition = v300;
                    }
                    else
                    {
                    }

                    const Vector v311 = state.m_firstMorph.m_playback.m_output;
                    v373 = v311;
                }
                else
                {
                    const size_t v337 = state.m_firstMorph.m_playback.m_framePosition;
                    const bool v342 = (v337 < 32);
                    if (v342)
                    {
                        const Vector v343 = Vector::Splat(static_cast<Number>(v337));
                        const Vector v344 = (v343 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                        const size_t v345 = (static_cast<size_t>(v337) + static_cast<size_t>(1));
                        const Vector v346 = (state.m_firstMorph.m_playback.m_frameDelta * v344);
                        const Vector v347 = (state.m_firstMorph.m_playback.m_frameStart + v346);
                        state.m_firstMorph.m_playback.m_output = v347;
                        state.m_firstMorph.m_playback.m_framePosition = v345;
                    }
                    else
                    {
                    }

                    const Vector v356 = state.m_firstMorph.m_playback.m_output;
                    v373 = v356;
                }

                v374 = v373;
            }

            v375 = v374;
        }

        const bool v376 = std::isfinite(input.m_period);
        const bool v377 = !v376;
        bool v380;
        if (v377)
        {
            v380 = true;
        }
        else
        {
            const bool v378 = (input.m_period <= 0.0);
            bool v379;
            if (v378)
            {
                v379 = true;
            }
            else
            {
                v379 = false;
            }

            v380 = v379;
        }

        const bool v381 = (v380 == true);
        Vector v746;
        if (v381)
        {
            const Vector v390 = state.m_secondMorph.m_playback.m_output;
            v746 = v390;
        }
        else
        {
            const size_t v416 = state.m_secondMorph.m_playback.m_framePosition;
            const bool v421 = (v416 < 32);
            bool v427;
            if (v421)
            {
                const Vector v422 = Vector::Splat(static_cast<Number>(v416));
                const Vector v423 = (v422 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                const size_t v424 = (static_cast<size_t>(v416) + static_cast<size_t>(1));
                const Vector v425 = (state.m_secondMorph.m_playback.m_frameDelta * v423);
                const Vector v426 = (state.m_secondMorph.m_playback.m_frameStart + v425);
                state.m_secondMorph.m_playback.m_output = v426;
                state.m_secondMorph.m_playback.m_framePosition = v424;
                v427 = true;
            }
            else
            {
                v427 = false;
            }

            const bool v428 = (v427 == true);
            Vector v745;
            if (v428)
            {
                const Vector v437 = state.m_secondMorph.m_playback.m_output;
                v745 = v437;
            }
            else
            {
                const Vector v454 = state.m_secondMorph.m_playback.m_source;
                const Vector v455 = state.m_secondMorph.m_playback.m_target;
                const Vector v456 = state.m_secondMorph.m_playback.m_shape;
                const WideVector v457 = state.m_secondMorph.m_playback.m_waitingSamples;
                const WideVector v458 = state.m_secondMorph.m_playback.m_movingIncrement;
                const Vector v460 = state.m_secondMorph.m_playback.m_frameEnd;
                const size_t v464 = state.m_secondMorph.m_playback.m_frameStartSamples;
                const double v465 = state.m_secondMorph.m_playback.m_roundSamples;
                const bool v467 = state.m_secondMorph.m_playback.m_hasRound;
                const size_t v468 = (static_cast<size_t>(v464) + static_cast<size_t>(32));
                const double v469 = (1.0 / input.m_period);
                const bool v470 = (v468 < 9007199254740961);
                bool v497;
                if (v470)
                {
                    const bool v471 = (v467 == true);
                    bool v496;
                    if (v471)
                    {
                        const double v472 = static_cast<double>(v468);
                        const bool v473 = (v472 < v465);
                        bool v495;
                        if (v473)
                        {
                            const size_t v474 = (static_cast<size_t>(v468) + static_cast<size_t>(32));
                            const WideVector v475 = WideVector::Splat(static_cast<double>(v474));
                            const WideVector v476 = (v475 - v457);
                            const WideVector v477 = WideVector::IfLess(v476, WideVector::Splat(0.0), WideVector::Splat(0.0), v476);
                            const WideVector v478 = (v477 * v458);
                            const WideVector v479 = WideVector::IfLess(WideVector::Splat(1.0), v478, WideVector::Splat(1.0), v478);
                            const Vector v480 = v479.template Convert<Number>();
                            const Vector v481 = (v480 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            const Vector v482 = Math4096::Cos2pi(v481);
                            const Vector v483 = (v482 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            const Vector v484 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v483);
                            const Vector v485 = (v456 * v484);
                            const Vector v486 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v456);
                            const Vector v487 = (v486 * v480);
                            const Vector v488 = (v485 + v487);
                            const Vector v489 = (v455 * v488);
                            const Vector v490 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v488);
                            const Vector v491 = (v454 * v490);
                            const Vector v492 = (v489 + v491);
                            const Vector v493 = (v492 - v460);
                            const size_t v494 = 0;
                            state.m_secondMorph.m_playback.m_frameStart = v460;
                            state.m_secondMorph.m_playback.m_frameEnd = v492;
                            state.m_secondMorph.m_playback.m_frameDelta = v493;
                            state.m_secondMorph.m_playback.m_framePosition = v494;
                            state.m_secondMorph.m_playback.m_frameStartSamples = v468;
                            state.m_secondMorph.m_playback.m_sampleRate = v469;
                            v495 = false;
                        }
                        else
                        {
                            state.m_secondMorph.m_playback.m_sampleRate = v469;
                            v495 = true;
                        }

                        v496 = v495;
                    }
                    else
                    {
                        state.m_secondMorph.m_playback.m_sampleRate = v469;
                        v496 = true;
                    }

                    v497 = v496;
                }
                else
                {
                    state.m_secondMorph.m_playback.m_sampleRate = v469;
                    v497 = true;
                }

                const bool v498 = (v497 == true);
                Vector v744;
                if (v498)
                {
                    const double v511 = state.m_secondMorph.m_playback.m_sampleRate;
                    const bool v512 = state.m_secondMorph.m_playback.m_hasRound;
                    const bool v524 = !v512;
                    GangedRandomLFORound::Input v525;
                    v525.m_parameters.m_waiting.m_muSeconds = 0x18000000000000p-50;
                    v525.m_parameters.m_waiting.m_sigmaSeconds = v0;
                    v525.m_parameters.m_waiting.m_internalSigmaHz = v1;
                    v525.m_parameters.m_moving.m_muSeconds = v2;
                    v525.m_parameters.m_moving.m_sigmaSeconds = v3;
                    v525.m_parameters.m_moving.m_internalSigmaHz = v4;
                    v525.m_parameters.m_targetInternalSigma = 0xcccccdp-27f;
                    v525.m_sampleRate = v511;
                    v525.m_count = input.m_count;
                    v525.m_initial = v524;
                    GangedRandomLFORound::Process(state.m_secondMorph.m_round, v525);
                    const double v548 = state.m_secondMorph.m_round.m_roundSamples;
                    const size_t v549 = state.m_secondMorph.m_round.m_initialFrameStart;
                    const size_t v550 = state.m_secondMorph.m_round.m_initialPosition;
                    Vector v565{};
                    for (std::size_t v566 = 0; v566 < Size; ++v566)
                    {
                        const bool v567 = (v566 < 4);
                        float v569;
                        if (v567)
                        {
                            const float v568 = state.m_secondMorph.m_round.m_source[v566];
                            v569 = v568;
                        }
                        else
                        {
                            v569 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v565[v566] = v569;
                    }

                    Vector v570{};
                    for (std::size_t v571 = 0; v571 < Size; ++v571)
                    {
                        const bool v572 = (v571 < 4);
                        float v574;
                        if (v572)
                        {
                            const float v573 = state.m_secondMorph.m_round.m_target[v571];
                            v574 = v573;
                        }
                        else
                        {
                            v574 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v570[v571] = v574;
                    }

                    Vector v575{};
                    for (std::size_t v576 = 0; v576 < Size; ++v576)
                    {
                        const bool v577 = (v576 < 4);
                        float v579;
                        if (v577)
                        {
                            const float v578 = state.m_secondMorph.m_round.m_shape[v576];
                            v579 = v578;
                        }
                        else
                        {
                            v579 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v575[v576] = v579;
                    }

                    WideVector v580{};
                    for (std::size_t v581 = 0; v581 < Size; ++v581)
                    {
                        const bool v582 = (v581 < 4);
                        double v584;
                        if (v582)
                        {
                            const double v583 = state.m_secondMorph.m_round.m_waitingSamples[v581];
                            v584 = v583;
                        }
                        else
                        {
                            v584 = 0.0;
                        }

                        v580[v581] = v584;
                    }

                    WideVector v585{};
                    for (std::size_t v586 = 0; v586 < Size; ++v586)
                    {
                        const bool v587 = (v586 < 4);
                        double v589;
                        if (v587)
                        {
                            const double v588 = state.m_secondMorph.m_round.m_movingIncrement[v586];
                            v589 = v588;
                        }
                        else
                        {
                            v589 = 0.0;
                        }

                        v585[v586] = v589;
                    }

                    const WideVector v590 = WideVector::Splat(static_cast<double>(v549));
                    const WideVector v591 = (v590 - v580);
                    const WideVector v592 = WideVector::IfLess(v591, WideVector::Splat(0.0), WideVector::Splat(0.0), v591);
                    const WideVector v593 = (v592 * v585);
                    const WideVector v594 = WideVector::IfLess(WideVector::Splat(1.0), v593, WideVector::Splat(1.0), v593);
                    const Vector v595 = v594.template Convert<Number>();
                    const Vector v596 = (v595 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v597 = Math4096::Cos2pi(v596);
                    const Vector v598 = (v597 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v599 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v598);
                    const Vector v600 = (v575 * v599);
                    const Vector v601 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v575);
                    const Vector v602 = (v601 * v595);
                    const Vector v603 = (v600 + v602);
                    const Vector v604 = (v570 * v603);
                    const Vector v605 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v603);
                    const Vector v606 = (v565 * v605);
                    const Vector v607 = (v604 + v606);
                    const size_t v608 = (static_cast<size_t>(v549) + static_cast<size_t>(32));
                    const WideVector v609 = WideVector::Splat(static_cast<double>(v608));
                    const WideVector v610 = (v609 - v580);
                    const WideVector v611 = WideVector::IfLess(v610, WideVector::Splat(0.0), WideVector::Splat(0.0), v610);
                    const WideVector v612 = (v611 * v585);
                    const WideVector v613 = WideVector::IfLess(WideVector::Splat(1.0), v612, WideVector::Splat(1.0), v612);
                    const Vector v614 = v613.template Convert<Number>();
                    const Vector v615 = (v614 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v616 = Math4096::Cos2pi(v615);
                    const Vector v617 = (v616 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v618 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v617);
                    const Vector v619 = (v575 * v618);
                    const Vector v620 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v575);
                    const Vector v621 = (v620 * v614);
                    const Vector v622 = (v619 + v621);
                    const Vector v623 = (v570 * v622);
                    const Vector v624 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v622);
                    const Vector v625 = (v565 * v624);
                    const Vector v626 = (v623 + v625);
                    Vector v627{};
                    for (std::size_t v628 = 0; v628 < Size; ++v628)
                    {
                        const bool v629 = (v628 < 4);
                        float v631;
                        if (v629)
                        {
                            const float v630 = state.m_secondMorph.m_round.m_source[v628];
                            v631 = v630;
                        }
                        else
                        {
                            v631 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v627[v628] = v631;
                    }

                    Vector v632{};
                    for (std::size_t v633 = 0; v633 < Size; ++v633)
                    {
                        const bool v634 = (v633 < 4);
                        float v636;
                        if (v634)
                        {
                            const float v635 = state.m_secondMorph.m_round.m_target[v633];
                            v636 = v635;
                        }
                        else
                        {
                            v636 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v632[v633] = v636;
                    }

                    Vector v637{};
                    for (std::size_t v638 = 0; v638 < Size; ++v638)
                    {
                        const bool v639 = (v638 < 4);
                        float v641;
                        if (v639)
                        {
                            const float v640 = state.m_secondMorph.m_round.m_shape[v638];
                            v641 = v640;
                        }
                        else
                        {
                            v641 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v637[v638] = v641;
                    }

                    WideVector v642{};
                    for (std::size_t v643 = 0; v643 < Size; ++v643)
                    {
                        const bool v644 = (v643 < 4);
                        double v646;
                        if (v644)
                        {
                            const double v645 = state.m_secondMorph.m_round.m_waitingSamples[v643];
                            v646 = v645;
                        }
                        else
                        {
                            v646 = 0.0;
                        }

                        v642[v643] = v646;
                    }

                    WideVector v647{};
                    for (std::size_t v648 = 0; v648 < Size; ++v648)
                    {
                        const bool v649 = (v648 < 4);
                        double v651;
                        if (v649)
                        {
                            const double v650 = state.m_secondMorph.m_round.m_movingIncrement[v648];
                            v651 = v650;
                        }
                        else
                        {
                            v651 = 0.0;
                        }

                        v647[v648] = v651;
                    }

                    const Vector v652 = (v626 - v607);
                    const bool v653 = true;
                    state.m_secondMorph.m_playback.m_source = v627;
                    state.m_secondMorph.m_playback.m_target = v632;
                    state.m_secondMorph.m_playback.m_shape = v637;
                    state.m_secondMorph.m_playback.m_waitingSamples = v642;
                    state.m_secondMorph.m_playback.m_movingIncrement = v647;
                    state.m_secondMorph.m_playback.m_frameStart = v607;
                    state.m_secondMorph.m_playback.m_frameEnd = v626;
                    state.m_secondMorph.m_playback.m_frameDelta = v652;
                    state.m_secondMorph.m_playback.m_output = v607;
                    state.m_secondMorph.m_playback.m_framePosition = v550;
                    state.m_secondMorph.m_playback.m_frameStartSamples = v549;
                    state.m_secondMorph.m_playback.m_roundSamples = v548;
                    state.m_secondMorph.m_playback.m_hasRound = v653;
                    const size_t v663 = state.m_secondMorph.m_playback.m_framePosition;
                    const bool v668 = (v663 < 32);
                    if (v668)
                    {
                        const Vector v669 = Vector::Splat(static_cast<Number>(v663));
                        const Vector v670 = (v669 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                        const size_t v671 = (static_cast<size_t>(v663) + static_cast<size_t>(1));
                        const Vector v672 = (state.m_secondMorph.m_playback.m_frameDelta * v670);
                        const Vector v673 = (state.m_secondMorph.m_playback.m_frameStart + v672);
                        state.m_secondMorph.m_playback.m_output = v673;
                        state.m_secondMorph.m_playback.m_framePosition = v671;
                    }
                    else
                    {
                    }

                    const Vector v682 = state.m_secondMorph.m_playback.m_output;
                    v744 = v682;
                }
                else
                {
                    const size_t v708 = state.m_secondMorph.m_playback.m_framePosition;
                    const bool v713 = (v708 < 32);
                    if (v713)
                    {
                        const Vector v714 = Vector::Splat(static_cast<Number>(v708));
                        const Vector v715 = (v714 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                        const size_t v716 = (static_cast<size_t>(v708) + static_cast<size_t>(1));
                        const Vector v717 = (state.m_secondMorph.m_playback.m_frameDelta * v715);
                        const Vector v718 = (state.m_secondMorph.m_playback.m_frameStart + v717);
                        state.m_secondMorph.m_playback.m_output = v718;
                        state.m_secondMorph.m_playback.m_framePosition = v716;
                    }
                    else
                    {
                    }

                    const Vector v727 = state.m_secondMorph.m_playback.m_output;
                    v744 = v727;
                }

                v745 = v744;
            }

            v746 = v745;
        }

        const Vector v755 = state.m_core.m_first.m_sample;
        const Vector v766 = state.m_core.m_second.m_sample;
        const Vector v769 = (input.m_baseFreq * input.m_detune);
        const Vector v770 = (input.m_baseFreq * input.m_offsetFreqFactor);
        const Vector v771 = (v770 / input.m_detune);
        const Vector v772 = (v769 * input.m_scalePerFrequency);
        const Vector v773 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v772);
        const Vector v774 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v773, v773, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v775 = state.m_core.m_first.m_core.m_controls.m_dKnob;
        const Vector v777 = state.m_core.m_first.m_core.m_controls.m_vKnob;
        const bool v779 = (input.m_first.m_knobs.m_dKnob != v775);
        const bool v780 = (v779 == true);
        Vector v798;
        if (v780)
        {
            const Vector v781 = (input.m_first.m_knobs.m_dKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v782 = Math4096::Cos2pi(v781);
            const Vector v783 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v782);
            const Vector v784 = (v783 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v785 = input.m_first.m_knobs.m_dKnob;
            state.m_core.m_first.m_core.m_controls.m_dKnob = v785;
            state.m_core.m_first.m_core.m_controls.m_d = v784;
            const bool v786 = (input.m_first.m_knobs.m_vKnob != v777);
            const bool v787 = (v786 == true);
            if (v787)
            {
                const Vector v788 = (input.m_first.m_knobs.m_vKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                const Vector v789 = input.m_first.m_knobs.m_vKnob;
                state.m_core.m_first.m_core.m_controls.m_vKnob = v789;
                state.m_core.m_first.m_core.m_controls.m_v = v788;
            }
            else
            {
            }

            v798 = v784;
        }
        else
        {
            const Vector v791 = state.m_core.m_first.m_core.m_controls.m_d;
            const bool v794 = (input.m_first.m_knobs.m_vKnob != v777);
            const bool v795 = (v794 == true);
            if (v795)
            {
                const Vector v796 = (input.m_first.m_knobs.m_vKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                const Vector v797 = input.m_first.m_knobs.m_vKnob;
                state.m_core.m_first.m_core.m_controls.m_vKnob = v797;
                state.m_core.m_first.m_core.m_controls.m_v = v796;
            }
            else
            {
            }

            v798 = v791;
        }

        const Vector v800 = state.m_core.m_first.m_core.m_controls.m_d;
        const Vector v802 = state.m_core.m_first.m_core.m_controls.m_v;
        const Vector v803 = state.m_core.m_first.m_core.m_clock.m_phase;
        const Vector v804 = (v803 + v769);
        const Vector v805 = v804.Floor();
        const Vector v806 = (v804 - v805);
        const Vector v807 = Vector::IfLess(v804, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v808 = Vector::IfLess(v804, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v804, v806);
        state.m_core.m_first.m_core.m_clock.m_phase = v808;
        const bool v809 = (v807 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v810 = (v809 == true);
        WideVector v818;
        if (v810)
        {
            const WideVector v811 = v807.template Convert<double>();
            const WideVector v812 = v806.template Convert<double>();
            const WideVector v813 = (-v812);
            const WideVector v814 = v769.template Convert<double>();
            const WideVector v815 = WideVector::IfLess(WideVector::Splat(0.0), v811, v813, WideVector::Splat(0.0));
            const WideVector v816 = WideVector::IfLess(WideVector::Splat(0.0), v811, v814, WideVector::Splat(1.0));
            const WideVector v817 = (v815 / v816);
            v818 = v817;
        }
        else
        {
            v818 = WideVector::Splat(0.0);
        }

        state.m_core.m_first.m_core.m_top.m_crossed = v807;
        state.m_core.m_first.m_core.m_top.m_offset = v818;
        state.m_core.m_first.m_core.m_dutyScale = v774;
        const Vector v819 = state.m_core.m_first.m_core.m_clock.m_phase;
        const Vector v820 = (v800 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v821 = (v820 * v774);
        const Vector v822 = (v821 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v823 = (input.m_first.m_crossModIndex * v766);
        const Vector v824 = (v819 + v823);
        const Vector v825 = v824.Floor();
        const Vector v826 = (v824 - v825);
        const Vector v827 = (v802 / v822);
        const Vector v828 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v802);
        const Vector v829 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v822);
        const Vector v830 = (v828 / v829);
        const Vector v831 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v822);
        const Vector v832 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v822);
        const Vector v833 = Vector::IfLess(v831, v822, v832, v822);
        const Vector v834 = (v833 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v835 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v822);
        const Vector v836 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v822);
        const Vector v837 = Vector::IfLess(v835, v822, v836, v822);
        const Vector v838 = (v837 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v839 = (v822 - v838);
        const Vector v840 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v822);
        const Vector v841 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v822);
        const Vector v842 = Vector::IfLess(v840, v822, v841, v822);
        const Vector v843 = (v842 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v844 = (v822 + v843);
        const Vector v845 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v822);
        const Vector v846 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v822);
        const Vector v847 = Vector::IfLess(v845, v822, v846, v822);
        const Vector v848 = (v847 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v849 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v848);
        const Vector v850 = (v827 * v826);
        const Vector v851 = (v826 - v822);
        const Vector v852 = (v830 * v851);
        const Vector v853 = (v802 + v852);
        const Vector v854 = (v826 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v855 = Vector::IfLess(v844, v826, v854, v826);
        const Vector v856 = (v855 - v822);
        const Vector v857 = Vector::IfLess(v834, v855, v856, v855);
        const Vector v858 = Vector::IfLess(v834, v855, v827, v830);
        const Vector v859 = (v830 - v827);
        const Vector v860 = (-v859);
        const Vector v861 = Vector::IfLess(v834, v855, v859, v860);
        const Vector v862 = Vector::IfLess(v834, v855, v802, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v863 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v822);
        const Vector v864 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v822);
        const Vector v865 = Vector::IfLess(v863, v822, v864, v822);
        const Vector v866 = (v865 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v867 = (v857 + v866);
        const Vector v868 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v822);
        const Vector v869 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v822);
        const Vector v870 = Vector::IfLess(v868, v822, v869, v822);
        const Vector v871 = (v870 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v872 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v822);
        const Vector v873 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v822);
        const Vector v874 = Vector::IfLess(v872, v822, v873, v822);
        const Vector v875 = (v874 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v876 = (v871 + v875);
        const Vector v877 = (v867 / v876);
        const Vector v878 = (v877 * v877);
        const Vector v879 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v822);
        const Vector v880 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v822);
        const Vector v881 = Vector::IfLess(v879, v822, v880, v822);
        const Vector v882 = (v881 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v883 = (v877 * v882);
        const Vector v884 = (v878 * v883);
        const Vector v885 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v877);
        const Vector v886 = (v884 * v885);
        const Vector v887 = Vector::FusedMultiplyAdd(v858, v857, v862);
        const Vector v888 = Vector::FusedMultiplyAdd(v861, v886, v887);
        const Vector v889 = (v888 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v890 = Vector::IfLess(v844, v826, v889, v888);
        const Vector v891 = Vector::IfLess(v826, v849, v853, v890);
        const Vector v892 = Vector::IfLess(v844, v826, v891, v890);
        const Vector v893 = Vector::IfLess(v826, v839, v850, v892);
        const Vector v894 = Vector::IfLess(v834, v826, v893, v890);
        const Vector v895 = v894.Floor();
        const Vector v896 = (v894 - v895);
        const Vector v897 = Vector::IfLess(v896, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v896, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v898 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v769, v769, input.m_maxFreq);
        const Vector v899 = (input.m_maxFreq / v898);
        const Vector v900 = v899.Log2();
        const Vector v901 = (input.m_first.m_harmonics * v900);
        const Vector v902 = v901.Exp2();
        const Vector v903 = (v902 * v769);
        const Vector v904 = (v897 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-13f : 0x10000000000000p-42)));
        const Vector v905 = v904.Floor();
        const Vector v906 = (v904 - v905);
        const MultiChannelNumber<std::uint32_t, Size> v907 = v905.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v908{};
        for (std::size_t v909 = 0; v909 < Size; ++v909)
        {
            const size_t v910 = (static_cast<size_t>(v907[v909]) % static_cast<size_t>(1024));
            v908[v909] = static_cast<std::uint32_t>(v910);
        }

        const Vector v911 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v769, v769, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v912 = (v903 / v911);
        const Vector v913 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v912, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v912);
        const Vector v914 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v769, v913, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)));
        const Vector v915 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v914, v914, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v916 = Vector::IfLess(v903, v769, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x804000p-14f : 0x10080000000000p-43)), v915);
        const MultiChannelNumber<std::uint32_t, Size> v917 = v916.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v918{};
        MultiChannelNumber<std::uint32_t, Size> v919{};
        MultiChannelNumber<std::uint32_t, Size> v920{};
        MultiChannelNumber<std::uint32_t, Size> v921{};
        MultiChannelNumber<std::uint32_t, Size> v922{};
        for (std::size_t v923 = 0; v923 < Size; ++v923)
        {
            const bool v924 = (v917[v923] < 513);
            size_t v946;
            size_t v947;
            size_t v948;
            size_t v949;
            size_t v950;
            if (v924)
            {
                const bool v925 = (input.m_bands.m_lookup[v917[v923]] < 24);
                size_t v929;
                if (v925)
                {
                    const size_t v926 = (static_cast<size_t>(input.m_bands.m_lookup[v917[v923]]) + static_cast<size_t>(1));
                    const bool v927 = (input.m_bands.m_components[v926] <= v917[v923]);
                    size_t v928;
                    if (v927)
                    {
                        v928 = v926;
                    }
                    else
                    {
                        v928 = input.m_bands.m_lookup[v917[v923]];
                    }

                    v929 = v928;
                }
                else
                {
                    v929 = input.m_bands.m_lookup[v917[v923]];
                }

                const bool v930 = (v929 < 24);
                size_t v942;
                size_t v943;
                size_t v944;
                size_t v945;
                if (v930)
                {
                    const size_t v931 = (static_cast<size_t>(v929) + static_cast<size_t>(1));
                    const bool v932 = (input.m_bands.m_components[v929] <= v917[v923]);
                    size_t v938;
                    size_t v939;
                    size_t v940;
                    size_t v941;
                    if (v932)
                    {
                        const bool v933 = (v917[v923] < input.m_bands.m_components[v931]);
                        size_t v934;
                        size_t v935;
                        size_t v936;
                        size_t v937;
                        if (v933)
                        {
                            v934 = v931;
                            v935 = input.m_bands.m_components[v929];
                            v936 = input.m_bands.m_components[v931];
                            v937 = 1;
                        }
                        else
                        {
                            v934 = 25;
                            v935 = 0;
                            v936 = 1;
                            v937 = 0;
                        }

                        v938 = v934;
                        v939 = v935;
                        v940 = v936;
                        v941 = v937;
                    }
                    else
                    {
                        v938 = 25;
                        v939 = 0;
                        v940 = 1;
                        v941 = 0;
                    }

                    v942 = v938;
                    v943 = v939;
                    v944 = v940;
                    v945 = v941;
                }
                else
                {
                    v942 = 25;
                    v943 = 0;
                    v944 = 1;
                    v945 = 0;
                }

                v946 = v929;
                v947 = v942;
                v948 = v943;
                v949 = v944;
                v950 = v945;
            }
            else
            {
                v946 = 25;
                v947 = 25;
                v948 = 0;
                v949 = 1;
                v950 = 0;
            }

            v918[v923] = static_cast<std::uint32_t>(v946);
            v919[v923] = static_cast<std::uint32_t>(v947);
            v920[v923] = static_cast<std::uint32_t>(v948);
            v921[v923] = static_cast<std::uint32_t>(v949);
            v922[v923] = static_cast<std::uint32_t>(v950);
        }

        const Vector v951 = v920.template Convert<Number>();
        const Vector v952 = v921.template Convert<Number>();
        const Vector v953 = (v915 - v951);
        const Vector v954 = (v952 - v951);
        const Vector v955 = (v953 / v954);
        const Vector v956 = v922.template Convert<Number>();
        const Vector v957 = (v955 * v956);
        Vector v958{};
        Vector v959{};
        Vector v960{};
        Vector v961{};
        for (std::size_t v962 = 0; v962 < Size; ++v962)
        {
            const size_t v963 = (static_cast<size_t>(v908[v962]) + static_cast<size_t>(1));
            const size_t v964 = (static_cast<size_t>(v963) % static_cast<size_t>(1024));
            const Number v993 = state.m_core.m_first.m_core.m_banks.m_left[v962].m_levels[v918[v962]].m_table[v908[v962]][v962];
            const Number v995 = state.m_core.m_first.m_core.m_banks.m_left[v962].m_levels[v918[v962]].m_table[v964][v962];
            const Number v998 = state.m_core.m_first.m_core.m_banks.m_left[v962].m_levels[v919[v962]].m_table[v908[v962]][v962];
            const Number v1000 = state.m_core.m_first.m_core.m_banks.m_left[v962].m_levels[v919[v962]].m_table[v964][v962];
            v958[v962] = v993;
            v959[v962] = v995;
            v960[v962] = v998;
            v961[v962] = v1000;
        }

        const Vector v1001 = (v959 - v958);
        const Vector v1002 = Vector::FusedMultiplyAdd(v906, v1001, v958);
        const Vector v1003 = (v961 - v960);
        const Vector v1004 = Vector::FusedMultiplyAdd(v906, v1003, v960);
        const Vector v1005 = (v1004 - v1002);
        const Vector v1006 = Vector::FusedMultiplyAdd(v957, v1005, v1002);
        Vector v1007{};
        Vector v1008{};
        Vector v1009{};
        Vector v1010{};
        for (std::size_t v1011 = 0; v1011 < Size; ++v1011)
        {
            const size_t v1012 = (static_cast<size_t>(v908[v1011]) + static_cast<size_t>(1));
            const size_t v1013 = (static_cast<size_t>(v1012) % static_cast<size_t>(1024));
            const Number v1042 = state.m_core.m_first.m_core.m_banks.m_right[v1011].m_levels[v918[v1011]].m_table[v908[v1011]][v1011];
            const Number v1044 = state.m_core.m_first.m_core.m_banks.m_right[v1011].m_levels[v918[v1011]].m_table[v1013][v1011];
            const Number v1047 = state.m_core.m_first.m_core.m_banks.m_right[v1011].m_levels[v919[v1011]].m_table[v908[v1011]][v1011];
            const Number v1049 = state.m_core.m_first.m_core.m_banks.m_right[v1011].m_levels[v919[v1011]].m_table[v1013][v1011];
            v1007[v1011] = v1042;
            v1008[v1011] = v1044;
            v1009[v1011] = v1047;
            v1010[v1011] = v1049;
        }

        const Vector v1050 = (v1008 - v1007);
        const Vector v1051 = Vector::FusedMultiplyAdd(v906, v1050, v1007);
        const Vector v1052 = (v1010 - v1009);
        const Vector v1053 = Vector::FusedMultiplyAdd(v906, v1052, v1009);
        const Vector v1054 = (v1053 - v1051);
        const Vector v1055 = Vector::FusedMultiplyAdd(v957, v1054, v1051);
        const Vector v1056 = (v1055 - v1006);
        const Vector v1057 = Vector::FusedMultiplyAdd(v375, v1056, v1006);
        const Vector v1058 = (-v1057);
        const Vector v1059 = (input.m_first.m_crossModIndex * v766);
        state.m_core.m_first.m_sample = v1058;
        state.m_core.m_first.m_frequency = v769;
        state.m_core.m_first.m_phaseMod = v1059;
        const Vector v1060 = (v771 * input.m_scalePerFrequency);
        const Vector v1061 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1060);
        const Vector v1062 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1061, v1061, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v1063 = state.m_core.m_second.m_core.m_controls.m_dKnob;
        const Vector v1065 = state.m_core.m_second.m_core.m_controls.m_vKnob;
        const bool v1067 = (input.m_second.m_knobs.m_dKnob != v1063);
        const bool v1068 = (v1067 == true);
        Vector v1086;
        if (v1068)
        {
            const Vector v1069 = (input.m_second.m_knobs.m_dKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1070 = Math4096::Cos2pi(v1069);
            const Vector v1071 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1070);
            const Vector v1072 = (v1071 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1073 = input.m_second.m_knobs.m_dKnob;
            state.m_core.m_second.m_core.m_controls.m_dKnob = v1073;
            state.m_core.m_second.m_core.m_controls.m_d = v1072;
            const bool v1074 = (input.m_second.m_knobs.m_vKnob != v1065);
            const bool v1075 = (v1074 == true);
            if (v1075)
            {
                const Vector v1076 = (input.m_second.m_knobs.m_vKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                const Vector v1077 = input.m_second.m_knobs.m_vKnob;
                state.m_core.m_second.m_core.m_controls.m_vKnob = v1077;
                state.m_core.m_second.m_core.m_controls.m_v = v1076;
            }
            else
            {
            }

            v1086 = v1072;
        }
        else
        {
            const Vector v1079 = state.m_core.m_second.m_core.m_controls.m_d;
            const bool v1082 = (input.m_second.m_knobs.m_vKnob != v1065);
            const bool v1083 = (v1082 == true);
            if (v1083)
            {
                const Vector v1084 = (input.m_second.m_knobs.m_vKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                const Vector v1085 = input.m_second.m_knobs.m_vKnob;
                state.m_core.m_second.m_core.m_controls.m_vKnob = v1085;
                state.m_core.m_second.m_core.m_controls.m_v = v1084;
            }
            else
            {
            }

            v1086 = v1079;
        }

        const Vector v1088 = state.m_core.m_second.m_core.m_controls.m_d;
        const Vector v1090 = state.m_core.m_second.m_core.m_controls.m_v;
        const Vector v1091 = state.m_core.m_second.m_core.m_clock.m_phase;
        const Vector v1092 = (v1091 + v771);
        const Vector v1093 = v1092.Floor();
        const Vector v1094 = (v1092 - v1093);
        const Vector v1095 = Vector::IfLess(v1092, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1096 = Vector::IfLess(v1092, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1092, v1094);
        state.m_core.m_second.m_core.m_clock.m_phase = v1096;
        const bool v1097 = (v1095 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v1098 = (v1097 == true);
        WideVector v1106;
        if (v1098)
        {
            const WideVector v1099 = v1095.template Convert<double>();
            const WideVector v1100 = v1094.template Convert<double>();
            const WideVector v1101 = (-v1100);
            const WideVector v1102 = v771.template Convert<double>();
            const WideVector v1103 = WideVector::IfLess(WideVector::Splat(0.0), v1099, v1101, WideVector::Splat(0.0));
            const WideVector v1104 = WideVector::IfLess(WideVector::Splat(0.0), v1099, v1102, WideVector::Splat(1.0));
            const WideVector v1105 = (v1103 / v1104);
            v1106 = v1105;
        }
        else
        {
            v1106 = WideVector::Splat(0.0);
        }

        state.m_core.m_second.m_core.m_top.m_crossed = v1095;
        state.m_core.m_second.m_core.m_top.m_offset = v1106;
        state.m_core.m_second.m_core.m_dutyScale = v1062;
        const Vector v1107 = state.m_core.m_second.m_core.m_clock.m_phase;
        const Vector v1108 = (v1088 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1109 = (v1108 * v1062);
        const Vector v1110 = (v1109 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1111 = (v755 * input.m_second.m_crossModIndex);
        const Vector v1112 = (v1107 + v1111);
        const Vector v1113 = v1112.Floor();
        const Vector v1114 = (v1112 - v1113);
        const Vector v1115 = (v1090 / v1110);
        const Vector v1116 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1090);
        const Vector v1117 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1110);
        const Vector v1118 = (v1116 / v1117);
        const Vector v1119 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1110);
        const Vector v1120 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1110);
        const Vector v1121 = Vector::IfLess(v1119, v1110, v1120, v1110);
        const Vector v1122 = (v1121 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1123 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1110);
        const Vector v1124 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1110);
        const Vector v1125 = Vector::IfLess(v1123, v1110, v1124, v1110);
        const Vector v1126 = (v1125 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1127 = (v1110 - v1126);
        const Vector v1128 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1110);
        const Vector v1129 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1110);
        const Vector v1130 = Vector::IfLess(v1128, v1110, v1129, v1110);
        const Vector v1131 = (v1130 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1132 = (v1110 + v1131);
        const Vector v1133 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1110);
        const Vector v1134 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1110);
        const Vector v1135 = Vector::IfLess(v1133, v1110, v1134, v1110);
        const Vector v1136 = (v1135 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1137 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1136);
        const Vector v1138 = (v1115 * v1114);
        const Vector v1139 = (v1114 - v1110);
        const Vector v1140 = (v1118 * v1139);
        const Vector v1141 = (v1090 + v1140);
        const Vector v1142 = (v1114 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1143 = Vector::IfLess(v1132, v1114, v1142, v1114);
        const Vector v1144 = (v1143 - v1110);
        const Vector v1145 = Vector::IfLess(v1122, v1143, v1144, v1143);
        const Vector v1146 = Vector::IfLess(v1122, v1143, v1115, v1118);
        const Vector v1147 = (v1118 - v1115);
        const Vector v1148 = (-v1147);
        const Vector v1149 = Vector::IfLess(v1122, v1143, v1147, v1148);
        const Vector v1150 = Vector::IfLess(v1122, v1143, v1090, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v1151 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1110);
        const Vector v1152 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1110);
        const Vector v1153 = Vector::IfLess(v1151, v1110, v1152, v1110);
        const Vector v1154 = (v1153 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1155 = (v1145 + v1154);
        const Vector v1156 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1110);
        const Vector v1157 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1110);
        const Vector v1158 = Vector::IfLess(v1156, v1110, v1157, v1110);
        const Vector v1159 = (v1158 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1160 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1110);
        const Vector v1161 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1110);
        const Vector v1162 = Vector::IfLess(v1160, v1110, v1161, v1110);
        const Vector v1163 = (v1162 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1164 = (v1159 + v1163);
        const Vector v1165 = (v1155 / v1164);
        const Vector v1166 = (v1165 * v1165);
        const Vector v1167 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1110);
        const Vector v1168 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1110);
        const Vector v1169 = Vector::IfLess(v1167, v1110, v1168, v1110);
        const Vector v1170 = (v1169 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1171 = (v1165 * v1170);
        const Vector v1172 = (v1166 * v1171);
        const Vector v1173 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v1165);
        const Vector v1174 = (v1172 * v1173);
        const Vector v1175 = Vector::FusedMultiplyAdd(v1146, v1145, v1150);
        const Vector v1176 = Vector::FusedMultiplyAdd(v1149, v1174, v1175);
        const Vector v1177 = (v1176 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1178 = Vector::IfLess(v1132, v1114, v1177, v1176);
        const Vector v1179 = Vector::IfLess(v1114, v1137, v1141, v1178);
        const Vector v1180 = Vector::IfLess(v1132, v1114, v1179, v1178);
        const Vector v1181 = Vector::IfLess(v1114, v1127, v1138, v1180);
        const Vector v1182 = Vector::IfLess(v1122, v1114, v1181, v1178);
        const Vector v1183 = v1182.Floor();
        const Vector v1184 = (v1182 - v1183);
        const Vector v1185 = Vector::IfLess(v1184, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1184, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v1186 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v771, v771, input.m_maxFreq);
        const Vector v1187 = (input.m_maxFreq / v1186);
        const Vector v1188 = v1187.Log2();
        const Vector v1189 = (input.m_second.m_harmonics * v1188);
        const Vector v1190 = v1189.Exp2();
        const Vector v1191 = (v1190 * v771);
        const Vector v1192 = (v1185 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-13f : 0x10000000000000p-42)));
        const Vector v1193 = v1192.Floor();
        const Vector v1194 = (v1192 - v1193);
        const MultiChannelNumber<std::uint32_t, Size> v1195 = v1193.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v1196{};
        for (std::size_t v1197 = 0; v1197 < Size; ++v1197)
        {
            const size_t v1198 = (static_cast<size_t>(v1195[v1197]) % static_cast<size_t>(1024));
            v1196[v1197] = static_cast<std::uint32_t>(v1198);
        }

        const Vector v1199 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v771, v771, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1200 = (v1191 / v1199);
        const Vector v1201 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v1200, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v1200);
        const Vector v1202 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v771, v1201, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)));
        const Vector v1203 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1202, v1202, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v1204 = Vector::IfLess(v1191, v771, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x804000p-14f : 0x10080000000000p-43)), v1203);
        const MultiChannelNumber<std::uint32_t, Size> v1205 = v1204.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v1206{};
        MultiChannelNumber<std::uint32_t, Size> v1207{};
        MultiChannelNumber<std::uint32_t, Size> v1208{};
        MultiChannelNumber<std::uint32_t, Size> v1209{};
        MultiChannelNumber<std::uint32_t, Size> v1210{};
        for (std::size_t v1211 = 0; v1211 < Size; ++v1211)
        {
            const bool v1212 = (v1205[v1211] < 513);
            size_t v1234;
            size_t v1235;
            size_t v1236;
            size_t v1237;
            size_t v1238;
            if (v1212)
            {
                const bool v1213 = (input.m_bands.m_lookup[v1205[v1211]] < 24);
                size_t v1217;
                if (v1213)
                {
                    const size_t v1214 = (static_cast<size_t>(input.m_bands.m_lookup[v1205[v1211]]) + static_cast<size_t>(1));
                    const bool v1215 = (input.m_bands.m_components[v1214] <= v1205[v1211]);
                    size_t v1216;
                    if (v1215)
                    {
                        v1216 = v1214;
                    }
                    else
                    {
                        v1216 = input.m_bands.m_lookup[v1205[v1211]];
                    }

                    v1217 = v1216;
                }
                else
                {
                    v1217 = input.m_bands.m_lookup[v1205[v1211]];
                }

                const bool v1218 = (v1217 < 24);
                size_t v1230;
                size_t v1231;
                size_t v1232;
                size_t v1233;
                if (v1218)
                {
                    const size_t v1219 = (static_cast<size_t>(v1217) + static_cast<size_t>(1));
                    const bool v1220 = (input.m_bands.m_components[v1217] <= v1205[v1211]);
                    size_t v1226;
                    size_t v1227;
                    size_t v1228;
                    size_t v1229;
                    if (v1220)
                    {
                        const bool v1221 = (v1205[v1211] < input.m_bands.m_components[v1219]);
                        size_t v1222;
                        size_t v1223;
                        size_t v1224;
                        size_t v1225;
                        if (v1221)
                        {
                            v1222 = v1219;
                            v1223 = input.m_bands.m_components[v1217];
                            v1224 = input.m_bands.m_components[v1219];
                            v1225 = 1;
                        }
                        else
                        {
                            v1222 = 25;
                            v1223 = 0;
                            v1224 = 1;
                            v1225 = 0;
                        }

                        v1226 = v1222;
                        v1227 = v1223;
                        v1228 = v1224;
                        v1229 = v1225;
                    }
                    else
                    {
                        v1226 = 25;
                        v1227 = 0;
                        v1228 = 1;
                        v1229 = 0;
                    }

                    v1230 = v1226;
                    v1231 = v1227;
                    v1232 = v1228;
                    v1233 = v1229;
                }
                else
                {
                    v1230 = 25;
                    v1231 = 0;
                    v1232 = 1;
                    v1233 = 0;
                }

                v1234 = v1217;
                v1235 = v1230;
                v1236 = v1231;
                v1237 = v1232;
                v1238 = v1233;
            }
            else
            {
                v1234 = 25;
                v1235 = 25;
                v1236 = 0;
                v1237 = 1;
                v1238 = 0;
            }

            v1206[v1211] = static_cast<std::uint32_t>(v1234);
            v1207[v1211] = static_cast<std::uint32_t>(v1235);
            v1208[v1211] = static_cast<std::uint32_t>(v1236);
            v1209[v1211] = static_cast<std::uint32_t>(v1237);
            v1210[v1211] = static_cast<std::uint32_t>(v1238);
        }

        const Vector v1239 = v1208.template Convert<Number>();
        const Vector v1240 = v1209.template Convert<Number>();
        const Vector v1241 = (v1203 - v1239);
        const Vector v1242 = (v1240 - v1239);
        const Vector v1243 = (v1241 / v1242);
        const Vector v1244 = v1210.template Convert<Number>();
        const Vector v1245 = (v1243 * v1244);
        Vector v1246{};
        Vector v1247{};
        Vector v1248{};
        Vector v1249{};
        for (std::size_t v1250 = 0; v1250 < Size; ++v1250)
        {
            const size_t v1251 = (static_cast<size_t>(v1196[v1250]) + static_cast<size_t>(1));
            const size_t v1252 = (static_cast<size_t>(v1251) % static_cast<size_t>(1024));
            const Number v1281 = state.m_core.m_second.m_core.m_banks.m_left[v1250].m_levels[v1206[v1250]].m_table[v1196[v1250]][v1250];
            const Number v1283 = state.m_core.m_second.m_core.m_banks.m_left[v1250].m_levels[v1206[v1250]].m_table[v1252][v1250];
            const Number v1286 = state.m_core.m_second.m_core.m_banks.m_left[v1250].m_levels[v1207[v1250]].m_table[v1196[v1250]][v1250];
            const Number v1288 = state.m_core.m_second.m_core.m_banks.m_left[v1250].m_levels[v1207[v1250]].m_table[v1252][v1250];
            v1246[v1250] = v1281;
            v1247[v1250] = v1283;
            v1248[v1250] = v1286;
            v1249[v1250] = v1288;
        }

        const Vector v1289 = (v1247 - v1246);
        const Vector v1290 = Vector::FusedMultiplyAdd(v1194, v1289, v1246);
        const Vector v1291 = (v1249 - v1248);
        const Vector v1292 = Vector::FusedMultiplyAdd(v1194, v1291, v1248);
        const Vector v1293 = (v1292 - v1290);
        const Vector v1294 = Vector::FusedMultiplyAdd(v1245, v1293, v1290);
        Vector v1295{};
        Vector v1296{};
        Vector v1297{};
        Vector v1298{};
        for (std::size_t v1299 = 0; v1299 < Size; ++v1299)
        {
            const size_t v1300 = (static_cast<size_t>(v1196[v1299]) + static_cast<size_t>(1));
            const size_t v1301 = (static_cast<size_t>(v1300) % static_cast<size_t>(1024));
            const Number v1330 = state.m_core.m_second.m_core.m_banks.m_right[v1299].m_levels[v1206[v1299]].m_table[v1196[v1299]][v1299];
            const Number v1332 = state.m_core.m_second.m_core.m_banks.m_right[v1299].m_levels[v1206[v1299]].m_table[v1301][v1299];
            const Number v1335 = state.m_core.m_second.m_core.m_banks.m_right[v1299].m_levels[v1207[v1299]].m_table[v1196[v1299]][v1299];
            const Number v1337 = state.m_core.m_second.m_core.m_banks.m_right[v1299].m_levels[v1207[v1299]].m_table[v1301][v1299];
            v1295[v1299] = v1330;
            v1296[v1299] = v1332;
            v1297[v1299] = v1335;
            v1298[v1299] = v1337;
        }

        const Vector v1338 = (v1296 - v1295);
        const Vector v1339 = Vector::FusedMultiplyAdd(v1194, v1338, v1295);
        const Vector v1340 = (v1298 - v1297);
        const Vector v1341 = Vector::FusedMultiplyAdd(v1194, v1340, v1297);
        const Vector v1342 = (v1341 - v1339);
        const Vector v1343 = Vector::FusedMultiplyAdd(v1245, v1342, v1339);
        const Vector v1344 = (v1343 - v1294);
        const Vector v1345 = Vector::FusedMultiplyAdd(v746, v1344, v1294);
        const Vector v1346 = (-v1345);
        const Vector v1347 = (v755 * input.m_second.m_crossModIndex);
        state.m_core.m_second.m_sample = v1346;
        state.m_core.m_second.m_frequency = v771;
        state.m_core.m_second.m_phaseMod = v1347;
        const Vector v1348 = (input.m_fade * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1349 = Math4096::Cos2pi(v1348);
        const Vector v1350 = (v1058 * v1349);
        const Vector v1351 = (v1348 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-24f : 0x18000000000000p-53)));
        const Vector v1352 = Math4096::Cos2pi(v1351);
        const Vector v1353 = (v1346 * v1352);
        const Vector v1354 = (v1350 + v1353);
        const Vector v1355 = state.m_core.m_reducer.m_amount;
        const bool v1357 = (input.m_bitCrushAmount != v1355);
        const bool v1358 = (v1357 == true);
        if (v1358)
        {
            const Vector v1359 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_bitCrushAmount);
            const Vector v1360 = (v1359 * v1359);
            const Vector v1361 = (v1360 * v1359);
            const Vector v1362 = v1359.Sqrt();
            const Vector v1363 = (v1361 * v1362);
            const Vector v1364 = (v1363 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x880000p-19f : 0x11000000000000p-48)));
            const Vector v1365 = (v1364 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1366 = (-v1365);
            const Vector v1367 = v1366.Exp2();
            const Vector v1368 = input.m_bitCrushAmount;
            state.m_core.m_reducer.m_amount = v1368;
            state.m_core.m_reducer.m_steps = v1367;
        }
        else
        {
        }

        const Vector v1369 = state.m_core.m_reducer.m_amount;
        const Vector v1370 = state.m_core.m_reducer.m_steps;
        const Vector v1371 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1369, v1370, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1372 = (v1354 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1373 = (v1372 / v1371);
        const Vector v1374 = v1373.Abs();
        const Vector v1375 = v1374.Floor();
        const Vector v1376 = (v1374 - v1375);
        const Vector v1377 = (v1375 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1378 = Vector::IfLess(v1376, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v1375, v1377);
        const Vector v1379 = (v1354 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1380 = (v1379 / v1371);
        const Vector v1381 = (-v1378);
        const Vector v1382 = Vector::IfLess(v1380, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1381, v1378);
        const Vector v1383 = (v1382 * v1371);
        const Vector v1384 = (v1383 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1385 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1369, v1384, v1354);
        const Vector v1386 = (v1058 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1387 = (v1386 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1388 = (v1346 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1389 = (v1388 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        Output output;
        output.m_sample = v1385;
        output.m_firstModulation = v1387;
        output.m_secondModulation = v1389;
        return output;
    }

};
