#pragma once

// Generated from DSP.SpectralModel.hop. Do not edit.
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

#include "SpectralModel32.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct PartialMachineHop32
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
            struct
            {
                float m_threshold;
            } m_extraction;

            struct
            {
                size_t m_budget;
                std::array<float, 4> m_linearFrequency;
                std::array<float, 4> m_attack;
                std::array<float, 4> m_decay;
                std::array<float, 4> m_portamento;
                std::array<float, 4> m_density;
            } m_tracking;

        } m_model;

        struct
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
        } m_synthesis;

    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        SpectralModel32::Input v0;
        v0.m_extraction.m_threshold = input.m_model.m_extraction.m_threshold;
        v0.m_tracking.m_budget = input.m_model.m_tracking.m_budget;
        v0.m_tracking.m_linearFrequency = input.m_model.m_tracking.m_linearFrequency;
        v0.m_tracking.m_attack = input.m_model.m_tracking.m_attack;
        v0.m_tracking.m_decay = input.m_model.m_tracking.m_decay;
        v0.m_tracking.m_portamento = input.m_model.m_tracking.m_portamento;
        v0.m_tracking.m_density = input.m_model.m_tracking.m_density;
        SpectralModel32::Process(state.m_model, v0);
        struct loop_v1_Type
        {
        };

        [[maybe_unused]] loop_v1_Type loop_v1;
        for (std::size_t v2 = 0; v2 < 2048; ++v2)
        {
            const Vector v3 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_output.m_real[v2] = v3;
            const Vector v4 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_output.m_imag[v2] = v4;
        }

        const size_t v18 = state.m_model.m_count;
        struct loop_v25_Type
        {
        };

        [[maybe_unused]] loop_v25_Type loop_v25;
        for (std::size_t v26 = 0; v26 < v18; ++v26)
        {
            const float v47 = std::get<0>(state.m_model.m_atoms.m_entries[v26]);
            const float v48 = std::get<1>(state.m_model.m_atoms.m_entries[v26]);
            const float v49 = std::get<2>(state.m_model.m_atoms.m_entries[v26]);
            const float v50 = std::get<3>(state.m_model.m_atoms.m_entries[v26]);
            const float v51 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v26]));
            const size_t v52 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v26]));
            const float v53 = std::get<5>(state.m_model.m_atoms.m_entries[v26]);
            const float v54 = std::get<6>(state.m_model.m_atoms.m_entries[v26]);
            const double v55 = std::get<7>(state.m_model.m_atoms.m_entries[v26]);
            const double v56 = static_cast<double>(input.m_synthesis.m_controls.m_pitchDepth[v52]);
            const bool v57 = (0x119799812dea11p-92 <= v56);
            double v59;
            if (v57)
            {
                const double v58 = static_cast<double>(input.m_synthesis.m_controls.m_pitchDepth[v52]);
                v59 = v58;
            }
            else
            {
                v59 = 0x119799812dea11p-92;
            }

            const bool v60 = (v52 < 3);
            size_t v62;
            if (v60)
            {
                const size_t v61 = (static_cast<size_t>(v52) + static_cast<size_t>(1));
                v62 = v61;
            }
            else
            {
                v62 = 0;
            }

            const double v63 = static_cast<double>(input.m_synthesis.m_controls.m_pitchDepth[v62]);
            const bool v64 = (0x119799812dea11p-92 <= v63);
            double v69;
            if (v64)
            {
                const bool v65 = (v52 < 3);
                size_t v67;
                if (v65)
                {
                    const size_t v66 = (static_cast<size_t>(v52) + static_cast<size_t>(1));
                    v67 = v66;
                }
                else
                {
                    v67 = 0;
                }

                const double v68 = static_cast<double>(input.m_synthesis.m_controls.m_pitchDepth[v67]);
                v69 = v68;
            }
            else
            {
                v69 = 0x119799812dea11p-92;
            }

            const bool v70 = (v59 == v69);
            const bool v71 = (v70 == true);
            float v80;
            if (v71)
            {
                const float v72 = static_cast<float>(v59);
                v80 = v72;
            }
            else
            {
                const double v73 = static_cast<double>(v51);
                const double v74 = (v69 / v59);
                const double v75 = std::log(v74);
                const double v76 = (v73 * v75);
                const double v77 = std::exp(v76);
                const double v78 = (v59 * v77);
                const float v79 = static_cast<float>(v78);
                v80 = v79;
            }

            const double v81 = static_cast<double>(v80);
            const double v82 = std::log(v81);
            const bool v83 = (v52 < 3);
            size_t v85;
            if (v83)
            {
                const size_t v84 = (static_cast<size_t>(v52) + static_cast<size_t>(1));
                v85 = v84;
            }
            else
            {
                v85 = 0;
            }

            const float v86 = (input.m_synthesis.m_controls.m_pitch[v85] - input.m_synthesis.m_controls.m_pitch[v52]);
            const float v87 = (v86 * v51);
            const float v88 = (input.m_synthesis.m_controls.m_pitch[v52] + v87);
            const double v89 = static_cast<double>(v88);
            const double v90 = (v82 * v89);
            const double v91 = std::exp(v90);
            const float v92 = static_cast<float>(v91);
            const float v93 = (v53 * v92);
            const double v94 = static_cast<double>(input.m_synthesis.m_controls.m_base[v52]);
            const bool v95 = (0x119799812dea11p-92 <= v94);
            double v97;
            if (v95)
            {
                const double v96 = static_cast<double>(input.m_synthesis.m_controls.m_base[v52]);
                v97 = v96;
            }
            else
            {
                v97 = 0x119799812dea11p-92;
            }

            const bool v98 = (v52 < 3);
            size_t v100;
            if (v98)
            {
                const size_t v99 = (static_cast<size_t>(v52) + static_cast<size_t>(1));
                v100 = v99;
            }
            else
            {
                v100 = 0;
            }

            const double v101 = static_cast<double>(input.m_synthesis.m_controls.m_base[v100]);
            const bool v102 = (0x119799812dea11p-92 <= v101);
            double v107;
            if (v102)
            {
                const bool v103 = (v52 < 3);
                size_t v105;
                if (v103)
                {
                    const size_t v104 = (static_cast<size_t>(v52) + static_cast<size_t>(1));
                    v105 = v104;
                }
                else
                {
                    v105 = 0;
                }

                const double v106 = static_cast<double>(input.m_synthesis.m_controls.m_base[v105]);
                v107 = v106;
            }
            else
            {
                v107 = 0x119799812dea11p-92;
            }

            const bool v108 = (v97 == v107);
            const bool v109 = (v108 == true);
            float v118;
            if (v109)
            {
                const float v110 = static_cast<float>(v97);
                v118 = v110;
            }
            else
            {
                const double v111 = static_cast<double>(v51);
                const double v112 = (v107 / v97);
                const double v113 = std::log(v112);
                const double v114 = (v111 * v113);
                const double v115 = std::exp(v114);
                const double v116 = (v97 * v115);
                const float v117 = static_cast<float>(v116);
                v118 = v117;
            }

            const double v119 = static_cast<double>(input.m_synthesis.m_controls.m_width[v52]);
            const bool v120 = (0x119799812dea11p-92 <= v119);
            double v122;
            if (v120)
            {
                const double v121 = static_cast<double>(input.m_synthesis.m_controls.m_width[v52]);
                v122 = v121;
            }
            else
            {
                v122 = 0x119799812dea11p-92;
            }

            const bool v123 = (v52 < 3);
            size_t v125;
            if (v123)
            {
                const size_t v124 = (static_cast<size_t>(v52) + static_cast<size_t>(1));
                v125 = v124;
            }
            else
            {
                v125 = 0;
            }

            const double v126 = static_cast<double>(input.m_synthesis.m_controls.m_width[v125]);
            const bool v127 = (0x119799812dea11p-92 <= v126);
            double v132;
            if (v127)
            {
                const bool v128 = (v52 < 3);
                size_t v130;
                if (v128)
                {
                    const size_t v129 = (static_cast<size_t>(v52) + static_cast<size_t>(1));
                    v130 = v129;
                }
                else
                {
                    v130 = 0;
                }

                const double v131 = static_cast<double>(input.m_synthesis.m_controls.m_width[v130]);
                v132 = v131;
            }
            else
            {
                v132 = 0x119799812dea11p-92;
            }

            const bool v133 = (v122 == v132);
            const bool v134 = (v133 == true);
            float v143;
            if (v134)
            {
                const float v135 = static_cast<float>(v122);
                v143 = v135;
            }
            else
            {
                const double v136 = static_cast<double>(v51);
                const double v137 = (v132 / v122);
                const double v138 = std::log(v137);
                const double v139 = (v136 * v138);
                const double v140 = std::exp(v139);
                const double v141 = (v122 * v140);
                const float v142 = static_cast<float>(v141);
                v143 = v142;
            }

            const float v144 = (v118 * v143);
            const bool v145 = (v53 < v118);
            float v159;
            if (v145)
            {
                const double v146 = static_cast<double>(0xa00000p-20f);
                const double v147 = std::log(v146);
                const float v148 = (-0xc00000p-20f);
                const float v149 = (v118 / v53);
                const double v150 = static_cast<double>(v149);
                const double v151 = std::log2(v150);
                const float v152 = static_cast<float>(v151);
                const float v153 = (v148 * v152);
                const float v154 = (v153 / 0xa00000p-19f);
                const double v155 = static_cast<double>(v154);
                const double v156 = (v147 * v155);
                const double v157 = std::exp(v156);
                const float v158 = static_cast<float>(v157);
                v159 = v158;
            }
            else
            {
                v159 = 1.0f;
            }

            const bool v160 = (v144 < v53);
            float v174;
            if (v160)
            {
                const double v161 = static_cast<double>(0xa00000p-20f);
                const double v162 = std::log(v161);
                const float v163 = (-0xc00000p-20f);
                const float v164 = (v53 / v144);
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

            const float v175 = (v159 * v174);
            const double v176 = static_cast<double>(input.m_synthesis.m_controls.m_volume[v52]);
            const bool v177 = (0x119799812dea11p-92 <= v176);
            double v179;
            if (v177)
            {
                const double v178 = static_cast<double>(input.m_synthesis.m_controls.m_volume[v52]);
                v179 = v178;
            }
            else
            {
                v179 = 0x119799812dea11p-92;
            }

            const bool v180 = (v52 < 3);
            size_t v182;
            if (v180)
            {
                const size_t v181 = (static_cast<size_t>(v52) + static_cast<size_t>(1));
                v182 = v181;
            }
            else
            {
                v182 = 0;
            }

            const double v183 = static_cast<double>(input.m_synthesis.m_controls.m_volume[v182]);
            const bool v184 = (0x119799812dea11p-92 <= v183);
            double v189;
            if (v184)
            {
                const bool v185 = (v52 < 3);
                size_t v187;
                if (v185)
                {
                    const size_t v186 = (static_cast<size_t>(v52) + static_cast<size_t>(1));
                    v187 = v186;
                }
                else
                {
                    v187 = 0;
                }

                const double v188 = static_cast<double>(input.m_synthesis.m_controls.m_volume[v187]);
                v189 = v188;
            }
            else
            {
                v189 = 0x119799812dea11p-92;
            }

            const bool v190 = (v179 == v189);
            const bool v191 = (v190 == true);
            float v200;
            if (v191)
            {
                const float v192 = static_cast<float>(v179);
                v200 = v192;
            }
            else
            {
                const double v193 = static_cast<double>(v51);
                const double v194 = (v189 / v179);
                const double v195 = std::log(v194);
                const double v196 = (v193 * v195);
                const double v197 = std::exp(v196);
                const double v198 = (v179 * v197);
                const float v199 = static_cast<float>(v198);
                v200 = v199;
            }

            const float v201 = (v175 * v200);
            const float v202 = (v54 * v201);
            const double v203 = static_cast<double>(input.m_synthesis.m_controls.m_bassCutoff[v52]);
            const bool v204 = (0x119799812dea11p-92 <= v203);
            double v206;
            if (v204)
            {
                const double v205 = static_cast<double>(input.m_synthesis.m_controls.m_bassCutoff[v52]);
                v206 = v205;
            }
            else
            {
                v206 = 0x119799812dea11p-92;
            }

            const bool v207 = (v52 < 3);
            size_t v209;
            if (v207)
            {
                const size_t v208 = (static_cast<size_t>(v52) + static_cast<size_t>(1));
                v209 = v208;
            }
            else
            {
                v209 = 0;
            }

            const double v210 = static_cast<double>(input.m_synthesis.m_controls.m_bassCutoff[v209]);
            const bool v211 = (0x119799812dea11p-92 <= v210);
            double v216;
            if (v211)
            {
                const bool v212 = (v52 < 3);
                size_t v214;
                if (v212)
                {
                    const size_t v213 = (static_cast<size_t>(v52) + static_cast<size_t>(1));
                    v214 = v213;
                }
                else
                {
                    v214 = 0;
                }

                const double v215 = static_cast<double>(input.m_synthesis.m_controls.m_bassCutoff[v214]);
                v216 = v215;
            }
            else
            {
                v216 = 0x119799812dea11p-92;
            }

            const bool v217 = (v206 == v216);
            const bool v218 = (v217 == true);
            float v227;
            if (v218)
            {
                const float v219 = static_cast<float>(v206);
                v227 = v219;
            }
            else
            {
                const double v220 = static_cast<double>(v51);
                const double v221 = (v216 / v206);
                const double v222 = std::log(v221);
                const double v223 = (v220 * v222);
                const double v224 = std::exp(v223);
                const double v225 = (v206 * v224);
                const float v226 = static_cast<float>(v225);
                v227 = v226;
            }

            const bool v228 = (v53 < v227);
            float v237;
            if (v228)
            {
                v237 = 0.0f;
            }
            else
            {
                const float v229 = (v227 * 0x800000p-20f);
                const bool v230 = (v229 < v53);
                float v236;
                if (v230)
                {
                    v236 = 1.0f;
                }
                else
                {
                    const float v231 = (v53 / v227);
                    const double v232 = static_cast<double>(v231);
                    const double v233 = std::log2(v232);
                    const float v234 = static_cast<float>(v233);
                    const float v235 = (v234 / 0xc00000p-22f);
                    v236 = v235;
                }

                v237 = v236;
            }

            const double v238 = static_cast<double>(input.m_synthesis.m_controls.m_azimuthFactor[v52]);
            const bool v239 = (0x119799812dea11p-92 <= v238);
            double v241;
            if (v239)
            {
                const double v240 = static_cast<double>(input.m_synthesis.m_controls.m_azimuthFactor[v52]);
                v241 = v240;
            }
            else
            {
                v241 = 0x119799812dea11p-92;
            }

            const bool v242 = (v52 < 3);
            size_t v244;
            if (v242)
            {
                const size_t v243 = (static_cast<size_t>(v52) + static_cast<size_t>(1));
                v244 = v243;
            }
            else
            {
                v244 = 0;
            }

            const double v245 = static_cast<double>(input.m_synthesis.m_controls.m_azimuthFactor[v244]);
            const bool v246 = (0x119799812dea11p-92 <= v245);
            double v251;
            if (v246)
            {
                const bool v247 = (v52 < 3);
                size_t v249;
                if (v247)
                {
                    const size_t v248 = (static_cast<size_t>(v52) + static_cast<size_t>(1));
                    v249 = v248;
                }
                else
                {
                    v249 = 0;
                }

                const double v250 = static_cast<double>(input.m_synthesis.m_controls.m_azimuthFactor[v249]);
                v251 = v250;
            }
            else
            {
                v251 = 0x119799812dea11p-92;
            }

            const bool v252 = (v241 == v251);
            const bool v253 = (v252 == true);
            float v262;
            if (v253)
            {
                const float v254 = static_cast<float>(v241);
                v262 = v254;
            }
            else
            {
                const double v255 = static_cast<double>(v51);
                const double v256 = (v251 / v241);
                const double v257 = std::log(v256);
                const double v258 = (v255 * v257);
                const double v259 = std::exp(v258);
                const double v260 = (v241 * v259);
                const float v261 = static_cast<float>(v260);
                v262 = v261;
            }

            const double v263 = static_cast<double>(v262);
            const double v264 = static_cast<double>(v53);
            const double v265 = std::log2(v264);
            const float v266 = static_cast<float>(v265);
            const float v267 = (v266 + 0xa00000p-20f);
            const double v268 = static_cast<double>(v267);
            const double v269 = (v263 * v268);
            const double v270 = (v269 + input.m_synthesis.m_controls.m_azimuthOffset);
            const double v271 = std::floor(v270);
            const double v272 = (v270 - v271);
            const float v273 = static_cast<float>(v272);
            const bool v274 = (v52 < 3);
            size_t v276;
            if (v274)
            {
                const size_t v275 = (static_cast<size_t>(v52) + static_cast<size_t>(1));
                v276 = v275;
            }
            else
            {
                v276 = 0;
            }

            const float v277 = (input.m_synthesis.m_controls.m_unison[v276] - input.m_synthesis.m_controls.m_unison[v52]);
            const float v278 = (v277 * v51);
            const float v279 = (input.m_synthesis.m_controls.m_unison[v52] + v278);
            const float v280 = (0x800000p-22f * v279);
            const bool v281 = (1.0f <= v280);
            float v283;
            if (v281)
            {
                v283 = 1.0f;
            }
            else
            {
                const float v282 = (0x800000p-22f * v279);
                v283 = v282;
            }

            const bool v284 = (1.0f <= v279);
            float v285;
            if (v284)
            {
                v285 = 1.0f;
            }
            else
            {
                v285 = v279;
            }

            const float v286 = (v283 * 0x800000p-22f);
            const float v287 = MultiChannelNumber<float, 1>::Splat(v286).Exp2()[0];
            const float v288 = (v287 - 1.0f);
            const float v289 = (v288 / 0xc00000p-22f);
            const float v290 = (v285 * 0x800000p-22f);
            const float v291 = MultiChannelNumber<float, 1>::Splat(v290).Exp2()[0];
            const float v292 = (v291 - 1.0f);
            const float v293 = (v292 / 0xc00000p-22f);
            const float v294 = (v289 * v289);
            const float v295 = (1.0f + v294);
            const float v296 = (v289 * v289);
            const float v297 = (v295 + v296);
            const float v298 = (v293 * v293);
            const float v299 = (v297 + v298);
            const float v300 = (v293 * v293);
            const float v301 = (v299 + v300);
            const float v302 = std::sqrt(v301);
            struct loop_v303_Type
            {
            };

            [[maybe_unused]] loop_v303_Type loop_v303;
            for (std::size_t v304 = 0; v304 < 5; ++v304)
            {
                const bool v305 = (v304 == 0);
                bool v306;
                if (v305)
                {
                    v306 = true;
                }
                else
                {
                    v306 = false;
                }

                const bool v307 = (v306 == true);
                float v310;
                if (v307)
                {
                    v310 = 1.0f;
                }
                else
                {
                    const bool v308 = (v304 <= 2);
                    float v309;
                    if (v308)
                    {
                        v309 = v289;
                    }
                    else
                    {
                        v309 = v293;
                    }

                    v310 = v309;
                }

                const bool v311 = (v310 == 0.0f);
                const bool v312 = !v311;
                const bool v313 = (v312 == true);
                if (v313)
                {
                    const bool v314 = (v304 == 0);
                    bool v315;
                    if (v314)
                    {
                        v315 = true;
                    }
                    else
                    {
                        v315 = false;
                    }

                    const bool v316 = (v315 == true);
                    float v319;
                    if (v316)
                    {
                        v319 = 0.0f;
                    }
                    else
                    {
                        const bool v317 = (v304 <= 2);
                        float v318;
                        if (v317)
                        {
                            v318 = v283;
                        }
                        else
                        {
                            v318 = v285;
                        }

                        v319 = v318;
                    }

                    const bool v320 = (v304 == 1);
                    bool v321;
                    if (v320)
                    {
                        v321 = true;
                    }
                    else
                    {
                        v321 = false;
                    }

                    bool v324;
                    if (v321)
                    {
                        v324 = true;
                    }
                    else
                    {
                        const bool v322 = (v304 == 3);
                        bool v323;
                        if (v322)
                        {
                            v323 = true;
                        }
                        else
                        {
                            v323 = false;
                        }

                        v324 = v323;
                    }

                    const bool v325 = (v324 == true);
                    float v327;
                    if (v325)
                    {
                        const float v326 = (-v319);
                        v327 = v326;
                    }
                    else
                    {
                        v327 = v319;
                    }

                    const bool v328 = (v304 <= 2);
                    float v329;
                    if (v328)
                    {
                        v329 = 0x800000p-20f;
                    }
                    else
                    {
                        v329 = 0x800000p-21f;
                    }

                    const float v330 = (v327 / v329);
                    const double v331 = static_cast<double>(0x87ae14p-23f);
                    const double v332 = std::log(v331);
                    const double v333 = static_cast<double>(v327);
                    const double v334 = (v332 * v333);
                    const double v335 = std::exp(v334);
                    const float v336 = static_cast<float>(v335);
                    const double v337 = static_cast<double>(v336);
                    const double v338 = (v55 * v337);
                    const double v339 = static_cast<double>(v92);
                    const double v340 = (v338 * v339);
                    const float v341 = static_cast<float>(v340);
                    const float v342 = (v273 + v330);
                    const float v343 = (v273 + v330);
                    const float v344 = std::floor(v343);
                    const float v345 = (v342 - v344);
                    const float v346 = (0x800000p-22f * v237);
                    const float v347 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v345))[0];
                    const float v348 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v345))[0];
                    const float v349 = (v346 * v347);
                    const float v350 = (v346 * v348);
                    const float v351 = (v349 * v349);
                    const float v352 = (v351 + 0xd80000p-19f);
                    const float v353 = (v349 * v352);
                    const float v354 = (v349 * 0x900000p-20f);
                    const float v355 = std::fma(v354, v349, 0xd80000p-19f);
                    const float v356 = (v353 / v355);
                    const float v357 = (-1.0f);
                    const bool v358 = (v357 < v356);
                    float v360;
                    if (v358)
                    {
                        v360 = v356;
                    }
                    else
                    {
                        const float v359 = (-1.0f);
                        v360 = v359;
                    }

                    const bool v361 = (v360 < 1.0f);
                    float v366;
                    if (v361)
                    {
                        const float v362 = (-1.0f);
                        const bool v363 = (v362 < v356);
                        float v365;
                        if (v363)
                        {
                            v365 = v356;
                        }
                        else
                        {
                            const float v364 = (-1.0f);
                            v365 = v364;
                        }

                        v366 = v365;
                    }
                    else
                    {
                        v366 = 1.0f;
                    }

                    const float v367 = (0x800000p-24f * v366);
                    const float v368 = (0x800000p-24f + v367);
                    const float v369 = (v350 * v350);
                    const float v370 = (v369 + 0xd80000p-19f);
                    const float v371 = (v350 * v370);
                    const float v372 = (v350 * 0x900000p-20f);
                    const float v373 = std::fma(v372, v350, 0xd80000p-19f);
                    const float v374 = (v371 / v373);
                    const float v375 = (-1.0f);
                    const bool v376 = (v375 < v374);
                    float v378;
                    if (v376)
                    {
                        v378 = v374;
                    }
                    else
                    {
                        const float v377 = (-1.0f);
                        v378 = v377;
                    }

                    const bool v379 = (v378 < 1.0f);
                    float v384;
                    if (v379)
                    {
                        const float v380 = (-1.0f);
                        const bool v381 = (v380 < v374);
                        float v383;
                        if (v381)
                        {
                            v383 = v374;
                        }
                        else
                        {
                            const float v382 = (-1.0f);
                            v383 = v382;
                        }

                        v384 = v383;
                    }
                    else
                    {
                        v384 = 1.0f;
                    }

                    const float v385 = (0x800000p-24f * v384);
                    const float v386 = (0x800000p-24f + v385);
                    const float v387 = (1.0f - v368);
                    const float v388 = (1.0f - v386);
                    const float v389 = (v387 * v386);
                    const float v390 = (v389 / 0x800000p-21f);
                    const float v391 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v390))[0];
                    const float v392 = (v368 * v386);
                    const float v393 = (v392 / 0x800000p-21f);
                    const float v394 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v393))[0];
                    const float v395 = (v368 * v388);
                    const float v396 = (v395 / 0x800000p-21f);
                    const float v397 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v396))[0];
                    const float v398 = (v387 * v388);
                    const float v399 = (v398 / 0x800000p-21f);
                    const float v400 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v399))[0];
                    static_assert(Size == 4);
                    Vector v401{};
                    for (std::size_t v402 = 0; v402 < 4; ++v402)
                    {
                        const bool v403 = (v402 == 0);
                        bool v404;
                        if (v403)
                        {
                            v404 = true;
                        }
                        else
                        {
                            v404 = false;
                        }

                        const bool v405 = (v404 == true);
                        float v414;
                        if (v405)
                        {
                            v414 = v391;
                        }
                        else
                        {
                            const bool v406 = (v402 == 1);
                            bool v407;
                            if (v406)
                            {
                                v407 = true;
                            }
                            else
                            {
                                v407 = false;
                            }

                            const bool v408 = (v407 == true);
                            float v413;
                            if (v408)
                            {
                                v413 = v394;
                            }
                            else
                            {
                                const bool v409 = (v402 == 2);
                                bool v410;
                                if (v409)
                                {
                                    v410 = true;
                                }
                                else
                                {
                                    v410 = false;
                                }

                                const bool v411 = (v410 == true);
                                float v412;
                                if (v411)
                                {
                                    v412 = v397;
                                }
                                else
                                {
                                    v412 = v400;
                                }

                                v413 = v412;
                            }

                            v414 = v413;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v401[v402] = v414;
                    }

                    const float v415 = (v93 * v336);
                    const float v416 = (v415 * 0x800000p-11f);
                    const float v417 = std::floor(v416);
                    const double v418 = static_cast<double>(v417);
                    const std::int64_t v419 = CodegenInteger::SaturatingFromFloat(v418);
                    const float v420 = (v310 / v302);
                    const float v421 = (v202 * v420);
                    const float v422 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v341))[0];
                    const float v423 = (v421 * v422);
                    const float v424 = (v310 / v302);
                    const float v425 = (v202 * v424);
                    const float v426 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v341))[0];
                    const float v427 = (v425 * v426);
                    struct loop_v428_Type
                    {
                    };

                    [[maybe_unused]] loop_v428_Type loop_v428;
                    for (std::size_t v429 = 0; v429 < 17; ++v429)
                    {
                        const bool v430 = (static_cast<std::int64_t>(-8LL) <= v419);
                        bool v431;
                        if (v430)
                        {
                            v431 = true;
                        }
                        else
                        {
                            v431 = false;
                        }

                        bool v446;
                        size_t v447;
                        if (v431)
                        {
                            const bool v432 = (v419 <= static_cast<std::int64_t>(2055LL));
                            bool v433;
                            if (v432)
                            {
                                v433 = true;
                            }
                            else
                            {
                                v433 = false;
                            }

                            bool v444;
                            size_t v445;
                            if (v433)
                            {
                                const std::int64_t v434 = static_cast<std::int64_t>(v429);
                                const std::int64_t v435 = (static_cast<std::int64_t>(v419) + static_cast<std::int64_t>(v434));
                                const std::int64_t v436 = (static_cast<std::int64_t>(v435) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                                const bool v437 = (static_cast<std::int64_t>(0LL) < v436);
                                bool v442;
                                size_t v443;
                                if (v437)
                                {
                                    const bool v438 = (v436 < static_cast<std::int64_t>(2048LL));
                                    bool v440;
                                    size_t v441;
                                    if (v438)
                                    {
                                        const size_t v439 = static_cast<size_t>(v436);
                                        v440 = true;
                                        v441 = v439;
                                    }
                                    else
                                    {
                                        v440 = false;
                                        v441 = size_t{};
                                    }

                                    v442 = v440;
                                    v443 = v441;
                                }
                                else
                                {
                                    v442 = false;
                                    v443 = size_t{};
                                }

                                v444 = v442;
                                v445 = v443;
                            }
                            else
                            {
                                v444 = false;
                                v445 = size_t{};
                            }

                            v446 = v444;
                            v447 = v445;
                        }
                        else
                        {
                            v446 = false;
                            v447 = size_t{};
                        }

                        if (v446)
                        {
                            const float v468 = static_cast<float>(v447);
                            const float v469 = (v416 - v468);
                            const float v470 = (v469 + 0x800000p-20f);
                            const float v471 = (v470 * 0x800000p-11f);
                            const float v472 = (v471 / 0x880000p-19f);
                            const double v473 = static_cast<double>(v472);
                            const std::int64_t v474 = CodegenInteger::SaturatingFromFloat(v473);
                            const bool v475 = (v472 <= 0.0f);
                            float v504;
                            float v505;
                            if (v475)
                            {
                                const float v476 = state.m_model.m_extraction.m_hann.m_real[0];
                                const float v477 = state.m_model.m_extraction.m_hann.m_imag[0];
                                v504 = v476;
                                v505 = v477;
                            }
                            else
                            {
                                const bool v478 = (static_cast<std::int64_t>(0LL) <= v474);
                                float v502;
                                float v503;
                                if (v478)
                                {
                                    const size_t v479 = static_cast<size_t>(v474);
                                    const bool v480 = (v479 < 4096);
                                    float v498;
                                    float v499;
                                    if (v480)
                                    {
                                        const size_t v481 = (static_cast<size_t>(v479) + static_cast<size_t>(1));
                                        const float v482 = static_cast<float>(v479);
                                        const float v483 = (v472 - v482);
                                        const float v484 = state.m_model.m_extraction.m_hann.m_real[v479];
                                        const float v485 = (1.0f - v483);
                                        const float v486 = (v484 * v485);
                                        const float v487 = state.m_model.m_extraction.m_hann.m_real[v481];
                                        const float v488 = (v487 * v483);
                                        const float v489 = (v486 + v488);
                                        const float v490 = state.m_model.m_extraction.m_hann.m_imag[v479];
                                        const float v491 = (1.0f - v483);
                                        const float v492 = (v490 * v491);
                                        const float v493 = state.m_model.m_extraction.m_hann.m_imag[v481];
                                        const float v494 = (v493 * v483);
                                        const float v495 = (v492 + v494);
                                        v498 = v489;
                                        v499 = v495;
                                    }
                                    else
                                    {
                                        const float v496 = state.m_model.m_extraction.m_hann.m_real[4096];
                                        const float v497 = state.m_model.m_extraction.m_hann.m_imag[4096];
                                        v498 = v496;
                                        v499 = v497;
                                    }

                                    v502 = v498;
                                    v503 = v499;
                                }
                                else
                                {
                                    const float v500 = state.m_model.m_extraction.m_hann.m_real[0];
                                    const float v501 = state.m_model.m_extraction.m_hann.m_imag[0];
                                    v502 = v500;
                                    v503 = v501;
                                }

                                v504 = v502;
                                v505 = v503;
                            }

                            static_assert(Size == 4);
                            Vector v506{};
                            for (std::size_t v507 = 0; v507 < 4; ++v507)
                            {
                                const float v508 = (v423 * v504);
                                const float v509 = (v427 * v505);
                                const float v510 = (v508 - v509);
                                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                                v506[v507] = v510;
                            }

                            static_assert(Size == 4);
                            Vector v511{};
                            for (std::size_t v512 = 0; v512 < 4; ++v512)
                            {
                                const float v513 = (v423 * v505);
                                const float v514 = (v427 * v504);
                                const float v515 = (v513 + v514);
                                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                                v511[v512] = v515;
                            }

                            const Vector v516 = (v506 * v401);
                            const Vector v517 = (v511 * v401);
                            const Vector v518 = (state.m_output.m_real[v447] + v516);
                            state.m_output.m_real[v447] = v518;
                            const Vector v519 = (state.m_output.m_imag[v447] + v517);
                            state.m_output.m_imag[v447] = v519;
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

            const bool v520 = (v52 < 3);
            size_t v522;
            if (v520)
            {
                const size_t v521 = (static_cast<size_t>(v52) + static_cast<size_t>(1));
                v522 = v521;
            }
            else
            {
                v522 = 0;
            }

            const float v523 = (input.m_synthesis.m_controls.m_feedback[v522] - input.m_synthesis.m_controls.m_feedback[v52]);
            const float v524 = (v523 * v51);
            const float v525 = (input.m_synthesis.m_controls.m_feedback[v52] + v524);
            const bool v526 = (0xa7c5acp-40f <= v202);
            float v527;
            if (v526)
            {
                v527 = v202;
            }
            else
            {
                v527 = 0xa7c5acp-40f;
            }

            const float v528 = (v527 / v54);
            const double v529 = static_cast<double>(v528);
            const double v530 = std::log2(v529);
            const float v531 = static_cast<float>(v530);
            const float v532 = (v525 * v531);
            const float v533 = MultiChannelNumber<float, 1>::Splat(v532).Exp2()[0];
            const float v534 = (v54 * v533);
            const float v535 = (0x800000p-13f * v53);
            const double v536 = static_cast<double>(v535);
            const double v537 = (v55 + v536);
            std::get<0>(state.m_model.m_atoms.m_entries[v26]) = v47;
            std::get<1>(state.m_model.m_atoms.m_entries[v26]) = v48;
            std::get<2>(state.m_model.m_atoms.m_entries[v26]) = v49;
            std::get<3>(state.m_model.m_atoms.m_entries[v26]) = v50;
            std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v26])) = v51;
            std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v26])) = v52;
            std::get<5>(state.m_model.m_atoms.m_entries[v26]) = v53;
            std::get<6>(state.m_model.m_atoms.m_entries[v26]) = v534;
            std::get<7>(state.m_model.m_atoms.m_entries[v26]) = v537;
        }

        struct loop_v538_Type
        {
        };

        [[maybe_unused]] loop_v538_Type loop_v538;
        for (std::size_t v539 = 0; v539 < 2047; ++v539)
        {
            const size_t v540 = (static_cast<size_t>(v539) + static_cast<size_t>(1));
            const float v561 = state.m_model.m_residual[v540];
            const bool v562 = (0.0f < v561);
            if (v562)
            {
                const float v563 = static_cast<float>(v540);
                const float v564 = (v563 / 0x800000p-11f);
                const float v585 = state.m_model.m_binLogFrequencies[v540];
                const bool v586 = (v585 <= 0.0f);
                float v635;
                if (v586)
                {
                    const double v587 = static_cast<double>(input.m_synthesis.m_linearFrequency[0]);
                    const bool v588 = (0x119799812dea11p-92 <= v587);
                    double v590;
                    if (v588)
                    {
                        const double v589 = static_cast<double>(input.m_synthesis.m_linearFrequency[0]);
                        v590 = v589;
                    }
                    else
                    {
                        v590 = 0x119799812dea11p-92;
                    }

                    const float v591 = static_cast<float>(v590);
                    v635 = v591;
                }
                else
                {
                    const bool v592 = (0xc00000p-21f < v585);
                    float v634;
                    if (v592)
                    {
                        const double v593 = static_cast<double>(input.m_synthesis.m_linearFrequency[3]);
                        const bool v594 = (0x119799812dea11p-92 <= v593);
                        double v596;
                        if (v594)
                        {
                            const double v595 = static_cast<double>(input.m_synthesis.m_linearFrequency[3]);
                            v596 = v595;
                        }
                        else
                        {
                            v596 = 0x119799812dea11p-92;
                        }

                        const float v597 = static_cast<float>(v596);
                        v634 = v597;
                    }
                    else
                    {
                        const bool v598 = (v585 <= 0x800000p-22f);
                        float v607;
                        size_t v608;
                        if (v598)
                        {
                            const float v599 = (v585 / 0x800000p-22f);
                            v607 = v599;
                            v608 = 0;
                        }
                        else
                        {
                            const bool v600 = (v585 <= 0x800000p-21f);
                            float v605;
                            size_t v606;
                            if (v600)
                            {
                                const float v601 = (v585 - 0x800000p-22f);
                                const float v602 = (v601 / 0x800000p-22f);
                                v605 = v602;
                                v606 = 1;
                            }
                            else
                            {
                                const float v603 = (v585 - 0x800000p-21f);
                                const float v604 = (v603 / 0x800000p-22f);
                                v605 = v604;
                                v606 = 2;
                            }

                            v607 = v605;
                            v608 = v606;
                        }

                        const double v609 = static_cast<double>(input.m_synthesis.m_linearFrequency[v608]);
                        const bool v610 = (0x119799812dea11p-92 <= v609);
                        double v612;
                        if (v610)
                        {
                            const double v611 = static_cast<double>(input.m_synthesis.m_linearFrequency[v608]);
                            v612 = v611;
                        }
                        else
                        {
                            v612 = 0x119799812dea11p-92;
                        }

                        const bool v613 = (v608 < 3);
                        size_t v615;
                        if (v613)
                        {
                            const size_t v614 = (static_cast<size_t>(v608) + static_cast<size_t>(1));
                            v615 = v614;
                        }
                        else
                        {
                            v615 = 0;
                        }

                        const double v616 = static_cast<double>(input.m_synthesis.m_linearFrequency[v615]);
                        const bool v617 = (0x119799812dea11p-92 <= v616);
                        double v622;
                        if (v617)
                        {
                            const bool v618 = (v608 < 3);
                            size_t v620;
                            if (v618)
                            {
                                const size_t v619 = (static_cast<size_t>(v608) + static_cast<size_t>(1));
                                v620 = v619;
                            }
                            else
                            {
                                v620 = 0;
                            }

                            const double v621 = static_cast<double>(input.m_synthesis.m_linearFrequency[v620]);
                            v622 = v621;
                        }
                        else
                        {
                            v622 = 0x119799812dea11p-92;
                        }

                        const bool v623 = (v612 == v622);
                        const bool v624 = (v623 == true);
                        float v633;
                        if (v624)
                        {
                            const float v625 = static_cast<float>(v612);
                            v633 = v625;
                        }
                        else
                        {
                            const double v626 = static_cast<double>(v607);
                            const double v627 = (v622 / v612);
                            const double v628 = std::log(v627);
                            const double v629 = (v626 * v628);
                            const double v630 = std::exp(v629);
                            const double v631 = (v612 * v630);
                            const float v632 = static_cast<float>(v631);
                            v633 = v632;
                        }

                        v634 = v633;
                    }

                    v635 = v634;
                }

                const float v636 = (v585 * v635);
                const float v637 = (v636 * 0x800000p-21f);
                const float v638 = std::floor(v637);
                const double v639 = static_cast<double>(v638);
                const std::int64_t v640 = CodegenInteger::SaturatingFromFloat(v639);
                const std::int64_t v641 = CodegenInteger::FloorMod(v640, static_cast<std::int64_t>(4LL));
                const float v642 = (v637 - v638);
                const size_t v643 = static_cast<size_t>(v641);
                const double v644 = static_cast<double>(input.m_synthesis.m_controls.m_base[v643]);
                const bool v645 = (0x119799812dea11p-92 <= v644);
                double v647;
                if (v645)
                {
                    const double v646 = static_cast<double>(input.m_synthesis.m_controls.m_base[v643]);
                    v647 = v646;
                }
                else
                {
                    v647 = 0x119799812dea11p-92;
                }

                const bool v648 = (v643 < 3);
                size_t v650;
                if (v648)
                {
                    const size_t v649 = (static_cast<size_t>(v643) + static_cast<size_t>(1));
                    v650 = v649;
                }
                else
                {
                    v650 = 0;
                }

                const double v651 = static_cast<double>(input.m_synthesis.m_controls.m_base[v650]);
                const bool v652 = (0x119799812dea11p-92 <= v651);
                double v657;
                if (v652)
                {
                    const bool v653 = (v643 < 3);
                    size_t v655;
                    if (v653)
                    {
                        const size_t v654 = (static_cast<size_t>(v643) + static_cast<size_t>(1));
                        v655 = v654;
                    }
                    else
                    {
                        v655 = 0;
                    }

                    const double v656 = static_cast<double>(input.m_synthesis.m_controls.m_base[v655]);
                    v657 = v656;
                }
                else
                {
                    v657 = 0x119799812dea11p-92;
                }

                const bool v658 = (v647 == v657);
                const bool v659 = (v658 == true);
                float v668;
                if (v659)
                {
                    const float v660 = static_cast<float>(v647);
                    v668 = v660;
                }
                else
                {
                    const double v661 = static_cast<double>(v642);
                    const double v662 = (v657 / v647);
                    const double v663 = std::log(v662);
                    const double v664 = (v661 * v663);
                    const double v665 = std::exp(v664);
                    const double v666 = (v647 * v665);
                    const float v667 = static_cast<float>(v666);
                    v668 = v667;
                }

                const double v669 = static_cast<double>(input.m_synthesis.m_controls.m_width[v643]);
                const bool v670 = (0x119799812dea11p-92 <= v669);
                double v672;
                if (v670)
                {
                    const double v671 = static_cast<double>(input.m_synthesis.m_controls.m_width[v643]);
                    v672 = v671;
                }
                else
                {
                    v672 = 0x119799812dea11p-92;
                }

                const bool v673 = (v643 < 3);
                size_t v675;
                if (v673)
                {
                    const size_t v674 = (static_cast<size_t>(v643) + static_cast<size_t>(1));
                    v675 = v674;
                }
                else
                {
                    v675 = 0;
                }

                const double v676 = static_cast<double>(input.m_synthesis.m_controls.m_width[v675]);
                const bool v677 = (0x119799812dea11p-92 <= v676);
                double v682;
                if (v677)
                {
                    const bool v678 = (v643 < 3);
                    size_t v680;
                    if (v678)
                    {
                        const size_t v679 = (static_cast<size_t>(v643) + static_cast<size_t>(1));
                        v680 = v679;
                    }
                    else
                    {
                        v680 = 0;
                    }

                    const double v681 = static_cast<double>(input.m_synthesis.m_controls.m_width[v680]);
                    v682 = v681;
                }
                else
                {
                    v682 = 0x119799812dea11p-92;
                }

                const bool v683 = (v672 == v682);
                const bool v684 = (v683 == true);
                float v693;
                if (v684)
                {
                    const float v685 = static_cast<float>(v672);
                    v693 = v685;
                }
                else
                {
                    const double v686 = static_cast<double>(v642);
                    const double v687 = (v682 / v672);
                    const double v688 = std::log(v687);
                    const double v689 = (v686 * v688);
                    const double v690 = std::exp(v689);
                    const double v691 = (v672 * v690);
                    const float v692 = static_cast<float>(v691);
                    v693 = v692;
                }

                const float v694 = (v668 * v693);
                const bool v695 = (v564 < v668);
                float v709;
                if (v695)
                {
                    const double v696 = static_cast<double>(0xa00000p-20f);
                    const double v697 = std::log(v696);
                    const float v698 = (-0xc00000p-20f);
                    const float v699 = (v668 / v564);
                    const double v700 = static_cast<double>(v699);
                    const double v701 = std::log2(v700);
                    const float v702 = static_cast<float>(v701);
                    const float v703 = (v698 * v702);
                    const float v704 = (v703 / 0xa00000p-19f);
                    const double v705 = static_cast<double>(v704);
                    const double v706 = (v697 * v705);
                    const double v707 = std::exp(v706);
                    const float v708 = static_cast<float>(v707);
                    v709 = v708;
                }
                else
                {
                    v709 = 1.0f;
                }

                const bool v710 = (v694 < v564);
                float v724;
                if (v710)
                {
                    const double v711 = static_cast<double>(0xa00000p-20f);
                    const double v712 = std::log(v711);
                    const float v713 = (-0xc00000p-20f);
                    const float v714 = (v564 / v694);
                    const double v715 = static_cast<double>(v714);
                    const double v716 = std::log2(v715);
                    const float v717 = static_cast<float>(v716);
                    const float v718 = (v713 * v717);
                    const float v719 = (v718 / 0xa00000p-19f);
                    const double v720 = static_cast<double>(v719);
                    const double v721 = (v712 * v720);
                    const double v722 = std::exp(v721);
                    const float v723 = static_cast<float>(v722);
                    v724 = v723;
                }
                else
                {
                    v724 = 1.0f;
                }

                const float v725 = (v709 * v724);
                const double v726 = static_cast<double>(input.m_synthesis.m_controls.m_volume[v643]);
                const bool v727 = (0x119799812dea11p-92 <= v726);
                double v729;
                if (v727)
                {
                    const double v728 = static_cast<double>(input.m_synthesis.m_controls.m_volume[v643]);
                    v729 = v728;
                }
                else
                {
                    v729 = 0x119799812dea11p-92;
                }

                const bool v730 = (v643 < 3);
                size_t v732;
                if (v730)
                {
                    const size_t v731 = (static_cast<size_t>(v643) + static_cast<size_t>(1));
                    v732 = v731;
                }
                else
                {
                    v732 = 0;
                }

                const double v733 = static_cast<double>(input.m_synthesis.m_controls.m_volume[v732]);
                const bool v734 = (0x119799812dea11p-92 <= v733);
                double v739;
                if (v734)
                {
                    const bool v735 = (v643 < 3);
                    size_t v737;
                    if (v735)
                    {
                        const size_t v736 = (static_cast<size_t>(v643) + static_cast<size_t>(1));
                        v737 = v736;
                    }
                    else
                    {
                        v737 = 0;
                    }

                    const double v738 = static_cast<double>(input.m_synthesis.m_controls.m_volume[v737]);
                    v739 = v738;
                }
                else
                {
                    v739 = 0x119799812dea11p-92;
                }

                const bool v740 = (v729 == v739);
                const bool v741 = (v740 == true);
                float v750;
                if (v741)
                {
                    const float v742 = static_cast<float>(v729);
                    v750 = v742;
                }
                else
                {
                    const double v743 = static_cast<double>(v642);
                    const double v744 = (v739 / v729);
                    const double v745 = std::log(v744);
                    const double v746 = (v743 * v745);
                    const double v747 = std::exp(v746);
                    const double v748 = (v729 * v747);
                    const float v749 = static_cast<float>(v748);
                    v750 = v749;
                }

                const float v751 = (v725 * v750);
                const float v752 = (v561 * v751);
                const double v753 = static_cast<double>(input.m_synthesis.m_controls.m_azimuthFactor[v643]);
                const bool v754 = (0x119799812dea11p-92 <= v753);
                double v756;
                if (v754)
                {
                    const double v755 = static_cast<double>(input.m_synthesis.m_controls.m_azimuthFactor[v643]);
                    v756 = v755;
                }
                else
                {
                    v756 = 0x119799812dea11p-92;
                }

                const bool v757 = (v643 < 3);
                size_t v759;
                if (v757)
                {
                    const size_t v758 = (static_cast<size_t>(v643) + static_cast<size_t>(1));
                    v759 = v758;
                }
                else
                {
                    v759 = 0;
                }

                const double v760 = static_cast<double>(input.m_synthesis.m_controls.m_azimuthFactor[v759]);
                const bool v761 = (0x119799812dea11p-92 <= v760);
                double v766;
                if (v761)
                {
                    const bool v762 = (v643 < 3);
                    size_t v764;
                    if (v762)
                    {
                        const size_t v763 = (static_cast<size_t>(v643) + static_cast<size_t>(1));
                        v764 = v763;
                    }
                    else
                    {
                        v764 = 0;
                    }

                    const double v765 = static_cast<double>(input.m_synthesis.m_controls.m_azimuthFactor[v764]);
                    v766 = v765;
                }
                else
                {
                    v766 = 0x119799812dea11p-92;
                }

                const bool v767 = (v756 == v766);
                const bool v768 = (v767 == true);
                float v777;
                if (v768)
                {
                    const float v769 = static_cast<float>(v756);
                    v777 = v769;
                }
                else
                {
                    const double v770 = static_cast<double>(v642);
                    const double v771 = (v766 / v756);
                    const double v772 = std::log(v771);
                    const double v773 = (v770 * v772);
                    const double v774 = std::exp(v773);
                    const double v775 = (v756 * v774);
                    const float v776 = static_cast<float>(v775);
                    v777 = v776;
                }

                const double v778 = static_cast<double>(v777);
                const double v779 = static_cast<double>(v585);
                const double v780 = (v778 * v779);
                const double v781 = (v780 + input.m_synthesis.m_controls.m_azimuthOffset);
                const double v782 = std::floor(v781);
                const double v783 = (v781 - v782);
                const float v784 = static_cast<float>(v783);
                const double v785 = static_cast<double>(input.m_synthesis.m_controls.m_bassCutoff[v643]);
                const bool v786 = (0x119799812dea11p-92 <= v785);
                double v788;
                if (v786)
                {
                    const double v787 = static_cast<double>(input.m_synthesis.m_controls.m_bassCutoff[v643]);
                    v788 = v787;
                }
                else
                {
                    v788 = 0x119799812dea11p-92;
                }

                const bool v789 = (v643 < 3);
                size_t v791;
                if (v789)
                {
                    const size_t v790 = (static_cast<size_t>(v643) + static_cast<size_t>(1));
                    v791 = v790;
                }
                else
                {
                    v791 = 0;
                }

                const double v792 = static_cast<double>(input.m_synthesis.m_controls.m_bassCutoff[v791]);
                const bool v793 = (0x119799812dea11p-92 <= v792);
                double v798;
                if (v793)
                {
                    const bool v794 = (v643 < 3);
                    size_t v796;
                    if (v794)
                    {
                        const size_t v795 = (static_cast<size_t>(v643) + static_cast<size_t>(1));
                        v796 = v795;
                    }
                    else
                    {
                        v796 = 0;
                    }

                    const double v797 = static_cast<double>(input.m_synthesis.m_controls.m_bassCutoff[v796]);
                    v798 = v797;
                }
                else
                {
                    v798 = 0x119799812dea11p-92;
                }

                const bool v799 = (v788 == v798);
                const bool v800 = (v799 == true);
                float v809;
                if (v800)
                {
                    const float v801 = static_cast<float>(v788);
                    v809 = v801;
                }
                else
                {
                    const double v802 = static_cast<double>(v642);
                    const double v803 = (v798 / v788);
                    const double v804 = std::log(v803);
                    const double v805 = (v802 * v804);
                    const double v806 = std::exp(v805);
                    const double v807 = (v788 * v806);
                    const float v808 = static_cast<float>(v807);
                    v809 = v808;
                }

                const bool v810 = (v564 < v809);
                float v819;
                if (v810)
                {
                    v819 = 0.0f;
                }
                else
                {
                    const float v811 = (v809 * 0x800000p-20f);
                    const bool v812 = (v811 < v564);
                    float v818;
                    if (v812)
                    {
                        v818 = 1.0f;
                    }
                    else
                    {
                        const float v813 = (v564 / v809);
                        const double v814 = static_cast<double>(v813);
                        const double v815 = std::log2(v814);
                        const float v816 = static_cast<float>(v815);
                        const float v817 = (v816 / 0xc00000p-22f);
                        v818 = v817;
                    }

                    v819 = v818;
                }

                const float v820 = (0x800000p-22f * v819);
                const float v821 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v784))[0];
                const float v822 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v784))[0];
                const float v823 = (v820 * v821);
                const float v824 = (v820 * v822);
                const float v825 = (v823 * v823);
                const float v826 = (v825 + 0xd80000p-19f);
                const float v827 = (v823 * v826);
                const float v828 = (v823 * 0x900000p-20f);
                const float v829 = std::fma(v828, v823, 0xd80000p-19f);
                const float v830 = (v827 / v829);
                const float v831 = (-1.0f);
                const bool v832 = (v831 < v830);
                float v834;
                if (v832)
                {
                    v834 = v830;
                }
                else
                {
                    const float v833 = (-1.0f);
                    v834 = v833;
                }

                const bool v835 = (v834 < 1.0f);
                float v840;
                if (v835)
                {
                    const float v836 = (-1.0f);
                    const bool v837 = (v836 < v830);
                    float v839;
                    if (v837)
                    {
                        v839 = v830;
                    }
                    else
                    {
                        const float v838 = (-1.0f);
                        v839 = v838;
                    }

                    v840 = v839;
                }
                else
                {
                    v840 = 1.0f;
                }

                const float v841 = (0x800000p-24f * v840);
                const float v842 = (0x800000p-24f + v841);
                const float v843 = (v824 * v824);
                const float v844 = (v843 + 0xd80000p-19f);
                const float v845 = (v824 * v844);
                const float v846 = (v824 * 0x900000p-20f);
                const float v847 = std::fma(v846, v824, 0xd80000p-19f);
                const float v848 = (v845 / v847);
                const float v849 = (-1.0f);
                const bool v850 = (v849 < v848);
                float v852;
                if (v850)
                {
                    v852 = v848;
                }
                else
                {
                    const float v851 = (-1.0f);
                    v852 = v851;
                }

                const bool v853 = (v852 < 1.0f);
                float v858;
                if (v853)
                {
                    const float v854 = (-1.0f);
                    const bool v855 = (v854 < v848);
                    float v857;
                    if (v855)
                    {
                        v857 = v848;
                    }
                    else
                    {
                        const float v856 = (-1.0f);
                        v857 = v856;
                    }

                    v858 = v857;
                }
                else
                {
                    v858 = 1.0f;
                }

                const float v859 = (0x800000p-24f * v858);
                const float v860 = (0x800000p-24f + v859);
                const float v861 = (1.0f - v842);
                const float v862 = (1.0f - v860);
                const float v863 = (v861 * v860);
                const float v864 = (v863 / 0x800000p-21f);
                const float v865 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v864))[0];
                const float v866 = (v842 * v860);
                const float v867 = (v866 / 0x800000p-21f);
                const float v868 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v867))[0];
                const float v869 = (v842 * v862);
                const float v870 = (v869 / 0x800000p-21f);
                const float v871 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v870))[0];
                const float v872 = (v861 * v862);
                const float v873 = (v872 / 0x800000p-21f);
                const float v874 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v873))[0];
                static_assert(Size == 4);
                Vector v875{};
                for (std::size_t v876 = 0; v876 < 4; ++v876)
                {
                    const bool v877 = (v876 == 0);
                    bool v878;
                    if (v877)
                    {
                        v878 = true;
                    }
                    else
                    {
                        v878 = false;
                    }

                    const bool v879 = (v878 == true);
                    float v888;
                    if (v879)
                    {
                        v888 = v865;
                    }
                    else
                    {
                        const bool v880 = (v876 == 1);
                        bool v881;
                        if (v880)
                        {
                            v881 = true;
                        }
                        else
                        {
                            v881 = false;
                        }

                        const bool v882 = (v881 == true);
                        float v887;
                        if (v882)
                        {
                            v887 = v868;
                        }
                        else
                        {
                            const bool v883 = (v876 == 2);
                            bool v884;
                            if (v883)
                            {
                                v884 = true;
                            }
                            else
                            {
                                v884 = false;
                            }

                            const bool v885 = (v884 == true);
                            float v886;
                            if (v885)
                            {
                                v886 = v871;
                            }
                            else
                            {
                                v886 = v874;
                            }

                            v887 = v886;
                        }

                        v888 = v887;
                    }

                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v875[v876] = v888;
                }

                const float v909 = state.m_phases[v539];
                const float v910 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v909))[0];
                const float v911 = (v752 * v910);
                const float v912 = state.m_phases[v539];
                const float v913 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v912))[0];
                const float v914 = (v752 * v913);
                static_assert(Size == 4);
                Vector v915{};
                for (std::size_t v916 = 0; v916 < 4; ++v916)
                {
                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v915[v916] = v911;
                }

                static_assert(Size == 4);
                Vector v917{};
                for (std::size_t v918 = 0; v918 < 4; ++v918)
                {
                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v917[v918] = v914;
                }

                const Vector v919 = (v915 * v875);
                const Vector v920 = (v917 * v875);
                const Vector v921 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) * v919);
                const Vector v922 = (state.m_output.m_real[v540] + v921);
                state.m_output.m_real[v540] = v922;
                const Vector v923 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) * v920);
                const Vector v924 = (state.m_output.m_imag[v540] + v923);
                state.m_output.m_imag[v540] = v924;
                const Vector v926 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-25f : -0x10000000000000p-54)) * v919);
                const Vector v928 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-25f : -0x10000000000000p-54)) * v920);
                const bool v929 = (1 < v540);
                if (v929)
                {
                    const size_t v930 = (static_cast<size_t>(v540) - static_cast<size_t>(1));
                    const size_t v931 = (static_cast<size_t>(v540) - static_cast<size_t>(1));
                    const Vector v932 = (state.m_output.m_real[v931] + v926);
                    state.m_output.m_real[v930] = v932;
                    const size_t v933 = (static_cast<size_t>(v540) - static_cast<size_t>(1));
                    const size_t v934 = (static_cast<size_t>(v540) - static_cast<size_t>(1));
                    const Vector v935 = (state.m_output.m_imag[v934] + v928);
                    state.m_output.m_imag[v933] = v935;
                    const bool v936 = (v540 < 2047);
                    if (v936)
                    {
                        const size_t v937 = (static_cast<size_t>(v540) + static_cast<size_t>(1));
                        const size_t v938 = (static_cast<size_t>(v540) + static_cast<size_t>(1));
                        const Vector v939 = (state.m_output.m_real[v938] + v926);
                        state.m_output.m_real[v937] = v939;
                        const size_t v940 = (static_cast<size_t>(v540) + static_cast<size_t>(1));
                        const size_t v941 = (static_cast<size_t>(v540) + static_cast<size_t>(1));
                        const Vector v942 = (state.m_output.m_imag[v941] + v928);
                        state.m_output.m_imag[v940] = v942;
                    }
                    else
                    {
                    }

                }
                else
                {
                    const bool v943 = (v540 < 2047);
                    if (v943)
                    {
                        const size_t v944 = (static_cast<size_t>(v540) + static_cast<size_t>(1));
                        const size_t v945 = (static_cast<size_t>(v540) + static_cast<size_t>(1));
                        const Vector v946 = (state.m_output.m_real[v945] + v926);
                        state.m_output.m_real[v944] = v946;
                        const size_t v947 = (static_cast<size_t>(v540) + static_cast<size_t>(1));
                        const size_t v948 = (static_cast<size_t>(v540) + static_cast<size_t>(1));
                        const Vector v949 = (state.m_output.m_imag[v948] + v928);
                        state.m_output.m_imag[v947] = v949;
                    }
                    else
                    {
                    }

                }

                const bool v950 = (0xa7c5acp-40f <= v561);
                float v951;
                if (v950)
                {
                    v951 = 0xa7c5acp-40f;
                }
                else
                {
                    v951 = v561;
                }

                const bool v952 = (v643 < 3);
                size_t v954;
                if (v952)
                {
                    const size_t v953 = (static_cast<size_t>(v643) + static_cast<size_t>(1));
                    v954 = v953;
                }
                else
                {
                    v954 = 0;
                }

                const float v955 = (input.m_synthesis.m_controls.m_feedback[v954] - input.m_synthesis.m_controls.m_feedback[v643]);
                const float v956 = (v955 * v642);
                const float v957 = (input.m_synthesis.m_controls.m_feedback[v643] + v956);
                const bool v958 = (v951 <= v752);
                float v959;
                if (v958)
                {
                    v959 = v752;
                }
                else
                {
                    v959 = v951;
                }

                const float v960 = (v959 / v561);
                const double v961 = static_cast<double>(v960);
                const double v962 = std::log2(v961);
                const float v963 = static_cast<float>(v962);
                const float v964 = (v957 * v963);
                const float v965 = MultiChannelNumber<float, 1>::Splat(v964).Exp2()[0];
                const float v966 = (v561 * v965);
                state.m_model.m_residual[v540] = v966;
            }
            else
            {
            }

        }

    }

};
