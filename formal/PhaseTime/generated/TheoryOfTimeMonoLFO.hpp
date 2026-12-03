#pragma once

// Generated from PhaseTime.TheoryOfTimeRuntime.processMono. Do not edit.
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
#include "MultiChannelNumber.hpp"

struct TheoryOfTimeMonoLFO
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct State
    {
        size_t m_size;
        float m_slope;
        float m_center;
        float m_totalWeight;
        std::array<float, 6> m_weights;
        std::array<float, 6> m_values;
        float m_holdAlpha;
        float m_heldValue;
        float m_heldOutput;
        float m_rawOutput;
        float m_output;
    };

    struct Input
    {
        size_t m_size;
        double m_masterPhase;
        std::array<double, 6> m_cycleRatio;
        float m_phaseShift;
        float m_mult;
        float m_minWaveMultLimit;
        std::array<float, 6> m_waveMultLimits;
        float m_attackFrac;
        float m_shape;
        float m_slope;
        float m_center;
        std::array<float, 6> m_externalWeights;
        float m_trig;
        float m_shFade;
        float m_amplitude;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const size_t v0 = state.m_size;
        const float v1 = state.m_slope;
        const float v2 = state.m_center;
        const bool v11 = (input.m_size == v0);
        const bool v12 = !v11;
        bool v15;
        if (v12)
        {
            v15 = true;
        }
        else
        {
            const bool v13 = (input.m_slope == v1);
            const bool v14 = !v13;
            v15 = v14;
        }

        bool v18;
        if (v15)
        {
            v18 = true;
        }
        else
        {
            const bool v16 = (input.m_center == v2);
            const bool v17 = !v16;
            v18 = v17;
        }

        const bool v19 = (v18 == true);
        if (v19)
        {
            const float v20 = static_cast<float>(input.m_size);
            const float v21 = (input.m_center * v20);
            const float v22 = (input.m_slope * v20);
            const bool v23 = (v22 < 0x800000p-24f);
            float v27;
            if (v23)
            {
                v27 = 0x800000p-22f;
            }
            else
            {
                const bool v24 = (v22 < 0x800000p-24f);
                float v25;
                if (v24)
                {
                    v25 = 0x800000p-24f;
                }
                else
                {
                    v25 = v22;
                }

                const float v26 = (1.0f / v25);
                v27 = v26;
            }

            const size_t v28 = input.m_size;
            [[maybe_unused]] float loop_v29;
            loop_v29 = 0.0f;
            for (std::size_t v30 = 0; v30 < v28; ++v30)
            {
                const float v31 = static_cast<float>(v30);
                const float v32 = (v31 - v21);
                const bool v33 = (v32 < 0.0f);
                float v39;
                if (v33)
                {
                    const float v34 = static_cast<float>(v30);
                    const float v35 = (v34 - v21);
                    const float v36 = (-v35);
                    v39 = v36;
                }
                else
                {
                    const float v37 = static_cast<float>(v30);
                    const float v38 = (v37 - v21);
                    v39 = v38;
                }

                const float v40 = (v39 - 0x800000p-25f);
                const bool v41 = (0.0f < v40);
                float v43;
                if (v41)
                {
                    const float v42 = (v39 - 0x800000p-25f);
                    v43 = v42;
                }
                else
                {
                    v43 = 0.0f;
                }

                const float v44 = (v43 * v27);
                const float v45 = (1.0f - v44);
                const bool v46 = (0.0f < v45);
                float v53;
                if (v46)
                {
                    const float v47 = (v39 - 0x800000p-25f);
                    const bool v48 = (0.0f < v47);
                    float v50;
                    if (v48)
                    {
                        const float v49 = (v39 - 0x800000p-25f);
                        v50 = v49;
                    }
                    else
                    {
                        v50 = 0.0f;
                    }

                    const float v51 = (v50 * v27);
                    const float v52 = (1.0f - v51);
                    v53 = v52;
                }
                else
                {
                    v53 = 0.0f;
                }

                const bool v54 = (v30 == 0);
                const bool v55 = (v54 == true);
                float v58;
                if (v55)
                {
                    const bool v56 = (v21 < 0x800000p-25f);
                    float v57;
                    if (v56)
                    {
                        v57 = 1.0f;
                    }
                    else
                    {
                        v57 = v53;
                    }

                    v58 = v57;
                }
                else
                {
                    v58 = v53;
                }

                const size_t v59 = (static_cast<size_t>(input.m_size) - static_cast<size_t>(1));
                const bool v60 = (v30 == v59);
                const bool v61 = (v60 == true);
                float v66;
                if (v61)
                {
                    const float v62 = static_cast<float>(input.m_size);
                    const float v63 = (v62 - 0x800000p-25f);
                    const bool v64 = (v21 < v63);
                    float v65;
                    if (v64)
                    {
                        v65 = v58;
                    }
                    else
                    {
                        v65 = 1.0f;
                    }

                    v66 = v65;
                }
                else
                {
                    v66 = v58;
                }

                state.m_weights[v30] = v66;
                const float v67 = (loop_v29 + v66);
                loop_v29 = v67;
            }

            const size_t v68 = input.m_size;
            const float v69 = input.m_slope;
            const float v70 = input.m_center;
            const float v71 = loop_v29;
            state.m_size = v68;
            state.m_slope = v69;
            state.m_center = v70;
            state.m_totalWeight = v71;
        }
        else
        {
        }

        const bool v72 = (input.m_size == 0);
        const bool v73 = !v72;
        const bool v74 = (v73 == true);
        if (v74)
        {
            const bool v75 = (input.m_mult < input.m_minWaveMultLimit);
            float v76;
            if (v75)
            {
                v76 = input.m_mult;
            }
            else
            {
                v76 = input.m_minWaveMultLimit;
            }

            const bool v77 = (v76 == input.m_mult);
            const bool v78 = !v77;
            const bool v79 = (v78 == true);
            if (v79)
            {
                const bool v80 = (0xffbe77p-24f < input.m_attackFrac);
                float v81;
                if (v80)
                {
                    v81 = 0xffbe77p-24f;
                }
                else
                {
                    v81 = input.m_attackFrac;
                }

                const bool v82 = (0x83126fp-33f < v81);
                float v85;
                if (v82)
                {
                    const bool v83 = (0xffbe77p-24f < input.m_attackFrac);
                    float v84;
                    if (v83)
                    {
                        v84 = 0xffbe77p-24f;
                    }
                    else
                    {
                        v84 = input.m_attackFrac;
                    }

                    v85 = v84;
                }
                else
                {
                    v85 = 0x83126fp-33f;
                }

                const double v86 = static_cast<double>(input.m_phaseShift);
                const float v87 = std::floor(input.m_mult);
                const float v88 = (input.m_mult - v87);
                const bool v89 = (0.0f < v88);
                float v90;
                if (v89)
                {
                    v90 = v88;
                }
                else
                {
                    v90 = 1.0f;
                }

                const float v91 = (1.0f / v90);
                const float v92 = (input.m_shape * 0x800000p-22f);
                const bool v93 = (1.0f < v92);
                float v95;
                if (v93)
                {
                    v95 = 1.0f;
                }
                else
                {
                    const float v94 = (input.m_shape * 0x800000p-22f);
                    v95 = v94;
                }

                const bool v96 = (0.0f < v95);
                float v101;
                if (v96)
                {
                    const float v97 = (input.m_shape * 0x800000p-22f);
                    const bool v98 = (1.0f < v97);
                    float v100;
                    if (v98)
                    {
                        v100 = 1.0f;
                    }
                    else
                    {
                        const float v99 = (input.m_shape * 0x800000p-22f);
                        v100 = v99;
                    }

                    v101 = v100;
                }
                else
                {
                    v101 = 0.0f;
                }

                const float v102 = (input.m_shape * 0x800000p-22f);
                const float v103 = (v102 - 1.0f);
                const bool v104 = (1.0f < v103);
                float v107;
                if (v104)
                {
                    v107 = 1.0f;
                }
                else
                {
                    const float v105 = (input.m_shape * 0x800000p-22f);
                    const float v106 = (v105 - 1.0f);
                    v107 = v106;
                }

                const bool v108 = (0.0f < v107);
                float v115;
                if (v108)
                {
                    const float v109 = (input.m_shape * 0x800000p-22f);
                    const float v110 = (v109 - 1.0f);
                    const bool v111 = (1.0f < v110);
                    float v114;
                    if (v111)
                    {
                        v114 = 1.0f;
                    }
                    else
                    {
                        const float v112 = (input.m_shape * 0x800000p-22f);
                        const float v113 = (v112 - 1.0f);
                        v114 = v113;
                    }

                    v115 = v114;
                }
                else
                {
                    v115 = 0.0f;
                }

                const float v116 = (1.0f - v101);
                const float v117 = (v101 - v115);
                const float v118 = (1.0f / v85);
                const float v119 = (1.0f - v85);
                const float v120 = (1.0f / v119);
                const bool v121 = (v115 == 0.0f);
                const bool v122 = !v121;
                const size_t v123 = input.m_size;
                [[maybe_unused]] float loop_v124;
                loop_v124 = 0.0f;
                for (std::size_t v125 = 0; v125 < v123; ++v125)
                {
                    const float v137 = state.m_weights[v125];
                    const bool v138 = (v137 == 0.0f);
                    const bool v139 = !v138;
                    const bool v140 = !v139;
                    const bool v141 = (v140 == true);
                    float v196;
                    if (v141)
                    {
                        v196 = loop_v124;
                    }
                    else
                    {
                        const bool v142 = (input.m_mult < input.m_waveMultLimits[v125]);
                        float v143;
                        if (v142)
                        {
                            v143 = input.m_mult;
                        }
                        else
                        {
                            v143 = input.m_waveMultLimits[v125];
                        }

                        const bool v144 = (v143 == input.m_mult);
                        const bool v145 = !v144;
                        const bool v146 = (v145 == true);
                        float v152;
                        float v153;
                        float v154;
                        float v155;
                        if (v146)
                        {
                            const float v147 = std::floor(v143);
                            const float v148 = (v143 - v147);
                            const bool v149 = (0.0f < v148);
                            float v150;
                            if (v149)
                            {
                                v150 = v148;
                            }
                            else
                            {
                                v150 = 1.0f;
                            }

                            const float v151 = (1.0f / v150);
                            v152 = v143;
                            v153 = v147;
                            v154 = v148;
                            v155 = v151;
                        }
                        else
                        {
                            v152 = input.m_mult;
                            v153 = v87;
                            v154 = v88;
                            v155 = v91;
                        }

                        const double v156 = (input.m_masterPhase * input.m_cycleRatio[v125]);
                        const double v157 = (v156 + v86);
                        const double v158 = (v157 + 0x18000000000000p-53);
                        const double v159 = (v156 + v86);
                        const double v160 = (v159 + 0x18000000000000p-53);
                        const double v161 = std::floor(v160);
                        const double v162 = (v158 - v161);
                        const float v163 = static_cast<float>(v162);
                        const float v164 = (v163 * v152);
                        const bool v165 = (v153 < v164);
                        float v170;
                        if (v165)
                        {
                            const float v166 = (v164 - v153);
                            const float v167 = (v166 * v155);
                            v170 = v167;
                        }
                        else
                        {
                            const float v168 = std::floor(v164);
                            const float v169 = (v164 - v168);
                            v170 = v169;
                        }

                        const bool v171 = (v153 < v164);
                        float v172;
                        if (v171)
                        {
                            v172 = v154;
                        }
                        else
                        {
                            v172 = 1.0f;
                        }

                        const float v173 = (v170 * v118);
                        const float v174 = (v170 - v85);
                        const float v175 = (v174 * v120);
                        const float v176 = (1.0f - v175);
                        const bool v177 = (v85 < v170);
                        float v178;
                        if (v177)
                        {
                            v178 = v176;
                        }
                        else
                        {
                            v178 = v173;
                        }

                        const float v179 = Math4096::CosPiUnit(MultiChannelNumber<float, 1>::Splat(v178))[0];
                        const float v180 = (1.0f - v179);
                        const float v181 = (v180 * 0x800000p-24f);
                        const bool v182 = (v122 == true);
                        float v186;
                        if (v182)
                        {
                            const float v183 = Math4096::SatNegCosPiUnit(MultiChannelNumber<float, 1>::Splat(v178))[0];
                            const float v184 = (1.0f + v183);
                            const float v185 = (v184 * 0x800000p-24f);
                            v186 = v185;
                        }
                        else
                        {
                            v186 = 0.0f;
                        }

                        const float v187 = (v178 * v116);
                        const float v188 = (v181 * v117);
                        const float v189 = (v187 + v188);
                        const float v190 = (v186 * v115);
                        const float v191 = (v189 + v190);
                        const float v192 = (v172 * v191);
                        state.m_values[v125] = v192;
                        const float v193 = (v192 * v137);
                        const float v194 = (v193 * input.m_externalWeights[v125]);
                        const float v195 = (loop_v124 + v194);
                        v196 = v195;
                    }

                    loop_v124 = v196;
                }

                const float v200 = state.m_totalWeight;
                const bool v208 = (0.0f < v200);
                float v209;
                if (v208)
                {
                    v209 = v200;
                }
                else
                {
                    v209 = 1.0f;
                }

                const float v210 = (loop_v124 / v209);
                const float v217 = state.m_holdAlpha;
                const float v218 = state.m_heldValue;
                const float v219 = state.m_heldOutput;
                const bool v222 = (0.0f < input.m_trig);
                float v223;
                if (v222)
                {
                    v223 = v210;
                }
                else
                {
                    v223 = v218;
                }

                const float v224 = (1.0f - v217);
                const float v225 = (v224 * v219);
                const float v226 = std::fma(v217, v223, v225);
                const float v227 = (v226 * input.m_shFade);
                const float v228 = (1.0f - input.m_shFade);
                const float v229 = (v210 * v228);
                const float v230 = (v227 + v229);
                const float v231 = (v230 * input.m_amplitude);
                const float v232 = (1.0f - input.m_amplitude);
                const float v233 = (v232 * 0x800000p-24f);
                const float v234 = (v231 + v233);
                state.m_heldValue = v223;
                state.m_heldOutput = v226;
                state.m_rawOutput = v230;
                state.m_output = v234;
            }
            else
            {
                const bool v235 = (0xffbe77p-24f < input.m_attackFrac);
                float v236;
                if (v235)
                {
                    v236 = 0xffbe77p-24f;
                }
                else
                {
                    v236 = input.m_attackFrac;
                }

                const bool v237 = (0x83126fp-33f < v236);
                float v240;
                if (v237)
                {
                    const bool v238 = (0xffbe77p-24f < input.m_attackFrac);
                    float v239;
                    if (v238)
                    {
                        v239 = 0xffbe77p-24f;
                    }
                    else
                    {
                        v239 = input.m_attackFrac;
                    }

                    v240 = v239;
                }
                else
                {
                    v240 = 0x83126fp-33f;
                }

                const double v241 = static_cast<double>(input.m_phaseShift);
                const float v242 = std::floor(input.m_mult);
                const float v243 = (input.m_mult - v242);
                const bool v244 = (0.0f < v243);
                float v245;
                if (v244)
                {
                    v245 = v243;
                }
                else
                {
                    v245 = 1.0f;
                }

                const float v246 = (1.0f / v245);
                const float v247 = (input.m_shape * 0x800000p-22f);
                const bool v248 = (1.0f < v247);
                float v250;
                if (v248)
                {
                    v250 = 1.0f;
                }
                else
                {
                    const float v249 = (input.m_shape * 0x800000p-22f);
                    v250 = v249;
                }

                const bool v251 = (0.0f < v250);
                float v256;
                if (v251)
                {
                    const float v252 = (input.m_shape * 0x800000p-22f);
                    const bool v253 = (1.0f < v252);
                    float v255;
                    if (v253)
                    {
                        v255 = 1.0f;
                    }
                    else
                    {
                        const float v254 = (input.m_shape * 0x800000p-22f);
                        v255 = v254;
                    }

                    v256 = v255;
                }
                else
                {
                    v256 = 0.0f;
                }

                const float v257 = (input.m_shape * 0x800000p-22f);
                const float v258 = (v257 - 1.0f);
                const bool v259 = (1.0f < v258);
                float v262;
                if (v259)
                {
                    v262 = 1.0f;
                }
                else
                {
                    const float v260 = (input.m_shape * 0x800000p-22f);
                    const float v261 = (v260 - 1.0f);
                    v262 = v261;
                }

                const bool v263 = (0.0f < v262);
                float v270;
                if (v263)
                {
                    const float v264 = (input.m_shape * 0x800000p-22f);
                    const float v265 = (v264 - 1.0f);
                    const bool v266 = (1.0f < v265);
                    float v269;
                    if (v266)
                    {
                        v269 = 1.0f;
                    }
                    else
                    {
                        const float v267 = (input.m_shape * 0x800000p-22f);
                        const float v268 = (v267 - 1.0f);
                        v269 = v268;
                    }

                    v270 = v269;
                }
                else
                {
                    v270 = 0.0f;
                }

                const float v271 = (1.0f - v256);
                const float v272 = (v256 - v270);
                const float v273 = (1.0f / v240);
                const float v274 = (1.0f - v240);
                const float v275 = (1.0f / v274);
                const bool v276 = (v270 == 0.0f);
                const bool v277 = !v276;
                const size_t v278 = input.m_size;
                [[maybe_unused]] float loop_v279;
                loop_v279 = 0.0f;
                for (std::size_t v280 = 0; v280 < v278; ++v280)
                {
                    const float v292 = state.m_weights[v280];
                    const bool v293 = (v292 == 0.0f);
                    const bool v294 = !v293;
                    const bool v295 = !v294;
                    const bool v296 = (v295 == true);
                    float v337;
                    if (v296)
                    {
                        v337 = loop_v279;
                    }
                    else
                    {
                        const double v297 = (input.m_masterPhase * input.m_cycleRatio[v280]);
                        const double v298 = (v297 + v241);
                        const double v299 = (v298 + 0x18000000000000p-53);
                        const double v300 = (v297 + v241);
                        const double v301 = (v300 + 0x18000000000000p-53);
                        const double v302 = std::floor(v301);
                        const double v303 = (v299 - v302);
                        const float v304 = static_cast<float>(v303);
                        const float v305 = (v304 * input.m_mult);
                        const bool v306 = (v242 < v305);
                        float v311;
                        if (v306)
                        {
                            const float v307 = (v305 - v242);
                            const float v308 = (v307 * v246);
                            v311 = v308;
                        }
                        else
                        {
                            const float v309 = std::floor(v305);
                            const float v310 = (v305 - v309);
                            v311 = v310;
                        }

                        const bool v312 = (v242 < v305);
                        float v313;
                        if (v312)
                        {
                            v313 = v243;
                        }
                        else
                        {
                            v313 = 1.0f;
                        }

                        const float v314 = (v311 * v273);
                        const float v315 = (v311 - v240);
                        const float v316 = (v315 * v275);
                        const float v317 = (1.0f - v316);
                        const bool v318 = (v240 < v311);
                        float v319;
                        if (v318)
                        {
                            v319 = v317;
                        }
                        else
                        {
                            v319 = v314;
                        }

                        const float v320 = Math4096::CosPiUnit(MultiChannelNumber<float, 1>::Splat(v319))[0];
                        const float v321 = (1.0f - v320);
                        const float v322 = (v321 * 0x800000p-24f);
                        const bool v323 = (v277 == true);
                        float v327;
                        if (v323)
                        {
                            const float v324 = Math4096::SatNegCosPiUnit(MultiChannelNumber<float, 1>::Splat(v319))[0];
                            const float v325 = (1.0f + v324);
                            const float v326 = (v325 * 0x800000p-24f);
                            v327 = v326;
                        }
                        else
                        {
                            v327 = 0.0f;
                        }

                        const float v328 = (v319 * v271);
                        const float v329 = (v322 * v272);
                        const float v330 = (v328 + v329);
                        const float v331 = (v327 * v270);
                        const float v332 = (v330 + v331);
                        const float v333 = (v313 * v332);
                        state.m_values[v280] = v333;
                        const float v334 = (v333 * v292);
                        const float v335 = (v334 * input.m_externalWeights[v280]);
                        const float v336 = (loop_v279 + v335);
                        v337 = v336;
                    }

                    loop_v279 = v337;
                }

                const float v341 = state.m_totalWeight;
                const bool v349 = (0.0f < v341);
                float v350;
                if (v349)
                {
                    v350 = v341;
                }
                else
                {
                    v350 = 1.0f;
                }

                const float v351 = (loop_v279 / v350);
                const float v358 = state.m_holdAlpha;
                const float v359 = state.m_heldValue;
                const float v360 = state.m_heldOutput;
                const bool v363 = (0.0f < input.m_trig);
                float v364;
                if (v363)
                {
                    v364 = v351;
                }
                else
                {
                    v364 = v359;
                }

                const float v365 = (1.0f - v358);
                const float v366 = (v365 * v360);
                const float v367 = std::fma(v358, v364, v366);
                const float v368 = (v367 * input.m_shFade);
                const float v369 = (1.0f - input.m_shFade);
                const float v370 = (v351 * v369);
                const float v371 = (v368 + v370);
                const float v372 = (v371 * input.m_amplitude);
                const float v373 = (1.0f - input.m_amplitude);
                const float v374 = (v373 * 0x800000p-24f);
                const float v375 = (v372 + v374);
                state.m_heldValue = v364;
                state.m_heldOutput = v367;
                state.m_rawOutput = v371;
                state.m_output = v375;
            }

        }
        else
        {
        }

    }

};
