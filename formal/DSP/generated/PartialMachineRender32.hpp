#pragma once

// Generated from DSP.SpectralModel.render. Do not edit.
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
            state.m_output.m_real[v1] = v2;
            const Vector v3 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_output.m_imag[v1] = v3;
        }

        const size_t v17 = state.m_model.m_count;
        struct loop_v24_Type
        {
        };

        [[maybe_unused]] loop_v24_Type loop_v24;
        for (std::size_t v25 = 0; v25 < v17; ++v25)
        {
            const float v46 = std::get<0>(state.m_model.m_atoms.m_entries[v25]);
            const float v47 = std::get<1>(state.m_model.m_atoms.m_entries[v25]);
            const float v48 = std::get<2>(state.m_model.m_atoms.m_entries[v25]);
            const float v49 = std::get<3>(state.m_model.m_atoms.m_entries[v25]);
            const float v50 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v25]));
            const size_t v51 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v25]));
            const float v52 = std::get<5>(state.m_model.m_atoms.m_entries[v25]);
            const float v53 = std::get<6>(state.m_model.m_atoms.m_entries[v25]);
            const double v54 = std::get<7>(state.m_model.m_atoms.m_entries[v25]);
            const double v55 = static_cast<double>(input.m_controls.m_pitchDepth[v51]);
            const bool v56 = (0x119799812dea11p-92 <= v55);
            double v58;
            if (v56)
            {
                const double v57 = static_cast<double>(input.m_controls.m_pitchDepth[v51]);
                v58 = v57;
            }
            else
            {
                v58 = 0x119799812dea11p-92;
            }

            const bool v59 = (v51 < 3);
            size_t v61;
            if (v59)
            {
                const size_t v60 = (static_cast<size_t>(v51) + static_cast<size_t>(1));
                v61 = v60;
            }
            else
            {
                v61 = 0;
            }

            const double v62 = static_cast<double>(input.m_controls.m_pitchDepth[v61]);
            const bool v63 = (0x119799812dea11p-92 <= v62);
            double v68;
            if (v63)
            {
                const bool v64 = (v51 < 3);
                size_t v66;
                if (v64)
                {
                    const size_t v65 = (static_cast<size_t>(v51) + static_cast<size_t>(1));
                    v66 = v65;
                }
                else
                {
                    v66 = 0;
                }

                const double v67 = static_cast<double>(input.m_controls.m_pitchDepth[v66]);
                v68 = v67;
            }
            else
            {
                v68 = 0x119799812dea11p-92;
            }

            const bool v69 = (v58 == v68);
            const bool v70 = (v69 == true);
            float v79;
            if (v70)
            {
                const float v71 = static_cast<float>(v58);
                v79 = v71;
            }
            else
            {
                const double v72 = static_cast<double>(v50);
                const double v73 = (v68 / v58);
                const double v74 = std::log(v73);
                const double v75 = (v72 * v74);
                const double v76 = std::exp(v75);
                const double v77 = (v58 * v76);
                const float v78 = static_cast<float>(v77);
                v79 = v78;
            }

            const double v80 = static_cast<double>(v79);
            const double v81 = std::log(v80);
            const bool v82 = (v51 < 3);
            size_t v84;
            if (v82)
            {
                const size_t v83 = (static_cast<size_t>(v51) + static_cast<size_t>(1));
                v84 = v83;
            }
            else
            {
                v84 = 0;
            }

            const float v85 = (input.m_controls.m_pitch[v84] - input.m_controls.m_pitch[v51]);
            const float v86 = (v85 * v50);
            const float v87 = (input.m_controls.m_pitch[v51] + v86);
            const double v88 = static_cast<double>(v87);
            const double v89 = (v81 * v88);
            const double v90 = std::exp(v89);
            const float v91 = static_cast<float>(v90);
            const float v92 = (v52 * v91);
            const double v93 = static_cast<double>(input.m_controls.m_base[v51]);
            const bool v94 = (0x119799812dea11p-92 <= v93);
            double v96;
            if (v94)
            {
                const double v95 = static_cast<double>(input.m_controls.m_base[v51]);
                v96 = v95;
            }
            else
            {
                v96 = 0x119799812dea11p-92;
            }

            const bool v97 = (v51 < 3);
            size_t v99;
            if (v97)
            {
                const size_t v98 = (static_cast<size_t>(v51) + static_cast<size_t>(1));
                v99 = v98;
            }
            else
            {
                v99 = 0;
            }

            const double v100 = static_cast<double>(input.m_controls.m_base[v99]);
            const bool v101 = (0x119799812dea11p-92 <= v100);
            double v106;
            if (v101)
            {
                const bool v102 = (v51 < 3);
                size_t v104;
                if (v102)
                {
                    const size_t v103 = (static_cast<size_t>(v51) + static_cast<size_t>(1));
                    v104 = v103;
                }
                else
                {
                    v104 = 0;
                }

                const double v105 = static_cast<double>(input.m_controls.m_base[v104]);
                v106 = v105;
            }
            else
            {
                v106 = 0x119799812dea11p-92;
            }

            const bool v107 = (v96 == v106);
            const bool v108 = (v107 == true);
            float v117;
            if (v108)
            {
                const float v109 = static_cast<float>(v96);
                v117 = v109;
            }
            else
            {
                const double v110 = static_cast<double>(v50);
                const double v111 = (v106 / v96);
                const double v112 = std::log(v111);
                const double v113 = (v110 * v112);
                const double v114 = std::exp(v113);
                const double v115 = (v96 * v114);
                const float v116 = static_cast<float>(v115);
                v117 = v116;
            }

            const double v118 = static_cast<double>(input.m_controls.m_width[v51]);
            const bool v119 = (0x119799812dea11p-92 <= v118);
            double v121;
            if (v119)
            {
                const double v120 = static_cast<double>(input.m_controls.m_width[v51]);
                v121 = v120;
            }
            else
            {
                v121 = 0x119799812dea11p-92;
            }

            const bool v122 = (v51 < 3);
            size_t v124;
            if (v122)
            {
                const size_t v123 = (static_cast<size_t>(v51) + static_cast<size_t>(1));
                v124 = v123;
            }
            else
            {
                v124 = 0;
            }

            const double v125 = static_cast<double>(input.m_controls.m_width[v124]);
            const bool v126 = (0x119799812dea11p-92 <= v125);
            double v131;
            if (v126)
            {
                const bool v127 = (v51 < 3);
                size_t v129;
                if (v127)
                {
                    const size_t v128 = (static_cast<size_t>(v51) + static_cast<size_t>(1));
                    v129 = v128;
                }
                else
                {
                    v129 = 0;
                }

                const double v130 = static_cast<double>(input.m_controls.m_width[v129]);
                v131 = v130;
            }
            else
            {
                v131 = 0x119799812dea11p-92;
            }

            const bool v132 = (v121 == v131);
            const bool v133 = (v132 == true);
            float v142;
            if (v133)
            {
                const float v134 = static_cast<float>(v121);
                v142 = v134;
            }
            else
            {
                const double v135 = static_cast<double>(v50);
                const double v136 = (v131 / v121);
                const double v137 = std::log(v136);
                const double v138 = (v135 * v137);
                const double v139 = std::exp(v138);
                const double v140 = (v121 * v139);
                const float v141 = static_cast<float>(v140);
                v142 = v141;
            }

            const float v143 = (v117 * v142);
            const bool v144 = (v52 < v117);
            float v158;
            if (v144)
            {
                const double v145 = static_cast<double>(0xa00000p-20f);
                const double v146 = std::log(v145);
                const float v147 = (-0xc00000p-20f);
                const float v148 = (v117 / v52);
                const double v149 = static_cast<double>(v148);
                const double v150 = std::log2(v149);
                const float v151 = static_cast<float>(v150);
                const float v152 = (v147 * v151);
                const float v153 = (v152 / 0xa00000p-19f);
                const double v154 = static_cast<double>(v153);
                const double v155 = (v146 * v154);
                const double v156 = std::exp(v155);
                const float v157 = static_cast<float>(v156);
                v158 = v157;
            }
            else
            {
                v158 = 1.0f;
            }

            const bool v159 = (v143 < v52);
            float v173;
            if (v159)
            {
                const double v160 = static_cast<double>(0xa00000p-20f);
                const double v161 = std::log(v160);
                const float v162 = (-0xc00000p-20f);
                const float v163 = (v52 / v143);
                const double v164 = static_cast<double>(v163);
                const double v165 = std::log2(v164);
                const float v166 = static_cast<float>(v165);
                const float v167 = (v162 * v166);
                const float v168 = (v167 / 0xa00000p-19f);
                const double v169 = static_cast<double>(v168);
                const double v170 = (v161 * v169);
                const double v171 = std::exp(v170);
                const float v172 = static_cast<float>(v171);
                v173 = v172;
            }
            else
            {
                v173 = 1.0f;
            }

            const float v174 = (v158 * v173);
            const double v175 = static_cast<double>(input.m_controls.m_volume[v51]);
            const bool v176 = (0x119799812dea11p-92 <= v175);
            double v178;
            if (v176)
            {
                const double v177 = static_cast<double>(input.m_controls.m_volume[v51]);
                v178 = v177;
            }
            else
            {
                v178 = 0x119799812dea11p-92;
            }

            const bool v179 = (v51 < 3);
            size_t v181;
            if (v179)
            {
                const size_t v180 = (static_cast<size_t>(v51) + static_cast<size_t>(1));
                v181 = v180;
            }
            else
            {
                v181 = 0;
            }

            const double v182 = static_cast<double>(input.m_controls.m_volume[v181]);
            const bool v183 = (0x119799812dea11p-92 <= v182);
            double v188;
            if (v183)
            {
                const bool v184 = (v51 < 3);
                size_t v186;
                if (v184)
                {
                    const size_t v185 = (static_cast<size_t>(v51) + static_cast<size_t>(1));
                    v186 = v185;
                }
                else
                {
                    v186 = 0;
                }

                const double v187 = static_cast<double>(input.m_controls.m_volume[v186]);
                v188 = v187;
            }
            else
            {
                v188 = 0x119799812dea11p-92;
            }

            const bool v189 = (v178 == v188);
            const bool v190 = (v189 == true);
            float v199;
            if (v190)
            {
                const float v191 = static_cast<float>(v178);
                v199 = v191;
            }
            else
            {
                const double v192 = static_cast<double>(v50);
                const double v193 = (v188 / v178);
                const double v194 = std::log(v193);
                const double v195 = (v192 * v194);
                const double v196 = std::exp(v195);
                const double v197 = (v178 * v196);
                const float v198 = static_cast<float>(v197);
                v199 = v198;
            }

            const float v200 = (v174 * v199);
            const float v201 = (v53 * v200);
            const double v202 = static_cast<double>(input.m_controls.m_bassCutoff[v51]);
            const bool v203 = (0x119799812dea11p-92 <= v202);
            double v205;
            if (v203)
            {
                const double v204 = static_cast<double>(input.m_controls.m_bassCutoff[v51]);
                v205 = v204;
            }
            else
            {
                v205 = 0x119799812dea11p-92;
            }

            const bool v206 = (v51 < 3);
            size_t v208;
            if (v206)
            {
                const size_t v207 = (static_cast<size_t>(v51) + static_cast<size_t>(1));
                v208 = v207;
            }
            else
            {
                v208 = 0;
            }

            const double v209 = static_cast<double>(input.m_controls.m_bassCutoff[v208]);
            const bool v210 = (0x119799812dea11p-92 <= v209);
            double v215;
            if (v210)
            {
                const bool v211 = (v51 < 3);
                size_t v213;
                if (v211)
                {
                    const size_t v212 = (static_cast<size_t>(v51) + static_cast<size_t>(1));
                    v213 = v212;
                }
                else
                {
                    v213 = 0;
                }

                const double v214 = static_cast<double>(input.m_controls.m_bassCutoff[v213]);
                v215 = v214;
            }
            else
            {
                v215 = 0x119799812dea11p-92;
            }

            const bool v216 = (v205 == v215);
            const bool v217 = (v216 == true);
            float v226;
            if (v217)
            {
                const float v218 = static_cast<float>(v205);
                v226 = v218;
            }
            else
            {
                const double v219 = static_cast<double>(v50);
                const double v220 = (v215 / v205);
                const double v221 = std::log(v220);
                const double v222 = (v219 * v221);
                const double v223 = std::exp(v222);
                const double v224 = (v205 * v223);
                const float v225 = static_cast<float>(v224);
                v226 = v225;
            }

            const bool v227 = (v52 < v226);
            float v236;
            if (v227)
            {
                v236 = 0.0f;
            }
            else
            {
                const float v228 = (v226 * 0x800000p-20f);
                const bool v229 = (v228 < v52);
                float v235;
                if (v229)
                {
                    v235 = 1.0f;
                }
                else
                {
                    const float v230 = (v52 / v226);
                    const double v231 = static_cast<double>(v230);
                    const double v232 = std::log2(v231);
                    const float v233 = static_cast<float>(v232);
                    const float v234 = (v233 / 0xc00000p-22f);
                    v235 = v234;
                }

                v236 = v235;
            }

            const double v237 = static_cast<double>(input.m_controls.m_azimuthFactor[v51]);
            const bool v238 = (0x119799812dea11p-92 <= v237);
            double v240;
            if (v238)
            {
                const double v239 = static_cast<double>(input.m_controls.m_azimuthFactor[v51]);
                v240 = v239;
            }
            else
            {
                v240 = 0x119799812dea11p-92;
            }

            const bool v241 = (v51 < 3);
            size_t v243;
            if (v241)
            {
                const size_t v242 = (static_cast<size_t>(v51) + static_cast<size_t>(1));
                v243 = v242;
            }
            else
            {
                v243 = 0;
            }

            const double v244 = static_cast<double>(input.m_controls.m_azimuthFactor[v243]);
            const bool v245 = (0x119799812dea11p-92 <= v244);
            double v250;
            if (v245)
            {
                const bool v246 = (v51 < 3);
                size_t v248;
                if (v246)
                {
                    const size_t v247 = (static_cast<size_t>(v51) + static_cast<size_t>(1));
                    v248 = v247;
                }
                else
                {
                    v248 = 0;
                }

                const double v249 = static_cast<double>(input.m_controls.m_azimuthFactor[v248]);
                v250 = v249;
            }
            else
            {
                v250 = 0x119799812dea11p-92;
            }

            const bool v251 = (v240 == v250);
            const bool v252 = (v251 == true);
            float v261;
            if (v252)
            {
                const float v253 = static_cast<float>(v240);
                v261 = v253;
            }
            else
            {
                const double v254 = static_cast<double>(v50);
                const double v255 = (v250 / v240);
                const double v256 = std::log(v255);
                const double v257 = (v254 * v256);
                const double v258 = std::exp(v257);
                const double v259 = (v240 * v258);
                const float v260 = static_cast<float>(v259);
                v261 = v260;
            }

            const double v262 = static_cast<double>(v261);
            const double v263 = static_cast<double>(v52);
            const double v264 = std::log2(v263);
            const float v265 = static_cast<float>(v264);
            const float v266 = (v265 + 0xa00000p-20f);
            const double v267 = static_cast<double>(v266);
            const double v268 = (v262 * v267);
            const double v269 = (v268 + input.m_controls.m_azimuthOffset);
            const double v270 = std::floor(v269);
            const double v271 = (v269 - v270);
            const float v272 = static_cast<float>(v271);
            const bool v273 = (v51 < 3);
            size_t v275;
            if (v273)
            {
                const size_t v274 = (static_cast<size_t>(v51) + static_cast<size_t>(1));
                v275 = v274;
            }
            else
            {
                v275 = 0;
            }

            const float v276 = (input.m_controls.m_unison[v275] - input.m_controls.m_unison[v51]);
            const float v277 = (v276 * v50);
            const float v278 = (input.m_controls.m_unison[v51] + v277);
            const float v279 = (0x800000p-22f * v278);
            const bool v280 = (1.0f <= v279);
            float v282;
            if (v280)
            {
                v282 = 1.0f;
            }
            else
            {
                const float v281 = (0x800000p-22f * v278);
                v282 = v281;
            }

            const bool v283 = (1.0f <= v278);
            float v284;
            if (v283)
            {
                v284 = 1.0f;
            }
            else
            {
                v284 = v278;
            }

            const float v285 = (v282 * 0x800000p-22f);
            const float v286 = MultiChannelNumber<float, 1>::Splat(v285).Exp2()[0];
            const float v287 = (v286 - 1.0f);
            const float v288 = (v287 / 0xc00000p-22f);
            const float v289 = (v284 * 0x800000p-22f);
            const float v290 = MultiChannelNumber<float, 1>::Splat(v289).Exp2()[0];
            const float v291 = (v290 - 1.0f);
            const float v292 = (v291 / 0xc00000p-22f);
            const float v293 = (v288 * v288);
            const float v294 = (1.0f + v293);
            const float v295 = (v288 * v288);
            const float v296 = (v294 + v295);
            const float v297 = (v292 * v292);
            const float v298 = (v296 + v297);
            const float v299 = (v292 * v292);
            const float v300 = (v298 + v299);
            const float v301 = std::sqrt(v300);
            struct loop_v302_Type
            {
            };

            [[maybe_unused]] loop_v302_Type loop_v302;
            for (std::size_t v303 = 0; v303 < 5; ++v303)
            {
                const bool v304 = (v303 == 0);
                bool v305;
                if (v304)
                {
                    v305 = true;
                }
                else
                {
                    v305 = false;
                }

                const bool v306 = (v305 == true);
                float v309;
                if (v306)
                {
                    v309 = 1.0f;
                }
                else
                {
                    const bool v307 = (v303 <= 2);
                    float v308;
                    if (v307)
                    {
                        v308 = v288;
                    }
                    else
                    {
                        v308 = v292;
                    }

                    v309 = v308;
                }

                const bool v310 = (v309 == 0.0f);
                const bool v311 = !v310;
                const bool v312 = (v311 == true);
                if (v312)
                {
                    const bool v313 = (v303 == 0);
                    bool v314;
                    if (v313)
                    {
                        v314 = true;
                    }
                    else
                    {
                        v314 = false;
                    }

                    const bool v315 = (v314 == true);
                    float v318;
                    if (v315)
                    {
                        v318 = 0.0f;
                    }
                    else
                    {
                        const bool v316 = (v303 <= 2);
                        float v317;
                        if (v316)
                        {
                            v317 = v282;
                        }
                        else
                        {
                            v317 = v284;
                        }

                        v318 = v317;
                    }

                    const bool v319 = (v303 == 1);
                    bool v320;
                    if (v319)
                    {
                        v320 = true;
                    }
                    else
                    {
                        v320 = false;
                    }

                    bool v323;
                    if (v320)
                    {
                        v323 = true;
                    }
                    else
                    {
                        const bool v321 = (v303 == 3);
                        bool v322;
                        if (v321)
                        {
                            v322 = true;
                        }
                        else
                        {
                            v322 = false;
                        }

                        v323 = v322;
                    }

                    const bool v324 = (v323 == true);
                    float v326;
                    if (v324)
                    {
                        const float v325 = (-v318);
                        v326 = v325;
                    }
                    else
                    {
                        v326 = v318;
                    }

                    const bool v327 = (v303 <= 2);
                    float v328;
                    if (v327)
                    {
                        v328 = 0x800000p-20f;
                    }
                    else
                    {
                        v328 = 0x800000p-21f;
                    }

                    const float v329 = (v326 / v328);
                    const double v330 = static_cast<double>(0x87ae14p-23f);
                    const double v331 = std::log(v330);
                    const double v332 = static_cast<double>(v326);
                    const double v333 = (v331 * v332);
                    const double v334 = std::exp(v333);
                    const float v335 = static_cast<float>(v334);
                    const double v336 = static_cast<double>(v335);
                    const double v337 = (v54 * v336);
                    const double v338 = static_cast<double>(v91);
                    const double v339 = (v337 * v338);
                    const float v340 = static_cast<float>(v339);
                    const float v341 = (v272 + v329);
                    const float v342 = (v272 + v329);
                    const float v343 = std::floor(v342);
                    const float v344 = (v341 - v343);
                    const float v345 = (0x800000p-22f * v236);
                    const float v346 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v344))[0];
                    const float v347 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v344))[0];
                    const float v348 = (v345 * v346);
                    const float v349 = (v345 * v347);
                    const float v350 = (v348 * v348);
                    const float v351 = (v350 + 0xd80000p-19f);
                    const float v352 = (v348 * v351);
                    const float v353 = (v348 * 0x900000p-20f);
                    const float v354 = std::fma(v353, v348, 0xd80000p-19f);
                    const float v355 = (v352 / v354);
                    const float v356 = (-1.0f);
                    const bool v357 = (v356 < v355);
                    float v359;
                    if (v357)
                    {
                        v359 = v355;
                    }
                    else
                    {
                        const float v358 = (-1.0f);
                        v359 = v358;
                    }

                    const bool v360 = (v359 < 1.0f);
                    float v365;
                    if (v360)
                    {
                        const float v361 = (-1.0f);
                        const bool v362 = (v361 < v355);
                        float v364;
                        if (v362)
                        {
                            v364 = v355;
                        }
                        else
                        {
                            const float v363 = (-1.0f);
                            v364 = v363;
                        }

                        v365 = v364;
                    }
                    else
                    {
                        v365 = 1.0f;
                    }

                    const float v366 = (0x800000p-24f * v365);
                    const float v367 = (0x800000p-24f + v366);
                    const float v368 = (v349 * v349);
                    const float v369 = (v368 + 0xd80000p-19f);
                    const float v370 = (v349 * v369);
                    const float v371 = (v349 * 0x900000p-20f);
                    const float v372 = std::fma(v371, v349, 0xd80000p-19f);
                    const float v373 = (v370 / v372);
                    const float v374 = (-1.0f);
                    const bool v375 = (v374 < v373);
                    float v377;
                    if (v375)
                    {
                        v377 = v373;
                    }
                    else
                    {
                        const float v376 = (-1.0f);
                        v377 = v376;
                    }

                    const bool v378 = (v377 < 1.0f);
                    float v383;
                    if (v378)
                    {
                        const float v379 = (-1.0f);
                        const bool v380 = (v379 < v373);
                        float v382;
                        if (v380)
                        {
                            v382 = v373;
                        }
                        else
                        {
                            const float v381 = (-1.0f);
                            v382 = v381;
                        }

                        v383 = v382;
                    }
                    else
                    {
                        v383 = 1.0f;
                    }

                    const float v384 = (0x800000p-24f * v383);
                    const float v385 = (0x800000p-24f + v384);
                    const float v386 = (1.0f - v367);
                    const float v387 = (1.0f - v385);
                    const float v388 = (v386 * v385);
                    const float v389 = (v388 / 0x800000p-21f);
                    const float v390 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v389))[0];
                    const float v391 = (v367 * v385);
                    const float v392 = (v391 / 0x800000p-21f);
                    const float v393 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v392))[0];
                    const float v394 = (v367 * v387);
                    const float v395 = (v394 / 0x800000p-21f);
                    const float v396 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v395))[0];
                    const float v397 = (v386 * v387);
                    const float v398 = (v397 / 0x800000p-21f);
                    const float v399 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v398))[0];
                    static_assert(Size == 4);
                    Vector v400{};
                    for (std::size_t v401 = 0; v401 < 4; ++v401)
                    {
                        const bool v402 = (v401 == 0);
                        bool v403;
                        if (v402)
                        {
                            v403 = true;
                        }
                        else
                        {
                            v403 = false;
                        }

                        const bool v404 = (v403 == true);
                        float v413;
                        if (v404)
                        {
                            v413 = v390;
                        }
                        else
                        {
                            const bool v405 = (v401 == 1);
                            bool v406;
                            if (v405)
                            {
                                v406 = true;
                            }
                            else
                            {
                                v406 = false;
                            }

                            const bool v407 = (v406 == true);
                            float v412;
                            if (v407)
                            {
                                v412 = v393;
                            }
                            else
                            {
                                const bool v408 = (v401 == 2);
                                bool v409;
                                if (v408)
                                {
                                    v409 = true;
                                }
                                else
                                {
                                    v409 = false;
                                }

                                const bool v410 = (v409 == true);
                                float v411;
                                if (v410)
                                {
                                    v411 = v396;
                                }
                                else
                                {
                                    v411 = v399;
                                }

                                v412 = v411;
                            }

                            v413 = v412;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v400[v401] = v413;
                    }

                    const float v414 = (v92 * v335);
                    const float v415 = (v414 * 0x800000p-11f);
                    const float v416 = std::floor(v415);
                    const double v417 = static_cast<double>(v416);
                    const std::int64_t v418 = CodegenInteger::SaturatingFromFloat(v417);
                    const float v419 = (v309 / v301);
                    const float v420 = (v201 * v419);
                    const float v421 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v340))[0];
                    const float v422 = (v420 * v421);
                    const float v423 = (v309 / v301);
                    const float v424 = (v201 * v423);
                    const float v425 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v340))[0];
                    const float v426 = (v424 * v425);
                    struct loop_v427_Type
                    {
                    };

                    [[maybe_unused]] loop_v427_Type loop_v427;
                    for (std::size_t v428 = 0; v428 < 17; ++v428)
                    {
                        const bool v429 = (static_cast<std::int64_t>(-8LL) <= v418);
                        bool v430;
                        if (v429)
                        {
                            v430 = true;
                        }
                        else
                        {
                            v430 = false;
                        }

                        bool v445;
                        size_t v446;
                        if (v430)
                        {
                            const bool v431 = (v418 <= static_cast<std::int64_t>(2055LL));
                            bool v432;
                            if (v431)
                            {
                                v432 = true;
                            }
                            else
                            {
                                v432 = false;
                            }

                            bool v443;
                            size_t v444;
                            if (v432)
                            {
                                const std::int64_t v433 = static_cast<std::int64_t>(v428);
                                const std::int64_t v434 = (static_cast<std::int64_t>(v418) + static_cast<std::int64_t>(v433));
                                const std::int64_t v435 = (static_cast<std::int64_t>(v434) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                                const bool v436 = (static_cast<std::int64_t>(0LL) < v435);
                                bool v441;
                                size_t v442;
                                if (v436)
                                {
                                    const bool v437 = (v435 < static_cast<std::int64_t>(2048LL));
                                    bool v439;
                                    size_t v440;
                                    if (v437)
                                    {
                                        const size_t v438 = static_cast<size_t>(v435);
                                        v439 = true;
                                        v440 = v438;
                                    }
                                    else
                                    {
                                        v439 = false;
                                        v440 = size_t{};
                                    }

                                    v441 = v439;
                                    v442 = v440;
                                }
                                else
                                {
                                    v441 = false;
                                    v442 = size_t{};
                                }

                                v443 = v441;
                                v444 = v442;
                            }
                            else
                            {
                                v443 = false;
                                v444 = size_t{};
                            }

                            v445 = v443;
                            v446 = v444;
                        }
                        else
                        {
                            v445 = false;
                            v446 = size_t{};
                        }

                        if (v445)
                        {
                            const float v467 = static_cast<float>(v446);
                            const float v468 = (v415 - v467);
                            const float v469 = (v468 + 0x800000p-20f);
                            const float v470 = (v469 * 0x800000p-11f);
                            const float v471 = (v470 / 0x880000p-19f);
                            const double v472 = static_cast<double>(v471);
                            const std::int64_t v473 = CodegenInteger::SaturatingFromFloat(v472);
                            const bool v474 = (v471 <= 0.0f);
                            float v503;
                            float v504;
                            if (v474)
                            {
                                const float v475 = state.m_model.m_extraction.m_hann.m_real[0];
                                const float v476 = state.m_model.m_extraction.m_hann.m_imag[0];
                                v503 = v475;
                                v504 = v476;
                            }
                            else
                            {
                                const bool v477 = (static_cast<std::int64_t>(0LL) <= v473);
                                float v501;
                                float v502;
                                if (v477)
                                {
                                    const size_t v478 = static_cast<size_t>(v473);
                                    const bool v479 = (v478 < 4096);
                                    float v497;
                                    float v498;
                                    if (v479)
                                    {
                                        const size_t v480 = (static_cast<size_t>(v478) + static_cast<size_t>(1));
                                        const float v481 = static_cast<float>(v478);
                                        const float v482 = (v471 - v481);
                                        const float v483 = state.m_model.m_extraction.m_hann.m_real[v478];
                                        const float v484 = (1.0f - v482);
                                        const float v485 = (v483 * v484);
                                        const float v486 = state.m_model.m_extraction.m_hann.m_real[v480];
                                        const float v487 = (v486 * v482);
                                        const float v488 = (v485 + v487);
                                        const float v489 = state.m_model.m_extraction.m_hann.m_imag[v478];
                                        const float v490 = (1.0f - v482);
                                        const float v491 = (v489 * v490);
                                        const float v492 = state.m_model.m_extraction.m_hann.m_imag[v480];
                                        const float v493 = (v492 * v482);
                                        const float v494 = (v491 + v493);
                                        v497 = v488;
                                        v498 = v494;
                                    }
                                    else
                                    {
                                        const float v495 = state.m_model.m_extraction.m_hann.m_real[4096];
                                        const float v496 = state.m_model.m_extraction.m_hann.m_imag[4096];
                                        v497 = v495;
                                        v498 = v496;
                                    }

                                    v501 = v497;
                                    v502 = v498;
                                }
                                else
                                {
                                    const float v499 = state.m_model.m_extraction.m_hann.m_real[0];
                                    const float v500 = state.m_model.m_extraction.m_hann.m_imag[0];
                                    v501 = v499;
                                    v502 = v500;
                                }

                                v503 = v501;
                                v504 = v502;
                            }

                            static_assert(Size == 4);
                            Vector v505{};
                            for (std::size_t v506 = 0; v506 < 4; ++v506)
                            {
                                const float v507 = (v422 * v503);
                                const float v508 = (v426 * v504);
                                const float v509 = (v507 - v508);
                                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                                v505[v506] = v509;
                            }

                            static_assert(Size == 4);
                            Vector v510{};
                            for (std::size_t v511 = 0; v511 < 4; ++v511)
                            {
                                const float v512 = (v422 * v504);
                                const float v513 = (v426 * v503);
                                const float v514 = (v512 + v513);
                                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                                v510[v511] = v514;
                            }

                            const Vector v515 = (v505 * v400);
                            const Vector v516 = (v510 * v400);
                            const Vector v517 = (state.m_output.m_real[v446] + v515);
                            state.m_output.m_real[v446] = v517;
                            const Vector v518 = (state.m_output.m_imag[v446] + v516);
                            state.m_output.m_imag[v446] = v518;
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

            const bool v519 = (v51 < 3);
            size_t v521;
            if (v519)
            {
                const size_t v520 = (static_cast<size_t>(v51) + static_cast<size_t>(1));
                v521 = v520;
            }
            else
            {
                v521 = 0;
            }

            const float v522 = (input.m_controls.m_feedback[v521] - input.m_controls.m_feedback[v51]);
            const float v523 = (v522 * v50);
            const float v524 = (input.m_controls.m_feedback[v51] + v523);
            const bool v525 = (0xa7c5acp-40f <= v201);
            float v526;
            if (v525)
            {
                v526 = v201;
            }
            else
            {
                v526 = 0xa7c5acp-40f;
            }

            const float v527 = (v526 / v53);
            const double v528 = static_cast<double>(v527);
            const double v529 = std::log2(v528);
            const float v530 = static_cast<float>(v529);
            const float v531 = (v524 * v530);
            const float v532 = MultiChannelNumber<float, 1>::Splat(v531).Exp2()[0];
            const float v533 = (v53 * v532);
            const float v534 = (0x800000p-13f * v52);
            const double v535 = static_cast<double>(v534);
            const double v536 = (v54 + v535);
            std::get<0>(state.m_model.m_atoms.m_entries[v25]) = v46;
            std::get<1>(state.m_model.m_atoms.m_entries[v25]) = v47;
            std::get<2>(state.m_model.m_atoms.m_entries[v25]) = v48;
            std::get<3>(state.m_model.m_atoms.m_entries[v25]) = v49;
            std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v25])) = v50;
            std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v25])) = v51;
            std::get<5>(state.m_model.m_atoms.m_entries[v25]) = v52;
            std::get<6>(state.m_model.m_atoms.m_entries[v25]) = v533;
            std::get<7>(state.m_model.m_atoms.m_entries[v25]) = v536;
        }

        struct loop_v537_Type
        {
        };

        [[maybe_unused]] loop_v537_Type loop_v537;
        for (std::size_t v538 = 0; v538 < 2047; ++v538)
        {
            const size_t v539 = (static_cast<size_t>(v538) + static_cast<size_t>(1));
            const float v560 = state.m_model.m_residual[v539];
            const bool v561 = (0.0f < v560);
            if (v561)
            {
                const float v562 = static_cast<float>(v539);
                const float v563 = (v562 / 0x800000p-11f);
                const float v584 = state.m_model.m_binLogFrequencies[v539];
                const bool v585 = (v584 <= 0.0f);
                float v634;
                if (v585)
                {
                    const double v586 = static_cast<double>(input.m_linearFrequency[0]);
                    const bool v587 = (0x119799812dea11p-92 <= v586);
                    double v589;
                    if (v587)
                    {
                        const double v588 = static_cast<double>(input.m_linearFrequency[0]);
                        v589 = v588;
                    }
                    else
                    {
                        v589 = 0x119799812dea11p-92;
                    }

                    const float v590 = static_cast<float>(v589);
                    v634 = v590;
                }
                else
                {
                    const bool v591 = (0xc00000p-21f < v584);
                    float v633;
                    if (v591)
                    {
                        const double v592 = static_cast<double>(input.m_linearFrequency[3]);
                        const bool v593 = (0x119799812dea11p-92 <= v592);
                        double v595;
                        if (v593)
                        {
                            const double v594 = static_cast<double>(input.m_linearFrequency[3]);
                            v595 = v594;
                        }
                        else
                        {
                            v595 = 0x119799812dea11p-92;
                        }

                        const float v596 = static_cast<float>(v595);
                        v633 = v596;
                    }
                    else
                    {
                        const bool v597 = (v584 <= 0x800000p-22f);
                        float v606;
                        size_t v607;
                        if (v597)
                        {
                            const float v598 = (v584 / 0x800000p-22f);
                            v606 = v598;
                            v607 = 0;
                        }
                        else
                        {
                            const bool v599 = (v584 <= 0x800000p-21f);
                            float v604;
                            size_t v605;
                            if (v599)
                            {
                                const float v600 = (v584 - 0x800000p-22f);
                                const float v601 = (v600 / 0x800000p-22f);
                                v604 = v601;
                                v605 = 1;
                            }
                            else
                            {
                                const float v602 = (v584 - 0x800000p-21f);
                                const float v603 = (v602 / 0x800000p-22f);
                                v604 = v603;
                                v605 = 2;
                            }

                            v606 = v604;
                            v607 = v605;
                        }

                        const double v608 = static_cast<double>(input.m_linearFrequency[v607]);
                        const bool v609 = (0x119799812dea11p-92 <= v608);
                        double v611;
                        if (v609)
                        {
                            const double v610 = static_cast<double>(input.m_linearFrequency[v607]);
                            v611 = v610;
                        }
                        else
                        {
                            v611 = 0x119799812dea11p-92;
                        }

                        const bool v612 = (v607 < 3);
                        size_t v614;
                        if (v612)
                        {
                            const size_t v613 = (static_cast<size_t>(v607) + static_cast<size_t>(1));
                            v614 = v613;
                        }
                        else
                        {
                            v614 = 0;
                        }

                        const double v615 = static_cast<double>(input.m_linearFrequency[v614]);
                        const bool v616 = (0x119799812dea11p-92 <= v615);
                        double v621;
                        if (v616)
                        {
                            const bool v617 = (v607 < 3);
                            size_t v619;
                            if (v617)
                            {
                                const size_t v618 = (static_cast<size_t>(v607) + static_cast<size_t>(1));
                                v619 = v618;
                            }
                            else
                            {
                                v619 = 0;
                            }

                            const double v620 = static_cast<double>(input.m_linearFrequency[v619]);
                            v621 = v620;
                        }
                        else
                        {
                            v621 = 0x119799812dea11p-92;
                        }

                        const bool v622 = (v611 == v621);
                        const bool v623 = (v622 == true);
                        float v632;
                        if (v623)
                        {
                            const float v624 = static_cast<float>(v611);
                            v632 = v624;
                        }
                        else
                        {
                            const double v625 = static_cast<double>(v606);
                            const double v626 = (v621 / v611);
                            const double v627 = std::log(v626);
                            const double v628 = (v625 * v627);
                            const double v629 = std::exp(v628);
                            const double v630 = (v611 * v629);
                            const float v631 = static_cast<float>(v630);
                            v632 = v631;
                        }

                        v633 = v632;
                    }

                    v634 = v633;
                }

                const float v635 = (v584 * v634);
                const float v636 = (v635 * 0x800000p-21f);
                const float v637 = std::floor(v636);
                const double v638 = static_cast<double>(v637);
                const std::int64_t v639 = CodegenInteger::SaturatingFromFloat(v638);
                const std::int64_t v640 = CodegenInteger::FloorMod(v639, static_cast<std::int64_t>(4LL));
                const float v641 = (v636 - v637);
                const size_t v642 = static_cast<size_t>(v640);
                const double v643 = static_cast<double>(input.m_controls.m_base[v642]);
                const bool v644 = (0x119799812dea11p-92 <= v643);
                double v646;
                if (v644)
                {
                    const double v645 = static_cast<double>(input.m_controls.m_base[v642]);
                    v646 = v645;
                }
                else
                {
                    v646 = 0x119799812dea11p-92;
                }

                const bool v647 = (v642 < 3);
                size_t v649;
                if (v647)
                {
                    const size_t v648 = (static_cast<size_t>(v642) + static_cast<size_t>(1));
                    v649 = v648;
                }
                else
                {
                    v649 = 0;
                }

                const double v650 = static_cast<double>(input.m_controls.m_base[v649]);
                const bool v651 = (0x119799812dea11p-92 <= v650);
                double v656;
                if (v651)
                {
                    const bool v652 = (v642 < 3);
                    size_t v654;
                    if (v652)
                    {
                        const size_t v653 = (static_cast<size_t>(v642) + static_cast<size_t>(1));
                        v654 = v653;
                    }
                    else
                    {
                        v654 = 0;
                    }

                    const double v655 = static_cast<double>(input.m_controls.m_base[v654]);
                    v656 = v655;
                }
                else
                {
                    v656 = 0x119799812dea11p-92;
                }

                const bool v657 = (v646 == v656);
                const bool v658 = (v657 == true);
                float v667;
                if (v658)
                {
                    const float v659 = static_cast<float>(v646);
                    v667 = v659;
                }
                else
                {
                    const double v660 = static_cast<double>(v641);
                    const double v661 = (v656 / v646);
                    const double v662 = std::log(v661);
                    const double v663 = (v660 * v662);
                    const double v664 = std::exp(v663);
                    const double v665 = (v646 * v664);
                    const float v666 = static_cast<float>(v665);
                    v667 = v666;
                }

                const double v668 = static_cast<double>(input.m_controls.m_width[v642]);
                const bool v669 = (0x119799812dea11p-92 <= v668);
                double v671;
                if (v669)
                {
                    const double v670 = static_cast<double>(input.m_controls.m_width[v642]);
                    v671 = v670;
                }
                else
                {
                    v671 = 0x119799812dea11p-92;
                }

                const bool v672 = (v642 < 3);
                size_t v674;
                if (v672)
                {
                    const size_t v673 = (static_cast<size_t>(v642) + static_cast<size_t>(1));
                    v674 = v673;
                }
                else
                {
                    v674 = 0;
                }

                const double v675 = static_cast<double>(input.m_controls.m_width[v674]);
                const bool v676 = (0x119799812dea11p-92 <= v675);
                double v681;
                if (v676)
                {
                    const bool v677 = (v642 < 3);
                    size_t v679;
                    if (v677)
                    {
                        const size_t v678 = (static_cast<size_t>(v642) + static_cast<size_t>(1));
                        v679 = v678;
                    }
                    else
                    {
                        v679 = 0;
                    }

                    const double v680 = static_cast<double>(input.m_controls.m_width[v679]);
                    v681 = v680;
                }
                else
                {
                    v681 = 0x119799812dea11p-92;
                }

                const bool v682 = (v671 == v681);
                const bool v683 = (v682 == true);
                float v692;
                if (v683)
                {
                    const float v684 = static_cast<float>(v671);
                    v692 = v684;
                }
                else
                {
                    const double v685 = static_cast<double>(v641);
                    const double v686 = (v681 / v671);
                    const double v687 = std::log(v686);
                    const double v688 = (v685 * v687);
                    const double v689 = std::exp(v688);
                    const double v690 = (v671 * v689);
                    const float v691 = static_cast<float>(v690);
                    v692 = v691;
                }

                const float v693 = (v667 * v692);
                const bool v694 = (v563 < v667);
                float v708;
                if (v694)
                {
                    const double v695 = static_cast<double>(0xa00000p-20f);
                    const double v696 = std::log(v695);
                    const float v697 = (-0xc00000p-20f);
                    const float v698 = (v667 / v563);
                    const double v699 = static_cast<double>(v698);
                    const double v700 = std::log2(v699);
                    const float v701 = static_cast<float>(v700);
                    const float v702 = (v697 * v701);
                    const float v703 = (v702 / 0xa00000p-19f);
                    const double v704 = static_cast<double>(v703);
                    const double v705 = (v696 * v704);
                    const double v706 = std::exp(v705);
                    const float v707 = static_cast<float>(v706);
                    v708 = v707;
                }
                else
                {
                    v708 = 1.0f;
                }

                const bool v709 = (v693 < v563);
                float v723;
                if (v709)
                {
                    const double v710 = static_cast<double>(0xa00000p-20f);
                    const double v711 = std::log(v710);
                    const float v712 = (-0xc00000p-20f);
                    const float v713 = (v563 / v693);
                    const double v714 = static_cast<double>(v713);
                    const double v715 = std::log2(v714);
                    const float v716 = static_cast<float>(v715);
                    const float v717 = (v712 * v716);
                    const float v718 = (v717 / 0xa00000p-19f);
                    const double v719 = static_cast<double>(v718);
                    const double v720 = (v711 * v719);
                    const double v721 = std::exp(v720);
                    const float v722 = static_cast<float>(v721);
                    v723 = v722;
                }
                else
                {
                    v723 = 1.0f;
                }

                const float v724 = (v708 * v723);
                const double v725 = static_cast<double>(input.m_controls.m_volume[v642]);
                const bool v726 = (0x119799812dea11p-92 <= v725);
                double v728;
                if (v726)
                {
                    const double v727 = static_cast<double>(input.m_controls.m_volume[v642]);
                    v728 = v727;
                }
                else
                {
                    v728 = 0x119799812dea11p-92;
                }

                const bool v729 = (v642 < 3);
                size_t v731;
                if (v729)
                {
                    const size_t v730 = (static_cast<size_t>(v642) + static_cast<size_t>(1));
                    v731 = v730;
                }
                else
                {
                    v731 = 0;
                }

                const double v732 = static_cast<double>(input.m_controls.m_volume[v731]);
                const bool v733 = (0x119799812dea11p-92 <= v732);
                double v738;
                if (v733)
                {
                    const bool v734 = (v642 < 3);
                    size_t v736;
                    if (v734)
                    {
                        const size_t v735 = (static_cast<size_t>(v642) + static_cast<size_t>(1));
                        v736 = v735;
                    }
                    else
                    {
                        v736 = 0;
                    }

                    const double v737 = static_cast<double>(input.m_controls.m_volume[v736]);
                    v738 = v737;
                }
                else
                {
                    v738 = 0x119799812dea11p-92;
                }

                const bool v739 = (v728 == v738);
                const bool v740 = (v739 == true);
                float v749;
                if (v740)
                {
                    const float v741 = static_cast<float>(v728);
                    v749 = v741;
                }
                else
                {
                    const double v742 = static_cast<double>(v641);
                    const double v743 = (v738 / v728);
                    const double v744 = std::log(v743);
                    const double v745 = (v742 * v744);
                    const double v746 = std::exp(v745);
                    const double v747 = (v728 * v746);
                    const float v748 = static_cast<float>(v747);
                    v749 = v748;
                }

                const float v750 = (v724 * v749);
                const float v751 = (v560 * v750);
                const double v752 = static_cast<double>(input.m_controls.m_azimuthFactor[v642]);
                const bool v753 = (0x119799812dea11p-92 <= v752);
                double v755;
                if (v753)
                {
                    const double v754 = static_cast<double>(input.m_controls.m_azimuthFactor[v642]);
                    v755 = v754;
                }
                else
                {
                    v755 = 0x119799812dea11p-92;
                }

                const bool v756 = (v642 < 3);
                size_t v758;
                if (v756)
                {
                    const size_t v757 = (static_cast<size_t>(v642) + static_cast<size_t>(1));
                    v758 = v757;
                }
                else
                {
                    v758 = 0;
                }

                const double v759 = static_cast<double>(input.m_controls.m_azimuthFactor[v758]);
                const bool v760 = (0x119799812dea11p-92 <= v759);
                double v765;
                if (v760)
                {
                    const bool v761 = (v642 < 3);
                    size_t v763;
                    if (v761)
                    {
                        const size_t v762 = (static_cast<size_t>(v642) + static_cast<size_t>(1));
                        v763 = v762;
                    }
                    else
                    {
                        v763 = 0;
                    }

                    const double v764 = static_cast<double>(input.m_controls.m_azimuthFactor[v763]);
                    v765 = v764;
                }
                else
                {
                    v765 = 0x119799812dea11p-92;
                }

                const bool v766 = (v755 == v765);
                const bool v767 = (v766 == true);
                float v776;
                if (v767)
                {
                    const float v768 = static_cast<float>(v755);
                    v776 = v768;
                }
                else
                {
                    const double v769 = static_cast<double>(v641);
                    const double v770 = (v765 / v755);
                    const double v771 = std::log(v770);
                    const double v772 = (v769 * v771);
                    const double v773 = std::exp(v772);
                    const double v774 = (v755 * v773);
                    const float v775 = static_cast<float>(v774);
                    v776 = v775;
                }

                const double v777 = static_cast<double>(v776);
                const double v778 = static_cast<double>(v584);
                const double v779 = (v777 * v778);
                const double v780 = (v779 + input.m_controls.m_azimuthOffset);
                const double v781 = std::floor(v780);
                const double v782 = (v780 - v781);
                const float v783 = static_cast<float>(v782);
                const double v784 = static_cast<double>(input.m_controls.m_bassCutoff[v642]);
                const bool v785 = (0x119799812dea11p-92 <= v784);
                double v787;
                if (v785)
                {
                    const double v786 = static_cast<double>(input.m_controls.m_bassCutoff[v642]);
                    v787 = v786;
                }
                else
                {
                    v787 = 0x119799812dea11p-92;
                }

                const bool v788 = (v642 < 3);
                size_t v790;
                if (v788)
                {
                    const size_t v789 = (static_cast<size_t>(v642) + static_cast<size_t>(1));
                    v790 = v789;
                }
                else
                {
                    v790 = 0;
                }

                const double v791 = static_cast<double>(input.m_controls.m_bassCutoff[v790]);
                const bool v792 = (0x119799812dea11p-92 <= v791);
                double v797;
                if (v792)
                {
                    const bool v793 = (v642 < 3);
                    size_t v795;
                    if (v793)
                    {
                        const size_t v794 = (static_cast<size_t>(v642) + static_cast<size_t>(1));
                        v795 = v794;
                    }
                    else
                    {
                        v795 = 0;
                    }

                    const double v796 = static_cast<double>(input.m_controls.m_bassCutoff[v795]);
                    v797 = v796;
                }
                else
                {
                    v797 = 0x119799812dea11p-92;
                }

                const bool v798 = (v787 == v797);
                const bool v799 = (v798 == true);
                float v808;
                if (v799)
                {
                    const float v800 = static_cast<float>(v787);
                    v808 = v800;
                }
                else
                {
                    const double v801 = static_cast<double>(v641);
                    const double v802 = (v797 / v787);
                    const double v803 = std::log(v802);
                    const double v804 = (v801 * v803);
                    const double v805 = std::exp(v804);
                    const double v806 = (v787 * v805);
                    const float v807 = static_cast<float>(v806);
                    v808 = v807;
                }

                const bool v809 = (v563 < v808);
                float v818;
                if (v809)
                {
                    v818 = 0.0f;
                }
                else
                {
                    const float v810 = (v808 * 0x800000p-20f);
                    const bool v811 = (v810 < v563);
                    float v817;
                    if (v811)
                    {
                        v817 = 1.0f;
                    }
                    else
                    {
                        const float v812 = (v563 / v808);
                        const double v813 = static_cast<double>(v812);
                        const double v814 = std::log2(v813);
                        const float v815 = static_cast<float>(v814);
                        const float v816 = (v815 / 0xc00000p-22f);
                        v817 = v816;
                    }

                    v818 = v817;
                }

                const float v819 = (0x800000p-22f * v818);
                const float v820 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v783))[0];
                const float v821 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v783))[0];
                const float v822 = (v819 * v820);
                const float v823 = (v819 * v821);
                const float v824 = (v822 * v822);
                const float v825 = (v824 + 0xd80000p-19f);
                const float v826 = (v822 * v825);
                const float v827 = (v822 * 0x900000p-20f);
                const float v828 = std::fma(v827, v822, 0xd80000p-19f);
                const float v829 = (v826 / v828);
                const float v830 = (-1.0f);
                const bool v831 = (v830 < v829);
                float v833;
                if (v831)
                {
                    v833 = v829;
                }
                else
                {
                    const float v832 = (-1.0f);
                    v833 = v832;
                }

                const bool v834 = (v833 < 1.0f);
                float v839;
                if (v834)
                {
                    const float v835 = (-1.0f);
                    const bool v836 = (v835 < v829);
                    float v838;
                    if (v836)
                    {
                        v838 = v829;
                    }
                    else
                    {
                        const float v837 = (-1.0f);
                        v838 = v837;
                    }

                    v839 = v838;
                }
                else
                {
                    v839 = 1.0f;
                }

                const float v840 = (0x800000p-24f * v839);
                const float v841 = (0x800000p-24f + v840);
                const float v842 = (v823 * v823);
                const float v843 = (v842 + 0xd80000p-19f);
                const float v844 = (v823 * v843);
                const float v845 = (v823 * 0x900000p-20f);
                const float v846 = std::fma(v845, v823, 0xd80000p-19f);
                const float v847 = (v844 / v846);
                const float v848 = (-1.0f);
                const bool v849 = (v848 < v847);
                float v851;
                if (v849)
                {
                    v851 = v847;
                }
                else
                {
                    const float v850 = (-1.0f);
                    v851 = v850;
                }

                const bool v852 = (v851 < 1.0f);
                float v857;
                if (v852)
                {
                    const float v853 = (-1.0f);
                    const bool v854 = (v853 < v847);
                    float v856;
                    if (v854)
                    {
                        v856 = v847;
                    }
                    else
                    {
                        const float v855 = (-1.0f);
                        v856 = v855;
                    }

                    v857 = v856;
                }
                else
                {
                    v857 = 1.0f;
                }

                const float v858 = (0x800000p-24f * v857);
                const float v859 = (0x800000p-24f + v858);
                const float v860 = (1.0f - v841);
                const float v861 = (1.0f - v859);
                const float v862 = (v860 * v859);
                const float v863 = (v862 / 0x800000p-21f);
                const float v864 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v863))[0];
                const float v865 = (v841 * v859);
                const float v866 = (v865 / 0x800000p-21f);
                const float v867 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v866))[0];
                const float v868 = (v841 * v861);
                const float v869 = (v868 / 0x800000p-21f);
                const float v870 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v869))[0];
                const float v871 = (v860 * v861);
                const float v872 = (v871 / 0x800000p-21f);
                const float v873 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v872))[0];
                static_assert(Size == 4);
                Vector v874{};
                for (std::size_t v875 = 0; v875 < 4; ++v875)
                {
                    const bool v876 = (v875 == 0);
                    bool v877;
                    if (v876)
                    {
                        v877 = true;
                    }
                    else
                    {
                        v877 = false;
                    }

                    const bool v878 = (v877 == true);
                    float v887;
                    if (v878)
                    {
                        v887 = v864;
                    }
                    else
                    {
                        const bool v879 = (v875 == 1);
                        bool v880;
                        if (v879)
                        {
                            v880 = true;
                        }
                        else
                        {
                            v880 = false;
                        }

                        const bool v881 = (v880 == true);
                        float v886;
                        if (v881)
                        {
                            v886 = v867;
                        }
                        else
                        {
                            const bool v882 = (v875 == 2);
                            bool v883;
                            if (v882)
                            {
                                v883 = true;
                            }
                            else
                            {
                                v883 = false;
                            }

                            const bool v884 = (v883 == true);
                            float v885;
                            if (v884)
                            {
                                v885 = v870;
                            }
                            else
                            {
                                v885 = v873;
                            }

                            v886 = v885;
                        }

                        v887 = v886;
                    }

                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v874[v875] = v887;
                }

                const float v908 = state.m_phases[v538];
                const float v909 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v908))[0];
                const float v910 = (v751 * v909);
                const float v911 = state.m_phases[v538];
                const float v912 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v911))[0];
                const float v913 = (v751 * v912);
                static_assert(Size == 4);
                Vector v914{};
                for (std::size_t v915 = 0; v915 < 4; ++v915)
                {
                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v914[v915] = v910;
                }

                static_assert(Size == 4);
                Vector v916{};
                for (std::size_t v917 = 0; v917 < 4; ++v917)
                {
                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v916[v917] = v913;
                }

                const Vector v918 = (v914 * v874);
                const Vector v919 = (v916 * v874);
                const Vector v920 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) * v918);
                const Vector v921 = (state.m_output.m_real[v539] + v920);
                state.m_output.m_real[v539] = v921;
                const Vector v922 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) * v919);
                const Vector v923 = (state.m_output.m_imag[v539] + v922);
                state.m_output.m_imag[v539] = v923;
                const Vector v925 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-25f : -0x10000000000000p-54)) * v918);
                const Vector v927 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-25f : -0x10000000000000p-54)) * v919);
                const bool v928 = (1 < v539);
                if (v928)
                {
                    const size_t v929 = (static_cast<size_t>(v539) - static_cast<size_t>(1));
                    const size_t v930 = (static_cast<size_t>(v539) - static_cast<size_t>(1));
                    const Vector v931 = (state.m_output.m_real[v930] + v925);
                    state.m_output.m_real[v929] = v931;
                    const size_t v932 = (static_cast<size_t>(v539) - static_cast<size_t>(1));
                    const size_t v933 = (static_cast<size_t>(v539) - static_cast<size_t>(1));
                    const Vector v934 = (state.m_output.m_imag[v933] + v927);
                    state.m_output.m_imag[v932] = v934;
                    const bool v935 = (v539 < 2047);
                    if (v935)
                    {
                        const size_t v936 = (static_cast<size_t>(v539) + static_cast<size_t>(1));
                        const size_t v937 = (static_cast<size_t>(v539) + static_cast<size_t>(1));
                        const Vector v938 = (state.m_output.m_real[v937] + v925);
                        state.m_output.m_real[v936] = v938;
                        const size_t v939 = (static_cast<size_t>(v539) + static_cast<size_t>(1));
                        const size_t v940 = (static_cast<size_t>(v539) + static_cast<size_t>(1));
                        const Vector v941 = (state.m_output.m_imag[v940] + v927);
                        state.m_output.m_imag[v939] = v941;
                    }
                    else
                    {
                    }

                }
                else
                {
                    const bool v942 = (v539 < 2047);
                    if (v942)
                    {
                        const size_t v943 = (static_cast<size_t>(v539) + static_cast<size_t>(1));
                        const size_t v944 = (static_cast<size_t>(v539) + static_cast<size_t>(1));
                        const Vector v945 = (state.m_output.m_real[v944] + v925);
                        state.m_output.m_real[v943] = v945;
                        const size_t v946 = (static_cast<size_t>(v539) + static_cast<size_t>(1));
                        const size_t v947 = (static_cast<size_t>(v539) + static_cast<size_t>(1));
                        const Vector v948 = (state.m_output.m_imag[v947] + v927);
                        state.m_output.m_imag[v946] = v948;
                    }
                    else
                    {
                    }

                }

                const bool v949 = (0xa7c5acp-40f <= v560);
                float v950;
                if (v949)
                {
                    v950 = 0xa7c5acp-40f;
                }
                else
                {
                    v950 = v560;
                }

                const bool v951 = (v642 < 3);
                size_t v953;
                if (v951)
                {
                    const size_t v952 = (static_cast<size_t>(v642) + static_cast<size_t>(1));
                    v953 = v952;
                }
                else
                {
                    v953 = 0;
                }

                const float v954 = (input.m_controls.m_feedback[v953] - input.m_controls.m_feedback[v642]);
                const float v955 = (v954 * v641);
                const float v956 = (input.m_controls.m_feedback[v642] + v955);
                const bool v957 = (v950 <= v751);
                float v958;
                if (v957)
                {
                    v958 = v751;
                }
                else
                {
                    v958 = v950;
                }

                const float v959 = (v958 / v560);
                const double v960 = static_cast<double>(v959);
                const double v961 = std::log2(v960);
                const float v962 = static_cast<float>(v961);
                const float v963 = (v956 * v962);
                const float v964 = MultiChannelNumber<float, 1>::Splat(v963).Exp2()[0];
                const float v965 = (v560 * v964);
                state.m_model.m_residual[v539] = v965;
            }
            else
            {
            }

        }

    }

};
