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
        double m_mixOutput;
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
        double m_phaseTravel;
        double m_maxSlewCycles;
        size_t m_slewDoublings;
        double m_slewStepScale;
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
        const bool v12 = (input.m_size == v0);
        const bool v13 = !v12;
        bool v16;
        if (v13)
        {
            v16 = true;
        }
        else
        {
            const bool v14 = (input.m_slope == v1);
            const bool v15 = !v14;
            v16 = v15;
        }

        bool v19;
        if (v16)
        {
            v19 = true;
        }
        else
        {
            const bool v17 = (input.m_center == v2);
            const bool v18 = !v17;
            v19 = v18;
        }

        const bool v20 = (v19 == true);
        if (v20)
        {
            const float v21 = static_cast<float>(input.m_size);
            const float v22 = (input.m_center * v21);
            const float v23 = (input.m_slope * v21);
            const bool v24 = (v23 < 0x800000p-24f);
            float v28;
            if (v24)
            {
                v28 = 0x800000p-22f;
            }
            else
            {
                const bool v25 = (v23 < 0x800000p-24f);
                float v26;
                if (v25)
                {
                    v26 = 0x800000p-24f;
                }
                else
                {
                    v26 = v23;
                }

                const float v27 = (1.0f / v26);
                v28 = v27;
            }

            const size_t v29 = input.m_size;
            [[maybe_unused]] float loop_v30;
            loop_v30 = 0.0f;
            for (std::size_t v31 = 0; v31 < v29; ++v31)
            {
                const float v32 = static_cast<float>(v31);
                const float v33 = (v32 - v22);
                const bool v34 = (v33 < 0.0f);
                float v40;
                if (v34)
                {
                    const float v35 = static_cast<float>(v31);
                    const float v36 = (v35 - v22);
                    const float v37 = (-v36);
                    v40 = v37;
                }
                else
                {
                    const float v38 = static_cast<float>(v31);
                    const float v39 = (v38 - v22);
                    v40 = v39;
                }

                const float v41 = (v40 - 0x800000p-25f);
                const bool v42 = (0.0f < v41);
                float v44;
                if (v42)
                {
                    const float v43 = (v40 - 0x800000p-25f);
                    v44 = v43;
                }
                else
                {
                    v44 = 0.0f;
                }

                const float v45 = (v44 * v28);
                const float v46 = (1.0f - v45);
                const bool v47 = (0.0f < v46);
                float v54;
                if (v47)
                {
                    const float v48 = (v40 - 0x800000p-25f);
                    const bool v49 = (0.0f < v48);
                    float v51;
                    if (v49)
                    {
                        const float v50 = (v40 - 0x800000p-25f);
                        v51 = v50;
                    }
                    else
                    {
                        v51 = 0.0f;
                    }

                    const float v52 = (v51 * v28);
                    const float v53 = (1.0f - v52);
                    v54 = v53;
                }
                else
                {
                    v54 = 0.0f;
                }

                const bool v55 = (v31 == 0);
                const bool v56 = (v55 == true);
                float v59;
                if (v56)
                {
                    const bool v57 = (v22 < 0x800000p-25f);
                    float v58;
                    if (v57)
                    {
                        v58 = 1.0f;
                    }
                    else
                    {
                        v58 = v54;
                    }

                    v59 = v58;
                }
                else
                {
                    v59 = v54;
                }

                const size_t v60 = (static_cast<size_t>(input.m_size) - static_cast<size_t>(1));
                const bool v61 = (v31 == v60);
                const bool v62 = (v61 == true);
                float v67;
                if (v62)
                {
                    const float v63 = static_cast<float>(input.m_size);
                    const float v64 = (v63 - 0x800000p-25f);
                    const bool v65 = (v22 < v64);
                    float v66;
                    if (v65)
                    {
                        v66 = v59;
                    }
                    else
                    {
                        v66 = 1.0f;
                    }

                    v67 = v66;
                }
                else
                {
                    v67 = v59;
                }

                state.m_weights[v31] = v67;
                const float v68 = (loop_v30 + v67);
                loop_v30 = v68;
            }

            const size_t v69 = input.m_size;
            const float v70 = input.m_slope;
            const float v71 = input.m_center;
            const float v72 = loop_v30;
            state.m_size = v69;
            state.m_slope = v70;
            state.m_center = v71;
            state.m_totalWeight = v72;
        }
        else
        {
        }

        const bool v73 = (input.m_size == 0);
        const bool v74 = !v73;
        const bool v75 = (v74 == true);
        if (v75)
        {
            const bool v76 = (input.m_mult < input.m_minWaveMultLimit);
            float v77;
            if (v76)
            {
                v77 = input.m_mult;
            }
            else
            {
                v77 = input.m_minWaveMultLimit;
            }

            const bool v78 = (v77 == input.m_mult);
            const bool v79 = !v78;
            const bool v80 = (v79 == true);
            if (v80)
            {
                const bool v81 = (0xffbe77p-24f < input.m_attackFrac);
                float v82;
                if (v81)
                {
                    v82 = 0xffbe77p-24f;
                }
                else
                {
                    v82 = input.m_attackFrac;
                }

                const bool v83 = (0x83126fp-33f < v82);
                float v86;
                if (v83)
                {
                    const bool v84 = (0xffbe77p-24f < input.m_attackFrac);
                    float v85;
                    if (v84)
                    {
                        v85 = 0xffbe77p-24f;
                    }
                    else
                    {
                        v85 = input.m_attackFrac;
                    }

                    v86 = v85;
                }
                else
                {
                    v86 = 0x83126fp-33f;
                }

                const double v87 = static_cast<double>(input.m_phaseShift);
                const float v88 = std::floor(input.m_mult);
                const float v89 = (input.m_mult - v88);
                const bool v90 = (0.0f < v89);
                float v91;
                if (v90)
                {
                    v91 = v89;
                }
                else
                {
                    v91 = 1.0f;
                }

                const float v92 = (1.0f / v91);
                const float v93 = (input.m_shape * 0x800000p-22f);
                const bool v94 = (1.0f < v93);
                float v96;
                if (v94)
                {
                    v96 = 1.0f;
                }
                else
                {
                    const float v95 = (input.m_shape * 0x800000p-22f);
                    v96 = v95;
                }

                const bool v97 = (0.0f < v96);
                float v102;
                if (v97)
                {
                    const float v98 = (input.m_shape * 0x800000p-22f);
                    const bool v99 = (1.0f < v98);
                    float v101;
                    if (v99)
                    {
                        v101 = 1.0f;
                    }
                    else
                    {
                        const float v100 = (input.m_shape * 0x800000p-22f);
                        v101 = v100;
                    }

                    v102 = v101;
                }
                else
                {
                    v102 = 0.0f;
                }

                const float v103 = (input.m_shape * 0x800000p-22f);
                const float v104 = (v103 - 1.0f);
                const bool v105 = (1.0f < v104);
                float v108;
                if (v105)
                {
                    v108 = 1.0f;
                }
                else
                {
                    const float v106 = (input.m_shape * 0x800000p-22f);
                    const float v107 = (v106 - 1.0f);
                    v108 = v107;
                }

                const bool v109 = (0.0f < v108);
                float v116;
                if (v109)
                {
                    const float v110 = (input.m_shape * 0x800000p-22f);
                    const float v111 = (v110 - 1.0f);
                    const bool v112 = (1.0f < v111);
                    float v115;
                    if (v112)
                    {
                        v115 = 1.0f;
                    }
                    else
                    {
                        const float v113 = (input.m_shape * 0x800000p-22f);
                        const float v114 = (v113 - 1.0f);
                        v115 = v114;
                    }

                    v116 = v115;
                }
                else
                {
                    v116 = 0.0f;
                }

                const float v117 = (1.0f - v102);
                const float v118 = (v102 - v116);
                const float v119 = (1.0f / v86);
                const float v120 = (1.0f - v86);
                const float v121 = (1.0f / v120);
                const bool v122 = (v116 == 0.0f);
                const bool v123 = !v122;
                const size_t v124 = input.m_size;
                struct loop_v125_Type
                {
                    float m_signal;
                    double m_maxSpeed;
                };

                [[maybe_unused]] loop_v125_Type loop_v125;
                loop_v125.m_signal = 0.0f;
                loop_v125.m_maxSpeed = 0.0;
                for (std::size_t v126 = 0; v126 < v124; ++v126)
                {
                    const float v139 = state.m_weights[v126];
                    const bool v140 = (v139 == 0.0f);
                    const bool v141 = !v140;
                    const bool v142 = !v141;
                    const bool v143 = (v142 == true);
                    float v205;
                    double v206;
                    if (v143)
                    {
                        v205 = loop_v125.m_signal;
                        v206 = loop_v125.m_maxSpeed;
                    }
                    else
                    {
                        const bool v144 = (input.m_mult < input.m_waveMultLimits[v126]);
                        float v145;
                        if (v144)
                        {
                            v145 = input.m_mult;
                        }
                        else
                        {
                            v145 = input.m_waveMultLimits[v126];
                        }

                        const bool v146 = (v145 == input.m_mult);
                        const bool v147 = !v146;
                        const bool v148 = (v147 == true);
                        float v154;
                        float v155;
                        float v156;
                        float v157;
                        if (v148)
                        {
                            const float v149 = std::floor(v145);
                            const float v150 = (v145 - v149);
                            const bool v151 = (0.0f < v150);
                            float v152;
                            if (v151)
                            {
                                v152 = v150;
                            }
                            else
                            {
                                v152 = 1.0f;
                            }

                            const float v153 = (1.0f / v152);
                            v154 = v145;
                            v155 = v149;
                            v156 = v150;
                            v157 = v153;
                        }
                        else
                        {
                            v154 = input.m_mult;
                            v155 = v88;
                            v156 = v89;
                            v157 = v92;
                        }

                        const double v158 = (input.m_masterPhase * input.m_cycleRatio[v126]);
                        const double v159 = (v158 + v87);
                        const double v160 = (v159 + 0x18000000000000p-53);
                        const double v161 = (v158 + v87);
                        const double v162 = (v161 + 0x18000000000000p-53);
                        const double v163 = std::floor(v162);
                        const double v164 = (v160 - v163);
                        const float v165 = static_cast<float>(v164);
                        const float v166 = (v165 * v154);
                        const bool v167 = (v155 < v166);
                        float v172;
                        if (v167)
                        {
                            const float v168 = (v166 - v155);
                            const float v169 = (v168 * v157);
                            v172 = v169;
                        }
                        else
                        {
                            const float v170 = std::floor(v166);
                            const float v171 = (v166 - v170);
                            v172 = v171;
                        }

                        const bool v173 = (v155 < v166);
                        float v174;
                        if (v173)
                        {
                            v174 = v156;
                        }
                        else
                        {
                            v174 = 1.0f;
                        }

                        const float v175 = (v172 * v119);
                        const float v176 = (v172 - v86);
                        const float v177 = (v176 * v121);
                        const float v178 = (1.0f - v177);
                        const bool v179 = (v86 < v172);
                        float v180;
                        if (v179)
                        {
                            v180 = v178;
                        }
                        else
                        {
                            v180 = v175;
                        }

                        const float v181 = Math4096::CosPiUnit(MultiChannelNumber<float, 1>::Splat(v180))[0];
                        const float v182 = (1.0f - v181);
                        const float v183 = (v182 * 0x800000p-24f);
                        const bool v184 = (v123 == true);
                        float v188;
                        if (v184)
                        {
                            const float v185 = Math4096::SatNegCosPiUnit(MultiChannelNumber<float, 1>::Splat(v180))[0];
                            const float v186 = (1.0f + v185);
                            const float v187 = (v186 * 0x800000p-24f);
                            v188 = v187;
                        }
                        else
                        {
                            v188 = 0.0f;
                        }

                        const float v189 = (v180 * v117);
                        const float v190 = (v183 * v118);
                        const float v191 = (v189 + v190);
                        const float v192 = (v188 * v116);
                        const float v193 = (v191 + v192);
                        const float v194 = (v174 * v193);
                        const double v195 = static_cast<double>(v145);
                        const double v196 = (input.m_cycleRatio[v126] * v195);
                        state.m_values[v126] = v194;
                        const float v197 = (v194 * v139);
                        const float v198 = (v197 * input.m_externalWeights[v126]);
                        const float v199 = (loop_v125.m_signal + v198);
                        const double v200 = static_cast<double>(v139);
                        const bool v201 = (0.0 < v200);
                        double v204;
                        if (v201)
                        {
                            const bool v202 = (loop_v125.m_maxSpeed < v196);
                            double v203;
                            if (v202)
                            {
                                v203 = v196;
                            }
                            else
                            {
                                v203 = loop_v125.m_maxSpeed;
                            }

                            v204 = v203;
                        }
                        else
                        {
                            v204 = loop_v125.m_maxSpeed;
                        }

                        v205 = v199;
                        v206 = v204;
                    }

                    loop_v125.m_signal = v205;
                    loop_v125.m_maxSpeed = v206;
                }

                const float v210 = state.m_totalWeight;
                const bool v219 = (0.0f < v210);
                float v220;
                if (v219)
                {
                    v220 = v210;
                }
                else
                {
                    v220 = 1.0f;
                }

                const float v221 = (loop_v125.m_signal / v220);
                const double v228 = state.m_mixOutput;
                const float v229 = state.m_holdAlpha;
                const float v230 = state.m_heldValue;
                const float v231 = state.m_heldOutput;
                const double v234 = (0x10000000000000p-49 * loop_v125.m_maxSpeed);
                const double v235 = (v234 * input.m_phaseTravel);
                const bool v236 = (v235 < input.m_maxSlewCycles);
                double v239;
                if (v236)
                {
                    const double v237 = (0x10000000000000p-49 * loop_v125.m_maxSpeed);
                    const double v238 = (v237 * input.m_phaseTravel);
                    v239 = v238;
                }
                else
                {
                    v239 = input.m_maxSlewCycles;
                }

                const double v240 = (v239 * input.m_slewStepScale);
                const float v241 = static_cast<float>(v240);
                const float v242 = (1.0f / 0xb40000p-14f);
                const float v243 = (-v242);
                const float v244 = (v241 * 0xc90fdbp-21f);
                const float v245 = (1.0f / 0xf00000p-17f);
                const float v246 = std::fma(v243, v244, v245);
                const float v247 = (v241 * 0xc90fdbp-21f);
                const float v248 = (1.0f / 0xc00000p-19f);
                const float v249 = (-v248);
                const float v250 = std::fma(v246, v247, v249);
                const float v251 = (v241 * 0xc90fdbp-21f);
                const float v252 = (1.0f / 0xc00000p-21f);
                const float v253 = std::fma(v250, v251, v252);
                const float v254 = (v241 * 0xc90fdbp-21f);
                const float v255 = (1.0f / 0x800000p-22f);
                const float v256 = (-v255);
                const float v257 = std::fma(v253, v254, v256);
                const float v258 = (v241 * 0xc90fdbp-21f);
                const float v259 = (v241 * 0xc90fdbp-21f);
                const float v260 = std::fma(v257, v259, 1.0f);
                const float v261 = (v258 * v260);
                const size_t v262 = input.m_slewDoublings;
                [[maybe_unused]] float loop_v263;
                loop_v263 = v261;
                for (std::size_t v264 = 0; v264 < v262; ++v264)
                {
                    const float v265 = (0x800000p-22f - loop_v263);
                    const float v266 = (loop_v263 * v265);
                    loop_v263 = v266;
                }

                const double v267 = static_cast<double>(loop_v263);
                const double v268 = static_cast<double>(v221);
                const double v269 = (1.0 - v267);
                const double v270 = (v269 * v228);
                const double v271 = std::fma(v267, v268, v270);
                const bool v272 = (0.0f < input.m_trig);
                float v274;
                if (v272)
                {
                    const float v273 = static_cast<float>(v271);
                    v274 = v273;
                }
                else
                {
                    v274 = v230;
                }

                const float v275 = (1.0f - v229);
                const float v276 = (v275 * v231);
                const float v277 = std::fma(v229, v274, v276);
                const float v278 = (v277 * input.m_shFade);
                const float v279 = static_cast<float>(v271);
                const float v280 = (1.0f - input.m_shFade);
                const float v281 = (v279 * v280);
                const float v282 = (v278 + v281);
                const float v283 = (v282 * input.m_amplitude);
                const float v284 = (1.0f - input.m_amplitude);
                const float v285 = (v284 * 0x800000p-24f);
                const float v286 = (v283 + v285);
                state.m_mixOutput = v271;
                state.m_heldValue = v274;
                state.m_heldOutput = v277;
                state.m_rawOutput = v282;
                state.m_output = v286;
            }
            else
            {
                const bool v287 = (0xffbe77p-24f < input.m_attackFrac);
                float v288;
                if (v287)
                {
                    v288 = 0xffbe77p-24f;
                }
                else
                {
                    v288 = input.m_attackFrac;
                }

                const bool v289 = (0x83126fp-33f < v288);
                float v292;
                if (v289)
                {
                    const bool v290 = (0xffbe77p-24f < input.m_attackFrac);
                    float v291;
                    if (v290)
                    {
                        v291 = 0xffbe77p-24f;
                    }
                    else
                    {
                        v291 = input.m_attackFrac;
                    }

                    v292 = v291;
                }
                else
                {
                    v292 = 0x83126fp-33f;
                }

                const double v293 = static_cast<double>(input.m_phaseShift);
                const float v294 = std::floor(input.m_mult);
                const float v295 = (input.m_mult - v294);
                const bool v296 = (0.0f < v295);
                float v297;
                if (v296)
                {
                    v297 = v295;
                }
                else
                {
                    v297 = 1.0f;
                }

                const float v298 = (1.0f / v297);
                const float v299 = (input.m_shape * 0x800000p-22f);
                const bool v300 = (1.0f < v299);
                float v302;
                if (v300)
                {
                    v302 = 1.0f;
                }
                else
                {
                    const float v301 = (input.m_shape * 0x800000p-22f);
                    v302 = v301;
                }

                const bool v303 = (0.0f < v302);
                float v308;
                if (v303)
                {
                    const float v304 = (input.m_shape * 0x800000p-22f);
                    const bool v305 = (1.0f < v304);
                    float v307;
                    if (v305)
                    {
                        v307 = 1.0f;
                    }
                    else
                    {
                        const float v306 = (input.m_shape * 0x800000p-22f);
                        v307 = v306;
                    }

                    v308 = v307;
                }
                else
                {
                    v308 = 0.0f;
                }

                const float v309 = (input.m_shape * 0x800000p-22f);
                const float v310 = (v309 - 1.0f);
                const bool v311 = (1.0f < v310);
                float v314;
                if (v311)
                {
                    v314 = 1.0f;
                }
                else
                {
                    const float v312 = (input.m_shape * 0x800000p-22f);
                    const float v313 = (v312 - 1.0f);
                    v314 = v313;
                }

                const bool v315 = (0.0f < v314);
                float v322;
                if (v315)
                {
                    const float v316 = (input.m_shape * 0x800000p-22f);
                    const float v317 = (v316 - 1.0f);
                    const bool v318 = (1.0f < v317);
                    float v321;
                    if (v318)
                    {
                        v321 = 1.0f;
                    }
                    else
                    {
                        const float v319 = (input.m_shape * 0x800000p-22f);
                        const float v320 = (v319 - 1.0f);
                        v321 = v320;
                    }

                    v322 = v321;
                }
                else
                {
                    v322 = 0.0f;
                }

                const float v323 = (1.0f - v308);
                const float v324 = (v308 - v322);
                const float v325 = (1.0f / v292);
                const float v326 = (1.0f - v292);
                const float v327 = (1.0f / v326);
                const bool v328 = (v322 == 0.0f);
                const bool v329 = !v328;
                const size_t v330 = input.m_size;
                struct loop_v331_Type
                {
                    float m_signal;
                    double m_maxSpeed;
                };

                [[maybe_unused]] loop_v331_Type loop_v331;
                loop_v331.m_signal = 0.0f;
                loop_v331.m_maxSpeed = 0.0;
                for (std::size_t v332 = 0; v332 < v330; ++v332)
                {
                    const float v345 = state.m_weights[v332];
                    const bool v346 = (v345 == 0.0f);
                    const bool v347 = !v346;
                    const bool v348 = !v347;
                    const bool v349 = (v348 == true);
                    float v395;
                    double v396;
                    if (v349)
                    {
                        v395 = loop_v331.m_signal;
                        v396 = loop_v331.m_maxSpeed;
                    }
                    else
                    {
                        const double v350 = (input.m_masterPhase * input.m_cycleRatio[v332]);
                        const double v351 = (v350 + v293);
                        const double v352 = (v351 + 0x18000000000000p-53);
                        const double v353 = (v350 + v293);
                        const double v354 = (v353 + 0x18000000000000p-53);
                        const double v355 = std::floor(v354);
                        const double v356 = (v352 - v355);
                        const float v357 = static_cast<float>(v356);
                        const float v358 = (v357 * input.m_mult);
                        const bool v359 = (v294 < v358);
                        float v364;
                        if (v359)
                        {
                            const float v360 = (v358 - v294);
                            const float v361 = (v360 * v298);
                            v364 = v361;
                        }
                        else
                        {
                            const float v362 = std::floor(v358);
                            const float v363 = (v358 - v362);
                            v364 = v363;
                        }

                        const bool v365 = (v294 < v358);
                        float v366;
                        if (v365)
                        {
                            v366 = v295;
                        }
                        else
                        {
                            v366 = 1.0f;
                        }

                        const float v367 = (v364 * v325);
                        const float v368 = (v364 - v292);
                        const float v369 = (v368 * v327);
                        const float v370 = (1.0f - v369);
                        const bool v371 = (v292 < v364);
                        float v372;
                        if (v371)
                        {
                            v372 = v370;
                        }
                        else
                        {
                            v372 = v367;
                        }

                        const float v373 = Math4096::CosPiUnit(MultiChannelNumber<float, 1>::Splat(v372))[0];
                        const float v374 = (1.0f - v373);
                        const float v375 = (v374 * 0x800000p-24f);
                        const bool v376 = (v329 == true);
                        float v380;
                        if (v376)
                        {
                            const float v377 = Math4096::SatNegCosPiUnit(MultiChannelNumber<float, 1>::Splat(v372))[0];
                            const float v378 = (1.0f + v377);
                            const float v379 = (v378 * 0x800000p-24f);
                            v380 = v379;
                        }
                        else
                        {
                            v380 = 0.0f;
                        }

                        const float v381 = (v372 * v323);
                        const float v382 = (v375 * v324);
                        const float v383 = (v381 + v382);
                        const float v384 = (v380 * v322);
                        const float v385 = (v383 + v384);
                        const float v386 = (v366 * v385);
                        state.m_values[v332] = v386;
                        const float v387 = (v386 * v345);
                        const float v388 = (v387 * input.m_externalWeights[v332]);
                        const float v389 = (loop_v331.m_signal + v388);
                        const double v390 = static_cast<double>(v345);
                        const bool v391 = (0.0 < v390);
                        double v394;
                        if (v391)
                        {
                            const bool v392 = (loop_v331.m_maxSpeed < input.m_cycleRatio[v332]);
                            double v393;
                            if (v392)
                            {
                                v393 = input.m_cycleRatio[v332];
                            }
                            else
                            {
                                v393 = loop_v331.m_maxSpeed;
                            }

                            v394 = v393;
                        }
                        else
                        {
                            v394 = loop_v331.m_maxSpeed;
                        }

                        v395 = v389;
                        v396 = v394;
                    }

                    loop_v331.m_signal = v395;
                    loop_v331.m_maxSpeed = v396;
                }

                const float v400 = state.m_totalWeight;
                const bool v409 = (0.0f < v400);
                float v410;
                if (v409)
                {
                    v410 = v400;
                }
                else
                {
                    v410 = 1.0f;
                }

                const double v411 = static_cast<double>(input.m_mult);
                const double v412 = (loop_v331.m_maxSpeed * v411);
                const float v413 = (loop_v331.m_signal / v410);
                const double v420 = state.m_mixOutput;
                const float v421 = state.m_holdAlpha;
                const float v422 = state.m_heldValue;
                const float v423 = state.m_heldOutput;
                const double v426 = (0x10000000000000p-49 * v412);
                const double v427 = (v426 * input.m_phaseTravel);
                const bool v428 = (v427 < input.m_maxSlewCycles);
                double v431;
                if (v428)
                {
                    const double v429 = (0x10000000000000p-49 * v412);
                    const double v430 = (v429 * input.m_phaseTravel);
                    v431 = v430;
                }
                else
                {
                    v431 = input.m_maxSlewCycles;
                }

                const double v432 = (v431 * input.m_slewStepScale);
                const float v433 = static_cast<float>(v432);
                const float v434 = (1.0f / 0xb40000p-14f);
                const float v435 = (-v434);
                const float v436 = (v433 * 0xc90fdbp-21f);
                const float v437 = (1.0f / 0xf00000p-17f);
                const float v438 = std::fma(v435, v436, v437);
                const float v439 = (v433 * 0xc90fdbp-21f);
                const float v440 = (1.0f / 0xc00000p-19f);
                const float v441 = (-v440);
                const float v442 = std::fma(v438, v439, v441);
                const float v443 = (v433 * 0xc90fdbp-21f);
                const float v444 = (1.0f / 0xc00000p-21f);
                const float v445 = std::fma(v442, v443, v444);
                const float v446 = (v433 * 0xc90fdbp-21f);
                const float v447 = (1.0f / 0x800000p-22f);
                const float v448 = (-v447);
                const float v449 = std::fma(v445, v446, v448);
                const float v450 = (v433 * 0xc90fdbp-21f);
                const float v451 = (v433 * 0xc90fdbp-21f);
                const float v452 = std::fma(v449, v451, 1.0f);
                const float v453 = (v450 * v452);
                const size_t v454 = input.m_slewDoublings;
                [[maybe_unused]] float loop_v455;
                loop_v455 = v453;
                for (std::size_t v456 = 0; v456 < v454; ++v456)
                {
                    const float v457 = (0x800000p-22f - loop_v455);
                    const float v458 = (loop_v455 * v457);
                    loop_v455 = v458;
                }

                const double v459 = static_cast<double>(loop_v455);
                const double v460 = static_cast<double>(v413);
                const double v461 = (1.0 - v459);
                const double v462 = (v461 * v420);
                const double v463 = std::fma(v459, v460, v462);
                const bool v464 = (0.0f < input.m_trig);
                float v466;
                if (v464)
                {
                    const float v465 = static_cast<float>(v463);
                    v466 = v465;
                }
                else
                {
                    v466 = v422;
                }

                const float v467 = (1.0f - v421);
                const float v468 = (v467 * v423);
                const float v469 = std::fma(v421, v466, v468);
                const float v470 = (v469 * input.m_shFade);
                const float v471 = static_cast<float>(v463);
                const float v472 = (1.0f - input.m_shFade);
                const float v473 = (v471 * v472);
                const float v474 = (v470 + v473);
                const float v475 = (v474 * input.m_amplitude);
                const float v476 = (1.0f - input.m_amplitude);
                const float v477 = (v476 * 0x800000p-24f);
                const float v478 = (v475 + v477);
                state.m_mixOutput = v463;
                state.m_heldValue = v466;
                state.m_heldOutput = v469;
                state.m_rawOutput = v474;
                state.m_output = v478;
            }

        }
        else
        {
        }

    }

};
