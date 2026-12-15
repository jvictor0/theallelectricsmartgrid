#pragma once

// Generated from DSP.Tests.PartialMachineKernels.synthesis4. Do not edit.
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

#include "FourierStorage.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct TestPartialSynthesis4
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    template<typename Borrowed0, typename Borrowed1>
    struct Input
    {
        struct
        {
            const Borrowed0& m_value;
        } m_kernel;

        struct
        {
            const Borrowed1& m_value;
        } m_binLogs;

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
        } m_controls;

    };

    template<typename State, typename Borrowed0, typename Borrowed1>
    static void Process(State& state, [[maybe_unused]] const Input<Borrowed0, Borrowed1>& input)
    {
        struct loop_v0_Type
        {
        };

        [[maybe_unused]] loop_v0_Type loop_v0;
        for (std::size_t v1 = 0; v1 < 2048; ++v1)
        {
            state.m_transform.m_synthesis.m_components[v1].m_real = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_transform.m_synthesis.m_components[v1].m_imag = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        }

        const size_t v2 = state.m_model.m_count;
        struct loop_v3_Type
        {
        };

        [[maybe_unused]] loop_v3_Type loop_v3;
        for (std::size_t v4 = 0; v4 < v2; ++v4)
        {
            const float v5 = std::get<0>(state.m_model.m_atoms.m_entries[v4]);
            const float v6 = std::get<1>(state.m_model.m_atoms.m_entries[v4]);
            const float v7 = std::get<2>(state.m_model.m_atoms.m_entries[v4]);
            const float v8 = std::get<3>(state.m_model.m_atoms.m_entries[v4]);
            const float v9 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v4]));
            const size_t v10 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v4]));
            const float v11 = std::get<5>(state.m_model.m_atoms.m_entries[v4]);
            const float v12 = std::get<6>(state.m_model.m_atoms.m_entries[v4]);
            const double v13 = std::get<7>(state.m_model.m_atoms.m_entries[v4]);
            const double v14 = static_cast<double>(input.m_controls.m_controls.m_pitchDepth[v10]);
            const bool v15 = (0x119799812dea11p-92 <= v14);
            double v17;
            if (v15)
            {
                const double v16 = static_cast<double>(input.m_controls.m_controls.m_pitchDepth[v10]);
                v17 = v16;
            }
            else
            {
                v17 = 0x119799812dea11p-92;
            }

            const bool v18 = (v10 < 3);
            size_t v20;
            if (v18)
            {
                const size_t v19 = (static_cast<size_t>(v10) + static_cast<size_t>(1));
                v20 = v19;
            }
            else
            {
                v20 = 0;
            }

            const double v21 = static_cast<double>(input.m_controls.m_controls.m_pitchDepth[v20]);
            const bool v22 = (0x119799812dea11p-92 <= v21);
            double v27;
            if (v22)
            {
                const bool v23 = (v10 < 3);
                size_t v25;
                if (v23)
                {
                    const size_t v24 = (static_cast<size_t>(v10) + static_cast<size_t>(1));
                    v25 = v24;
                }
                else
                {
                    v25 = 0;
                }

                const double v26 = static_cast<double>(input.m_controls.m_controls.m_pitchDepth[v25]);
                v27 = v26;
            }
            else
            {
                v27 = 0x119799812dea11p-92;
            }

            const bool v28 = (v17 == v27);
            const bool v29 = (v28 == true);
            float v38;
            if (v29)
            {
                const float v30 = static_cast<float>(v17);
                v38 = v30;
            }
            else
            {
                const double v31 = static_cast<double>(v9);
                const double v32 = (v27 / v17);
                const double v33 = std::log(v32);
                const double v34 = (v31 * v33);
                const double v35 = std::exp(v34);
                const double v36 = (v17 * v35);
                const float v37 = static_cast<float>(v36);
                v38 = v37;
            }

            const double v39 = static_cast<double>(v38);
            const double v40 = std::log(v39);
            const bool v41 = (v10 < 3);
            size_t v43;
            if (v41)
            {
                const size_t v42 = (static_cast<size_t>(v10) + static_cast<size_t>(1));
                v43 = v42;
            }
            else
            {
                v43 = 0;
            }

            const float v44 = (input.m_controls.m_controls.m_pitch[v43] - input.m_controls.m_controls.m_pitch[v10]);
            const float v45 = (v44 * v9);
            const float v46 = (input.m_controls.m_controls.m_pitch[v10] + v45);
            const double v47 = static_cast<double>(v46);
            const double v48 = (v40 * v47);
            const double v49 = std::exp(v48);
            const float v50 = static_cast<float>(v49);
            const float v51 = (v11 * v50);
            const double v52 = static_cast<double>(input.m_controls.m_controls.m_base[v10]);
            const bool v53 = (0x119799812dea11p-92 <= v52);
            double v55;
            if (v53)
            {
                const double v54 = static_cast<double>(input.m_controls.m_controls.m_base[v10]);
                v55 = v54;
            }
            else
            {
                v55 = 0x119799812dea11p-92;
            }

            const bool v56 = (v10 < 3);
            size_t v58;
            if (v56)
            {
                const size_t v57 = (static_cast<size_t>(v10) + static_cast<size_t>(1));
                v58 = v57;
            }
            else
            {
                v58 = 0;
            }

            const double v59 = static_cast<double>(input.m_controls.m_controls.m_base[v58]);
            const bool v60 = (0x119799812dea11p-92 <= v59);
            double v65;
            if (v60)
            {
                const bool v61 = (v10 < 3);
                size_t v63;
                if (v61)
                {
                    const size_t v62 = (static_cast<size_t>(v10) + static_cast<size_t>(1));
                    v63 = v62;
                }
                else
                {
                    v63 = 0;
                }

                const double v64 = static_cast<double>(input.m_controls.m_controls.m_base[v63]);
                v65 = v64;
            }
            else
            {
                v65 = 0x119799812dea11p-92;
            }

            const bool v66 = (v55 == v65);
            const bool v67 = (v66 == true);
            float v76;
            if (v67)
            {
                const float v68 = static_cast<float>(v55);
                v76 = v68;
            }
            else
            {
                const double v69 = static_cast<double>(v9);
                const double v70 = (v65 / v55);
                const double v71 = std::log(v70);
                const double v72 = (v69 * v71);
                const double v73 = std::exp(v72);
                const double v74 = (v55 * v73);
                const float v75 = static_cast<float>(v74);
                v76 = v75;
            }

            const double v77 = static_cast<double>(input.m_controls.m_controls.m_width[v10]);
            const bool v78 = (0x119799812dea11p-92 <= v77);
            double v80;
            if (v78)
            {
                const double v79 = static_cast<double>(input.m_controls.m_controls.m_width[v10]);
                v80 = v79;
            }
            else
            {
                v80 = 0x119799812dea11p-92;
            }

            const bool v81 = (v10 < 3);
            size_t v83;
            if (v81)
            {
                const size_t v82 = (static_cast<size_t>(v10) + static_cast<size_t>(1));
                v83 = v82;
            }
            else
            {
                v83 = 0;
            }

            const double v84 = static_cast<double>(input.m_controls.m_controls.m_width[v83]);
            const bool v85 = (0x119799812dea11p-92 <= v84);
            double v90;
            if (v85)
            {
                const bool v86 = (v10 < 3);
                size_t v88;
                if (v86)
                {
                    const size_t v87 = (static_cast<size_t>(v10) + static_cast<size_t>(1));
                    v88 = v87;
                }
                else
                {
                    v88 = 0;
                }

                const double v89 = static_cast<double>(input.m_controls.m_controls.m_width[v88]);
                v90 = v89;
            }
            else
            {
                v90 = 0x119799812dea11p-92;
            }

            const bool v91 = (v80 == v90);
            const bool v92 = (v91 == true);
            float v101;
            if (v92)
            {
                const float v93 = static_cast<float>(v80);
                v101 = v93;
            }
            else
            {
                const double v94 = static_cast<double>(v9);
                const double v95 = (v90 / v80);
                const double v96 = std::log(v95);
                const double v97 = (v94 * v96);
                const double v98 = std::exp(v97);
                const double v99 = (v80 * v98);
                const float v100 = static_cast<float>(v99);
                v101 = v100;
            }

            const float v102 = (v76 * v101);
            const bool v103 = (v11 < v76);
            float v117;
            if (v103)
            {
                const double v104 = static_cast<double>(0xa00000p-20f);
                const double v105 = std::log(v104);
                const float v106 = (-0xc00000p-20f);
                const float v107 = (v76 / v11);
                const double v108 = static_cast<double>(v107);
                const double v109 = std::log2(v108);
                const float v110 = static_cast<float>(v109);
                const float v111 = (v106 * v110);
                const float v112 = (v111 / 0xa00000p-19f);
                const double v113 = static_cast<double>(v112);
                const double v114 = (v105 * v113);
                const double v115 = std::exp(v114);
                const float v116 = static_cast<float>(v115);
                v117 = v116;
            }
            else
            {
                v117 = 1.0f;
            }

            const bool v118 = (v102 < v11);
            float v132;
            if (v118)
            {
                const double v119 = static_cast<double>(0xa00000p-20f);
                const double v120 = std::log(v119);
                const float v121 = (-0xc00000p-20f);
                const float v122 = (v11 / v102);
                const double v123 = static_cast<double>(v122);
                const double v124 = std::log2(v123);
                const float v125 = static_cast<float>(v124);
                const float v126 = (v121 * v125);
                const float v127 = (v126 / 0xa00000p-19f);
                const double v128 = static_cast<double>(v127);
                const double v129 = (v120 * v128);
                const double v130 = std::exp(v129);
                const float v131 = static_cast<float>(v130);
                v132 = v131;
            }
            else
            {
                v132 = 1.0f;
            }

            const float v133 = (v117 * v132);
            const double v134 = static_cast<double>(input.m_controls.m_controls.m_volume[v10]);
            const bool v135 = (0x119799812dea11p-92 <= v134);
            double v137;
            if (v135)
            {
                const double v136 = static_cast<double>(input.m_controls.m_controls.m_volume[v10]);
                v137 = v136;
            }
            else
            {
                v137 = 0x119799812dea11p-92;
            }

            const bool v138 = (v10 < 3);
            size_t v140;
            if (v138)
            {
                const size_t v139 = (static_cast<size_t>(v10) + static_cast<size_t>(1));
                v140 = v139;
            }
            else
            {
                v140 = 0;
            }

            const double v141 = static_cast<double>(input.m_controls.m_controls.m_volume[v140]);
            const bool v142 = (0x119799812dea11p-92 <= v141);
            double v147;
            if (v142)
            {
                const bool v143 = (v10 < 3);
                size_t v145;
                if (v143)
                {
                    const size_t v144 = (static_cast<size_t>(v10) + static_cast<size_t>(1));
                    v145 = v144;
                }
                else
                {
                    v145 = 0;
                }

                const double v146 = static_cast<double>(input.m_controls.m_controls.m_volume[v145]);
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
                const double v151 = static_cast<double>(v9);
                const double v152 = (v147 / v137);
                const double v153 = std::log(v152);
                const double v154 = (v151 * v153);
                const double v155 = std::exp(v154);
                const double v156 = (v137 * v155);
                const float v157 = static_cast<float>(v156);
                v158 = v157;
            }

            const float v159 = (v133 * v158);
            const float v160 = (v12 * v159);
            const double v161 = static_cast<double>(input.m_controls.m_controls.m_bassCutoff[v10]);
            const bool v162 = (0x119799812dea11p-92 <= v161);
            double v164;
            if (v162)
            {
                const double v163 = static_cast<double>(input.m_controls.m_controls.m_bassCutoff[v10]);
                v164 = v163;
            }
            else
            {
                v164 = 0x119799812dea11p-92;
            }

            const bool v165 = (v10 < 3);
            size_t v167;
            if (v165)
            {
                const size_t v166 = (static_cast<size_t>(v10) + static_cast<size_t>(1));
                v167 = v166;
            }
            else
            {
                v167 = 0;
            }

            const double v168 = static_cast<double>(input.m_controls.m_controls.m_bassCutoff[v167]);
            const bool v169 = (0x119799812dea11p-92 <= v168);
            double v174;
            if (v169)
            {
                const bool v170 = (v10 < 3);
                size_t v172;
                if (v170)
                {
                    const size_t v171 = (static_cast<size_t>(v10) + static_cast<size_t>(1));
                    v172 = v171;
                }
                else
                {
                    v172 = 0;
                }

                const double v173 = static_cast<double>(input.m_controls.m_controls.m_bassCutoff[v172]);
                v174 = v173;
            }
            else
            {
                v174 = 0x119799812dea11p-92;
            }

            const bool v175 = (v164 == v174);
            const bool v176 = (v175 == true);
            float v185;
            if (v176)
            {
                const float v177 = static_cast<float>(v164);
                v185 = v177;
            }
            else
            {
                const double v178 = static_cast<double>(v9);
                const double v179 = (v174 / v164);
                const double v180 = std::log(v179);
                const double v181 = (v178 * v180);
                const double v182 = std::exp(v181);
                const double v183 = (v164 * v182);
                const float v184 = static_cast<float>(v183);
                v185 = v184;
            }

            const bool v186 = (v11 < v185);
            float v195;
            if (v186)
            {
                v195 = 0.0f;
            }
            else
            {
                const float v187 = (v185 * 0x800000p-20f);
                const bool v188 = (v187 < v11);
                float v194;
                if (v188)
                {
                    v194 = 1.0f;
                }
                else
                {
                    const float v189 = (v11 / v185);
                    const double v190 = static_cast<double>(v189);
                    const double v191 = std::log2(v190);
                    const float v192 = static_cast<float>(v191);
                    const float v193 = (v192 / 0xc00000p-22f);
                    v194 = v193;
                }

                v195 = v194;
            }

            const double v196 = static_cast<double>(input.m_controls.m_controls.m_azimuthFactor[v10]);
            const bool v197 = (0x119799812dea11p-92 <= v196);
            double v199;
            if (v197)
            {
                const double v198 = static_cast<double>(input.m_controls.m_controls.m_azimuthFactor[v10]);
                v199 = v198;
            }
            else
            {
                v199 = 0x119799812dea11p-92;
            }

            const bool v200 = (v10 < 3);
            size_t v202;
            if (v200)
            {
                const size_t v201 = (static_cast<size_t>(v10) + static_cast<size_t>(1));
                v202 = v201;
            }
            else
            {
                v202 = 0;
            }

            const double v203 = static_cast<double>(input.m_controls.m_controls.m_azimuthFactor[v202]);
            const bool v204 = (0x119799812dea11p-92 <= v203);
            double v209;
            if (v204)
            {
                const bool v205 = (v10 < 3);
                size_t v207;
                if (v205)
                {
                    const size_t v206 = (static_cast<size_t>(v10) + static_cast<size_t>(1));
                    v207 = v206;
                }
                else
                {
                    v207 = 0;
                }

                const double v208 = static_cast<double>(input.m_controls.m_controls.m_azimuthFactor[v207]);
                v209 = v208;
            }
            else
            {
                v209 = 0x119799812dea11p-92;
            }

            const bool v210 = (v199 == v209);
            const bool v211 = (v210 == true);
            float v220;
            if (v211)
            {
                const float v212 = static_cast<float>(v199);
                v220 = v212;
            }
            else
            {
                const double v213 = static_cast<double>(v9);
                const double v214 = (v209 / v199);
                const double v215 = std::log(v214);
                const double v216 = (v213 * v215);
                const double v217 = std::exp(v216);
                const double v218 = (v199 * v217);
                const float v219 = static_cast<float>(v218);
                v220 = v219;
            }

            const double v221 = static_cast<double>(v220);
            const double v222 = static_cast<double>(v11);
            const double v223 = std::log2(v222);
            const float v224 = static_cast<float>(v223);
            const float v225 = (v224 + 0xa00000p-20f);
            const double v226 = static_cast<double>(v225);
            const double v227 = (v221 * v226);
            const double v228 = (v227 + input.m_controls.m_controls.m_azimuthOffset);
            const double v229 = std::floor(v228);
            const double v230 = (v228 - v229);
            const float v231 = static_cast<float>(v230);
            const bool v232 = (v10 < 3);
            size_t v234;
            if (v232)
            {
                const size_t v233 = (static_cast<size_t>(v10) + static_cast<size_t>(1));
                v234 = v233;
            }
            else
            {
                v234 = 0;
            }

            const float v235 = (input.m_controls.m_controls.m_unison[v234] - input.m_controls.m_controls.m_unison[v10]);
            const float v236 = (v235 * v9);
            const float v237 = (input.m_controls.m_controls.m_unison[v10] + v236);
            const float v238 = (0x800000p-22f * v237);
            const bool v239 = (1.0f <= v238);
            float v241;
            if (v239)
            {
                v241 = 1.0f;
            }
            else
            {
                const float v240 = (0x800000p-22f * v237);
                v241 = v240;
            }

            const bool v242 = (1.0f <= v237);
            float v243;
            if (v242)
            {
                v243 = 1.0f;
            }
            else
            {
                v243 = v237;
            }

            const float v244 = (v241 * 0x800000p-22f);
            const float v245 = MultiChannelNumber<float, 1>::Splat(v244).Exp2()[0];
            const float v246 = (v245 - 1.0f);
            const float v247 = (v246 / 0xc00000p-22f);
            const float v248 = (v243 * 0x800000p-22f);
            const float v249 = MultiChannelNumber<float, 1>::Splat(v248).Exp2()[0];
            const float v250 = (v249 - 1.0f);
            const float v251 = (v250 / 0xc00000p-22f);
            const float v252 = (v247 * v247);
            const float v253 = (1.0f + v252);
            const float v254 = (v247 * v247);
            const float v255 = (v253 + v254);
            const float v256 = (v251 * v251);
            const float v257 = (v255 + v256);
            const float v258 = (v251 * v251);
            const float v259 = (v257 + v258);
            const float v260 = std::sqrt(v259);
            struct loop_v261_Type
            {
            };

            [[maybe_unused]] loop_v261_Type loop_v261;
            for (std::size_t v262 = 0; v262 < 5; ++v262)
            {
                const bool v263 = (v262 == 0);
                bool v264;
                if (v263)
                {
                    v264 = true;
                }
                else
                {
                    v264 = false;
                }

                const bool v265 = (v264 == true);
                float v268;
                if (v265)
                {
                    v268 = 1.0f;
                }
                else
                {
                    const bool v266 = (v262 <= 2);
                    float v267;
                    if (v266)
                    {
                        v267 = v247;
                    }
                    else
                    {
                        v267 = v251;
                    }

                    v268 = v267;
                }

                const bool v269 = (v268 == 0.0f);
                const bool v270 = !v269;
                const bool v271 = (v270 == true);
                if (v271)
                {
                    const bool v272 = (v262 == 0);
                    bool v273;
                    if (v272)
                    {
                        v273 = true;
                    }
                    else
                    {
                        v273 = false;
                    }

                    const bool v274 = (v273 == true);
                    float v277;
                    if (v274)
                    {
                        v277 = 0.0f;
                    }
                    else
                    {
                        const bool v275 = (v262 <= 2);
                        float v276;
                        if (v275)
                        {
                            v276 = v241;
                        }
                        else
                        {
                            v276 = v243;
                        }

                        v277 = v276;
                    }

                    const bool v278 = (v262 == 1);
                    bool v279;
                    if (v278)
                    {
                        v279 = true;
                    }
                    else
                    {
                        v279 = false;
                    }

                    bool v282;
                    if (v279)
                    {
                        v282 = true;
                    }
                    else
                    {
                        const bool v280 = (v262 == 3);
                        bool v281;
                        if (v280)
                        {
                            v281 = true;
                        }
                        else
                        {
                            v281 = false;
                        }

                        v282 = v281;
                    }

                    const bool v283 = (v282 == true);
                    float v285;
                    if (v283)
                    {
                        const float v284 = (-v277);
                        v285 = v284;
                    }
                    else
                    {
                        v285 = v277;
                    }

                    const bool v286 = (v262 <= 2);
                    float v287;
                    if (v286)
                    {
                        v287 = 0x800000p-20f;
                    }
                    else
                    {
                        v287 = 0x800000p-21f;
                    }

                    const float v288 = (v285 / v287);
                    const double v289 = static_cast<double>(0x87ae14p-23f);
                    const double v290 = std::log(v289);
                    const double v291 = static_cast<double>(v285);
                    const double v292 = (v290 * v291);
                    const double v293 = std::exp(v292);
                    const float v294 = static_cast<float>(v293);
                    const double v295 = static_cast<double>(v294);
                    const double v296 = (v13 * v295);
                    const double v297 = static_cast<double>(v50);
                    const double v298 = (v296 * v297);
                    const float v299 = static_cast<float>(v298);
                    const float v300 = (v231 + v288);
                    const float v301 = (v231 + v288);
                    const float v302 = std::floor(v301);
                    const float v303 = (v300 - v302);
                    const float v304 = (0x800000p-22f * v195);
                    const float v305 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v303))[0];
                    const float v306 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v303))[0];
                    const float v307 = (v304 * v305);
                    const float v308 = (v304 * v306);
                    const float v309 = (v307 * v307);
                    const float v310 = (v309 + 0xd80000p-19f);
                    const float v311 = (v307 * v310);
                    const float v312 = (v307 * 0x900000p-20f);
                    const float v313 = std::fma(v312, v307, 0xd80000p-19f);
                    const float v314 = (v311 / v313);
                    const float v315 = (-1.0f);
                    const bool v316 = (v315 < v314);
                    float v318;
                    if (v316)
                    {
                        v318 = v314;
                    }
                    else
                    {
                        const float v317 = (-1.0f);
                        v318 = v317;
                    }

                    const bool v319 = (v318 < 1.0f);
                    float v324;
                    if (v319)
                    {
                        const float v320 = (-1.0f);
                        const bool v321 = (v320 < v314);
                        float v323;
                        if (v321)
                        {
                            v323 = v314;
                        }
                        else
                        {
                            const float v322 = (-1.0f);
                            v323 = v322;
                        }

                        v324 = v323;
                    }
                    else
                    {
                        v324 = 1.0f;
                    }

                    const float v325 = (0x800000p-24f * v324);
                    const float v326 = (0x800000p-24f + v325);
                    const float v327 = (v308 * v308);
                    const float v328 = (v327 + 0xd80000p-19f);
                    const float v329 = (v308 * v328);
                    const float v330 = (v308 * 0x900000p-20f);
                    const float v331 = std::fma(v330, v308, 0xd80000p-19f);
                    const float v332 = (v329 / v331);
                    const float v333 = (-1.0f);
                    const bool v334 = (v333 < v332);
                    float v336;
                    if (v334)
                    {
                        v336 = v332;
                    }
                    else
                    {
                        const float v335 = (-1.0f);
                        v336 = v335;
                    }

                    const bool v337 = (v336 < 1.0f);
                    float v342;
                    if (v337)
                    {
                        const float v338 = (-1.0f);
                        const bool v339 = (v338 < v332);
                        float v341;
                        if (v339)
                        {
                            v341 = v332;
                        }
                        else
                        {
                            const float v340 = (-1.0f);
                            v341 = v340;
                        }

                        v342 = v341;
                    }
                    else
                    {
                        v342 = 1.0f;
                    }

                    const float v343 = (0x800000p-24f * v342);
                    const float v344 = (0x800000p-24f + v343);
                    const float v345 = (1.0f - v326);
                    const float v346 = (1.0f - v344);
                    const float v347 = (v345 * v344);
                    const float v348 = (v347 / 0x800000p-21f);
                    const float v349 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v348))[0];
                    const float v350 = (v326 * v344);
                    const float v351 = (v350 / 0x800000p-21f);
                    const float v352 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v351))[0];
                    const float v353 = (v326 * v346);
                    const float v354 = (v353 / 0x800000p-21f);
                    const float v355 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v354))[0];
                    const float v356 = (v345 * v346);
                    const float v357 = (v356 / 0x800000p-21f);
                    const float v358 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v357))[0];
                    static_assert(Size == 4);
                    Vector v359{};
                    for (std::size_t v360 = 0; v360 < 4; ++v360)
                    {
                        const bool v361 = (v360 == 0);
                        bool v362;
                        if (v361)
                        {
                            v362 = true;
                        }
                        else
                        {
                            v362 = false;
                        }

                        const bool v363 = (v362 == true);
                        float v372;
                        if (v363)
                        {
                            v372 = v349;
                        }
                        else
                        {
                            const bool v364 = (v360 == 1);
                            bool v365;
                            if (v364)
                            {
                                v365 = true;
                            }
                            else
                            {
                                v365 = false;
                            }

                            const bool v366 = (v365 == true);
                            float v371;
                            if (v366)
                            {
                                v371 = v352;
                            }
                            else
                            {
                                const bool v367 = (v360 == 2);
                                bool v368;
                                if (v367)
                                {
                                    v368 = true;
                                }
                                else
                                {
                                    v368 = false;
                                }

                                const bool v369 = (v368 == true);
                                float v370;
                                if (v369)
                                {
                                    v370 = v355;
                                }
                                else
                                {
                                    v370 = v358;
                                }

                                v371 = v370;
                            }

                            v372 = v371;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v359[v360] = v372;
                    }

                    const float v373 = (v51 * v294);
                    const float v374 = (v373 * 0x800000p-11f);
                    const float v375 = std::floor(v374);
                    const double v376 = static_cast<double>(v375);
                    const std::int64_t v377 = CodegenInteger::SaturatingFromFloat(v376);
                    const float v378 = (v268 / v260);
                    const float v379 = (v160 * v378);
                    const float v380 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v299))[0];
                    const float v381 = (v379 * v380);
                    const float v382 = (v268 / v260);
                    const float v383 = (v160 * v382);
                    const float v384 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v299))[0];
                    const float v385 = (v383 * v384);
                    struct loop_v386_Type
                    {
                    };

                    [[maybe_unused]] loop_v386_Type loop_v386;
                    for (std::size_t v387 = 0; v387 < 17; ++v387)
                    {
                        const bool v388 = (static_cast<std::int64_t>(-8LL) <= v377);
                        bool v389;
                        if (v388)
                        {
                            v389 = true;
                        }
                        else
                        {
                            v389 = false;
                        }

                        bool v404;
                        size_t v405;
                        if (v389)
                        {
                            const bool v390 = (v377 <= static_cast<std::int64_t>(2055LL));
                            bool v391;
                            if (v390)
                            {
                                v391 = true;
                            }
                            else
                            {
                                v391 = false;
                            }

                            bool v402;
                            size_t v403;
                            if (v391)
                            {
                                const std::int64_t v392 = static_cast<std::int64_t>(v387);
                                const std::int64_t v393 = (static_cast<std::int64_t>(v377) + static_cast<std::int64_t>(v392));
                                const std::int64_t v394 = (static_cast<std::int64_t>(v393) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                                const bool v395 = (static_cast<std::int64_t>(0LL) < v394);
                                bool v400;
                                size_t v401;
                                if (v395)
                                {
                                    const bool v396 = (v394 < static_cast<std::int64_t>(2048LL));
                                    bool v398;
                                    size_t v399;
                                    if (v396)
                                    {
                                        const size_t v397 = static_cast<size_t>(v394);
                                        v398 = true;
                                        v399 = v397;
                                    }
                                    else
                                    {
                                        v398 = false;
                                        v399 = size_t{};
                                    }

                                    v400 = v398;
                                    v401 = v399;
                                }
                                else
                                {
                                    v400 = false;
                                    v401 = size_t{};
                                }

                                v402 = v400;
                                v403 = v401;
                            }
                            else
                            {
                                v402 = false;
                                v403 = size_t{};
                            }

                            v404 = v402;
                            v405 = v403;
                        }
                        else
                        {
                            v404 = false;
                            v405 = size_t{};
                        }

                        if (v404)
                        {
                            const float v406 = static_cast<float>(v405);
                            const float v407 = (v374 - v406);
                            const float v408 = (v407 + 0x800000p-20f);
                            const float v409 = (v408 * 0x800000p-11f);
                            const float v410 = (v409 / 0x880000p-19f);
                            const double v411 = static_cast<double>(v410);
                            const std::int64_t v412 = CodegenInteger::SaturatingFromFloat(v411);
                            const bool v413 = (v410 <= 0.0f);
                            float v432;
                            float v433;
                            if (v413)
                            {
                                v432 = input.m_kernel.m_value.m_real[0];
                                v433 = input.m_kernel.m_value.m_imag[0];
                            }
                            else
                            {
                                const bool v414 = (static_cast<std::int64_t>(0LL) <= v412);
                                float v430;
                                float v431;
                                if (v414)
                                {
                                    const size_t v415 = static_cast<size_t>(v412);
                                    const bool v416 = (v415 < 4096);
                                    float v428;
                                    float v429;
                                    if (v416)
                                    {
                                        const size_t v417 = (static_cast<size_t>(v415) + static_cast<size_t>(1));
                                        const float v418 = static_cast<float>(v415);
                                        const float v419 = (v410 - v418);
                                        const float v420 = (1.0f - v419);
                                        const float v421 = (input.m_kernel.m_value.m_real[v415] * v420);
                                        const float v422 = (input.m_kernel.m_value.m_real[v417] * v419);
                                        const float v423 = (v421 + v422);
                                        const float v424 = (1.0f - v419);
                                        const float v425 = (input.m_kernel.m_value.m_imag[v415] * v424);
                                        const float v426 = (input.m_kernel.m_value.m_imag[v417] * v419);
                                        const float v427 = (v425 + v426);
                                        v428 = v423;
                                        v429 = v427;
                                    }
                                    else
                                    {
                                        v428 = input.m_kernel.m_value.m_real[4096];
                                        v429 = input.m_kernel.m_value.m_imag[4096];
                                    }

                                    v430 = v428;
                                    v431 = v429;
                                }
                                else
                                {
                                    v430 = input.m_kernel.m_value.m_real[0];
                                    v431 = input.m_kernel.m_value.m_imag[0];
                                }

                                v432 = v430;
                                v433 = v431;
                            }

                            static_assert(Size == 4);
                            Vector v434{};
                            for (std::size_t v435 = 0; v435 < 4; ++v435)
                            {
                                const float v436 = (v381 * v432);
                                const float v437 = (v385 * v433);
                                const float v438 = (v436 - v437);
                                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                                v434[v435] = v438;
                            }

                            static_assert(Size == 4);
                            Vector v439{};
                            for (std::size_t v440 = 0; v440 < 4; ++v440)
                            {
                                const float v441 = (v381 * v433);
                                const float v442 = (v385 * v432);
                                const float v443 = (v441 + v442);
                                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                                v439[v440] = v443;
                            }

                            const Vector v444 = (v434 * v359);
                            const Vector v445 = (v439 * v359);
                            const Vector v446 = state.m_transform.m_synthesis.m_components[v405].m_real;
                            const Vector v447 = (v446 + v444);
                            state.m_transform.m_synthesis.m_components[v405].m_real = v447;
                            const Vector v448 = state.m_transform.m_synthesis.m_components[v405].m_imag;
                            const Vector v449 = (v448 + v445);
                            state.m_transform.m_synthesis.m_components[v405].m_imag = v449;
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

            const bool v450 = (v10 < 3);
            size_t v452;
            if (v450)
            {
                const size_t v451 = (static_cast<size_t>(v10) + static_cast<size_t>(1));
                v452 = v451;
            }
            else
            {
                v452 = 0;
            }

            const float v453 = (input.m_controls.m_controls.m_feedback[v452] - input.m_controls.m_controls.m_feedback[v10]);
            const float v454 = (v453 * v9);
            const float v455 = (input.m_controls.m_controls.m_feedback[v10] + v454);
            const bool v456 = (0xa7c5acp-40f <= v160);
            float v457;
            if (v456)
            {
                v457 = v160;
            }
            else
            {
                v457 = 0xa7c5acp-40f;
            }

            const float v458 = (v457 / v12);
            const double v459 = static_cast<double>(v458);
            const double v460 = std::log2(v459);
            const float v461 = static_cast<float>(v460);
            const float v462 = (v455 * v461);
            const float v463 = MultiChannelNumber<float, 1>::Splat(v462).Exp2()[0];
            const float v464 = (v12 * v463);
            const float v465 = (0x800000p-13f * v11);
            const double v466 = static_cast<double>(v465);
            const double v467 = (v13 + v466);
            std::get<0>(state.m_model.m_atoms.m_entries[v4]) = v5;
            std::get<1>(state.m_model.m_atoms.m_entries[v4]) = v6;
            std::get<2>(state.m_model.m_atoms.m_entries[v4]) = v7;
            std::get<3>(state.m_model.m_atoms.m_entries[v4]) = v8;
            std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v4])) = v9;
            std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v4])) = v10;
            std::get<5>(state.m_model.m_atoms.m_entries[v4]) = v11;
            std::get<6>(state.m_model.m_atoms.m_entries[v4]) = v464;
            std::get<7>(state.m_model.m_atoms.m_entries[v4]) = v467;
        }

        struct loop_v468_Type
        {
        };

        [[maybe_unused]] loop_v468_Type loop_v468;
        for (std::size_t v469 = 0; v469 < 2047; ++v469)
        {
            const size_t v470 = (static_cast<size_t>(v469) + static_cast<size_t>(1));
            const float v471 = state.m_model.m_residual[v470];
            const bool v472 = (0.0f < v471);
            if (v472)
            {
                const float v473 = static_cast<float>(v470);
                const float v474 = (v473 / 0x800000p-11f);
                const bool v475 = (input.m_binLogs.m_value.m_values[v470] <= 0.0f);
                float v524;
                if (v475)
                {
                    const double v476 = static_cast<double>(input.m_controls.m_linearFrequency[0]);
                    const bool v477 = (0x119799812dea11p-92 <= v476);
                    double v479;
                    if (v477)
                    {
                        const double v478 = static_cast<double>(input.m_controls.m_linearFrequency[0]);
                        v479 = v478;
                    }
                    else
                    {
                        v479 = 0x119799812dea11p-92;
                    }

                    const float v480 = static_cast<float>(v479);
                    v524 = v480;
                }
                else
                {
                    const bool v481 = (0xc00000p-21f < input.m_binLogs.m_value.m_values[v470]);
                    float v523;
                    if (v481)
                    {
                        const double v482 = static_cast<double>(input.m_controls.m_linearFrequency[3]);
                        const bool v483 = (0x119799812dea11p-92 <= v482);
                        double v485;
                        if (v483)
                        {
                            const double v484 = static_cast<double>(input.m_controls.m_linearFrequency[3]);
                            v485 = v484;
                        }
                        else
                        {
                            v485 = 0x119799812dea11p-92;
                        }

                        const float v486 = static_cast<float>(v485);
                        v523 = v486;
                    }
                    else
                    {
                        const bool v487 = (input.m_binLogs.m_value.m_values[v470] <= 0x800000p-22f);
                        float v496;
                        size_t v497;
                        if (v487)
                        {
                            const float v488 = (input.m_binLogs.m_value.m_values[v470] / 0x800000p-22f);
                            v496 = v488;
                            v497 = 0;
                        }
                        else
                        {
                            const bool v489 = (input.m_binLogs.m_value.m_values[v470] <= 0x800000p-21f);
                            float v494;
                            size_t v495;
                            if (v489)
                            {
                                const float v490 = (input.m_binLogs.m_value.m_values[v470] - 0x800000p-22f);
                                const float v491 = (v490 / 0x800000p-22f);
                                v494 = v491;
                                v495 = 1;
                            }
                            else
                            {
                                const float v492 = (input.m_binLogs.m_value.m_values[v470] - 0x800000p-21f);
                                const float v493 = (v492 / 0x800000p-22f);
                                v494 = v493;
                                v495 = 2;
                            }

                            v496 = v494;
                            v497 = v495;
                        }

                        const double v498 = static_cast<double>(input.m_controls.m_linearFrequency[v497]);
                        const bool v499 = (0x119799812dea11p-92 <= v498);
                        double v501;
                        if (v499)
                        {
                            const double v500 = static_cast<double>(input.m_controls.m_linearFrequency[v497]);
                            v501 = v500;
                        }
                        else
                        {
                            v501 = 0x119799812dea11p-92;
                        }

                        const bool v502 = (v497 < 3);
                        size_t v504;
                        if (v502)
                        {
                            const size_t v503 = (static_cast<size_t>(v497) + static_cast<size_t>(1));
                            v504 = v503;
                        }
                        else
                        {
                            v504 = 0;
                        }

                        const double v505 = static_cast<double>(input.m_controls.m_linearFrequency[v504]);
                        const bool v506 = (0x119799812dea11p-92 <= v505);
                        double v511;
                        if (v506)
                        {
                            const bool v507 = (v497 < 3);
                            size_t v509;
                            if (v507)
                            {
                                const size_t v508 = (static_cast<size_t>(v497) + static_cast<size_t>(1));
                                v509 = v508;
                            }
                            else
                            {
                                v509 = 0;
                            }

                            const double v510 = static_cast<double>(input.m_controls.m_linearFrequency[v509]);
                            v511 = v510;
                        }
                        else
                        {
                            v511 = 0x119799812dea11p-92;
                        }

                        const bool v512 = (v501 == v511);
                        const bool v513 = (v512 == true);
                        float v522;
                        if (v513)
                        {
                            const float v514 = static_cast<float>(v501);
                            v522 = v514;
                        }
                        else
                        {
                            const double v515 = static_cast<double>(v496);
                            const double v516 = (v511 / v501);
                            const double v517 = std::log(v516);
                            const double v518 = (v515 * v517);
                            const double v519 = std::exp(v518);
                            const double v520 = (v501 * v519);
                            const float v521 = static_cast<float>(v520);
                            v522 = v521;
                        }

                        v523 = v522;
                    }

                    v524 = v523;
                }

                const float v525 = (input.m_binLogs.m_value.m_values[v470] * v524);
                const float v526 = (v525 * 0x800000p-21f);
                const float v527 = std::floor(v526);
                const double v528 = static_cast<double>(v527);
                const std::int64_t v529 = CodegenInteger::SaturatingFromFloat(v528);
                const std::int64_t v530 = CodegenInteger::FloorMod(v529, static_cast<std::int64_t>(4LL));
                const float v531 = (v526 - v527);
                const size_t v532 = static_cast<size_t>(v530);
                const double v533 = static_cast<double>(input.m_controls.m_controls.m_base[v532]);
                const bool v534 = (0x119799812dea11p-92 <= v533);
                double v536;
                if (v534)
                {
                    const double v535 = static_cast<double>(input.m_controls.m_controls.m_base[v532]);
                    v536 = v535;
                }
                else
                {
                    v536 = 0x119799812dea11p-92;
                }

                const bool v537 = (v532 < 3);
                size_t v539;
                if (v537)
                {
                    const size_t v538 = (static_cast<size_t>(v532) + static_cast<size_t>(1));
                    v539 = v538;
                }
                else
                {
                    v539 = 0;
                }

                const double v540 = static_cast<double>(input.m_controls.m_controls.m_base[v539]);
                const bool v541 = (0x119799812dea11p-92 <= v540);
                double v546;
                if (v541)
                {
                    const bool v542 = (v532 < 3);
                    size_t v544;
                    if (v542)
                    {
                        const size_t v543 = (static_cast<size_t>(v532) + static_cast<size_t>(1));
                        v544 = v543;
                    }
                    else
                    {
                        v544 = 0;
                    }

                    const double v545 = static_cast<double>(input.m_controls.m_controls.m_base[v544]);
                    v546 = v545;
                }
                else
                {
                    v546 = 0x119799812dea11p-92;
                }

                const bool v547 = (v536 == v546);
                const bool v548 = (v547 == true);
                float v557;
                if (v548)
                {
                    const float v549 = static_cast<float>(v536);
                    v557 = v549;
                }
                else
                {
                    const double v550 = static_cast<double>(v531);
                    const double v551 = (v546 / v536);
                    const double v552 = std::log(v551);
                    const double v553 = (v550 * v552);
                    const double v554 = std::exp(v553);
                    const double v555 = (v536 * v554);
                    const float v556 = static_cast<float>(v555);
                    v557 = v556;
                }

                const double v558 = static_cast<double>(input.m_controls.m_controls.m_width[v532]);
                const bool v559 = (0x119799812dea11p-92 <= v558);
                double v561;
                if (v559)
                {
                    const double v560 = static_cast<double>(input.m_controls.m_controls.m_width[v532]);
                    v561 = v560;
                }
                else
                {
                    v561 = 0x119799812dea11p-92;
                }

                const bool v562 = (v532 < 3);
                size_t v564;
                if (v562)
                {
                    const size_t v563 = (static_cast<size_t>(v532) + static_cast<size_t>(1));
                    v564 = v563;
                }
                else
                {
                    v564 = 0;
                }

                const double v565 = static_cast<double>(input.m_controls.m_controls.m_width[v564]);
                const bool v566 = (0x119799812dea11p-92 <= v565);
                double v571;
                if (v566)
                {
                    const bool v567 = (v532 < 3);
                    size_t v569;
                    if (v567)
                    {
                        const size_t v568 = (static_cast<size_t>(v532) + static_cast<size_t>(1));
                        v569 = v568;
                    }
                    else
                    {
                        v569 = 0;
                    }

                    const double v570 = static_cast<double>(input.m_controls.m_controls.m_width[v569]);
                    v571 = v570;
                }
                else
                {
                    v571 = 0x119799812dea11p-92;
                }

                const bool v572 = (v561 == v571);
                const bool v573 = (v572 == true);
                float v582;
                if (v573)
                {
                    const float v574 = static_cast<float>(v561);
                    v582 = v574;
                }
                else
                {
                    const double v575 = static_cast<double>(v531);
                    const double v576 = (v571 / v561);
                    const double v577 = std::log(v576);
                    const double v578 = (v575 * v577);
                    const double v579 = std::exp(v578);
                    const double v580 = (v561 * v579);
                    const float v581 = static_cast<float>(v580);
                    v582 = v581;
                }

                const float v583 = (v557 * v582);
                const bool v584 = (v474 < v557);
                float v598;
                if (v584)
                {
                    const double v585 = static_cast<double>(0xa00000p-20f);
                    const double v586 = std::log(v585);
                    const float v587 = (-0xc00000p-20f);
                    const float v588 = (v557 / v474);
                    const double v589 = static_cast<double>(v588);
                    const double v590 = std::log2(v589);
                    const float v591 = static_cast<float>(v590);
                    const float v592 = (v587 * v591);
                    const float v593 = (v592 / 0xa00000p-19f);
                    const double v594 = static_cast<double>(v593);
                    const double v595 = (v586 * v594);
                    const double v596 = std::exp(v595);
                    const float v597 = static_cast<float>(v596);
                    v598 = v597;
                }
                else
                {
                    v598 = 1.0f;
                }

                const bool v599 = (v583 < v474);
                float v613;
                if (v599)
                {
                    const double v600 = static_cast<double>(0xa00000p-20f);
                    const double v601 = std::log(v600);
                    const float v602 = (-0xc00000p-20f);
                    const float v603 = (v474 / v583);
                    const double v604 = static_cast<double>(v603);
                    const double v605 = std::log2(v604);
                    const float v606 = static_cast<float>(v605);
                    const float v607 = (v602 * v606);
                    const float v608 = (v607 / 0xa00000p-19f);
                    const double v609 = static_cast<double>(v608);
                    const double v610 = (v601 * v609);
                    const double v611 = std::exp(v610);
                    const float v612 = static_cast<float>(v611);
                    v613 = v612;
                }
                else
                {
                    v613 = 1.0f;
                }

                const float v614 = (v598 * v613);
                const double v615 = static_cast<double>(input.m_controls.m_controls.m_volume[v532]);
                const bool v616 = (0x119799812dea11p-92 <= v615);
                double v618;
                if (v616)
                {
                    const double v617 = static_cast<double>(input.m_controls.m_controls.m_volume[v532]);
                    v618 = v617;
                }
                else
                {
                    v618 = 0x119799812dea11p-92;
                }

                const bool v619 = (v532 < 3);
                size_t v621;
                if (v619)
                {
                    const size_t v620 = (static_cast<size_t>(v532) + static_cast<size_t>(1));
                    v621 = v620;
                }
                else
                {
                    v621 = 0;
                }

                const double v622 = static_cast<double>(input.m_controls.m_controls.m_volume[v621]);
                const bool v623 = (0x119799812dea11p-92 <= v622);
                double v628;
                if (v623)
                {
                    const bool v624 = (v532 < 3);
                    size_t v626;
                    if (v624)
                    {
                        const size_t v625 = (static_cast<size_t>(v532) + static_cast<size_t>(1));
                        v626 = v625;
                    }
                    else
                    {
                        v626 = 0;
                    }

                    const double v627 = static_cast<double>(input.m_controls.m_controls.m_volume[v626]);
                    v628 = v627;
                }
                else
                {
                    v628 = 0x119799812dea11p-92;
                }

                const bool v629 = (v618 == v628);
                const bool v630 = (v629 == true);
                float v639;
                if (v630)
                {
                    const float v631 = static_cast<float>(v618);
                    v639 = v631;
                }
                else
                {
                    const double v632 = static_cast<double>(v531);
                    const double v633 = (v628 / v618);
                    const double v634 = std::log(v633);
                    const double v635 = (v632 * v634);
                    const double v636 = std::exp(v635);
                    const double v637 = (v618 * v636);
                    const float v638 = static_cast<float>(v637);
                    v639 = v638;
                }

                const float v640 = (v614 * v639);
                const float v641 = (v471 * v640);
                const double v642 = static_cast<double>(input.m_controls.m_controls.m_azimuthFactor[v532]);
                const bool v643 = (0x119799812dea11p-92 <= v642);
                double v645;
                if (v643)
                {
                    const double v644 = static_cast<double>(input.m_controls.m_controls.m_azimuthFactor[v532]);
                    v645 = v644;
                }
                else
                {
                    v645 = 0x119799812dea11p-92;
                }

                const bool v646 = (v532 < 3);
                size_t v648;
                if (v646)
                {
                    const size_t v647 = (static_cast<size_t>(v532) + static_cast<size_t>(1));
                    v648 = v647;
                }
                else
                {
                    v648 = 0;
                }

                const double v649 = static_cast<double>(input.m_controls.m_controls.m_azimuthFactor[v648]);
                const bool v650 = (0x119799812dea11p-92 <= v649);
                double v655;
                if (v650)
                {
                    const bool v651 = (v532 < 3);
                    size_t v653;
                    if (v651)
                    {
                        const size_t v652 = (static_cast<size_t>(v532) + static_cast<size_t>(1));
                        v653 = v652;
                    }
                    else
                    {
                        v653 = 0;
                    }

                    const double v654 = static_cast<double>(input.m_controls.m_controls.m_azimuthFactor[v653]);
                    v655 = v654;
                }
                else
                {
                    v655 = 0x119799812dea11p-92;
                }

                const bool v656 = (v645 == v655);
                const bool v657 = (v656 == true);
                float v666;
                if (v657)
                {
                    const float v658 = static_cast<float>(v645);
                    v666 = v658;
                }
                else
                {
                    const double v659 = static_cast<double>(v531);
                    const double v660 = (v655 / v645);
                    const double v661 = std::log(v660);
                    const double v662 = (v659 * v661);
                    const double v663 = std::exp(v662);
                    const double v664 = (v645 * v663);
                    const float v665 = static_cast<float>(v664);
                    v666 = v665;
                }

                const double v667 = static_cast<double>(v666);
                const double v668 = static_cast<double>(input.m_binLogs.m_value.m_values[v470]);
                const double v669 = (v667 * v668);
                const double v670 = (v669 + input.m_controls.m_controls.m_azimuthOffset);
                const double v671 = std::floor(v670);
                const double v672 = (v670 - v671);
                const float v673 = static_cast<float>(v672);
                const double v674 = static_cast<double>(input.m_controls.m_controls.m_bassCutoff[v532]);
                const bool v675 = (0x119799812dea11p-92 <= v674);
                double v677;
                if (v675)
                {
                    const double v676 = static_cast<double>(input.m_controls.m_controls.m_bassCutoff[v532]);
                    v677 = v676;
                }
                else
                {
                    v677 = 0x119799812dea11p-92;
                }

                const bool v678 = (v532 < 3);
                size_t v680;
                if (v678)
                {
                    const size_t v679 = (static_cast<size_t>(v532) + static_cast<size_t>(1));
                    v680 = v679;
                }
                else
                {
                    v680 = 0;
                }

                const double v681 = static_cast<double>(input.m_controls.m_controls.m_bassCutoff[v680]);
                const bool v682 = (0x119799812dea11p-92 <= v681);
                double v687;
                if (v682)
                {
                    const bool v683 = (v532 < 3);
                    size_t v685;
                    if (v683)
                    {
                        const size_t v684 = (static_cast<size_t>(v532) + static_cast<size_t>(1));
                        v685 = v684;
                    }
                    else
                    {
                        v685 = 0;
                    }

                    const double v686 = static_cast<double>(input.m_controls.m_controls.m_bassCutoff[v685]);
                    v687 = v686;
                }
                else
                {
                    v687 = 0x119799812dea11p-92;
                }

                const bool v688 = (v677 == v687);
                const bool v689 = (v688 == true);
                float v698;
                if (v689)
                {
                    const float v690 = static_cast<float>(v677);
                    v698 = v690;
                }
                else
                {
                    const double v691 = static_cast<double>(v531);
                    const double v692 = (v687 / v677);
                    const double v693 = std::log(v692);
                    const double v694 = (v691 * v693);
                    const double v695 = std::exp(v694);
                    const double v696 = (v677 * v695);
                    const float v697 = static_cast<float>(v696);
                    v698 = v697;
                }

                const bool v699 = (v474 < v698);
                float v708;
                if (v699)
                {
                    v708 = 0.0f;
                }
                else
                {
                    const float v700 = (v698 * 0x800000p-20f);
                    const bool v701 = (v700 < v474);
                    float v707;
                    if (v701)
                    {
                        v707 = 1.0f;
                    }
                    else
                    {
                        const float v702 = (v474 / v698);
                        const double v703 = static_cast<double>(v702);
                        const double v704 = std::log2(v703);
                        const float v705 = static_cast<float>(v704);
                        const float v706 = (v705 / 0xc00000p-22f);
                        v707 = v706;
                    }

                    v708 = v707;
                }

                const float v709 = (0x800000p-22f * v708);
                const float v710 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v673))[0];
                const float v711 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v673))[0];
                const float v712 = (v709 * v710);
                const float v713 = (v709 * v711);
                const float v714 = (v712 * v712);
                const float v715 = (v714 + 0xd80000p-19f);
                const float v716 = (v712 * v715);
                const float v717 = (v712 * 0x900000p-20f);
                const float v718 = std::fma(v717, v712, 0xd80000p-19f);
                const float v719 = (v716 / v718);
                const float v720 = (-1.0f);
                const bool v721 = (v720 < v719);
                float v723;
                if (v721)
                {
                    v723 = v719;
                }
                else
                {
                    const float v722 = (-1.0f);
                    v723 = v722;
                }

                const bool v724 = (v723 < 1.0f);
                float v729;
                if (v724)
                {
                    const float v725 = (-1.0f);
                    const bool v726 = (v725 < v719);
                    float v728;
                    if (v726)
                    {
                        v728 = v719;
                    }
                    else
                    {
                        const float v727 = (-1.0f);
                        v728 = v727;
                    }

                    v729 = v728;
                }
                else
                {
                    v729 = 1.0f;
                }

                const float v730 = (0x800000p-24f * v729);
                const float v731 = (0x800000p-24f + v730);
                const float v732 = (v713 * v713);
                const float v733 = (v732 + 0xd80000p-19f);
                const float v734 = (v713 * v733);
                const float v735 = (v713 * 0x900000p-20f);
                const float v736 = std::fma(v735, v713, 0xd80000p-19f);
                const float v737 = (v734 / v736);
                const float v738 = (-1.0f);
                const bool v739 = (v738 < v737);
                float v741;
                if (v739)
                {
                    v741 = v737;
                }
                else
                {
                    const float v740 = (-1.0f);
                    v741 = v740;
                }

                const bool v742 = (v741 < 1.0f);
                float v747;
                if (v742)
                {
                    const float v743 = (-1.0f);
                    const bool v744 = (v743 < v737);
                    float v746;
                    if (v744)
                    {
                        v746 = v737;
                    }
                    else
                    {
                        const float v745 = (-1.0f);
                        v746 = v745;
                    }

                    v747 = v746;
                }
                else
                {
                    v747 = 1.0f;
                }

                const float v748 = (0x800000p-24f * v747);
                const float v749 = (0x800000p-24f + v748);
                const float v750 = (1.0f - v731);
                const float v751 = (1.0f - v749);
                const float v752 = (v750 * v749);
                const float v753 = (v752 / 0x800000p-21f);
                const float v754 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v753))[0];
                const float v755 = (v731 * v749);
                const float v756 = (v755 / 0x800000p-21f);
                const float v757 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v756))[0];
                const float v758 = (v731 * v751);
                const float v759 = (v758 / 0x800000p-21f);
                const float v760 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v759))[0];
                const float v761 = (v750 * v751);
                const float v762 = (v761 / 0x800000p-21f);
                const float v763 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v762))[0];
                static_assert(Size == 4);
                Vector v764{};
                for (std::size_t v765 = 0; v765 < 4; ++v765)
                {
                    const bool v766 = (v765 == 0);
                    bool v767;
                    if (v766)
                    {
                        v767 = true;
                    }
                    else
                    {
                        v767 = false;
                    }

                    const bool v768 = (v767 == true);
                    float v777;
                    if (v768)
                    {
                        v777 = v754;
                    }
                    else
                    {
                        const bool v769 = (v765 == 1);
                        bool v770;
                        if (v769)
                        {
                            v770 = true;
                        }
                        else
                        {
                            v770 = false;
                        }

                        const bool v771 = (v770 == true);
                        float v776;
                        if (v771)
                        {
                            v776 = v757;
                        }
                        else
                        {
                            const bool v772 = (v765 == 2);
                            bool v773;
                            if (v772)
                            {
                                v773 = true;
                            }
                            else
                            {
                                v773 = false;
                            }

                            const bool v774 = (v773 == true);
                            float v775;
                            if (v774)
                            {
                                v775 = v760;
                            }
                            else
                            {
                                v775 = v763;
                            }

                            v776 = v775;
                        }

                        v777 = v776;
                    }

                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v764[v765] = v777;
                }

                const std::uint64_t v778 = (state.m_residualSeed + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v779 = (v778 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v780 = (v778 ^ v779);
                const std::uint64_t v781 = (v780 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v782 = (v781 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v783 = (v781 ^ v782);
                const std::uint64_t v784 = (v783 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v785 = (v784 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v786 = (v784 ^ v785);
                const std::uint64_t v787 = (v786 >> (static_cast<std::uint64_t>(40ULL) & 63ULL));
                const double v788 = static_cast<double>(v787);
                const float v789 = static_cast<float>(v788);
                const float v790 = (1.0f / 0x800000p1f);
                const float v791 = (v789 * v790);
                state.m_residualSeed = v778;
                const float v792 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v791))[0];
                const float v793 = (v641 * v792);
                const float v794 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v791))[0];
                const float v795 = (v641 * v794);
                static_assert(Size == 4);
                Vector v796{};
                for (std::size_t v797 = 0; v797 < 4; ++v797)
                {
                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v796[v797] = v793;
                }

                static_assert(Size == 4);
                Vector v798{};
                for (std::size_t v799 = 0; v799 < 4; ++v799)
                {
                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v798[v799] = v795;
                }

                const Vector v800 = (v796 * v764);
                const Vector v801 = (v798 * v764);
                const Vector v802 = state.m_transform.m_synthesis.m_components[v470].m_real;
                const Vector v803 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) * v800);
                const Vector v804 = (v802 + v803);
                state.m_transform.m_synthesis.m_components[v470].m_real = v804;
                const Vector v805 = state.m_transform.m_synthesis.m_components[v470].m_imag;
                const Vector v806 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) * v801);
                const Vector v807 = (v805 + v806);
                state.m_transform.m_synthesis.m_components[v470].m_imag = v807;
                const Vector v809 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-25f : -0x10000000000000p-54)) * v800);
                const Vector v811 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-25f : -0x10000000000000p-54)) * v801);
                const bool v812 = (1 < v470);
                if (v812)
                {
                    const size_t v813 = (static_cast<size_t>(v470) - static_cast<size_t>(1));
                    const Vector v814 = state.m_transform.m_synthesis.m_components[v813].m_real;
                    const Vector v815 = (v814 + v809);
                    const size_t v816 = (static_cast<size_t>(v470) - static_cast<size_t>(1));
                    state.m_transform.m_synthesis.m_components[v816].m_real = v815;
                    const size_t v817 = (static_cast<size_t>(v470) - static_cast<size_t>(1));
                    const Vector v818 = state.m_transform.m_synthesis.m_components[v817].m_imag;
                    const Vector v819 = (v818 + v811);
                    const size_t v820 = (static_cast<size_t>(v470) - static_cast<size_t>(1));
                    state.m_transform.m_synthesis.m_components[v820].m_imag = v819;
                    const bool v821 = (v470 < 2047);
                    if (v821)
                    {
                        const size_t v822 = (static_cast<size_t>(v470) + static_cast<size_t>(1));
                        const Vector v823 = state.m_transform.m_synthesis.m_components[v822].m_real;
                        const Vector v824 = (v823 + v809);
                        const size_t v825 = (static_cast<size_t>(v470) + static_cast<size_t>(1));
                        state.m_transform.m_synthesis.m_components[v825].m_real = v824;
                        const size_t v826 = (static_cast<size_t>(v470) + static_cast<size_t>(1));
                        const Vector v827 = state.m_transform.m_synthesis.m_components[v826].m_imag;
                        const Vector v828 = (v827 + v811);
                        const size_t v829 = (static_cast<size_t>(v470) + static_cast<size_t>(1));
                        state.m_transform.m_synthesis.m_components[v829].m_imag = v828;
                    }
                    else
                    {
                    }

                }
                else
                {
                    const bool v830 = (v470 < 2047);
                    if (v830)
                    {
                        const size_t v831 = (static_cast<size_t>(v470) + static_cast<size_t>(1));
                        const Vector v832 = state.m_transform.m_synthesis.m_components[v831].m_real;
                        const Vector v833 = (v832 + v809);
                        const size_t v834 = (static_cast<size_t>(v470) + static_cast<size_t>(1));
                        state.m_transform.m_synthesis.m_components[v834].m_real = v833;
                        const size_t v835 = (static_cast<size_t>(v470) + static_cast<size_t>(1));
                        const Vector v836 = state.m_transform.m_synthesis.m_components[v835].m_imag;
                        const Vector v837 = (v836 + v811);
                        const size_t v838 = (static_cast<size_t>(v470) + static_cast<size_t>(1));
                        state.m_transform.m_synthesis.m_components[v838].m_imag = v837;
                    }
                    else
                    {
                    }

                }

                const bool v839 = (0xa7c5acp-40f <= v471);
                float v840;
                if (v839)
                {
                    v840 = 0xa7c5acp-40f;
                }
                else
                {
                    v840 = v471;
                }

                const bool v841 = (v532 < 3);
                size_t v843;
                if (v841)
                {
                    const size_t v842 = (static_cast<size_t>(v532) + static_cast<size_t>(1));
                    v843 = v842;
                }
                else
                {
                    v843 = 0;
                }

                const float v844 = (input.m_controls.m_controls.m_feedback[v843] - input.m_controls.m_controls.m_feedback[v532]);
                const float v845 = (v844 * v531);
                const float v846 = (input.m_controls.m_controls.m_feedback[v532] + v845);
                const bool v847 = (v840 <= v641);
                float v848;
                if (v847)
                {
                    v848 = v641;
                }
                else
                {
                    v848 = v840;
                }

                const float v849 = (v848 / v471);
                const double v850 = static_cast<double>(v849);
                const double v851 = std::log2(v850);
                const float v852 = static_cast<float>(v851);
                const float v853 = (v846 * v852);
                const float v854 = MultiChannelNumber<float, 1>::Splat(v853).Exp2()[0];
                const float v855 = (v471 * v854);
                state.m_model.m_residual[v470] = v855;
            }
            else
            {
            }

        }

    }

};
