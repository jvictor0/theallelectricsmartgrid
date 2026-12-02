#pragma once

// Generated from DSP.SpectralModel.render32. Do not edit.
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
#include <type_traits>

template<typename Number, size_t Size>
struct PartialMachineRender32
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        struct
        {
            std::array<float, 4> m_base;
            std::array<float, 4> m_width;
            std::array<float, 4> m_volume;
            std::array<float, 4> m_bassCutoff;
            std::array<float, 4> m_azimuthFactor;
            std::array<float, 4> m_feedback;
            std::array<float, 4> m_unison;
            std::array<float, 4> m_pitchDepth;
            std::array<float, 4> m_pitch;
            double m_azimuthOffset;
        } m_controls;

        std::array<float, 4> m_linearFrequency;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        struct loop_v0_Type
        {
        };

        [[maybe_unused]] loop_v0_Type loop_v0;
        for (std::size_t v1 = 0; v1 < 2048; ++v1)
        {
            const Vector v2 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_transform.m_synthesis.m_real[v1] = v2;
            const Vector v3 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_transform.m_synthesis.m_imag[v1] = v3;
        }

        const size_t v21 = state.m_model.m_count;
        struct loop_v32_Type
        {
        };

        [[maybe_unused]] loop_v32_Type loop_v32;
        for (std::size_t v33 = 0; v33 < v21; ++v33)
        {
            const float v62 = std::get<0>(state.m_model.m_atoms.m_entries[v33]);
            const float v63 = std::get<1>(state.m_model.m_atoms.m_entries[v33]);
            const float v64 = std::get<2>(state.m_model.m_atoms.m_entries[v33]);
            const float v65 = std::get<3>(state.m_model.m_atoms.m_entries[v33]);
            const float v66 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v33]));
            const size_t v67 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v33]));
            const float v68 = std::get<5>(state.m_model.m_atoms.m_entries[v33]);
            const float v69 = std::get<6>(state.m_model.m_atoms.m_entries[v33]);
            const double v70 = std::get<7>(state.m_model.m_atoms.m_entries[v33]);
            const double v71 = static_cast<double>(input.m_controls.m_pitchDepth[v67]);
            const bool v72 = (0x119799812dea11p-92 <= v71);
            double v74;
            if (v72)
            {
                const double v73 = static_cast<double>(input.m_controls.m_pitchDepth[v67]);
                v74 = v73;
            }
            else
            {
                v74 = 0x119799812dea11p-92;
            }

            const bool v75 = (v67 < 3);
            size_t v77;
            if (v75)
            {
                const size_t v76 = (static_cast<size_t>(v67) + static_cast<size_t>(1));
                v77 = v76;
            }
            else
            {
                v77 = 0;
            }

            const double v78 = static_cast<double>(input.m_controls.m_pitchDepth[v77]);
            const bool v79 = (0x119799812dea11p-92 <= v78);
            double v84;
            if (v79)
            {
                const bool v80 = (v67 < 3);
                size_t v82;
                if (v80)
                {
                    const size_t v81 = (static_cast<size_t>(v67) + static_cast<size_t>(1));
                    v82 = v81;
                }
                else
                {
                    v82 = 0;
                }

                const double v83 = static_cast<double>(input.m_controls.m_pitchDepth[v82]);
                v84 = v83;
            }
            else
            {
                v84 = 0x119799812dea11p-92;
            }

            const bool v85 = (v74 == v84);
            const bool v86 = (v85 == true);
            float v95;
            if (v86)
            {
                const float v87 = static_cast<float>(v74);
                v95 = v87;
            }
            else
            {
                const double v88 = static_cast<double>(v66);
                const double v89 = (v84 / v74);
                const double v90 = std::log(v89);
                const double v91 = (v88 * v90);
                const double v92 = std::exp(v91);
                const double v93 = (v74 * v92);
                const float v94 = static_cast<float>(v93);
                v95 = v94;
            }

            const double v96 = static_cast<double>(v95);
            const double v97 = std::log(v96);
            const bool v98 = (v67 < 3);
            size_t v100;
            if (v98)
            {
                const size_t v99 = (static_cast<size_t>(v67) + static_cast<size_t>(1));
                v100 = v99;
            }
            else
            {
                v100 = 0;
            }

            const float v101 = (input.m_controls.m_pitch[v100] - input.m_controls.m_pitch[v67]);
            const float v102 = (v101 * v66);
            const float v103 = (input.m_controls.m_pitch[v67] + v102);
            const double v104 = static_cast<double>(v103);
            const double v105 = (v97 * v104);
            const double v106 = std::exp(v105);
            const float v107 = static_cast<float>(v106);
            const float v108 = (v68 * v107);
            const double v109 = static_cast<double>(input.m_controls.m_base[v67]);
            const bool v110 = (0x119799812dea11p-92 <= v109);
            double v112;
            if (v110)
            {
                const double v111 = static_cast<double>(input.m_controls.m_base[v67]);
                v112 = v111;
            }
            else
            {
                v112 = 0x119799812dea11p-92;
            }

            const bool v113 = (v67 < 3);
            size_t v115;
            if (v113)
            {
                const size_t v114 = (static_cast<size_t>(v67) + static_cast<size_t>(1));
                v115 = v114;
            }
            else
            {
                v115 = 0;
            }

            const double v116 = static_cast<double>(input.m_controls.m_base[v115]);
            const bool v117 = (0x119799812dea11p-92 <= v116);
            double v122;
            if (v117)
            {
                const bool v118 = (v67 < 3);
                size_t v120;
                if (v118)
                {
                    const size_t v119 = (static_cast<size_t>(v67) + static_cast<size_t>(1));
                    v120 = v119;
                }
                else
                {
                    v120 = 0;
                }

                const double v121 = static_cast<double>(input.m_controls.m_base[v120]);
                v122 = v121;
            }
            else
            {
                v122 = 0x119799812dea11p-92;
            }

            const bool v123 = (v112 == v122);
            const bool v124 = (v123 == true);
            float v133;
            if (v124)
            {
                const float v125 = static_cast<float>(v112);
                v133 = v125;
            }
            else
            {
                const double v126 = static_cast<double>(v66);
                const double v127 = (v122 / v112);
                const double v128 = std::log(v127);
                const double v129 = (v126 * v128);
                const double v130 = std::exp(v129);
                const double v131 = (v112 * v130);
                const float v132 = static_cast<float>(v131);
                v133 = v132;
            }

            const double v134 = static_cast<double>(input.m_controls.m_width[v67]);
            const bool v135 = (0x119799812dea11p-92 <= v134);
            double v137;
            if (v135)
            {
                const double v136 = static_cast<double>(input.m_controls.m_width[v67]);
                v137 = v136;
            }
            else
            {
                v137 = 0x119799812dea11p-92;
            }

            const bool v138 = (v67 < 3);
            size_t v140;
            if (v138)
            {
                const size_t v139 = (static_cast<size_t>(v67) + static_cast<size_t>(1));
                v140 = v139;
            }
            else
            {
                v140 = 0;
            }

            const double v141 = static_cast<double>(input.m_controls.m_width[v140]);
            const bool v142 = (0x119799812dea11p-92 <= v141);
            double v147;
            if (v142)
            {
                const bool v143 = (v67 < 3);
                size_t v145;
                if (v143)
                {
                    const size_t v144 = (static_cast<size_t>(v67) + static_cast<size_t>(1));
                    v145 = v144;
                }
                else
                {
                    v145 = 0;
                }

                const double v146 = static_cast<double>(input.m_controls.m_width[v145]);
                v147 = v146;
            }
            else
            {
                v147 = 0x119799812dea11p-92;
            }

            const bool v148 = (v137 == v147);
            const bool v149 = (v148 == true);
            float v158;
            if (v149)
            {
                const float v150 = static_cast<float>(v137);
                v158 = v150;
            }
            else
            {
                const double v151 = static_cast<double>(v66);
                const double v152 = (v147 / v137);
                const double v153 = std::log(v152);
                const double v154 = (v151 * v153);
                const double v155 = std::exp(v154);
                const double v156 = (v137 * v155);
                const float v157 = static_cast<float>(v156);
                v158 = v157;
            }

            const float v159 = (v133 * v158);
            const bool v160 = (v68 < v133);
            float v174;
            if (v160)
            {
                const double v161 = static_cast<double>(0xa00000p-20f);
                const double v162 = std::log(v161);
                const float v163 = (-0xc00000p-20f);
                const float v164 = (v133 / v68);
                const double v165 = static_cast<double>(v164);
                const double v166 = std::log2(v165);
                const float v167 = static_cast<float>(v166);
                const float v168 = (v163 * v167);
                const float v169 = (v168 / 0xa00000p-19f);
                const double v170 = static_cast<double>(v169);
                const double v171 = (v162 * v170);
                const double v172 = std::exp(v171);
                const float v173 = static_cast<float>(v172);
                v174 = v173;
            }
            else
            {
                v174 = 1.0f;
            }

            const bool v175 = (v159 < v68);
            float v189;
            if (v175)
            {
                const double v176 = static_cast<double>(0xa00000p-20f);
                const double v177 = std::log(v176);
                const float v178 = (-0xc00000p-20f);
                const float v179 = (v68 / v159);
                const double v180 = static_cast<double>(v179);
                const double v181 = std::log2(v180);
                const float v182 = static_cast<float>(v181);
                const float v183 = (v178 * v182);
                const float v184 = (v183 / 0xa00000p-19f);
                const double v185 = static_cast<double>(v184);
                const double v186 = (v177 * v185);
                const double v187 = std::exp(v186);
                const float v188 = static_cast<float>(v187);
                v189 = v188;
            }
            else
            {
                v189 = 1.0f;
            }

            const float v190 = (v174 * v189);
            const double v191 = static_cast<double>(input.m_controls.m_volume[v67]);
            const bool v192 = (0x119799812dea11p-92 <= v191);
            double v194;
            if (v192)
            {
                const double v193 = static_cast<double>(input.m_controls.m_volume[v67]);
                v194 = v193;
            }
            else
            {
                v194 = 0x119799812dea11p-92;
            }

            const bool v195 = (v67 < 3);
            size_t v197;
            if (v195)
            {
                const size_t v196 = (static_cast<size_t>(v67) + static_cast<size_t>(1));
                v197 = v196;
            }
            else
            {
                v197 = 0;
            }

            const double v198 = static_cast<double>(input.m_controls.m_volume[v197]);
            const bool v199 = (0x119799812dea11p-92 <= v198);
            double v204;
            if (v199)
            {
                const bool v200 = (v67 < 3);
                size_t v202;
                if (v200)
                {
                    const size_t v201 = (static_cast<size_t>(v67) + static_cast<size_t>(1));
                    v202 = v201;
                }
                else
                {
                    v202 = 0;
                }

                const double v203 = static_cast<double>(input.m_controls.m_volume[v202]);
                v204 = v203;
            }
            else
            {
                v204 = 0x119799812dea11p-92;
            }

            const bool v205 = (v194 == v204);
            const bool v206 = (v205 == true);
            float v215;
            if (v206)
            {
                const float v207 = static_cast<float>(v194);
                v215 = v207;
            }
            else
            {
                const double v208 = static_cast<double>(v66);
                const double v209 = (v204 / v194);
                const double v210 = std::log(v209);
                const double v211 = (v208 * v210);
                const double v212 = std::exp(v211);
                const double v213 = (v194 * v212);
                const float v214 = static_cast<float>(v213);
                v215 = v214;
            }

            const float v216 = (v190 * v215);
            const float v217 = (v69 * v216);
            const double v218 = static_cast<double>(input.m_controls.m_bassCutoff[v67]);
            const bool v219 = (0x119799812dea11p-92 <= v218);
            double v221;
            if (v219)
            {
                const double v220 = static_cast<double>(input.m_controls.m_bassCutoff[v67]);
                v221 = v220;
            }
            else
            {
                v221 = 0x119799812dea11p-92;
            }

            const bool v222 = (v67 < 3);
            size_t v224;
            if (v222)
            {
                const size_t v223 = (static_cast<size_t>(v67) + static_cast<size_t>(1));
                v224 = v223;
            }
            else
            {
                v224 = 0;
            }

            const double v225 = static_cast<double>(input.m_controls.m_bassCutoff[v224]);
            const bool v226 = (0x119799812dea11p-92 <= v225);
            double v231;
            if (v226)
            {
                const bool v227 = (v67 < 3);
                size_t v229;
                if (v227)
                {
                    const size_t v228 = (static_cast<size_t>(v67) + static_cast<size_t>(1));
                    v229 = v228;
                }
                else
                {
                    v229 = 0;
                }

                const double v230 = static_cast<double>(input.m_controls.m_bassCutoff[v229]);
                v231 = v230;
            }
            else
            {
                v231 = 0x119799812dea11p-92;
            }

            const bool v232 = (v221 == v231);
            const bool v233 = (v232 == true);
            float v242;
            if (v233)
            {
                const float v234 = static_cast<float>(v221);
                v242 = v234;
            }
            else
            {
                const double v235 = static_cast<double>(v66);
                const double v236 = (v231 / v221);
                const double v237 = std::log(v236);
                const double v238 = (v235 * v237);
                const double v239 = std::exp(v238);
                const double v240 = (v221 * v239);
                const float v241 = static_cast<float>(v240);
                v242 = v241;
            }

            const bool v243 = (v68 < v242);
            float v252;
            if (v243)
            {
                v252 = 0.0f;
            }
            else
            {
                const float v244 = (v242 * 0x800000p-20f);
                const bool v245 = (v244 < v68);
                float v251;
                if (v245)
                {
                    v251 = 1.0f;
                }
                else
                {
                    const float v246 = (v68 / v242);
                    const double v247 = static_cast<double>(v246);
                    const double v248 = std::log2(v247);
                    const float v249 = static_cast<float>(v248);
                    const float v250 = (v249 / 0xc00000p-22f);
                    v251 = v250;
                }

                v252 = v251;
            }

            const double v253 = static_cast<double>(input.m_controls.m_azimuthFactor[v67]);
            const bool v254 = (0x119799812dea11p-92 <= v253);
            double v256;
            if (v254)
            {
                const double v255 = static_cast<double>(input.m_controls.m_azimuthFactor[v67]);
                v256 = v255;
            }
            else
            {
                v256 = 0x119799812dea11p-92;
            }

            const bool v257 = (v67 < 3);
            size_t v259;
            if (v257)
            {
                const size_t v258 = (static_cast<size_t>(v67) + static_cast<size_t>(1));
                v259 = v258;
            }
            else
            {
                v259 = 0;
            }

            const double v260 = static_cast<double>(input.m_controls.m_azimuthFactor[v259]);
            const bool v261 = (0x119799812dea11p-92 <= v260);
            double v266;
            if (v261)
            {
                const bool v262 = (v67 < 3);
                size_t v264;
                if (v262)
                {
                    const size_t v263 = (static_cast<size_t>(v67) + static_cast<size_t>(1));
                    v264 = v263;
                }
                else
                {
                    v264 = 0;
                }

                const double v265 = static_cast<double>(input.m_controls.m_azimuthFactor[v264]);
                v266 = v265;
            }
            else
            {
                v266 = 0x119799812dea11p-92;
            }

            const bool v267 = (v256 == v266);
            const bool v268 = (v267 == true);
            float v277;
            if (v268)
            {
                const float v269 = static_cast<float>(v256);
                v277 = v269;
            }
            else
            {
                const double v270 = static_cast<double>(v66);
                const double v271 = (v266 / v256);
                const double v272 = std::log(v271);
                const double v273 = (v270 * v272);
                const double v274 = std::exp(v273);
                const double v275 = (v256 * v274);
                const float v276 = static_cast<float>(v275);
                v277 = v276;
            }

            const double v278 = static_cast<double>(v277);
            const double v279 = static_cast<double>(v68);
            const double v280 = std::log2(v279);
            const float v281 = static_cast<float>(v280);
            const float v282 = (v281 + 0xa00000p-20f);
            const double v283 = static_cast<double>(v282);
            const double v284 = (v278 * v283);
            const double v285 = (v284 + input.m_controls.m_azimuthOffset);
            const double v286 = std::floor(v285);
            const double v287 = (v285 - v286);
            const float v288 = static_cast<float>(v287);
            const bool v289 = (v67 < 3);
            size_t v291;
            if (v289)
            {
                const size_t v290 = (static_cast<size_t>(v67) + static_cast<size_t>(1));
                v291 = v290;
            }
            else
            {
                v291 = 0;
            }

            const float v292 = (input.m_controls.m_unison[v291] - input.m_controls.m_unison[v67]);
            const float v293 = (v292 * v66);
            const float v294 = (input.m_controls.m_unison[v67] + v293);
            const float v295 = (0x800000p-22f * v294);
            const bool v296 = (1.0f <= v295);
            float v298;
            if (v296)
            {
                v298 = 1.0f;
            }
            else
            {
                const float v297 = (0x800000p-22f * v294);
                v298 = v297;
            }

            const bool v299 = (1.0f <= v294);
            float v300;
            if (v299)
            {
                v300 = 1.0f;
            }
            else
            {
                v300 = v294;
            }

            const float v301 = (v298 * 0x800000p-22f);
            const float v302 = MultiChannelNumber<float, 1>::Splat(v301).Exp2()[0];
            const float v303 = (v302 - 1.0f);
            const float v304 = (v303 / 0xc00000p-22f);
            const float v305 = (v300 * 0x800000p-22f);
            const float v306 = MultiChannelNumber<float, 1>::Splat(v305).Exp2()[0];
            const float v307 = (v306 - 1.0f);
            const float v308 = (v307 / 0xc00000p-22f);
            const float v309 = (v304 * v304);
            const float v310 = (1.0f + v309);
            const float v311 = (v304 * v304);
            const float v312 = (v310 + v311);
            const float v313 = (v308 * v308);
            const float v314 = (v312 + v313);
            const float v315 = (v308 * v308);
            const float v316 = (v314 + v315);
            const float v317 = std::sqrt(v316);
            struct loop_v318_Type
            {
            };

            [[maybe_unused]] loop_v318_Type loop_v318;
            for (std::size_t v319 = 0; v319 < 5; ++v319)
            {
                const bool v320 = (v319 == 0);
                bool v321;
                if (v320)
                {
                    v321 = true;
                }
                else
                {
                    v321 = false;
                }

                const bool v322 = (v321 == true);
                float v325;
                if (v322)
                {
                    v325 = 1.0f;
                }
                else
                {
                    const bool v323 = (v319 <= 2);
                    float v324;
                    if (v323)
                    {
                        v324 = v304;
                    }
                    else
                    {
                        v324 = v308;
                    }

                    v325 = v324;
                }

                const bool v326 = (v325 == 0.0f);
                const bool v327 = !v326;
                const bool v328 = (v327 == true);
                if (v328)
                {
                    const bool v329 = (v319 == 0);
                    bool v330;
                    if (v329)
                    {
                        v330 = true;
                    }
                    else
                    {
                        v330 = false;
                    }

                    const bool v331 = (v330 == true);
                    float v334;
                    if (v331)
                    {
                        v334 = 0.0f;
                    }
                    else
                    {
                        const bool v332 = (v319 <= 2);
                        float v333;
                        if (v332)
                        {
                            v333 = v298;
                        }
                        else
                        {
                            v333 = v300;
                        }

                        v334 = v333;
                    }

                    const bool v335 = (v319 == 1);
                    bool v336;
                    if (v335)
                    {
                        v336 = true;
                    }
                    else
                    {
                        v336 = false;
                    }

                    bool v339;
                    if (v336)
                    {
                        v339 = true;
                    }
                    else
                    {
                        const bool v337 = (v319 == 3);
                        bool v338;
                        if (v337)
                        {
                            v338 = true;
                        }
                        else
                        {
                            v338 = false;
                        }

                        v339 = v338;
                    }

                    const bool v340 = (v339 == true);
                    float v342;
                    if (v340)
                    {
                        const float v341 = (-v334);
                        v342 = v341;
                    }
                    else
                    {
                        v342 = v334;
                    }

                    const bool v343 = (v319 <= 2);
                    float v344;
                    if (v343)
                    {
                        v344 = 0x800000p-20f;
                    }
                    else
                    {
                        v344 = 0x800000p-21f;
                    }

                    const float v345 = (v342 / v344);
                    const double v346 = static_cast<double>(0x87ae14p-23f);
                    const double v347 = std::log(v346);
                    const double v348 = static_cast<double>(v342);
                    const double v349 = (v347 * v348);
                    const double v350 = std::exp(v349);
                    const float v351 = static_cast<float>(v350);
                    const double v352 = static_cast<double>(v351);
                    const double v353 = (v70 * v352);
                    const double v354 = static_cast<double>(v107);
                    const double v355 = (v353 * v354);
                    const float v356 = static_cast<float>(v355);
                    const float v357 = (v288 + v345);
                    const float v358 = (v288 + v345);
                    const float v359 = std::floor(v358);
                    const float v360 = (v357 - v359);
                    const float v361 = (0x800000p-22f * v252);
                    const float v362 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v360))[0];
                    const float v363 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v360))[0];
                    const float v364 = (v361 * v362);
                    const float v365 = (v361 * v363);
                    const float v366 = (v364 * v364);
                    const float v367 = (v366 + 0xd80000p-19f);
                    const float v368 = (v364 * v367);
                    const float v369 = (v364 * 0x900000p-20f);
                    const float v370 = std::fma(v369, v364, 0xd80000p-19f);
                    const float v371 = (v368 / v370);
                    const float v372 = (-1.0f);
                    const bool v373 = (v372 < v371);
                    float v375;
                    if (v373)
                    {
                        v375 = v371;
                    }
                    else
                    {
                        const float v374 = (-1.0f);
                        v375 = v374;
                    }

                    const bool v376 = (v375 < 1.0f);
                    float v381;
                    if (v376)
                    {
                        const float v377 = (-1.0f);
                        const bool v378 = (v377 < v371);
                        float v380;
                        if (v378)
                        {
                            v380 = v371;
                        }
                        else
                        {
                            const float v379 = (-1.0f);
                            v380 = v379;
                        }

                        v381 = v380;
                    }
                    else
                    {
                        v381 = 1.0f;
                    }

                    const float v382 = (0x800000p-24f * v381);
                    const float v383 = (0x800000p-24f + v382);
                    const float v384 = (v365 * v365);
                    const float v385 = (v384 + 0xd80000p-19f);
                    const float v386 = (v365 * v385);
                    const float v387 = (v365 * 0x900000p-20f);
                    const float v388 = std::fma(v387, v365, 0xd80000p-19f);
                    const float v389 = (v386 / v388);
                    const float v390 = (-1.0f);
                    const bool v391 = (v390 < v389);
                    float v393;
                    if (v391)
                    {
                        v393 = v389;
                    }
                    else
                    {
                        const float v392 = (-1.0f);
                        v393 = v392;
                    }

                    const bool v394 = (v393 < 1.0f);
                    float v399;
                    if (v394)
                    {
                        const float v395 = (-1.0f);
                        const bool v396 = (v395 < v389);
                        float v398;
                        if (v396)
                        {
                            v398 = v389;
                        }
                        else
                        {
                            const float v397 = (-1.0f);
                            v398 = v397;
                        }

                        v399 = v398;
                    }
                    else
                    {
                        v399 = 1.0f;
                    }

                    const float v400 = (0x800000p-24f * v399);
                    const float v401 = (0x800000p-24f + v400);
                    const float v402 = (1.0f - v383);
                    const float v403 = (1.0f - v401);
                    const float v404 = (v402 * v401);
                    const float v405 = (v404 / 0x800000p-21f);
                    const float v406 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v405))[0];
                    const float v407 = (v383 * v401);
                    const float v408 = (v407 / 0x800000p-21f);
                    const float v409 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v408))[0];
                    const float v410 = (v383 * v403);
                    const float v411 = (v410 / 0x800000p-21f);
                    const float v412 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v411))[0];
                    const float v413 = (v402 * v403);
                    const float v414 = (v413 / 0x800000p-21f);
                    const float v415 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v414))[0];
                    static_assert(Size == 4);
                    Vector v416{};
                    for (std::size_t v417 = 0; v417 < 4; ++v417)
                    {
                        const bool v418 = (v417 == 0);
                        bool v419;
                        if (v418)
                        {
                            v419 = true;
                        }
                        else
                        {
                            v419 = false;
                        }

                        const bool v420 = (v419 == true);
                        float v429;
                        if (v420)
                        {
                            v429 = v406;
                        }
                        else
                        {
                            const bool v421 = (v417 == 1);
                            bool v422;
                            if (v421)
                            {
                                v422 = true;
                            }
                            else
                            {
                                v422 = false;
                            }

                            const bool v423 = (v422 == true);
                            float v428;
                            if (v423)
                            {
                                v428 = v409;
                            }
                            else
                            {
                                const bool v424 = (v417 == 2);
                                bool v425;
                                if (v424)
                                {
                                    v425 = true;
                                }
                                else
                                {
                                    v425 = false;
                                }

                                const bool v426 = (v425 == true);
                                float v427;
                                if (v426)
                                {
                                    v427 = v412;
                                }
                                else
                                {
                                    v427 = v415;
                                }

                                v428 = v427;
                            }

                            v429 = v428;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v416[v417] = v429;
                    }

                    const float v430 = (v108 * v351);
                    const float v431 = (v430 * 0x800000p-11f);
                    const float v432 = std::floor(v431);
                    const double v433 = static_cast<double>(v432);
                    const std::int64_t v434 = CodegenInteger::SaturatingFromFloat(v433);
                    const float v435 = (v325 / v317);
                    const float v436 = (v217 * v435);
                    const float v437 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v356))[0];
                    const float v438 = (v436 * v437);
                    const float v439 = (v325 / v317);
                    const float v440 = (v217 * v439);
                    const float v441 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v356))[0];
                    const float v442 = (v440 * v441);
                    struct loop_v443_Type
                    {
                    };

                    [[maybe_unused]] loop_v443_Type loop_v443;
                    for (std::size_t v444 = 0; v444 < 17; ++v444)
                    {
                        const bool v445 = (static_cast<std::int64_t>(-8LL) <= v434);
                        bool v446;
                        if (v445)
                        {
                            v446 = true;
                        }
                        else
                        {
                            v446 = false;
                        }

                        bool v461;
                        size_t v462;
                        if (v446)
                        {
                            const bool v447 = (v434 <= static_cast<std::int64_t>(2055LL));
                            bool v448;
                            if (v447)
                            {
                                v448 = true;
                            }
                            else
                            {
                                v448 = false;
                            }

                            bool v459;
                            size_t v460;
                            if (v448)
                            {
                                const std::int64_t v449 = static_cast<std::int64_t>(v444);
                                const std::int64_t v450 = (static_cast<std::int64_t>(v434) + static_cast<std::int64_t>(v449));
                                const std::int64_t v451 = (static_cast<std::int64_t>(v450) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                                const bool v452 = (static_cast<std::int64_t>(0LL) < v451);
                                bool v457;
                                size_t v458;
                                if (v452)
                                {
                                    const bool v453 = (v451 < static_cast<std::int64_t>(2048LL));
                                    bool v455;
                                    size_t v456;
                                    if (v453)
                                    {
                                        const size_t v454 = static_cast<size_t>(v451);
                                        v455 = true;
                                        v456 = v454;
                                    }
                                    else
                                    {
                                        v455 = false;
                                        v456 = size_t{};
                                    }

                                    v457 = v455;
                                    v458 = v456;
                                }
                                else
                                {
                                    v457 = false;
                                    v458 = size_t{};
                                }

                                v459 = v457;
                                v460 = v458;
                            }
                            else
                            {
                                v459 = false;
                                v460 = size_t{};
                            }

                            v461 = v459;
                            v462 = v460;
                        }
                        else
                        {
                            v461 = false;
                            v462 = size_t{};
                        }

                        if (v461)
                        {
                            const float v491 = static_cast<float>(v462);
                            const float v492 = (v431 - v491);
                            const float v493 = (v492 + 0x800000p-20f);
                            const float v494 = (v493 * 0x800000p-11f);
                            const float v495 = (v494 / 0x880000p-19f);
                            const double v496 = static_cast<double>(v495);
                            const std::int64_t v497 = CodegenInteger::SaturatingFromFloat(v496);
                            const bool v498 = (v495 <= 0.0f);
                            float v527;
                            float v528;
                            if (v498)
                            {
                                const float v499 = state.m_model.m_extraction.m_hann.m_real[0];
                                const float v500 = state.m_model.m_extraction.m_hann.m_imag[0];
                                v527 = v499;
                                v528 = v500;
                            }
                            else
                            {
                                const bool v501 = (static_cast<std::int64_t>(0LL) <= v497);
                                float v525;
                                float v526;
                                if (v501)
                                {
                                    const size_t v502 = static_cast<size_t>(v497);
                                    const bool v503 = (v502 < 4096);
                                    float v521;
                                    float v522;
                                    if (v503)
                                    {
                                        const size_t v504 = (static_cast<size_t>(v502) + static_cast<size_t>(1));
                                        const float v505 = static_cast<float>(v502);
                                        const float v506 = (v495 - v505);
                                        const float v507 = state.m_model.m_extraction.m_hann.m_real[v502];
                                        const float v508 = (1.0f - v506);
                                        const float v509 = (v507 * v508);
                                        const float v510 = state.m_model.m_extraction.m_hann.m_real[v504];
                                        const float v511 = (v510 * v506);
                                        const float v512 = (v509 + v511);
                                        const float v513 = state.m_model.m_extraction.m_hann.m_imag[v502];
                                        const float v514 = (1.0f - v506);
                                        const float v515 = (v513 * v514);
                                        const float v516 = state.m_model.m_extraction.m_hann.m_imag[v504];
                                        const float v517 = (v516 * v506);
                                        const float v518 = (v515 + v517);
                                        v521 = v512;
                                        v522 = v518;
                                    }
                                    else
                                    {
                                        const float v519 = state.m_model.m_extraction.m_hann.m_real[4096];
                                        const float v520 = state.m_model.m_extraction.m_hann.m_imag[4096];
                                        v521 = v519;
                                        v522 = v520;
                                    }

                                    v525 = v521;
                                    v526 = v522;
                                }
                                else
                                {
                                    const float v523 = state.m_model.m_extraction.m_hann.m_real[0];
                                    const float v524 = state.m_model.m_extraction.m_hann.m_imag[0];
                                    v525 = v523;
                                    v526 = v524;
                                }

                                v527 = v525;
                                v528 = v526;
                            }

                            static_assert(Size == 4);
                            Vector v529{};
                            for (std::size_t v530 = 0; v530 < 4; ++v530)
                            {
                                const float v531 = (v438 * v527);
                                const float v532 = (v442 * v528);
                                const float v533 = (v531 - v532);
                                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                                v529[v530] = v533;
                            }

                            static_assert(Size == 4);
                            Vector v534{};
                            for (std::size_t v535 = 0; v535 < 4; ++v535)
                            {
                                const float v536 = (v438 * v528);
                                const float v537 = (v442 * v527);
                                const float v538 = (v536 + v537);
                                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                                v534[v535] = v538;
                            }

                            const Vector v539 = (v529 * v416);
                            const Vector v540 = (v534 * v416);
                            const Vector v541 = (state.m_transform.m_synthesis.m_real[v462] + v539);
                            state.m_transform.m_synthesis.m_real[v462] = v541;
                            const Vector v542 = (state.m_transform.m_synthesis.m_imag[v462] + v540);
                            state.m_transform.m_synthesis.m_imag[v462] = v542;
                        }
                        else
                        {
                        }

                    }

                }
                else
                {
                }

            }

            const bool v543 = (v67 < 3);
            size_t v545;
            if (v543)
            {
                const size_t v544 = (static_cast<size_t>(v67) + static_cast<size_t>(1));
                v545 = v544;
            }
            else
            {
                v545 = 0;
            }

            const float v546 = (input.m_controls.m_feedback[v545] - input.m_controls.m_feedback[v67]);
            const float v547 = (v546 * v66);
            const float v548 = (input.m_controls.m_feedback[v67] + v547);
            const bool v549 = (0xa7c5acp-40f <= v217);
            float v550;
            if (v549)
            {
                v550 = v217;
            }
            else
            {
                v550 = 0xa7c5acp-40f;
            }

            const float v551 = (v550 / v69);
            const double v552 = static_cast<double>(v551);
            const double v553 = std::log2(v552);
            const float v554 = static_cast<float>(v553);
            const float v555 = (v548 * v554);
            const float v556 = MultiChannelNumber<float, 1>::Splat(v555).Exp2()[0];
            const float v557 = (v69 * v556);
            const float v558 = (0x800000p-13f * v68);
            const double v559 = static_cast<double>(v558);
            const double v560 = (v70 + v559);
            std::get<0>(state.m_model.m_atoms.m_entries[v33]) = v62;
            std::get<1>(state.m_model.m_atoms.m_entries[v33]) = v63;
            std::get<2>(state.m_model.m_atoms.m_entries[v33]) = v64;
            std::get<3>(state.m_model.m_atoms.m_entries[v33]) = v65;
            std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v33])) = v66;
            std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v33])) = v67;
            std::get<5>(state.m_model.m_atoms.m_entries[v33]) = v68;
            std::get<6>(state.m_model.m_atoms.m_entries[v33]) = v557;
            std::get<7>(state.m_model.m_atoms.m_entries[v33]) = v560;
        }

        struct loop_v561_Type
        {
        };

        [[maybe_unused]] loop_v561_Type loop_v561;
        for (std::size_t v562 = 0; v562 < 2047; ++v562)
        {
            const size_t v563 = (static_cast<size_t>(v562) + static_cast<size_t>(1));
            const float v592 = state.m_model.m_residual[v563];
            const bool v593 = (0.0f < v592);
            if (v593)
            {
                const float v594 = static_cast<float>(v563);
                const float v595 = (v594 / 0x800000p-11f);
                const float v624 = state.m_model.m_binLogFrequencies[v563];
                const bool v625 = (v624 <= 0.0f);
                float v674;
                if (v625)
                {
                    const double v626 = static_cast<double>(input.m_linearFrequency[0]);
                    const bool v627 = (0x119799812dea11p-92 <= v626);
                    double v629;
                    if (v627)
                    {
                        const double v628 = static_cast<double>(input.m_linearFrequency[0]);
                        v629 = v628;
                    }
                    else
                    {
                        v629 = 0x119799812dea11p-92;
                    }

                    const float v630 = static_cast<float>(v629);
                    v674 = v630;
                }
                else
                {
                    const bool v631 = (0xc00000p-21f < v624);
                    float v673;
                    if (v631)
                    {
                        const double v632 = static_cast<double>(input.m_linearFrequency[3]);
                        const bool v633 = (0x119799812dea11p-92 <= v632);
                        double v635;
                        if (v633)
                        {
                            const double v634 = static_cast<double>(input.m_linearFrequency[3]);
                            v635 = v634;
                        }
                        else
                        {
                            v635 = 0x119799812dea11p-92;
                        }

                        const float v636 = static_cast<float>(v635);
                        v673 = v636;
                    }
                    else
                    {
                        const bool v637 = (v624 <= 0x800000p-22f);
                        float v646;
                        size_t v647;
                        if (v637)
                        {
                            const float v638 = (v624 / 0x800000p-22f);
                            v646 = v638;
                            v647 = 0;
                        }
                        else
                        {
                            const bool v639 = (v624 <= 0x800000p-21f);
                            float v644;
                            size_t v645;
                            if (v639)
                            {
                                const float v640 = (v624 - 0x800000p-22f);
                                const float v641 = (v640 / 0x800000p-22f);
                                v644 = v641;
                                v645 = 1;
                            }
                            else
                            {
                                const float v642 = (v624 - 0x800000p-21f);
                                const float v643 = (v642 / 0x800000p-22f);
                                v644 = v643;
                                v645 = 2;
                            }

                            v646 = v644;
                            v647 = v645;
                        }

                        const double v648 = static_cast<double>(input.m_linearFrequency[v647]);
                        const bool v649 = (0x119799812dea11p-92 <= v648);
                        double v651;
                        if (v649)
                        {
                            const double v650 = static_cast<double>(input.m_linearFrequency[v647]);
                            v651 = v650;
                        }
                        else
                        {
                            v651 = 0x119799812dea11p-92;
                        }

                        const bool v652 = (v647 < 3);
                        size_t v654;
                        if (v652)
                        {
                            const size_t v653 = (static_cast<size_t>(v647) + static_cast<size_t>(1));
                            v654 = v653;
                        }
                        else
                        {
                            v654 = 0;
                        }

                        const double v655 = static_cast<double>(input.m_linearFrequency[v654]);
                        const bool v656 = (0x119799812dea11p-92 <= v655);
                        double v661;
                        if (v656)
                        {
                            const bool v657 = (v647 < 3);
                            size_t v659;
                            if (v657)
                            {
                                const size_t v658 = (static_cast<size_t>(v647) + static_cast<size_t>(1));
                                v659 = v658;
                            }
                            else
                            {
                                v659 = 0;
                            }

                            const double v660 = static_cast<double>(input.m_linearFrequency[v659]);
                            v661 = v660;
                        }
                        else
                        {
                            v661 = 0x119799812dea11p-92;
                        }

                        const bool v662 = (v651 == v661);
                        const bool v663 = (v662 == true);
                        float v672;
                        if (v663)
                        {
                            const float v664 = static_cast<float>(v651);
                            v672 = v664;
                        }
                        else
                        {
                            const double v665 = static_cast<double>(v646);
                            const double v666 = (v661 / v651);
                            const double v667 = std::log(v666);
                            const double v668 = (v665 * v667);
                            const double v669 = std::exp(v668);
                            const double v670 = (v651 * v669);
                            const float v671 = static_cast<float>(v670);
                            v672 = v671;
                        }

                        v673 = v672;
                    }

                    v674 = v673;
                }

                const float v675 = (v624 * v674);
                const float v676 = (v675 * 0x800000p-21f);
                const float v677 = std::floor(v676);
                const double v678 = static_cast<double>(v677);
                const std::int64_t v679 = CodegenInteger::SaturatingFromFloat(v678);
                const std::int64_t v680 = CodegenInteger::FloorMod(v679, static_cast<std::int64_t>(4LL));
                const float v681 = (v676 - v677);
                const size_t v682 = static_cast<size_t>(v680);
                const double v683 = static_cast<double>(input.m_controls.m_base[v682]);
                const bool v684 = (0x119799812dea11p-92 <= v683);
                double v686;
                if (v684)
                {
                    const double v685 = static_cast<double>(input.m_controls.m_base[v682]);
                    v686 = v685;
                }
                else
                {
                    v686 = 0x119799812dea11p-92;
                }

                const bool v687 = (v682 < 3);
                size_t v689;
                if (v687)
                {
                    const size_t v688 = (static_cast<size_t>(v682) + static_cast<size_t>(1));
                    v689 = v688;
                }
                else
                {
                    v689 = 0;
                }

                const double v690 = static_cast<double>(input.m_controls.m_base[v689]);
                const bool v691 = (0x119799812dea11p-92 <= v690);
                double v696;
                if (v691)
                {
                    const bool v692 = (v682 < 3);
                    size_t v694;
                    if (v692)
                    {
                        const size_t v693 = (static_cast<size_t>(v682) + static_cast<size_t>(1));
                        v694 = v693;
                    }
                    else
                    {
                        v694 = 0;
                    }

                    const double v695 = static_cast<double>(input.m_controls.m_base[v694]);
                    v696 = v695;
                }
                else
                {
                    v696 = 0x119799812dea11p-92;
                }

                const bool v697 = (v686 == v696);
                const bool v698 = (v697 == true);
                float v707;
                if (v698)
                {
                    const float v699 = static_cast<float>(v686);
                    v707 = v699;
                }
                else
                {
                    const double v700 = static_cast<double>(v681);
                    const double v701 = (v696 / v686);
                    const double v702 = std::log(v701);
                    const double v703 = (v700 * v702);
                    const double v704 = std::exp(v703);
                    const double v705 = (v686 * v704);
                    const float v706 = static_cast<float>(v705);
                    v707 = v706;
                }

                const double v708 = static_cast<double>(input.m_controls.m_width[v682]);
                const bool v709 = (0x119799812dea11p-92 <= v708);
                double v711;
                if (v709)
                {
                    const double v710 = static_cast<double>(input.m_controls.m_width[v682]);
                    v711 = v710;
                }
                else
                {
                    v711 = 0x119799812dea11p-92;
                }

                const bool v712 = (v682 < 3);
                size_t v714;
                if (v712)
                {
                    const size_t v713 = (static_cast<size_t>(v682) + static_cast<size_t>(1));
                    v714 = v713;
                }
                else
                {
                    v714 = 0;
                }

                const double v715 = static_cast<double>(input.m_controls.m_width[v714]);
                const bool v716 = (0x119799812dea11p-92 <= v715);
                double v721;
                if (v716)
                {
                    const bool v717 = (v682 < 3);
                    size_t v719;
                    if (v717)
                    {
                        const size_t v718 = (static_cast<size_t>(v682) + static_cast<size_t>(1));
                        v719 = v718;
                    }
                    else
                    {
                        v719 = 0;
                    }

                    const double v720 = static_cast<double>(input.m_controls.m_width[v719]);
                    v721 = v720;
                }
                else
                {
                    v721 = 0x119799812dea11p-92;
                }

                const bool v722 = (v711 == v721);
                const bool v723 = (v722 == true);
                float v732;
                if (v723)
                {
                    const float v724 = static_cast<float>(v711);
                    v732 = v724;
                }
                else
                {
                    const double v725 = static_cast<double>(v681);
                    const double v726 = (v721 / v711);
                    const double v727 = std::log(v726);
                    const double v728 = (v725 * v727);
                    const double v729 = std::exp(v728);
                    const double v730 = (v711 * v729);
                    const float v731 = static_cast<float>(v730);
                    v732 = v731;
                }

                const float v733 = (v707 * v732);
                const bool v734 = (v595 < v707);
                float v748;
                if (v734)
                {
                    const double v735 = static_cast<double>(0xa00000p-20f);
                    const double v736 = std::log(v735);
                    const float v737 = (-0xc00000p-20f);
                    const float v738 = (v707 / v595);
                    const double v739 = static_cast<double>(v738);
                    const double v740 = std::log2(v739);
                    const float v741 = static_cast<float>(v740);
                    const float v742 = (v737 * v741);
                    const float v743 = (v742 / 0xa00000p-19f);
                    const double v744 = static_cast<double>(v743);
                    const double v745 = (v736 * v744);
                    const double v746 = std::exp(v745);
                    const float v747 = static_cast<float>(v746);
                    v748 = v747;
                }
                else
                {
                    v748 = 1.0f;
                }

                const bool v749 = (v733 < v595);
                float v763;
                if (v749)
                {
                    const double v750 = static_cast<double>(0xa00000p-20f);
                    const double v751 = std::log(v750);
                    const float v752 = (-0xc00000p-20f);
                    const float v753 = (v595 / v733);
                    const double v754 = static_cast<double>(v753);
                    const double v755 = std::log2(v754);
                    const float v756 = static_cast<float>(v755);
                    const float v757 = (v752 * v756);
                    const float v758 = (v757 / 0xa00000p-19f);
                    const double v759 = static_cast<double>(v758);
                    const double v760 = (v751 * v759);
                    const double v761 = std::exp(v760);
                    const float v762 = static_cast<float>(v761);
                    v763 = v762;
                }
                else
                {
                    v763 = 1.0f;
                }

                const float v764 = (v748 * v763);
                const double v765 = static_cast<double>(input.m_controls.m_volume[v682]);
                const bool v766 = (0x119799812dea11p-92 <= v765);
                double v768;
                if (v766)
                {
                    const double v767 = static_cast<double>(input.m_controls.m_volume[v682]);
                    v768 = v767;
                }
                else
                {
                    v768 = 0x119799812dea11p-92;
                }

                const bool v769 = (v682 < 3);
                size_t v771;
                if (v769)
                {
                    const size_t v770 = (static_cast<size_t>(v682) + static_cast<size_t>(1));
                    v771 = v770;
                }
                else
                {
                    v771 = 0;
                }

                const double v772 = static_cast<double>(input.m_controls.m_volume[v771]);
                const bool v773 = (0x119799812dea11p-92 <= v772);
                double v778;
                if (v773)
                {
                    const bool v774 = (v682 < 3);
                    size_t v776;
                    if (v774)
                    {
                        const size_t v775 = (static_cast<size_t>(v682) + static_cast<size_t>(1));
                        v776 = v775;
                    }
                    else
                    {
                        v776 = 0;
                    }

                    const double v777 = static_cast<double>(input.m_controls.m_volume[v776]);
                    v778 = v777;
                }
                else
                {
                    v778 = 0x119799812dea11p-92;
                }

                const bool v779 = (v768 == v778);
                const bool v780 = (v779 == true);
                float v789;
                if (v780)
                {
                    const float v781 = static_cast<float>(v768);
                    v789 = v781;
                }
                else
                {
                    const double v782 = static_cast<double>(v681);
                    const double v783 = (v778 / v768);
                    const double v784 = std::log(v783);
                    const double v785 = (v782 * v784);
                    const double v786 = std::exp(v785);
                    const double v787 = (v768 * v786);
                    const float v788 = static_cast<float>(v787);
                    v789 = v788;
                }

                const float v790 = (v764 * v789);
                const float v791 = (v592 * v790);
                const double v792 = static_cast<double>(input.m_controls.m_azimuthFactor[v682]);
                const bool v793 = (0x119799812dea11p-92 <= v792);
                double v795;
                if (v793)
                {
                    const double v794 = static_cast<double>(input.m_controls.m_azimuthFactor[v682]);
                    v795 = v794;
                }
                else
                {
                    v795 = 0x119799812dea11p-92;
                }

                const bool v796 = (v682 < 3);
                size_t v798;
                if (v796)
                {
                    const size_t v797 = (static_cast<size_t>(v682) + static_cast<size_t>(1));
                    v798 = v797;
                }
                else
                {
                    v798 = 0;
                }

                const double v799 = static_cast<double>(input.m_controls.m_azimuthFactor[v798]);
                const bool v800 = (0x119799812dea11p-92 <= v799);
                double v805;
                if (v800)
                {
                    const bool v801 = (v682 < 3);
                    size_t v803;
                    if (v801)
                    {
                        const size_t v802 = (static_cast<size_t>(v682) + static_cast<size_t>(1));
                        v803 = v802;
                    }
                    else
                    {
                        v803 = 0;
                    }

                    const double v804 = static_cast<double>(input.m_controls.m_azimuthFactor[v803]);
                    v805 = v804;
                }
                else
                {
                    v805 = 0x119799812dea11p-92;
                }

                const bool v806 = (v795 == v805);
                const bool v807 = (v806 == true);
                float v816;
                if (v807)
                {
                    const float v808 = static_cast<float>(v795);
                    v816 = v808;
                }
                else
                {
                    const double v809 = static_cast<double>(v681);
                    const double v810 = (v805 / v795);
                    const double v811 = std::log(v810);
                    const double v812 = (v809 * v811);
                    const double v813 = std::exp(v812);
                    const double v814 = (v795 * v813);
                    const float v815 = static_cast<float>(v814);
                    v816 = v815;
                }

                const double v817 = static_cast<double>(v816);
                const double v818 = static_cast<double>(v624);
                const double v819 = (v817 * v818);
                const double v820 = (v819 + input.m_controls.m_azimuthOffset);
                const double v821 = std::floor(v820);
                const double v822 = (v820 - v821);
                const float v823 = static_cast<float>(v822);
                const double v824 = static_cast<double>(input.m_controls.m_bassCutoff[v682]);
                const bool v825 = (0x119799812dea11p-92 <= v824);
                double v827;
                if (v825)
                {
                    const double v826 = static_cast<double>(input.m_controls.m_bassCutoff[v682]);
                    v827 = v826;
                }
                else
                {
                    v827 = 0x119799812dea11p-92;
                }

                const bool v828 = (v682 < 3);
                size_t v830;
                if (v828)
                {
                    const size_t v829 = (static_cast<size_t>(v682) + static_cast<size_t>(1));
                    v830 = v829;
                }
                else
                {
                    v830 = 0;
                }

                const double v831 = static_cast<double>(input.m_controls.m_bassCutoff[v830]);
                const bool v832 = (0x119799812dea11p-92 <= v831);
                double v837;
                if (v832)
                {
                    const bool v833 = (v682 < 3);
                    size_t v835;
                    if (v833)
                    {
                        const size_t v834 = (static_cast<size_t>(v682) + static_cast<size_t>(1));
                        v835 = v834;
                    }
                    else
                    {
                        v835 = 0;
                    }

                    const double v836 = static_cast<double>(input.m_controls.m_bassCutoff[v835]);
                    v837 = v836;
                }
                else
                {
                    v837 = 0x119799812dea11p-92;
                }

                const bool v838 = (v827 == v837);
                const bool v839 = (v838 == true);
                float v848;
                if (v839)
                {
                    const float v840 = static_cast<float>(v827);
                    v848 = v840;
                }
                else
                {
                    const double v841 = static_cast<double>(v681);
                    const double v842 = (v837 / v827);
                    const double v843 = std::log(v842);
                    const double v844 = (v841 * v843);
                    const double v845 = std::exp(v844);
                    const double v846 = (v827 * v845);
                    const float v847 = static_cast<float>(v846);
                    v848 = v847;
                }

                const bool v849 = (v595 < v848);
                float v858;
                if (v849)
                {
                    v858 = 0.0f;
                }
                else
                {
                    const float v850 = (v848 * 0x800000p-20f);
                    const bool v851 = (v850 < v595);
                    float v857;
                    if (v851)
                    {
                        v857 = 1.0f;
                    }
                    else
                    {
                        const float v852 = (v595 / v848);
                        const double v853 = static_cast<double>(v852);
                        const double v854 = std::log2(v853);
                        const float v855 = static_cast<float>(v854);
                        const float v856 = (v855 / 0xc00000p-22f);
                        v857 = v856;
                    }

                    v858 = v857;
                }

                const float v859 = (0x800000p-22f * v858);
                const float v860 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v823))[0];
                const float v861 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v823))[0];
                const float v862 = (v859 * v860);
                const float v863 = (v859 * v861);
                const float v864 = (v862 * v862);
                const float v865 = (v864 + 0xd80000p-19f);
                const float v866 = (v862 * v865);
                const float v867 = (v862 * 0x900000p-20f);
                const float v868 = std::fma(v867, v862, 0xd80000p-19f);
                const float v869 = (v866 / v868);
                const float v870 = (-1.0f);
                const bool v871 = (v870 < v869);
                float v873;
                if (v871)
                {
                    v873 = v869;
                }
                else
                {
                    const float v872 = (-1.0f);
                    v873 = v872;
                }

                const bool v874 = (v873 < 1.0f);
                float v879;
                if (v874)
                {
                    const float v875 = (-1.0f);
                    const bool v876 = (v875 < v869);
                    float v878;
                    if (v876)
                    {
                        v878 = v869;
                    }
                    else
                    {
                        const float v877 = (-1.0f);
                        v878 = v877;
                    }

                    v879 = v878;
                }
                else
                {
                    v879 = 1.0f;
                }

                const float v880 = (0x800000p-24f * v879);
                const float v881 = (0x800000p-24f + v880);
                const float v882 = (v863 * v863);
                const float v883 = (v882 + 0xd80000p-19f);
                const float v884 = (v863 * v883);
                const float v885 = (v863 * 0x900000p-20f);
                const float v886 = std::fma(v885, v863, 0xd80000p-19f);
                const float v887 = (v884 / v886);
                const float v888 = (-1.0f);
                const bool v889 = (v888 < v887);
                float v891;
                if (v889)
                {
                    v891 = v887;
                }
                else
                {
                    const float v890 = (-1.0f);
                    v891 = v890;
                }

                const bool v892 = (v891 < 1.0f);
                float v897;
                if (v892)
                {
                    const float v893 = (-1.0f);
                    const bool v894 = (v893 < v887);
                    float v896;
                    if (v894)
                    {
                        v896 = v887;
                    }
                    else
                    {
                        const float v895 = (-1.0f);
                        v896 = v895;
                    }

                    v897 = v896;
                }
                else
                {
                    v897 = 1.0f;
                }

                const float v898 = (0x800000p-24f * v897);
                const float v899 = (0x800000p-24f + v898);
                const float v900 = (1.0f - v881);
                const float v901 = (1.0f - v899);
                const float v902 = (v900 * v899);
                const float v903 = (v902 / 0x800000p-21f);
                const float v904 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v903))[0];
                const float v905 = (v881 * v899);
                const float v906 = (v905 / 0x800000p-21f);
                const float v907 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v906))[0];
                const float v908 = (v881 * v901);
                const float v909 = (v908 / 0x800000p-21f);
                const float v910 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v909))[0];
                const float v911 = (v900 * v901);
                const float v912 = (v911 / 0x800000p-21f);
                const float v913 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v912))[0];
                static_assert(Size == 4);
                Vector v914{};
                for (std::size_t v915 = 0; v915 < 4; ++v915)
                {
                    const bool v916 = (v915 == 0);
                    bool v917;
                    if (v916)
                    {
                        v917 = true;
                    }
                    else
                    {
                        v917 = false;
                    }

                    const bool v918 = (v917 == true);
                    float v927;
                    if (v918)
                    {
                        v927 = v904;
                    }
                    else
                    {
                        const bool v919 = (v915 == 1);
                        bool v920;
                        if (v919)
                        {
                            v920 = true;
                        }
                        else
                        {
                            v920 = false;
                        }

                        const bool v921 = (v920 == true);
                        float v926;
                        if (v921)
                        {
                            v926 = v907;
                        }
                        else
                        {
                            const bool v922 = (v915 == 2);
                            bool v923;
                            if (v922)
                            {
                                v923 = true;
                            }
                            else
                            {
                                v923 = false;
                            }

                            const bool v924 = (v923 == true);
                            float v925;
                            if (v924)
                            {
                                v925 = v910;
                            }
                            else
                            {
                                v925 = v913;
                            }

                            v926 = v925;
                        }

                        v927 = v926;
                    }

                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v914[v915] = v927;
                }

                const std::uint64_t v928 = (state.m_residualSeed + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v929 = (v928 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v930 = (v928 ^ v929);
                const std::uint64_t v931 = (v930 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v932 = (v931 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v933 = (v931 ^ v932);
                const std::uint64_t v934 = (v933 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v935 = (v934 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v936 = (v934 ^ v935);
                const std::uint64_t v937 = (v936 >> (static_cast<std::uint64_t>(40ULL) & 63ULL));
                const double v938 = static_cast<double>(v937);
                const float v939 = static_cast<float>(v938);
                const float v940 = (1.0f / 0x800000p1f);
                const float v941 = (v939 * v940);
                state.m_residualSeed = v928;
                const float v942 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v941))[0];
                const float v943 = (v791 * v942);
                const float v944 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v941))[0];
                const float v945 = (v791 * v944);
                static_assert(Size == 4);
                Vector v946{};
                for (std::size_t v947 = 0; v947 < 4; ++v947)
                {
                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v946[v947] = v943;
                }

                static_assert(Size == 4);
                Vector v948{};
                for (std::size_t v949 = 0; v949 < 4; ++v949)
                {
                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v948[v949] = v945;
                }

                const Vector v950 = (v946 * v914);
                const Vector v951 = (v948 * v914);
                const Vector v952 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) * v950);
                const Vector v953 = (state.m_transform.m_synthesis.m_real[v563] + v952);
                state.m_transform.m_synthesis.m_real[v563] = v953;
                const Vector v954 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) * v951);
                const Vector v955 = (state.m_transform.m_synthesis.m_imag[v563] + v954);
                state.m_transform.m_synthesis.m_imag[v563] = v955;
                const Vector v957 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-25f : -0x10000000000000p-54)) * v950);
                const Vector v959 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-25f : -0x10000000000000p-54)) * v951);
                const bool v960 = (1 < v563);
                if (v960)
                {
                    const size_t v961 = (static_cast<size_t>(v563) - static_cast<size_t>(1));
                    const size_t v962 = (static_cast<size_t>(v563) - static_cast<size_t>(1));
                    const Vector v963 = (state.m_transform.m_synthesis.m_real[v962] + v957);
                    state.m_transform.m_synthesis.m_real[v961] = v963;
                    const size_t v964 = (static_cast<size_t>(v563) - static_cast<size_t>(1));
                    const size_t v965 = (static_cast<size_t>(v563) - static_cast<size_t>(1));
                    const Vector v966 = (state.m_transform.m_synthesis.m_imag[v965] + v959);
                    state.m_transform.m_synthesis.m_imag[v964] = v966;
                    const bool v967 = (v563 < 2047);
                    if (v967)
                    {
                        const size_t v968 = (static_cast<size_t>(v563) + static_cast<size_t>(1));
                        const size_t v969 = (static_cast<size_t>(v563) + static_cast<size_t>(1));
                        const Vector v970 = (state.m_transform.m_synthesis.m_real[v969] + v957);
                        state.m_transform.m_synthesis.m_real[v968] = v970;
                        const size_t v971 = (static_cast<size_t>(v563) + static_cast<size_t>(1));
                        const size_t v972 = (static_cast<size_t>(v563) + static_cast<size_t>(1));
                        const Vector v973 = (state.m_transform.m_synthesis.m_imag[v972] + v959);
                        state.m_transform.m_synthesis.m_imag[v971] = v973;
                    }
                    else
                    {
                    }

                }
                else
                {
                    const bool v974 = (v563 < 2047);
                    if (v974)
                    {
                        const size_t v975 = (static_cast<size_t>(v563) + static_cast<size_t>(1));
                        const size_t v976 = (static_cast<size_t>(v563) + static_cast<size_t>(1));
                        const Vector v977 = (state.m_transform.m_synthesis.m_real[v976] + v957);
                        state.m_transform.m_synthesis.m_real[v975] = v977;
                        const size_t v978 = (static_cast<size_t>(v563) + static_cast<size_t>(1));
                        const size_t v979 = (static_cast<size_t>(v563) + static_cast<size_t>(1));
                        const Vector v980 = (state.m_transform.m_synthesis.m_imag[v979] + v959);
                        state.m_transform.m_synthesis.m_imag[v978] = v980;
                    }
                    else
                    {
                    }

                }

                const bool v981 = (0xa7c5acp-40f <= v592);
                float v982;
                if (v981)
                {
                    v982 = 0xa7c5acp-40f;
                }
                else
                {
                    v982 = v592;
                }

                const bool v983 = (v682 < 3);
                size_t v985;
                if (v983)
                {
                    const size_t v984 = (static_cast<size_t>(v682) + static_cast<size_t>(1));
                    v985 = v984;
                }
                else
                {
                    v985 = 0;
                }

                const float v986 = (input.m_controls.m_feedback[v985] - input.m_controls.m_feedback[v682]);
                const float v987 = (v986 * v681);
                const float v988 = (input.m_controls.m_feedback[v682] + v987);
                const bool v989 = (v982 <= v791);
                float v990;
                if (v989)
                {
                    v990 = v791;
                }
                else
                {
                    v990 = v982;
                }

                const float v991 = (v990 / v592);
                const double v992 = static_cast<double>(v991);
                const double v993 = std::log2(v992);
                const float v994 = static_cast<float>(v993);
                const float v995 = (v988 * v994);
                const float v996 = MultiChannelNumber<float, 1>::Splat(v995).Exp2()[0];
                const float v997 = (v592 * v996);
                state.m_model.m_residual[v563] = v997;
            }
            else
            {
            }

        }

    }

};
