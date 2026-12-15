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

        const Vector v747 = state.m_core.m_first.m_sample;
        const Vector v748 = state.m_core.m_second.m_sample;
        const Vector v749 = (input.m_baseFreq * input.m_detune);
        const Vector v750 = (input.m_baseFreq * input.m_offsetFreqFactor);
        const Vector v751 = (v750 / input.m_detune);
        const Vector v752 = (v749 * input.m_scalePerFrequency);
        const Vector v753 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v752);
        const Vector v754 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v753, v753, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v755 = state.m_core.m_first.m_core.m_controls.m_dKnob;
        const Vector v757 = state.m_core.m_first.m_core.m_controls.m_vKnob;
        const bool v759 = (input.m_first.m_knobs.m_dKnob != v755);
        const bool v760 = (v759 == true);
        [[maybe_unused]] Vector v778;
        if (v760)
        {
            const Vector v761 = (input.m_first.m_knobs.m_dKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v762 = Math4096::Cos2pi(v761);
            const Vector v763 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v762);
            const Vector v764 = (v763 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v765 = input.m_first.m_knobs.m_dKnob;
            state.m_core.m_first.m_core.m_controls.m_dKnob = v765;
            state.m_core.m_first.m_core.m_controls.m_d = v764;
            const bool v766 = (input.m_first.m_knobs.m_vKnob != v757);
            const bool v767 = (v766 == true);
            if (v767)
            {
                const Vector v768 = (input.m_first.m_knobs.m_vKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                const Vector v769 = input.m_first.m_knobs.m_vKnob;
                state.m_core.m_first.m_core.m_controls.m_vKnob = v769;
                state.m_core.m_first.m_core.m_controls.m_v = v768;
            }
            else
            {
            }

            v778 = v764;
        }
        else
        {
            const Vector v771 = state.m_core.m_first.m_core.m_controls.m_d;
            const bool v774 = (input.m_first.m_knobs.m_vKnob != v757);
            const bool v775 = (v774 == true);
            if (v775)
            {
                const Vector v776 = (input.m_first.m_knobs.m_vKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                const Vector v777 = input.m_first.m_knobs.m_vKnob;
                state.m_core.m_first.m_core.m_controls.m_vKnob = v777;
                state.m_core.m_first.m_core.m_controls.m_v = v776;
            }
            else
            {
            }

            v778 = v771;
        }

        const Vector v780 = state.m_core.m_first.m_core.m_controls.m_d;
        const Vector v782 = state.m_core.m_first.m_core.m_controls.m_v;
        const Vector v783 = state.m_core.m_first.m_core.m_clock.m_phase;
        const Vector v784 = (v783 + v749);
        const Vector v785 = v784.Floor();
        const Vector v786 = (v784 - v785);
        const Vector v787 = Vector::IfLess(v784, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v788 = Vector::IfLess(v784, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v784, v786);
        state.m_core.m_first.m_core.m_clock.m_phase = v788;
        const bool v789 = (v787 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v790 = (v789 == true);
        WideVector v798;
        if (v790)
        {
            const WideVector v791 = v787.template Convert<double>();
            const WideVector v792 = v786.template Convert<double>();
            const WideVector v793 = (-v792);
            const WideVector v794 = v749.template Convert<double>();
            const WideVector v795 = WideVector::IfLess(WideVector::Splat(0.0), v791, v793, WideVector::Splat(0.0));
            const WideVector v796 = WideVector::IfLess(WideVector::Splat(0.0), v791, v794, WideVector::Splat(1.0));
            const WideVector v797 = (v795 / v796);
            v798 = v797;
        }
        else
        {
            v798 = WideVector::Splat(0.0);
        }

        state.m_core.m_first.m_core.m_top.m_crossed = v787;
        state.m_core.m_first.m_core.m_top.m_offset = v798;
        state.m_core.m_first.m_core.m_dutyScale = v754;
        const Vector v799 = state.m_core.m_first.m_core.m_clock.m_phase;
        const Vector v800 = (v780 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v801 = (v800 * v754);
        const Vector v802 = (v801 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v803 = (input.m_first.m_crossModIndex * v748);
        const Vector v804 = (v799 + v803);
        const Vector v805 = v804.Floor();
        const Vector v806 = (v804 - v805);
        const Vector v807 = (v782 / v802);
        const Vector v808 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v782);
        const Vector v809 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v802);
        const Vector v810 = (v808 / v809);
        const Vector v811 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v802);
        const Vector v812 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v802);
        const Vector v813 = Vector::IfLess(v811, v802, v812, v802);
        const Vector v814 = (v813 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v815 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v802);
        const Vector v816 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v802);
        const Vector v817 = Vector::IfLess(v815, v802, v816, v802);
        const Vector v818 = (v817 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v819 = (v802 - v818);
        const Vector v820 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v802);
        const Vector v821 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v802);
        const Vector v822 = Vector::IfLess(v820, v802, v821, v802);
        const Vector v823 = (v822 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v824 = (v802 + v823);
        const Vector v825 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v802);
        const Vector v826 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v802);
        const Vector v827 = Vector::IfLess(v825, v802, v826, v802);
        const Vector v828 = (v827 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v829 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v828);
        const Vector v830 = (v807 * v806);
        const Vector v831 = (v806 - v802);
        const Vector v832 = (v810 * v831);
        const Vector v833 = (v782 + v832);
        const Vector v834 = (v806 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v835 = Vector::IfLess(v824, v806, v834, v806);
        const Vector v836 = (v835 - v802);
        const Vector v837 = Vector::IfLess(v814, v835, v836, v835);
        const Vector v838 = Vector::IfLess(v814, v835, v807, v810);
        const Vector v839 = (v810 - v807);
        const Vector v840 = (-v839);
        const Vector v841 = Vector::IfLess(v814, v835, v839, v840);
        const Vector v842 = Vector::IfLess(v814, v835, v782, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v843 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v802);
        const Vector v844 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v802);
        const Vector v845 = Vector::IfLess(v843, v802, v844, v802);
        const Vector v846 = (v845 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v847 = (v837 + v846);
        const Vector v848 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v802);
        const Vector v849 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v802);
        const Vector v850 = Vector::IfLess(v848, v802, v849, v802);
        const Vector v851 = (v850 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v852 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v802);
        const Vector v853 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v802);
        const Vector v854 = Vector::IfLess(v852, v802, v853, v802);
        const Vector v855 = (v854 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v856 = (v851 + v855);
        const Vector v857 = (v847 / v856);
        const Vector v858 = (v857 * v857);
        const Vector v859 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v802);
        const Vector v860 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v802);
        const Vector v861 = Vector::IfLess(v859, v802, v860, v802);
        const Vector v862 = (v861 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v863 = (v857 * v862);
        const Vector v864 = (v858 * v863);
        const Vector v865 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v857);
        const Vector v866 = (v864 * v865);
        const Vector v867 = Vector::FusedMultiplyAdd(v838, v837, v842);
        const Vector v868 = Vector::FusedMultiplyAdd(v841, v866, v867);
        const Vector v869 = (v868 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v870 = Vector::IfLess(v824, v806, v869, v868);
        const Vector v871 = Vector::IfLess(v806, v829, v833, v870);
        const Vector v872 = Vector::IfLess(v824, v806, v871, v870);
        const Vector v873 = Vector::IfLess(v806, v819, v830, v872);
        const Vector v874 = Vector::IfLess(v814, v806, v873, v870);
        const Vector v875 = v874.Floor();
        const Vector v876 = (v874 - v875);
        const Vector v877 = Vector::IfLess(v876, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v876, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v878 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v749, v749, input.m_maxFreq);
        const Vector v879 = (input.m_maxFreq / v878);
        const Vector v880 = v879.Log2();
        const Vector v881 = (input.m_first.m_harmonics * v880);
        const Vector v882 = v881.Exp2();
        const Vector v883 = (v882 * v749);
        const Vector v884 = (v877 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-13f : 0x10000000000000p-42)));
        const Vector v885 = v884.Floor();
        const Vector v886 = (v884 - v885);
        const MultiChannelNumber<std::uint32_t, Size> v887 = v885.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v888{};
        for (std::size_t v889 = 0; v889 < Size; ++v889)
        {
            const size_t v890 = (static_cast<size_t>(v887[v889]) % static_cast<size_t>(1024));
            v888[v889] = static_cast<std::uint32_t>(v890);
        }

        const Vector v891 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v749, v749, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v892 = (v883 / v891);
        const Vector v893 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v892, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v892);
        const Vector v894 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v749, v893, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)));
        const Vector v895 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v894, v894, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v896 = Vector::IfLess(v883, v749, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x804000p-14f : 0x10080000000000p-43)), v895);
        const MultiChannelNumber<std::uint32_t, Size> v897 = v896.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v898{};
        MultiChannelNumber<std::uint32_t, Size> v899{};
        MultiChannelNumber<std::uint32_t, Size> v900{};
        MultiChannelNumber<std::uint32_t, Size> v901{};
        MultiChannelNumber<std::uint32_t, Size> v902{};
        for (std::size_t v903 = 0; v903 < Size; ++v903)
        {
            const bool v904 = (v897[v903] < 513);
            size_t v926;
            size_t v927;
            size_t v928;
            size_t v929;
            size_t v930;
            if (v904)
            {
                const bool v905 = (input.m_bands.m_lookup[v897[v903]] < 24);
                size_t v909;
                if (v905)
                {
                    const size_t v906 = (static_cast<size_t>(input.m_bands.m_lookup[v897[v903]]) + static_cast<size_t>(1));
                    const bool v907 = (input.m_bands.m_components[v906] <= v897[v903]);
                    size_t v908;
                    if (v907)
                    {
                        v908 = v906;
                    }
                    else
                    {
                        v908 = input.m_bands.m_lookup[v897[v903]];
                    }

                    v909 = v908;
                }
                else
                {
                    v909 = input.m_bands.m_lookup[v897[v903]];
                }

                const bool v910 = (v909 < 24);
                size_t v922;
                size_t v923;
                size_t v924;
                size_t v925;
                if (v910)
                {
                    const size_t v911 = (static_cast<size_t>(v909) + static_cast<size_t>(1));
                    const bool v912 = (input.m_bands.m_components[v909] <= v897[v903]);
                    size_t v918;
                    size_t v919;
                    size_t v920;
                    size_t v921;
                    if (v912)
                    {
                        const bool v913 = (v897[v903] < input.m_bands.m_components[v911]);
                        size_t v914;
                        size_t v915;
                        size_t v916;
                        size_t v917;
                        if (v913)
                        {
                            v914 = v911;
                            v915 = input.m_bands.m_components[v909];
                            v916 = input.m_bands.m_components[v911];
                            v917 = 1;
                        }
                        else
                        {
                            v914 = 25;
                            v915 = 0;
                            v916 = 1;
                            v917 = 0;
                        }

                        v918 = v914;
                        v919 = v915;
                        v920 = v916;
                        v921 = v917;
                    }
                    else
                    {
                        v918 = 25;
                        v919 = 0;
                        v920 = 1;
                        v921 = 0;
                    }

                    v922 = v918;
                    v923 = v919;
                    v924 = v920;
                    v925 = v921;
                }
                else
                {
                    v922 = 25;
                    v923 = 0;
                    v924 = 1;
                    v925 = 0;
                }

                v926 = v909;
                v927 = v922;
                v928 = v923;
                v929 = v924;
                v930 = v925;
            }
            else
            {
                v926 = 25;
                v927 = 25;
                v928 = 0;
                v929 = 1;
                v930 = 0;
            }

            v898[v903] = static_cast<std::uint32_t>(v926);
            v899[v903] = static_cast<std::uint32_t>(v927);
            v900[v903] = static_cast<std::uint32_t>(v928);
            v901[v903] = static_cast<std::uint32_t>(v929);
            v902[v903] = static_cast<std::uint32_t>(v930);
        }

        const Vector v931 = v900.template Convert<Number>();
        const Vector v932 = v901.template Convert<Number>();
        const Vector v933 = (v895 - v931);
        const Vector v934 = (v932 - v931);
        const Vector v935 = (v933 / v934);
        const Vector v936 = v902.template Convert<Number>();
        const Vector v937 = (v935 * v936);
        Vector v938{};
        Vector v939{};
        Vector v940{};
        Vector v941{};
        for (std::size_t v942 = 0; v942 < Size; ++v942)
        {
            const size_t v943 = (static_cast<size_t>(v888[v942]) + static_cast<size_t>(1));
            const size_t v944 = (static_cast<size_t>(v943) % static_cast<size_t>(1024));
            const Number v973 = state.m_core.m_first.m_core.m_banks.m_left[v942].m_levels[v898[v942]].m_table[v888[v942]][v942];
            const Number v975 = state.m_core.m_first.m_core.m_banks.m_left[v942].m_levels[v898[v942]].m_table[v944][v942];
            const Number v978 = state.m_core.m_first.m_core.m_banks.m_left[v942].m_levels[v899[v942]].m_table[v888[v942]][v942];
            const Number v980 = state.m_core.m_first.m_core.m_banks.m_left[v942].m_levels[v899[v942]].m_table[v944][v942];
            v938[v942] = v973;
            v939[v942] = v975;
            v940[v942] = v978;
            v941[v942] = v980;
        }

        const Vector v981 = (v939 - v938);
        const Vector v982 = Vector::FusedMultiplyAdd(v886, v981, v938);
        const Vector v983 = (v941 - v940);
        const Vector v984 = Vector::FusedMultiplyAdd(v886, v983, v940);
        const Vector v985 = (v984 - v982);
        const Vector v986 = Vector::FusedMultiplyAdd(v937, v985, v982);
        Vector v987{};
        Vector v988{};
        Vector v989{};
        Vector v990{};
        for (std::size_t v991 = 0; v991 < Size; ++v991)
        {
            const size_t v992 = (static_cast<size_t>(v888[v991]) + static_cast<size_t>(1));
            const size_t v993 = (static_cast<size_t>(v992) % static_cast<size_t>(1024));
            const Number v1022 = state.m_core.m_first.m_core.m_banks.m_right[v991].m_levels[v898[v991]].m_table[v888[v991]][v991];
            const Number v1024 = state.m_core.m_first.m_core.m_banks.m_right[v991].m_levels[v898[v991]].m_table[v993][v991];
            const Number v1027 = state.m_core.m_first.m_core.m_banks.m_right[v991].m_levels[v899[v991]].m_table[v888[v991]][v991];
            const Number v1029 = state.m_core.m_first.m_core.m_banks.m_right[v991].m_levels[v899[v991]].m_table[v993][v991];
            v987[v991] = v1022;
            v988[v991] = v1024;
            v989[v991] = v1027;
            v990[v991] = v1029;
        }

        const Vector v1030 = (v988 - v987);
        const Vector v1031 = Vector::FusedMultiplyAdd(v886, v1030, v987);
        const Vector v1032 = (v990 - v989);
        const Vector v1033 = Vector::FusedMultiplyAdd(v886, v1032, v989);
        const Vector v1034 = (v1033 - v1031);
        const Vector v1035 = Vector::FusedMultiplyAdd(v937, v1034, v1031);
        const Vector v1036 = (v1035 - v986);
        const Vector v1037 = Vector::FusedMultiplyAdd(v375, v1036, v986);
        const Vector v1038 = (-v1037);
        const Vector v1039 = (input.m_first.m_crossModIndex * v748);
        state.m_core.m_first.m_sample = v1038;
        state.m_core.m_first.m_frequency = v749;
        state.m_core.m_first.m_phaseMod = v1039;
        const Vector v1040 = (v751 * input.m_scalePerFrequency);
        const Vector v1041 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1040);
        const Vector v1042 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1041, v1041, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v1043 = state.m_core.m_second.m_core.m_controls.m_dKnob;
        const Vector v1045 = state.m_core.m_second.m_core.m_controls.m_vKnob;
        const bool v1047 = (input.m_second.m_knobs.m_dKnob != v1043);
        const bool v1048 = (v1047 == true);
        [[maybe_unused]] Vector v1066;
        if (v1048)
        {
            const Vector v1049 = (input.m_second.m_knobs.m_dKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1050 = Math4096::Cos2pi(v1049);
            const Vector v1051 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1050);
            const Vector v1052 = (v1051 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1053 = input.m_second.m_knobs.m_dKnob;
            state.m_core.m_second.m_core.m_controls.m_dKnob = v1053;
            state.m_core.m_second.m_core.m_controls.m_d = v1052;
            const bool v1054 = (input.m_second.m_knobs.m_vKnob != v1045);
            const bool v1055 = (v1054 == true);
            if (v1055)
            {
                const Vector v1056 = (input.m_second.m_knobs.m_vKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                const Vector v1057 = input.m_second.m_knobs.m_vKnob;
                state.m_core.m_second.m_core.m_controls.m_vKnob = v1057;
                state.m_core.m_second.m_core.m_controls.m_v = v1056;
            }
            else
            {
            }

            v1066 = v1052;
        }
        else
        {
            const Vector v1059 = state.m_core.m_second.m_core.m_controls.m_d;
            const bool v1062 = (input.m_second.m_knobs.m_vKnob != v1045);
            const bool v1063 = (v1062 == true);
            if (v1063)
            {
                const Vector v1064 = (input.m_second.m_knobs.m_vKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                const Vector v1065 = input.m_second.m_knobs.m_vKnob;
                state.m_core.m_second.m_core.m_controls.m_vKnob = v1065;
                state.m_core.m_second.m_core.m_controls.m_v = v1064;
            }
            else
            {
            }

            v1066 = v1059;
        }

        const Vector v1068 = state.m_core.m_second.m_core.m_controls.m_d;
        const Vector v1070 = state.m_core.m_second.m_core.m_controls.m_v;
        const Vector v1071 = state.m_core.m_second.m_core.m_clock.m_phase;
        const Vector v1072 = (v1071 + v751);
        const Vector v1073 = v1072.Floor();
        const Vector v1074 = (v1072 - v1073);
        const Vector v1075 = Vector::IfLess(v1072, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1076 = Vector::IfLess(v1072, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1072, v1074);
        state.m_core.m_second.m_core.m_clock.m_phase = v1076;
        const bool v1077 = (v1075 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v1078 = (v1077 == true);
        WideVector v1086;
        if (v1078)
        {
            const WideVector v1079 = v1075.template Convert<double>();
            const WideVector v1080 = v1074.template Convert<double>();
            const WideVector v1081 = (-v1080);
            const WideVector v1082 = v751.template Convert<double>();
            const WideVector v1083 = WideVector::IfLess(WideVector::Splat(0.0), v1079, v1081, WideVector::Splat(0.0));
            const WideVector v1084 = WideVector::IfLess(WideVector::Splat(0.0), v1079, v1082, WideVector::Splat(1.0));
            const WideVector v1085 = (v1083 / v1084);
            v1086 = v1085;
        }
        else
        {
            v1086 = WideVector::Splat(0.0);
        }

        state.m_core.m_second.m_core.m_top.m_crossed = v1075;
        state.m_core.m_second.m_core.m_top.m_offset = v1086;
        state.m_core.m_second.m_core.m_dutyScale = v1042;
        const Vector v1087 = state.m_core.m_second.m_core.m_clock.m_phase;
        const Vector v1088 = (v1068 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1089 = (v1088 * v1042);
        const Vector v1090 = (v1089 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1091 = (v747 * input.m_second.m_crossModIndex);
        const Vector v1092 = (v1087 + v1091);
        const Vector v1093 = v1092.Floor();
        const Vector v1094 = (v1092 - v1093);
        const Vector v1095 = (v1070 / v1090);
        const Vector v1096 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1070);
        const Vector v1097 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1090);
        const Vector v1098 = (v1096 / v1097);
        const Vector v1099 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1090);
        const Vector v1100 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1090);
        const Vector v1101 = Vector::IfLess(v1099, v1090, v1100, v1090);
        const Vector v1102 = (v1101 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1103 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1090);
        const Vector v1104 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1090);
        const Vector v1105 = Vector::IfLess(v1103, v1090, v1104, v1090);
        const Vector v1106 = (v1105 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1107 = (v1090 - v1106);
        const Vector v1108 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1090);
        const Vector v1109 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1090);
        const Vector v1110 = Vector::IfLess(v1108, v1090, v1109, v1090);
        const Vector v1111 = (v1110 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1112 = (v1090 + v1111);
        const Vector v1113 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1090);
        const Vector v1114 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1090);
        const Vector v1115 = Vector::IfLess(v1113, v1090, v1114, v1090);
        const Vector v1116 = (v1115 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1117 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1116);
        const Vector v1118 = (v1095 * v1094);
        const Vector v1119 = (v1094 - v1090);
        const Vector v1120 = (v1098 * v1119);
        const Vector v1121 = (v1070 + v1120);
        const Vector v1122 = (v1094 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1123 = Vector::IfLess(v1112, v1094, v1122, v1094);
        const Vector v1124 = (v1123 - v1090);
        const Vector v1125 = Vector::IfLess(v1102, v1123, v1124, v1123);
        const Vector v1126 = Vector::IfLess(v1102, v1123, v1095, v1098);
        const Vector v1127 = (v1098 - v1095);
        const Vector v1128 = (-v1127);
        const Vector v1129 = Vector::IfLess(v1102, v1123, v1127, v1128);
        const Vector v1130 = Vector::IfLess(v1102, v1123, v1070, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v1131 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1090);
        const Vector v1132 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1090);
        const Vector v1133 = Vector::IfLess(v1131, v1090, v1132, v1090);
        const Vector v1134 = (v1133 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1135 = (v1125 + v1134);
        const Vector v1136 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1090);
        const Vector v1137 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1090);
        const Vector v1138 = Vector::IfLess(v1136, v1090, v1137, v1090);
        const Vector v1139 = (v1138 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1140 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1090);
        const Vector v1141 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1090);
        const Vector v1142 = Vector::IfLess(v1140, v1090, v1141, v1090);
        const Vector v1143 = (v1142 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1144 = (v1139 + v1143);
        const Vector v1145 = (v1135 / v1144);
        const Vector v1146 = (v1145 * v1145);
        const Vector v1147 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1090);
        const Vector v1148 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1090);
        const Vector v1149 = Vector::IfLess(v1147, v1090, v1148, v1090);
        const Vector v1150 = (v1149 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1151 = (v1145 * v1150);
        const Vector v1152 = (v1146 * v1151);
        const Vector v1153 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v1145);
        const Vector v1154 = (v1152 * v1153);
        const Vector v1155 = Vector::FusedMultiplyAdd(v1126, v1125, v1130);
        const Vector v1156 = Vector::FusedMultiplyAdd(v1129, v1154, v1155);
        const Vector v1157 = (v1156 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1158 = Vector::IfLess(v1112, v1094, v1157, v1156);
        const Vector v1159 = Vector::IfLess(v1094, v1117, v1121, v1158);
        const Vector v1160 = Vector::IfLess(v1112, v1094, v1159, v1158);
        const Vector v1161 = Vector::IfLess(v1094, v1107, v1118, v1160);
        const Vector v1162 = Vector::IfLess(v1102, v1094, v1161, v1158);
        const Vector v1163 = v1162.Floor();
        const Vector v1164 = (v1162 - v1163);
        const Vector v1165 = Vector::IfLess(v1164, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1164, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v1166 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v751, v751, input.m_maxFreq);
        const Vector v1167 = (input.m_maxFreq / v1166);
        const Vector v1168 = v1167.Log2();
        const Vector v1169 = (input.m_second.m_harmonics * v1168);
        const Vector v1170 = v1169.Exp2();
        const Vector v1171 = (v1170 * v751);
        const Vector v1172 = (v1165 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-13f : 0x10000000000000p-42)));
        const Vector v1173 = v1172.Floor();
        const Vector v1174 = (v1172 - v1173);
        const MultiChannelNumber<std::uint32_t, Size> v1175 = v1173.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v1176{};
        for (std::size_t v1177 = 0; v1177 < Size; ++v1177)
        {
            const size_t v1178 = (static_cast<size_t>(v1175[v1177]) % static_cast<size_t>(1024));
            v1176[v1177] = static_cast<std::uint32_t>(v1178);
        }

        const Vector v1179 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v751, v751, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1180 = (v1171 / v1179);
        const Vector v1181 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v1180, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v1180);
        const Vector v1182 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v751, v1181, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)));
        const Vector v1183 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1182, v1182, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v1184 = Vector::IfLess(v1171, v751, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x804000p-14f : 0x10080000000000p-43)), v1183);
        const MultiChannelNumber<std::uint32_t, Size> v1185 = v1184.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v1186{};
        MultiChannelNumber<std::uint32_t, Size> v1187{};
        MultiChannelNumber<std::uint32_t, Size> v1188{};
        MultiChannelNumber<std::uint32_t, Size> v1189{};
        MultiChannelNumber<std::uint32_t, Size> v1190{};
        for (std::size_t v1191 = 0; v1191 < Size; ++v1191)
        {
            const bool v1192 = (v1185[v1191] < 513);
            size_t v1214;
            size_t v1215;
            size_t v1216;
            size_t v1217;
            size_t v1218;
            if (v1192)
            {
                const bool v1193 = (input.m_bands.m_lookup[v1185[v1191]] < 24);
                size_t v1197;
                if (v1193)
                {
                    const size_t v1194 = (static_cast<size_t>(input.m_bands.m_lookup[v1185[v1191]]) + static_cast<size_t>(1));
                    const bool v1195 = (input.m_bands.m_components[v1194] <= v1185[v1191]);
                    size_t v1196;
                    if (v1195)
                    {
                        v1196 = v1194;
                    }
                    else
                    {
                        v1196 = input.m_bands.m_lookup[v1185[v1191]];
                    }

                    v1197 = v1196;
                }
                else
                {
                    v1197 = input.m_bands.m_lookup[v1185[v1191]];
                }

                const bool v1198 = (v1197 < 24);
                size_t v1210;
                size_t v1211;
                size_t v1212;
                size_t v1213;
                if (v1198)
                {
                    const size_t v1199 = (static_cast<size_t>(v1197) + static_cast<size_t>(1));
                    const bool v1200 = (input.m_bands.m_components[v1197] <= v1185[v1191]);
                    size_t v1206;
                    size_t v1207;
                    size_t v1208;
                    size_t v1209;
                    if (v1200)
                    {
                        const bool v1201 = (v1185[v1191] < input.m_bands.m_components[v1199]);
                        size_t v1202;
                        size_t v1203;
                        size_t v1204;
                        size_t v1205;
                        if (v1201)
                        {
                            v1202 = v1199;
                            v1203 = input.m_bands.m_components[v1197];
                            v1204 = input.m_bands.m_components[v1199];
                            v1205 = 1;
                        }
                        else
                        {
                            v1202 = 25;
                            v1203 = 0;
                            v1204 = 1;
                            v1205 = 0;
                        }

                        v1206 = v1202;
                        v1207 = v1203;
                        v1208 = v1204;
                        v1209 = v1205;
                    }
                    else
                    {
                        v1206 = 25;
                        v1207 = 0;
                        v1208 = 1;
                        v1209 = 0;
                    }

                    v1210 = v1206;
                    v1211 = v1207;
                    v1212 = v1208;
                    v1213 = v1209;
                }
                else
                {
                    v1210 = 25;
                    v1211 = 0;
                    v1212 = 1;
                    v1213 = 0;
                }

                v1214 = v1197;
                v1215 = v1210;
                v1216 = v1211;
                v1217 = v1212;
                v1218 = v1213;
            }
            else
            {
                v1214 = 25;
                v1215 = 25;
                v1216 = 0;
                v1217 = 1;
                v1218 = 0;
            }

            v1186[v1191] = static_cast<std::uint32_t>(v1214);
            v1187[v1191] = static_cast<std::uint32_t>(v1215);
            v1188[v1191] = static_cast<std::uint32_t>(v1216);
            v1189[v1191] = static_cast<std::uint32_t>(v1217);
            v1190[v1191] = static_cast<std::uint32_t>(v1218);
        }

        const Vector v1219 = v1188.template Convert<Number>();
        const Vector v1220 = v1189.template Convert<Number>();
        const Vector v1221 = (v1183 - v1219);
        const Vector v1222 = (v1220 - v1219);
        const Vector v1223 = (v1221 / v1222);
        const Vector v1224 = v1190.template Convert<Number>();
        const Vector v1225 = (v1223 * v1224);
        Vector v1226{};
        Vector v1227{};
        Vector v1228{};
        Vector v1229{};
        for (std::size_t v1230 = 0; v1230 < Size; ++v1230)
        {
            const size_t v1231 = (static_cast<size_t>(v1176[v1230]) + static_cast<size_t>(1));
            const size_t v1232 = (static_cast<size_t>(v1231) % static_cast<size_t>(1024));
            const Number v1261 = state.m_core.m_second.m_core.m_banks.m_left[v1230].m_levels[v1186[v1230]].m_table[v1176[v1230]][v1230];
            const Number v1263 = state.m_core.m_second.m_core.m_banks.m_left[v1230].m_levels[v1186[v1230]].m_table[v1232][v1230];
            const Number v1266 = state.m_core.m_second.m_core.m_banks.m_left[v1230].m_levels[v1187[v1230]].m_table[v1176[v1230]][v1230];
            const Number v1268 = state.m_core.m_second.m_core.m_banks.m_left[v1230].m_levels[v1187[v1230]].m_table[v1232][v1230];
            v1226[v1230] = v1261;
            v1227[v1230] = v1263;
            v1228[v1230] = v1266;
            v1229[v1230] = v1268;
        }

        const Vector v1269 = (v1227 - v1226);
        const Vector v1270 = Vector::FusedMultiplyAdd(v1174, v1269, v1226);
        const Vector v1271 = (v1229 - v1228);
        const Vector v1272 = Vector::FusedMultiplyAdd(v1174, v1271, v1228);
        const Vector v1273 = (v1272 - v1270);
        const Vector v1274 = Vector::FusedMultiplyAdd(v1225, v1273, v1270);
        Vector v1275{};
        Vector v1276{};
        Vector v1277{};
        Vector v1278{};
        for (std::size_t v1279 = 0; v1279 < Size; ++v1279)
        {
            const size_t v1280 = (static_cast<size_t>(v1176[v1279]) + static_cast<size_t>(1));
            const size_t v1281 = (static_cast<size_t>(v1280) % static_cast<size_t>(1024));
            const Number v1310 = state.m_core.m_second.m_core.m_banks.m_right[v1279].m_levels[v1186[v1279]].m_table[v1176[v1279]][v1279];
            const Number v1312 = state.m_core.m_second.m_core.m_banks.m_right[v1279].m_levels[v1186[v1279]].m_table[v1281][v1279];
            const Number v1315 = state.m_core.m_second.m_core.m_banks.m_right[v1279].m_levels[v1187[v1279]].m_table[v1176[v1279]][v1279];
            const Number v1317 = state.m_core.m_second.m_core.m_banks.m_right[v1279].m_levels[v1187[v1279]].m_table[v1281][v1279];
            v1275[v1279] = v1310;
            v1276[v1279] = v1312;
            v1277[v1279] = v1315;
            v1278[v1279] = v1317;
        }

        const Vector v1318 = (v1276 - v1275);
        const Vector v1319 = Vector::FusedMultiplyAdd(v1174, v1318, v1275);
        const Vector v1320 = (v1278 - v1277);
        const Vector v1321 = Vector::FusedMultiplyAdd(v1174, v1320, v1277);
        const Vector v1322 = (v1321 - v1319);
        const Vector v1323 = Vector::FusedMultiplyAdd(v1225, v1322, v1319);
        const Vector v1324 = (v1323 - v1274);
        const Vector v1325 = Vector::FusedMultiplyAdd(v746, v1324, v1274);
        const Vector v1326 = (-v1325);
        const Vector v1327 = (v747 * input.m_second.m_crossModIndex);
        state.m_core.m_second.m_sample = v1326;
        state.m_core.m_second.m_frequency = v751;
        state.m_core.m_second.m_phaseMod = v1327;
        const Vector v1328 = (input.m_fade * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v1329 = Math4096::Cos2pi(v1328);
        const Vector v1330 = (v1038 * v1329);
        const Vector v1331 = (v1328 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-24f : 0x18000000000000p-53)));
        const Vector v1332 = Math4096::Cos2pi(v1331);
        const Vector v1333 = (v1326 * v1332);
        const Vector v1334 = (v1330 + v1333);
        const Vector v1335 = state.m_core.m_reducer.m_amount;
        const bool v1337 = (input.m_bitCrushAmount != v1335);
        const bool v1338 = (v1337 == true);
        if (v1338)
        {
            const Vector v1339 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_bitCrushAmount);
            const Vector v1340 = (v1339 * v1339);
            const Vector v1341 = (v1340 * v1339);
            const Vector v1342 = v1339.Sqrt();
            const Vector v1343 = (v1341 * v1342);
            const Vector v1344 = (v1343 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x880000p-19f : 0x11000000000000p-48)));
            const Vector v1345 = (v1344 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1346 = (-v1345);
            const Vector v1347 = v1346.Exp2();
            const Vector v1348 = input.m_bitCrushAmount;
            state.m_core.m_reducer.m_amount = v1348;
            state.m_core.m_reducer.m_steps = v1347;
        }
        else
        {
        }

        const Vector v1349 = state.m_core.m_reducer.m_amount;
        const Vector v1350 = state.m_core.m_reducer.m_steps;
        const Vector v1351 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1349, v1350, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1352 = (v1334 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1353 = (v1352 / v1351);
        const Vector v1354 = v1353.Abs();
        const Vector v1355 = v1354.Floor();
        const Vector v1356 = (v1354 - v1355);
        const Vector v1357 = (v1355 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1358 = Vector::IfLess(v1356, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v1355, v1357);
        const Vector v1359 = (v1334 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1360 = (v1359 / v1351);
        const Vector v1361 = (-v1358);
        const Vector v1362 = Vector::IfLess(v1360, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1361, v1358);
        const Vector v1363 = (v1362 * v1351);
        const Vector v1364 = (v1363 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v1365 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1349, v1364, v1334);
        const Vector v1366 = (v1038 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1367 = (v1366 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1368 = (v1326 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1369 = (v1368 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        Output output;
        output.m_sample = v1365;
        output.m_firstModulation = v1367;
        output.m_secondModulation = v1369;
        return output;
    }

};
