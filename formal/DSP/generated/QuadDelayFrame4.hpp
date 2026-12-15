#pragma once

// Generated from DSP.Resynthesis.FrameRuntime.renderOwned4. Do not edit.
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

#include "FourierStorage.hpp"
#include "PriorityQueue.hpp"
struct QuadDelayFrame4
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        std::array<std::tuple<std::tuple<std::int64_t, std::int64_t>, float, float, float, float>, 4> m_controls;
        std::array<bool, 4> m_present;
    };

    template<typename State>
    [[gnu::noinline]] static bool Process(State& state, [[maybe_unused]] const Input& input)
    {
        PriorityQueueStorage<float, std::uint16_t, 4096> v0{};
        [[maybe_unused]] bool loop_v1;
        loop_v1 = false;
        for (std::size_t v2 = 0; v2 < 4; ++v2)
        {
            const bool v3 = (input.m_present[v2] == true);
            bool v24;
            if (v3)
            {
                v24 = true;
            }
            else
            {
                struct loop_v4_Type
                {
                };

                [[maybe_unused]] loop_v4_Type loop_v4;
                for (std::size_t v5 = 0; v5 < 2048; ++v5)
                {
                    const float v6 = 0.0f;
                    const float v7 = 0.0f;
                    const float v8 = 0.0f;
                    const double v9 = 0.0;
                    const float v10 = 0.0f;
                    state.m_analysisMagnitude[v5][v2] = v10;
                    state.m_previousMagnitude[v5][v2] = v6;
                    state.m_analysisPhase[v5][v2] = v7;
                    state.m_previousPhase[v5][v2] = v8;
                    state.m_omega[v5][v2] = v9;
                }

                struct loop_v11_Type
                {
                };

                [[maybe_unused]] loop_v11_Type loop_v11;
                for (std::size_t v12 = 0; v12 < 3; ++v12)
                {
                    struct loop_v13_Type
                    {
                    };

                    [[maybe_unused]] loop_v13_Type loop_v13;
                    for (std::size_t v14 = 0; v14 < 2048; ++v14)
                    {
                        const double v15 = 0.0;
                        state.m_oscillatorPhase[v12][v14][v2] = v15;
                    }

                }

                struct loop_v16_Type
                {
                };

                [[maybe_unused]] loop_v16_Type loop_v16;
                for (std::size_t v17 = 0; v17 < 2048; ++v17)
                {
                    const std::uint8_t v18 = static_cast<std::uint8_t>(0u);
                    std::get<0>(state.m_graph[v2])[v17] = v18;
                }

                const size_t v19 = 0;
                std::get<3>(state.m_graph[v2]) = v19;
                struct loop_v20_Type
                {
                };

                [[maybe_unused]] loop_v20_Type loop_v20;
                for (std::size_t v21 = 0; v21 < 2048; ++v21)
                {
                    const float v22 = 0.0f;
                    state.m_synthesisMagnitude[v21][v2] = v22;
                }

                const float v23 = 0.0f;
                state.m_slew[v2] = v23;
                v24 = loop_v1;
            }

            loop_v1 = v24;
        }

        const bool v25 = (loop_v1 == true);
        if (v25)
        {
            struct loop_v26_Type
            {
            };

            [[maybe_unused]] loop_v26_Type loop_v26;
            for (std::size_t v27 = 0; v27 < 4; ++v27)
            {
                const float v28 = std::get<4>(input.m_controls[v27]);
                state.m_slew[v27] = v28;
            }

            state.m_transform.m_analysis.Transform(state.m_transform.m_previous, state.m_transform.m_workspace);
            struct loop_v29_Type
            {
            };

            [[maybe_unused]] loop_v29_Type loop_v29;
            for (std::size_t v30 = 0; v30 < 4; ++v30)
            {
                struct loop_v31_Type
                {
                };

                [[maybe_unused]] loop_v31_Type loop_v31;
                for (std::size_t v32 = 0; v32 < 2047; ++v32)
                {
                    const size_t v33 = (static_cast<size_t>(v32) + static_cast<size_t>(1));
                    [[maybe_unused]] const auto v34 = state.m_transform.m_analysis.m_components[v33].m_real[v30];
                    const size_t v35 = (static_cast<size_t>(v32) + static_cast<size_t>(1));
                    [[maybe_unused]] const auto v36 = state.m_transform.m_analysis.m_components[v35].m_imag[v30];
                    const float v37 = (v34 * v34);
                    const float v38 = (v36 * v36);
                    const float v39 = (v37 + v38);
                    const float v40 = std::sqrt(v39);
                    const float v41 = static_cast<float>(static_cast<double>(Math::ATan2(v36, v34)) / 0x1921FB54442D18p-50);
                    const size_t v42 = (static_cast<size_t>(v32) + static_cast<size_t>(1));
                    const size_t v43 = (static_cast<size_t>(v32) + static_cast<size_t>(1));
                    state.m_previousMagnitude[v42][v30] = v40;
                    state.m_previousPhase[v43][v30] = v41;
                }

            }

            state.m_transform.m_analysis.Transform(state.m_transform.m_current, state.m_transform.m_workspace);
            struct loop_v44_Type
            {
            };

            [[maybe_unused]] loop_v44_Type loop_v44;
            for (std::size_t v45 = 0; v45 < 4; ++v45)
            {
                const float v47 = state.m_slew[v45];
                const bool v48 = (0x800000p-24f <= v47);
                if (v48)
                {
                    struct loop_v49_Type
                    {
                    };

                    [[maybe_unused]] loop_v49_Type loop_v49;
                    for (std::size_t v50 = 0; v50 < 2047; ++v50)
                    {
                        const size_t v51 = (static_cast<size_t>(v50) + static_cast<size_t>(1));
                        [[maybe_unused]] const auto v52 = state.m_transform.m_analysis.m_components[v51].m_real[v45];
                        const size_t v53 = (static_cast<size_t>(v50) + static_cast<size_t>(1));
                        [[maybe_unused]] const auto v54 = state.m_transform.m_analysis.m_components[v53].m_imag[v45];
                        const float v55 = (v52 * v52);
                        const float v56 = (v54 * v54);
                        const float v57 = (v55 + v56);
                        const float v58 = std::sqrt(v57);
                        const float v59 = static_cast<float>(static_cast<double>(Math::ATan2(v54, v52)) / 0x1921FB54442D18p-50);
                        const size_t v61 = (static_cast<size_t>(v50) + static_cast<size_t>(1));
                        const float v63 = state.m_previousPhase[v61][v45];
                        const size_t v64 = (static_cast<size_t>(v50) + static_cast<size_t>(1));
                        const size_t v65 = (static_cast<size_t>(v50) + static_cast<size_t>(1));
                        const size_t v66 = (static_cast<size_t>(v50) + static_cast<size_t>(1));
                        const float v67 = static_cast<float>(v66);
                        const float v68 = (v67 / 0x800000p-11f);
                        const double v69 = static_cast<double>(v68);
                        const double v70 = static_cast<double>(v59);
                        const double v71 = static_cast<double>(v63);
                        const double v72 = (v70 - v71);
                        const double v73 = (v69 * 0x10000000000000p-42);
                        const double v74 = (v72 - v73);
                        const double v75 = std::floor(v74);
                        const double v76 = (v74 - v75);
                        const bool v77 = (0x10000000000000p-53 < v76);
                        double v79;
                        if (v77)
                        {
                            const double v78 = (v76 - 1.0);
                            v79 = v78;
                        }
                        else
                        {
                            v79 = v76;
                        }

                        const double v80 = (v79 / 0x10000000000000p-42);
                        const double v81 = (v80 + v69);
                        const size_t v82 = (static_cast<size_t>(v50) + static_cast<size_t>(1));
                        state.m_analysisMagnitude[v82][v45] = v58;
                        state.m_analysisPhase[v64][v45] = v59;
                        state.m_omega[v65][v45] = v81;
                        const size_t v84 = (static_cast<size_t>(v50) + static_cast<size_t>(1));
                        const float v86 = state.m_synthesisMagnitude[v84][v45];
                        const size_t v87 = (static_cast<size_t>(v50) + static_cast<size_t>(1));
                        const bool v88 = (v86 < v58);
                        float v92;
                        if (v88)
                        {
                            const float v89 = (v58 - v86);
                            const float v90 = (v89 * 1.0f);
                            const float v91 = (v86 + v90);
                            v92 = v91;
                        }
                        else
                        {
                            v92 = v58;
                        }

                        state.m_synthesisMagnitude[v87][v45] = v92;
                    }

                }
                else
                {
                    const bool v93 = (v47 < 0xff7ceep-25f);
                    float v94;
                    if (v93)
                    {
                        v94 = v47;
                    }
                    else
                    {
                        v94 = 0xff7ceep-25f;
                    }

                    const float v95 = (v94 * 0xc90fdbp-21f);
                    const bool v96 = (v95 <= 0xcccccdp-28f);
                    float v138;
                    if (v96)
                    {
                        const float v97 = (-1.0f);
                        const float v98 = (v97 / 0xc00000p-19f);
                        const float v99 = (v98 * v95);
                        const float v100 = (1.0f / 0xc00000p-21f);
                        const float v101 = (v99 + v100);
                        const float v102 = (v101 * v95);
                        const float v103 = (v102 - 0x800000p-24f);
                        const float v104 = (v103 * v95);
                        const float v105 = (v104 + 1.0f);
                        const float v106 = (v95 * v105);
                        v138 = v106;
                    }
                    else
                    {
                        const float v107 = (v95 * 0x800000p-26f);
                        const float v108 = (-1.0f);
                        const float v109 = (v108 / 0xb40000p-14f);
                        const float v110 = (v109 * v107);
                        const float v111 = (1.0f / 0xf00000p-17f);
                        const float v112 = (v110 + v111);
                        const float v113 = (v112 * v107);
                        const float v114 = (1.0f / 0xc00000p-19f);
                        const float v115 = (v113 - v114);
                        const float v116 = (v115 * v107);
                        const float v117 = (1.0f / 0xc00000p-21f);
                        const float v118 = (v116 + v117);
                        const float v119 = (v118 * v107);
                        const float v120 = (v119 - 0x800000p-24f);
                        const float v121 = (v120 * v107);
                        const float v122 = (v121 + 1.0f);
                        const float v123 = (v107 * v122);
                        const float v124 = (0x800000p-22f - v123);
                        const float v125 = (v123 * v124);
                        const float v126 = (0x800000p-22f - v123);
                        const float v127 = (v123 * v126);
                        const float v128 = (0x800000p-22f - v127);
                        const float v129 = (v125 * v128);
                        const float v130 = (0x800000p-22f - v123);
                        const float v131 = (v123 * v130);
                        const float v132 = (0x800000p-22f - v123);
                        const float v133 = (v123 * v132);
                        const float v134 = (0x800000p-22f - v133);
                        const float v135 = (v131 * v134);
                        const float v136 = (0x800000p-22f - v135);
                        const float v137 = (v129 * v136);
                        v138 = v137;
                    }

                    struct loop_v139_Type
                    {
                    };

                    [[maybe_unused]] loop_v139_Type loop_v139;
                    for (std::size_t v140 = 0; v140 < 2047; ++v140)
                    {
                        const size_t v141 = (static_cast<size_t>(v140) + static_cast<size_t>(1));
                        [[maybe_unused]] const auto v142 = state.m_transform.m_analysis.m_components[v141].m_real[v45];
                        const size_t v143 = (static_cast<size_t>(v140) + static_cast<size_t>(1));
                        [[maybe_unused]] const auto v144 = state.m_transform.m_analysis.m_components[v143].m_imag[v45];
                        const float v145 = (v142 * v142);
                        const float v146 = (v144 * v144);
                        const float v147 = (v145 + v146);
                        const float v148 = std::sqrt(v147);
                        const float v149 = static_cast<float>(static_cast<double>(Math::ATan2(v144, v142)) / 0x1921FB54442D18p-50);
                        const size_t v151 = (static_cast<size_t>(v140) + static_cast<size_t>(1));
                        const float v153 = state.m_previousPhase[v151][v45];
                        const size_t v154 = (static_cast<size_t>(v140) + static_cast<size_t>(1));
                        const size_t v155 = (static_cast<size_t>(v140) + static_cast<size_t>(1));
                        const size_t v156 = (static_cast<size_t>(v140) + static_cast<size_t>(1));
                        const float v157 = static_cast<float>(v156);
                        const float v158 = (v157 / 0x800000p-11f);
                        const double v159 = static_cast<double>(v158);
                        const double v160 = static_cast<double>(v149);
                        const double v161 = static_cast<double>(v153);
                        const double v162 = (v160 - v161);
                        const double v163 = (v159 * 0x10000000000000p-42);
                        const double v164 = (v162 - v163);
                        const double v165 = std::floor(v164);
                        const double v166 = (v164 - v165);
                        const bool v167 = (0x10000000000000p-53 < v166);
                        double v169;
                        if (v167)
                        {
                            const double v168 = (v166 - 1.0);
                            v169 = v168;
                        }
                        else
                        {
                            v169 = v166;
                        }

                        const double v170 = (v169 / 0x10000000000000p-42);
                        const double v171 = (v170 + v159);
                        const size_t v172 = (static_cast<size_t>(v140) + static_cast<size_t>(1));
                        state.m_analysisMagnitude[v172][v45] = v148;
                        state.m_analysisPhase[v154][v45] = v149;
                        state.m_omega[v155][v45] = v171;
                        const size_t v174 = (static_cast<size_t>(v140) + static_cast<size_t>(1));
                        const float v176 = state.m_synthesisMagnitude[v174][v45];
                        const size_t v177 = (static_cast<size_t>(v140) + static_cast<size_t>(1));
                        const bool v178 = (v176 < v148);
                        float v182;
                        if (v178)
                        {
                            const float v179 = (v148 - v176);
                            const float v180 = (v179 * v138);
                            const float v181 = (v176 + v180);
                            v182 = v181;
                        }
                        else
                        {
                            v182 = v148;
                        }

                        state.m_synthesisMagnitude[v177][v45] = v182;
                    }

                }

            }

            struct loop_v183_Type
            {
            };

            [[maybe_unused]] loop_v183_Type loop_v183;
            for (std::size_t v184 = 0; v184 < 4; ++v184)
            {
                const size_t v185 = 0;
                std::get<3>(state.m_graph[v184]) = v185;
                [[maybe_unused]] float loop_v186;
                loop_v186 = 0.0f;
                for (std::size_t v187 = 0; v187 < 2047; ++v187)
                {
                    const size_t v189 = (static_cast<size_t>(v187) + static_cast<size_t>(1));
                    const float v191 = state.m_analysisMagnitude[v189][v184];
                    const size_t v193 = (static_cast<size_t>(v187) + static_cast<size_t>(1));
                    const float v195 = state.m_previousMagnitude[v193][v184];
                    const bool v196 = (loop_v186 <= v191);
                    float v197;
                    if (v196)
                    {
                        v197 = v191;
                    }
                    else
                    {
                        v197 = loop_v186;
                    }

                    const bool v198 = (v197 <= v195);
                    float v201;
                    if (v198)
                    {
                        v201 = v195;
                    }
                    else
                    {
                        const bool v199 = (loop_v186 <= v191);
                        float v200;
                        if (v199)
                        {
                            v200 = v191;
                        }
                        else
                        {
                            v200 = loop_v186;
                        }

                        v201 = v200;
                    }

                    loop_v186 = v201;
                }

                const double v202 = static_cast<double>(loop_v186);
                const double v203 = (v202 * 0x10763f01e8e5aep-64);
                const float v204 = static_cast<float>(v203);
                const double v205 = static_cast<double>(loop_v186);
                const double v206 = (v205 * 0x10624dd2f1a9fcp-62);
                const float v207 = static_cast<float>(v206);
                struct loop_v208_Type
                {
                };

                [[maybe_unused]] loop_v208_Type loop_v208;
                for (std::size_t v209 = 0; v209 < 2047; ++v209)
                {
                    const size_t v211 = (static_cast<size_t>(v209) + static_cast<size_t>(1));
                    const float v213 = state.m_analysisMagnitude[v211][v184];
                    const size_t v219 = (static_cast<size_t>(v209) + static_cast<size_t>(1));
                    const std::uint8_t v220 = std::get<0>(state.m_graph[v184])[v219];
                    const unsigned v221 = static_cast<unsigned>(v220);
                    const size_t v222 = (static_cast<size_t>(v209) + static_cast<size_t>(1));
                    const bool v223 = (v213 <= 0.0f);
                    unsigned v229;
                    if (v223)
                    {
                        v229 = 0u;
                    }
                    else
                    {
                        const bool v224 = (v213 < v204);
                        unsigned v228;
                        if (v224)
                        {
                            v228 = 0u;
                        }
                        else
                        {
                            unsigned v227;
                            if (v221 == 0u)
                            {
                                const bool v225 = (v207 < v213);
                                unsigned v226;
                                if (v225)
                                {
                                    v226 = 1u;
                                }
                                else
                                {
                                    v226 = 0u;
                                }

                                v227 = v226;
                            }
                            else
                            {
                                if (v221 == 1u)
                                {
                                }
                                else
                                {
                                }

                                v227 = 2u;
                            }

                            v228 = v227;
                        }

                        v229 = v228;
                    }

                    const std::uint8_t v230 = static_cast<std::uint8_t>(v229);
                    std::get<0>(state.m_graph[v184])[v222] = v230;
                    const bool v231 = (v213 <= 0.0f);
                    unsigned v237;
                    if (v231)
                    {
                        v237 = 0u;
                    }
                    else
                    {
                        const bool v232 = (v213 < v204);
                        unsigned v236;
                        if (v232)
                        {
                            v236 = 0u;
                        }
                        else
                        {
                            unsigned v235;
                            if (v221 == 0u)
                            {
                                const bool v233 = (v207 < v213);
                                unsigned v234;
                                if (v233)
                                {
                                    v234 = 1u;
                                }
                                else
                                {
                                    v234 = 0u;
                                }

                                v235 = v234;
                            }
                            else
                            {
                                if (v221 == 1u)
                                {
                                }
                                else
                                {
                                }

                                v235 = 2u;
                            }

                            v236 = v235;
                        }

                        v237 = v236;
                    }

                    if (v237 == 0u)
                    {
                        const std::uint64_t v238 = (state.m_rng[v184] + static_cast<std::uint64_t>(11400714819323198485ULL));
                        const std::uint64_t v239 = (v238 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                        const std::uint64_t v240 = (v238 ^ v239);
                        const std::uint64_t v241 = (v240 * static_cast<std::uint64_t>(13787848793156543929ULL));
                        const std::uint64_t v242 = (v241 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                        const std::uint64_t v243 = (v241 ^ v242);
                        const std::uint64_t v244 = (v243 * static_cast<std::uint64_t>(10723151780598845931ULL));
                        const std::uint64_t v245 = (v244 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                        const std::uint64_t v246 = (v244 ^ v245);
                        const std::uint64_t v247 = (v246 >> (static_cast<std::uint64_t>(40ULL) & 63ULL));
                        const double v248 = static_cast<double>(v247);
                        const float v249 = static_cast<float>(v248);
                        const float v250 = (1.0f / 0x800000p1f);
                        const float v251 = (v249 * v250);
                        const float v252 = (v251 - 0x800000p-24f);
                        state.m_rng[v184] = v238;
                        const size_t v257 = std::get<3>(state.m_graph[v184]);
                        const bool v258 = (v257 < 2047);
                        if (v258)
                        {
                            const size_t v259 = (static_cast<size_t>(v209) + static_cast<size_t>(1));
                            const std::int16_t v260 = static_cast<std::int16_t>(v259);
                            const size_t v261 = (static_cast<size_t>(v209) + static_cast<size_t>(1));
                            const std::int16_t v262 = static_cast<std::int16_t>(v261);
                            const double v263 = static_cast<double>(v252);
                            const size_t v264 = (static_cast<size_t>(v209) + static_cast<size_t>(1));
                            const std::uint16_t v265 = static_cast<std::uint16_t>(v257);
                            const size_t v266 = (static_cast<size_t>(v257) + static_cast<size_t>(1));
                            const bool v267 = true;
                            std::get<0>(std::get<1>(state.m_graph[v184])[v257]) = v260;
                            std::get<1>(std::get<1>(state.m_graph[v184])[v257]) = v262;
                            std::get<2>(std::get<1>(state.m_graph[v184])[v257]) = v263;
                            std::get<3>(std::get<1>(state.m_graph[v184])[v257]) = v267;
                            std::get<2>(state.m_graph[v184])[v264] = v265;
                            std::get<3>(state.m_graph[v184]) = v266;
                        }
                        else
                        {
                        }

                    }
                    else
                    {
                        if (v237 == 1u)
                        {
                            const size_t v269 = (static_cast<size_t>(v209) + static_cast<size_t>(1));
                            const float v271 = state.m_previousMagnitude[v269][v184];
                            const size_t v272 = (static_cast<size_t>(v209) + static_cast<size_t>(2047));
                            const size_t v273 = v0.m_size;
                            const bool v274 = (v273 < 4096);
                            if (v274)
                            {
                                v0.Push(v271, v272);
                            }
                            else
                            {
                            }

                        }
                        else
                        {
                            const size_t v276 = (static_cast<size_t>(v209) + static_cast<size_t>(1));
                            const float v278 = state.m_previousMagnitude[v276][v184];
                            const size_t v279 = (static_cast<size_t>(v209) + static_cast<size_t>(2047));
                            const size_t v280 = v0.m_size;
                            const bool v281 = (v280 < 4096);
                            if (v281)
                            {
                                v0.Push(v278, v279);
                            }
                            else
                            {
                            }

                        }

                    }

                }

                struct loop_v282_Type
                {
                };

                [[maybe_unused]] loop_v282_Type loop_v282;
                for (std::size_t v283 = 0; v283 < 4094; ++v283)
                {
                    [[maybe_unused]] const auto v284 = v0.TryPop();
                    bool v289;
                    size_t v290;
                    bool v291;
                    [[maybe_unused]] float v292;
                    if (v284.m_present)
                    {
                        const bool v285 = (2047 <= v284.m_value.m_payload);
                        size_t v287;
                        bool v288;
                        if (v285)
                        {
                            const size_t v286 = (static_cast<size_t>(v284.m_value.m_payload) - static_cast<size_t>(2047));
                            v287 = v286;
                            v288 = true;
                        }
                        else
                        {
                            v287 = v284.m_value.m_payload;
                            v288 = false;
                        }

                        v289 = true;
                        v290 = v287;
                        v291 = v288;
                        v292 = v284.m_value.m_priority;
                    }
                    else
                    {
                        v289 = false;
                        v290 = size_t{};
                        v291 = bool{};
                        v292 = float{};
                    }

                    bool v531;
                    if (v289)
                    {
                        const bool v293 = (v291 == true);
                        if (v293)
                        {
                            const size_t v298 = std::get<3>(state.m_graph[v184]);
                            const size_t v299 = (static_cast<size_t>(v290) + static_cast<size_t>(1));
                            const std::uint16_t v300 = std::get<2>(state.m_graph[v184])[v299];
                            const size_t v301 = static_cast<size_t>(v300);
                            const bool v302 = (v301 < v298);
                            bool v303;
                            if (v302)
                            {
                                v303 = true;
                            }
                            else
                            {
                                v303 = false;
                            }

                            bool v312;
                            if (v303)
                            {
                                const std::int16_t v304 = std::get<0>(std::get<1>(state.m_graph[v184])[v301]);
                                const size_t v308 = static_cast<size_t>(v304);
                                const size_t v309 = (static_cast<size_t>(v290) + static_cast<size_t>(1));
                                const bool v310 = (v308 == v309);
                                bool v311;
                                if (v310)
                                {
                                    v311 = true;
                                }
                                else
                                {
                                    v311 = false;
                                }

                                v312 = v311;
                            }
                            else
                            {
                                v312 = false;
                            }

                            const bool v313 = (v312 == true);
                            if (v313)
                            {
                            }
                            else
                            {
                                const size_t v315 = (static_cast<size_t>(v290) + static_cast<size_t>(1));
                                const double v317 = state.m_omega[v315][v184];
                                const size_t v322 = std::get<3>(state.m_graph[v184]);
                                const bool v323 = (v322 < 2047);
                                if (v323)
                                {
                                    const size_t v324 = (static_cast<size_t>(v290) + static_cast<size_t>(1));
                                    const std::int16_t v325 = static_cast<std::int16_t>(v324);
                                    const size_t v326 = (static_cast<size_t>(v290) + static_cast<size_t>(1));
                                    const std::int16_t v327 = static_cast<std::int16_t>(v326);
                                    const double v328 = (v317 * 0x10000000000000p-42);
                                    const size_t v329 = (static_cast<size_t>(v290) + static_cast<size_t>(1));
                                    const std::uint16_t v330 = static_cast<std::uint16_t>(v322);
                                    const size_t v331 = (static_cast<size_t>(v322) + static_cast<size_t>(1));
                                    const bool v332 = false;
                                    std::get<0>(std::get<1>(state.m_graph[v184])[v322]) = v325;
                                    std::get<1>(std::get<1>(state.m_graph[v184])[v322]) = v327;
                                    std::get<2>(std::get<1>(state.m_graph[v184])[v322]) = v328;
                                    std::get<3>(std::get<1>(state.m_graph[v184])[v322]) = v332;
                                    std::get<2>(state.m_graph[v184])[v329] = v330;
                                    std::get<3>(state.m_graph[v184]) = v331;
                                }
                                else
                                {
                                }

                                const size_t v334 = (static_cast<size_t>(v290) + static_cast<size_t>(1));
                                const float v336 = state.m_analysisMagnitude[v334][v184];
                                const size_t v337 = v0.m_size;
                                const bool v338 = (v337 < 4096);
                                if (v338)
                                {
                                    v0.Push(v336, v290);
                                }
                                else
                                {
                                }

                            }

                        }
                        else
                        {
                            const size_t v339 = (static_cast<size_t>(v290) + static_cast<size_t>(1));
                            const bool v340 = (v339 < 2047);
                            bool v341;
                            size_t v342;
                            if (v340)
                            {
                                v341 = true;
                                v342 = v339;
                            }
                            else
                            {
                                v341 = false;
                                v342 = size_t{};
                            }

                            if (v341)
                            {
                                const size_t v347 = std::get<3>(state.m_graph[v184]);
                                const size_t v348 = (static_cast<size_t>(v342) + static_cast<size_t>(1));
                                const std::uint16_t v349 = std::get<2>(state.m_graph[v184])[v348];
                                const size_t v350 = static_cast<size_t>(v349);
                                const bool v351 = (v350 < v347);
                                bool v352;
                                if (v351)
                                {
                                    v352 = true;
                                }
                                else
                                {
                                    v352 = false;
                                }

                                bool v361;
                                if (v352)
                                {
                                    const std::int16_t v353 = std::get<0>(std::get<1>(state.m_graph[v184])[v350]);
                                    const size_t v357 = static_cast<size_t>(v353);
                                    const size_t v358 = (static_cast<size_t>(v342) + static_cast<size_t>(1));
                                    const bool v359 = (v357 == v358);
                                    bool v360;
                                    if (v359)
                                    {
                                        v360 = true;
                                    }
                                    else
                                    {
                                        v360 = false;
                                    }

                                    v361 = v360;
                                }
                                else
                                {
                                    v361 = false;
                                }

                                const bool v362 = (v361 == true);
                                if (v362)
                                {
                                }
                                else
                                {
                                    const size_t v368 = (static_cast<size_t>(v290) + static_cast<size_t>(1));
                                    const std::uint16_t v369 = std::get<2>(state.m_graph[v184])[v368];
                                    const size_t v370 = static_cast<size_t>(v369);
                                    const std::int16_t v372 = std::get<1>(std::get<1>(state.m_graph[v184])[v370]);
                                    const size_t v375 = static_cast<size_t>(v372);
                                    const bool v376 = (0 < v375);
                                    size_t v386;
                                    if (v376)
                                    {
                                        const size_t v377 = (static_cast<size_t>(v290) + static_cast<size_t>(1));
                                        const std::uint16_t v378 = std::get<2>(state.m_graph[v184])[v377];
                                        const size_t v379 = static_cast<size_t>(v378);
                                        const std::int16_t v381 = std::get<1>(std::get<1>(state.m_graph[v184])[v379]);
                                        const size_t v384 = static_cast<size_t>(v381);
                                        const size_t v385 = (static_cast<size_t>(v384) - static_cast<size_t>(1));
                                        v386 = v385;
                                    }
                                    else
                                    {
                                        v386 = 0;
                                    }

                                    const size_t v387 = (static_cast<size_t>(v290) + static_cast<size_t>(1));
                                    const std::uint16_t v388 = std::get<2>(state.m_graph[v184])[v387];
                                    const size_t v389 = static_cast<size_t>(v388);
                                    const double v392 = std::get<2>(std::get<1>(state.m_graph[v184])[v389]);
                                    const size_t v402 = (static_cast<size_t>(v342) + static_cast<size_t>(1));
                                    const float v404 = state.m_analysisPhase[v402][v184];
                                    const size_t v406 = (static_cast<size_t>(v290) + static_cast<size_t>(1));
                                    const float v408 = state.m_analysisPhase[v406][v184];
                                    const float v409 = (v404 - v408);
                                    const double v410 = static_cast<double>(v409);
                                    const bool v411 = (v386 == v290);
                                    const bool v412 = (v411 == true);
                                    double v414;
                                    if (v412)
                                    {
                                        v414 = v410;
                                    }
                                    else
                                    {
                                        const double v413 = (v410 + v392);
                                        v414 = v413;
                                    }

                                    const size_t v419 = std::get<3>(state.m_graph[v184]);
                                    const bool v420 = (v419 < 2047);
                                    if (v420)
                                    {
                                        const size_t v421 = (static_cast<size_t>(v342) + static_cast<size_t>(1));
                                        const std::int16_t v422 = static_cast<std::int16_t>(v421);
                                        const size_t v423 = (static_cast<size_t>(v386) + static_cast<size_t>(1));
                                        const std::int16_t v424 = static_cast<std::int16_t>(v423);
                                        const size_t v425 = (static_cast<size_t>(v342) + static_cast<size_t>(1));
                                        const std::uint16_t v426 = static_cast<std::uint16_t>(v419);
                                        const size_t v427 = (static_cast<size_t>(v419) + static_cast<size_t>(1));
                                        const bool v428 = false;
                                        std::get<0>(std::get<1>(state.m_graph[v184])[v419]) = v422;
                                        std::get<1>(std::get<1>(state.m_graph[v184])[v419]) = v424;
                                        std::get<2>(std::get<1>(state.m_graph[v184])[v419]) = v414;
                                        std::get<3>(std::get<1>(state.m_graph[v184])[v419]) = v428;
                                        std::get<2>(state.m_graph[v184])[v425] = v426;
                                        std::get<3>(state.m_graph[v184]) = v427;
                                    }
                                    else
                                    {
                                    }

                                    const size_t v430 = (static_cast<size_t>(v342) + static_cast<size_t>(1));
                                    const float v432 = state.m_analysisMagnitude[v430][v184];
                                    const size_t v433 = v0.m_size;
                                    const bool v434 = (v433 < 4096);
                                    if (v434)
                                    {
                                        v0.Push(v432, v342);
                                    }
                                    else
                                    {
                                    }

                                }

                            }
                            else
                            {
                            }

                            const bool v435 = (0 < v290);
                            bool v437;
                            size_t v438;
                            if (v435)
                            {
                                const size_t v436 = (static_cast<size_t>(v290) - static_cast<size_t>(1));
                                v437 = true;
                                v438 = v436;
                            }
                            else
                            {
                                v437 = false;
                                v438 = size_t{};
                            }

                            if (v437)
                            {
                                const size_t v443 = std::get<3>(state.m_graph[v184]);
                                const size_t v444 = (static_cast<size_t>(v438) + static_cast<size_t>(1));
                                const std::uint16_t v445 = std::get<2>(state.m_graph[v184])[v444];
                                const size_t v446 = static_cast<size_t>(v445);
                                const bool v447 = (v446 < v443);
                                bool v448;
                                if (v447)
                                {
                                    v448 = true;
                                }
                                else
                                {
                                    v448 = false;
                                }

                                bool v457;
                                if (v448)
                                {
                                    const std::int16_t v449 = std::get<0>(std::get<1>(state.m_graph[v184])[v446]);
                                    const size_t v453 = static_cast<size_t>(v449);
                                    const size_t v454 = (static_cast<size_t>(v438) + static_cast<size_t>(1));
                                    const bool v455 = (v453 == v454);
                                    bool v456;
                                    if (v455)
                                    {
                                        v456 = true;
                                    }
                                    else
                                    {
                                        v456 = false;
                                    }

                                    v457 = v456;
                                }
                                else
                                {
                                    v457 = false;
                                }

                                const bool v458 = (v457 == true);
                                if (v458)
                                {
                                }
                                else
                                {
                                    const size_t v464 = (static_cast<size_t>(v290) + static_cast<size_t>(1));
                                    const std::uint16_t v465 = std::get<2>(state.m_graph[v184])[v464];
                                    const size_t v466 = static_cast<size_t>(v465);
                                    const std::int16_t v468 = std::get<1>(std::get<1>(state.m_graph[v184])[v466]);
                                    const size_t v471 = static_cast<size_t>(v468);
                                    const bool v472 = (0 < v471);
                                    size_t v482;
                                    if (v472)
                                    {
                                        const size_t v473 = (static_cast<size_t>(v290) + static_cast<size_t>(1));
                                        const std::uint16_t v474 = std::get<2>(state.m_graph[v184])[v473];
                                        const size_t v475 = static_cast<size_t>(v474);
                                        const std::int16_t v477 = std::get<1>(std::get<1>(state.m_graph[v184])[v475]);
                                        const size_t v480 = static_cast<size_t>(v477);
                                        const size_t v481 = (static_cast<size_t>(v480) - static_cast<size_t>(1));
                                        v482 = v481;
                                    }
                                    else
                                    {
                                        v482 = 0;
                                    }

                                    const size_t v483 = (static_cast<size_t>(v290) + static_cast<size_t>(1));
                                    const std::uint16_t v484 = std::get<2>(state.m_graph[v184])[v483];
                                    const size_t v485 = static_cast<size_t>(v484);
                                    const double v488 = std::get<2>(std::get<1>(state.m_graph[v184])[v485]);
                                    const size_t v498 = (static_cast<size_t>(v438) + static_cast<size_t>(1));
                                    const float v500 = state.m_analysisPhase[v498][v184];
                                    const size_t v502 = (static_cast<size_t>(v290) + static_cast<size_t>(1));
                                    const float v504 = state.m_analysisPhase[v502][v184];
                                    const float v505 = (v500 - v504);
                                    const double v506 = static_cast<double>(v505);
                                    const bool v507 = (v482 == v290);
                                    const bool v508 = (v507 == true);
                                    double v510;
                                    if (v508)
                                    {
                                        v510 = v506;
                                    }
                                    else
                                    {
                                        const double v509 = (v506 + v488);
                                        v510 = v509;
                                    }

                                    const size_t v515 = std::get<3>(state.m_graph[v184]);
                                    const bool v516 = (v515 < 2047);
                                    if (v516)
                                    {
                                        const size_t v517 = (static_cast<size_t>(v438) + static_cast<size_t>(1));
                                        const std::int16_t v518 = static_cast<std::int16_t>(v517);
                                        const size_t v519 = (static_cast<size_t>(v482) + static_cast<size_t>(1));
                                        const std::int16_t v520 = static_cast<std::int16_t>(v519);
                                        const size_t v521 = (static_cast<size_t>(v438) + static_cast<size_t>(1));
                                        const std::uint16_t v522 = static_cast<std::uint16_t>(v515);
                                        const size_t v523 = (static_cast<size_t>(v515) + static_cast<size_t>(1));
                                        const bool v524 = false;
                                        std::get<0>(std::get<1>(state.m_graph[v184])[v515]) = v518;
                                        std::get<1>(std::get<1>(state.m_graph[v184])[v515]) = v520;
                                        std::get<2>(std::get<1>(state.m_graph[v184])[v515]) = v510;
                                        std::get<3>(std::get<1>(state.m_graph[v184])[v515]) = v524;
                                        std::get<2>(state.m_graph[v184])[v521] = v522;
                                        std::get<3>(state.m_graph[v184]) = v523;
                                    }
                                    else
                                    {
                                    }

                                    const size_t v526 = (static_cast<size_t>(v438) + static_cast<size_t>(1));
                                    const float v528 = state.m_analysisMagnitude[v526][v184];
                                    const size_t v529 = v0.m_size;
                                    const bool v530 = (v529 < 4096);
                                    if (v530)
                                    {
                                        v0.Push(v528, v438);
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

                        v531 = false;
                    }
                    else
                    {
                        v531 = true;
                    }

                    if (v531)
                    {
                        break;
                    }
                }

            }

            struct loop_v532_Type
            {
            };

            [[maybe_unused]] loop_v532_Type loop_v532;
            for (std::size_t v533 = 0; v533 < 2048; ++v533)
            {
                state.m_transform.m_synthesis.m_components[v533] = {};
            }

            struct loop_v534_Type
            {
            };

            [[maybe_unused]] loop_v534_Type loop_v534;
            for (std::size_t v535 = 0; v535 < 4; ++v535)
            {
                struct loop_v536_Type
                {
                };

                [[maybe_unused]] loop_v536_Type loop_v536;
                for (std::size_t v537 = 0; v537 < 3; ++v537)
                {
                    const size_t v542 = std::get<3>(state.m_graph[v535]);
                    struct loop_v543_Type
                    {
                    };

                    [[maybe_unused]] loop_v543_Type loop_v543;
                    for (std::size_t v544 = 0; v544 < v542; ++v544)
                    {
                        const std::int16_t v550 = std::get<0>(std::get<1>(state.m_graph[v535])[v544]);
                        const std::int16_t v551 = std::get<1>(std::get<1>(state.m_graph[v535])[v544]);
                        const double v552 = std::get<2>(std::get<1>(state.m_graph[v535])[v544]);
                        const size_t v554 = static_cast<size_t>(v550);
                        const bool v555 = (0 < v554);
                        size_t v558;
                        if (v555)
                        {
                            const size_t v556 = static_cast<size_t>(v550);
                            const size_t v557 = (static_cast<size_t>(v556) - static_cast<size_t>(1));
                            v558 = v557;
                        }
                        else
                        {
                            v558 = 0;
                        }

                        const size_t v559 = static_cast<size_t>(v551);
                        const bool v560 = (0 < v559);
                        size_t v563;
                        if (v560)
                        {
                            const size_t v561 = static_cast<size_t>(v551);
                            const size_t v562 = (static_cast<size_t>(v561) - static_cast<size_t>(1));
                            v563 = v562;
                        }
                        else
                        {
                            v563 = 0;
                        }

                        const bool v564 = (v563 == v558);
                        const bool v565 = (v564 == true);
                        if (v565)
                        {
                            const size_t v568 = (static_cast<size_t>(v558) + static_cast<size_t>(1));
                            const double v570 = state.m_oscillatorPhase[v537][v568][v535];
                            const size_t v572 = (static_cast<size_t>(v558) + static_cast<size_t>(1));
                            const float v574 = state.m_analysisPhase[v572][v535];
                            const size_t v580 = (static_cast<size_t>(v558) + static_cast<size_t>(1));
                            const std::uint8_t v581 = std::get<0>(state.m_graph[v535])[v580];
                            const unsigned v582 = static_cast<unsigned>(v581);
                            bool v584;
                            if (v582 == 0u)
                            {
                                v584 = false;
                            }
                            else
                            {
                                bool v583;
                                if (v582 == 1u)
                                {
                                    v583 = true;
                                }
                                else
                                {
                                    v583 = false;
                                }

                                v584 = v583;
                            }

                            const size_t v585 = (static_cast<size_t>(v558) + static_cast<size_t>(1));
                            const bool v586 = (v584 == true);
                            double v596;
                            if (v586)
                            {
                                const double v587 = static_cast<double>(v574);
                                v596 = v587;
                            }
                            else
                            {
                                const bool v588 = (v537 == 0);
                                float v592;
                                if (v588)
                                {
                                    v592 = 1.0f;
                                }
                                else
                                {
                                    const bool v589 = (v537 == 1);
                                    float v591;
                                    if (v589)
                                    {
                                        v591 = std::get<3>(input.m_controls[v535]);
                                    }
                                    else
                                    {
                                        const float v590 = (1.0f / std::get<3>(input.m_controls[v535]));
                                        v591 = v590;
                                    }

                                    v592 = v591;
                                }

                                const double v593 = static_cast<double>(v592);
                                const double v594 = (v552 * v593);
                                const double v595 = (v570 + v594);
                                v596 = v595;
                            }

                            state.m_oscillatorPhase[v537][v585][v535] = v596;
                        }
                        else
                        {
                            const size_t v599 = (static_cast<size_t>(v563) + static_cast<size_t>(1));
                            const double v601 = state.m_oscillatorPhase[v537][v599][v535];
                            const size_t v603 = (static_cast<size_t>(v563) + static_cast<size_t>(1));
                            const double v605 = state.m_omega[v603][v535];
                            const size_t v606 = (static_cast<size_t>(v558) + static_cast<size_t>(1));
                            state.m_omega[v606][v535] = v605;
                            const size_t v607 = (static_cast<size_t>(v558) + static_cast<size_t>(1));
                            const double v608 = (v601 + v552);
                            state.m_oscillatorPhase[v537][v607][v535] = v608;
                        }

                    }

                }

                const float v609 = (std::get<1>(input.m_controls[v535]) * std::get<1>(input.m_controls[v535]));
                const float v610 = (v609 * std::get<1>(input.m_controls[v535]));
                const float v611 = (v610 * std::get<1>(input.m_controls[v535]));
                struct loop_v612_Type
                {
                };

                [[maybe_unused]] loop_v612_Type loop_v612;
                for (std::size_t v613 = 0; v613 < 3; ++v613)
                {
                    const bool v614 = (v613 == 0);
                    float v622;
                    if (v614)
                    {
                        const float v615 = (0x800000p-22f * std::get<2>(input.m_controls[v535]));
                        const float v616 = (v615 * std::get<2>(input.m_controls[v535]));
                        const float v617 = (v616 / 0xc00000p-22f);
                        const float v618 = (1.0f - v617);
                        const float v619 = std::sqrt(v618);
                        v622 = v619;
                    }
                    else
                    {
                        const float v620 = std::sqrt(0xc00000p-22f);
                        const float v621 = (std::get<2>(input.m_controls[v535]) / v620);
                        v622 = v621;
                    }

                    const float v623 = (1.0f - v611);
                    const bool v624 = (0.0f <= v623);
                    float v626;
                    if (v624)
                    {
                        const float v625 = (1.0f - v611);
                        v626 = v625;
                    }
                    else
                    {
                        v626 = 0.0f;
                    }

                    const float v627 = (v626 * v622);
                    const bool v628 = (0.0f <= v611);
                    float v629;
                    if (v628)
                    {
                        v629 = v611;
                    }
                    else
                    {
                        v629 = 0.0f;
                    }

                    const float v630 = (v629 * v622);
                    const bool v631 = (v627 == 0.0f);
                    const bool v632 = (v631 == true);
                    if (v632)
                    {
                        const bool v633 = (v630 == 0.0f);
                        const bool v634 = (v633 == true);
                        if (v634)
                        {
                        }
                        else
                        {
                            const bool v635 = (std::get<0>(std::get<0>(input.m_controls[v535])) == static_cast<std::int64_t>(1LL));
                            if (v635)
                            {
                                const bool v636 = (std::get<1>(std::get<0>(input.m_controls[v535])) == static_cast<std::int64_t>(1LL));
                                if (v636)
                                {
                                    struct loop_v637_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v637_Type loop_v637;
                                    for (std::size_t v638 = 0; v638 < 2047; ++v638)
                                    {
                                        const size_t v640 = (static_cast<size_t>(v638) + static_cast<size_t>(1));
                                        const float v642 = state.m_synthesisMagnitude[v640][v535];
                                        const size_t v645 = (static_cast<size_t>(v638) + static_cast<size_t>(1));
                                        const double v647 = state.m_oscillatorPhase[v613][v645][v535];
                                        const size_t v648 = (static_cast<size_t>(v638) + static_cast<size_t>(1));
                                        [[maybe_unused]] const auto v649 = state.m_transform.m_synthesis.m_components[v648].m_real[v535];
                                        const size_t v650 = (static_cast<size_t>(v638) + static_cast<size_t>(1));
                                        [[maybe_unused]] const auto v651 = state.m_transform.m_synthesis.m_components[v650].m_imag[v535];
                                        const double v652 = std::floor(v647);
                                        const double v653 = (v647 - v652);
                                        const float v654 = static_cast<float>(v653);
                                        const float v655 = (v630 * v642);
                                        const bool v656 = (0.0f <= v654);
                                        bool v657;
                                        if (v656)
                                        {
                                            v657 = true;
                                        }
                                        else
                                        {
                                            v657 = false;
                                        }

                                        const bool v658 = (v654 <= 1.0f);
                                        bool v659;
                                        if (v658)
                                        {
                                            v659 = true;
                                        }
                                        else
                                        {
                                            v659 = false;
                                        }

                                        bool v660;
                                        if (v657)
                                        {
                                            v660 = v659;
                                        }
                                        else
                                        {
                                            v660 = false;
                                        }

                                        const bool v661 = (v660 == true);
                                        float v667;
                                        float v668;
                                        if (v661)
                                        {
                                            const float v662 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v654))[0];
                                            const float v663 = (v655 * v662);
                                            const float v664 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v654))[0];
                                            const float v665 = (v655 * v664);
                                            v667 = v663;
                                            v668 = v665;
                                        }
                                        else
                                        {
                                            const float v666 = (v655 * 0.0f);
                                            v667 = v655;
                                            v668 = v666;
                                        }

                                        const size_t v669 = (static_cast<size_t>(v638) + static_cast<size_t>(1));
                                        const float v670 = (v649 + v667);
                                        state.m_transform.m_synthesis.m_components[v669].m_real[v535] = v670;
                                        const size_t v671 = (static_cast<size_t>(v638) + static_cast<size_t>(1));
                                        const float v672 = (v651 + v668);
                                        state.m_transform.m_synthesis.m_components[v671].m_imag[v535] = v672;
                                    }

                                }
                                else
                                {
                                    const double v673 = static_cast<double>(std::get<0>(std::get<0>(input.m_controls[v535])));
                                    const double v674 = static_cast<double>(std::get<1>(std::get<0>(input.m_controls[v535])));
                                    const double v675 = (v673 / v674);
                                    const size_t v680 = std::get<3>(state.m_graph[v535]);
                                    struct loop_v681_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v681_Type loop_v681;
                                    for (std::size_t v682 = 0; v682 < v680; ++v682)
                                    {
                                        const std::int16_t v688 = std::get<0>(std::get<1>(state.m_graph[v535])[v682]);
                                        const std::int16_t v689 = std::get<1>(std::get<1>(state.m_graph[v535])[v682]);
                                        const double v690 = std::get<2>(std::get<1>(state.m_graph[v535])[v682]);
                                        const bool v691 = std::get<3>(std::get<1>(state.m_graph[v535])[v682]);
                                        const size_t v692 = static_cast<size_t>(v688);
                                        const bool v693 = (0 < v692);
                                        size_t v696;
                                        if (v693)
                                        {
                                            const size_t v694 = static_cast<size_t>(v688);
                                            const size_t v695 = (static_cast<size_t>(v694) - static_cast<size_t>(1));
                                            v696 = v695;
                                        }
                                        else
                                        {
                                            v696 = 0;
                                        }

                                        const size_t v697 = static_cast<size_t>(v689);
                                        const bool v698 = (0 < v697);
                                        size_t v701;
                                        if (v698)
                                        {
                                            const size_t v699 = static_cast<size_t>(v689);
                                            const size_t v700 = (static_cast<size_t>(v699) - static_cast<size_t>(1));
                                            v701 = v700;
                                        }
                                        else
                                        {
                                            v701 = 0;
                                        }

                                        const bool v702 = (v691 == true);
                                        if (v702)
                                        {
                                        }
                                        else
                                        {
                                            const size_t v704 = (static_cast<size_t>(v701) + static_cast<size_t>(1));
                                            const double v706 = state.m_omega[v704][v535];
                                            const double v707 = (v706 * v675);
                                            const double v708 = (v707 * 0x10000000000000p-40);
                                            const double v709 = (-0x10000000000000p-40);
                                            const bool v710 = (v708 < v709);
                                            double v713;
                                            if (v710)
                                            {
                                                const double v711 = (-0x10000000000000p-40);
                                                v713 = v711;
                                            }
                                            else
                                            {
                                                const double v712 = (v707 * 0x10000000000000p-40);
                                                v713 = v712;
                                            }

                                            const bool v714 = (0x10000000000000p-40 < v713);
                                            double v721;
                                            if (v714)
                                            {
                                                v721 = 0x10000000000000p-40;
                                            }
                                            else
                                            {
                                                const double v715 = (v707 * 0x10000000000000p-40);
                                                const double v716 = (-0x10000000000000p-40);
                                                const bool v717 = (v715 < v716);
                                                double v720;
                                                if (v717)
                                                {
                                                    const double v718 = (-0x10000000000000p-40);
                                                    v720 = v718;
                                                }
                                                else
                                                {
                                                    const double v719 = (v707 * 0x10000000000000p-40);
                                                    v720 = v719;
                                                }

                                                v721 = v720;
                                            }

                                            const bool v722 = (v721 < 0.0);
                                            double v724;
                                            if (v722)
                                            {
                                                const double v723 = (-v721);
                                                v724 = v723;
                                            }
                                            else
                                            {
                                                v724 = v721;
                                            }

                                            const double v725 = std::floor(v724);
                                            const double v726 = (v724 - v725);
                                            const bool v727 = (0x10000000000000p-53 <= v726);
                                            double v729;
                                            if (v727)
                                            {
                                                const double v728 = (v725 + 1.0);
                                                v729 = v728;
                                            }
                                            else
                                            {
                                                v729 = v725;
                                            }

                                            const bool v730 = (v721 < 0.0);
                                            double v732;
                                            if (v730)
                                            {
                                                const double v731 = (-v729);
                                                v732 = v731;
                                            }
                                            else
                                            {
                                                v732 = v729;
                                            }

                                            const std::int64_t v733 = CodegenInteger::SaturatingFromFloat(v732);
                                            const bool v734 = (static_cast<std::int64_t>(1LL) <= v733);
                                            std::int64_t v735;
                                            if (v734)
                                            {
                                                v735 = v733;
                                            }
                                            else
                                            {
                                                v735 = static_cast<std::int64_t>(1LL);
                                            }

                                            const bool v736 = (v735 <= static_cast<std::int64_t>(4095LL));
                                            std::int64_t v739;
                                            if (v736)
                                            {
                                                const bool v737 = (static_cast<std::int64_t>(1LL) <= v733);
                                                std::int64_t v738;
                                                if (v737)
                                                {
                                                    v738 = v733;
                                                }
                                                else
                                                {
                                                    v738 = static_cast<std::int64_t>(1LL);
                                                }

                                                v739 = v738;
                                            }
                                            else
                                            {
                                                v739 = static_cast<std::int64_t>(4095LL);
                                            }

                                            const size_t v742 = (static_cast<size_t>(v701) + static_cast<size_t>(1));
                                            const double v744 = state.m_oscillatorPhase[v613][v742][v535];
                                            const double v745 = (v744 * v675);
                                            const bool v746 = (v701 == v696);
                                            const bool v747 = (v746 == true);
                                            std::int64_t v754;
                                            if (v747)
                                            {
                                                v754 = v739;
                                            }
                                            else
                                            {
                                                const size_t v748 = (static_cast<size_t>(v701) + static_cast<size_t>(1));
                                                const std::int64_t v749 = static_cast<std::int64_t>(v748);
                                                const size_t v750 = (static_cast<size_t>(v696) + static_cast<size_t>(1));
                                                const std::int64_t v751 = static_cast<std::int64_t>(v750);
                                                const std::int64_t v752 = (static_cast<std::int64_t>(v739) - static_cast<std::int64_t>(v749));
                                                const std::int64_t v753 = (static_cast<std::int64_t>(v752) + static_cast<std::int64_t>(v751));
                                                v754 = v753;
                                            }

                                            const bool v755 = (v701 == v696);
                                            const bool v756 = (v755 == true);
                                            double v758;
                                            if (v756)
                                            {
                                                v758 = v745;
                                            }
                                            else
                                            {
                                                const double v757 = (v745 + v690);
                                                v758 = v757;
                                            }

                                            const bool v759 = (static_cast<std::int64_t>(0LL) < v754);
                                            bool v760;
                                            if (v759)
                                            {
                                                v760 = true;
                                            }
                                            else
                                            {
                                                v760 = false;
                                            }

                                            bool v780;
                                            size_t v781;
                                            if (v760)
                                            {
                                                const bool v761 = (v754 < static_cast<std::int64_t>(2048LL));
                                                bool v762;
                                                if (v761)
                                                {
                                                    v762 = true;
                                                }
                                                else
                                                {
                                                    v762 = false;
                                                }

                                                bool v778;
                                                size_t v779;
                                                if (v762)
                                                {
                                                    const size_t v763 = static_cast<size_t>(v754);
                                                    const size_t v764 = (static_cast<size_t>(v763) - static_cast<size_t>(1));
                                                    const size_t v765 = (static_cast<size_t>(v764) + static_cast<size_t>(1));
                                                    const float v766 = static_cast<float>(v765);
                                                    const float v767 = (v766 / 0x800000p-11f);
                                                    const double v768 = static_cast<double>(v767);
                                                    const double v769 = (v707 - v768);
                                                    const double v770 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                    const bool v771 = (v770 < v769);
                                                    bool v776;
                                                    size_t v777;
                                                    if (v771)
                                                    {
                                                        v776 = false;
                                                        v777 = size_t{};
                                                    }
                                                    else
                                                    {
                                                        const double v772 = (-v769);
                                                        const bool v773 = (v770 < v772);
                                                        bool v774;
                                                        size_t v775;
                                                        if (v773)
                                                        {
                                                            v774 = false;
                                                            v775 = size_t{};
                                                        }
                                                        else
                                                        {
                                                            v774 = true;
                                                            v775 = v764;
                                                        }

                                                        v776 = v774;
                                                        v777 = v775;
                                                    }

                                                    v778 = v776;
                                                    v779 = v777;
                                                }
                                                else
                                                {
                                                    v778 = false;
                                                    v779 = size_t{};
                                                }

                                                v780 = v778;
                                                v781 = v779;
                                            }
                                            else
                                            {
                                                v780 = false;
                                                v781 = size_t{};
                                            }

                                            if (v780)
                                            {
                                                const size_t v783 = (static_cast<size_t>(v696) + static_cast<size_t>(1));
                                                const float v785 = state.m_synthesisMagnitude[v783][v535];
                                                const size_t v786 = (static_cast<size_t>(v781) + static_cast<size_t>(1));
                                                [[maybe_unused]] const auto v787 = state.m_transform.m_synthesis.m_components[v786].m_real[v535];
                                                const size_t v788 = (static_cast<size_t>(v781) + static_cast<size_t>(1));
                                                [[maybe_unused]] const auto v789 = state.m_transform.m_synthesis.m_components[v788].m_imag[v535];
                                                const double v790 = std::floor(v758);
                                                const double v791 = (v758 - v790);
                                                const float v792 = static_cast<float>(v791);
                                                const float v793 = (v630 * v785);
                                                const bool v794 = (0.0f <= v792);
                                                bool v795;
                                                if (v794)
                                                {
                                                    v795 = true;
                                                }
                                                else
                                                {
                                                    v795 = false;
                                                }

                                                const bool v796 = (v792 <= 1.0f);
                                                bool v797;
                                                if (v796)
                                                {
                                                    v797 = true;
                                                }
                                                else
                                                {
                                                    v797 = false;
                                                }

                                                bool v798;
                                                if (v795)
                                                {
                                                    v798 = v797;
                                                }
                                                else
                                                {
                                                    v798 = false;
                                                }

                                                const bool v799 = (v798 == true);
                                                float v805;
                                                float v806;
                                                if (v799)
                                                {
                                                    const float v800 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v792))[0];
                                                    const float v801 = (v793 * v800);
                                                    const float v802 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v792))[0];
                                                    const float v803 = (v793 * v802);
                                                    v805 = v801;
                                                    v806 = v803;
                                                }
                                                else
                                                {
                                                    const float v804 = (v793 * 0.0f);
                                                    v805 = v793;
                                                    v806 = v804;
                                                }

                                                const size_t v807 = (static_cast<size_t>(v781) + static_cast<size_t>(1));
                                                const float v808 = (v787 + v805);
                                                state.m_transform.m_synthesis.m_components[v807].m_real[v535] = v808;
                                                const size_t v809 = (static_cast<size_t>(v781) + static_cast<size_t>(1));
                                                const float v810 = (v789 + v806);
                                                state.m_transform.m_synthesis.m_components[v809].m_imag[v535] = v810;
                                            }
                                            else
                                            {
                                            }

                                        }

                                    }

                                }

                            }
                            else
                            {
                                const double v811 = static_cast<double>(std::get<0>(std::get<0>(input.m_controls[v535])));
                                const double v812 = static_cast<double>(std::get<1>(std::get<0>(input.m_controls[v535])));
                                const double v813 = (v811 / v812);
                                const size_t v818 = std::get<3>(state.m_graph[v535]);
                                struct loop_v819_Type
                                {
                                };

                                [[maybe_unused]] loop_v819_Type loop_v819;
                                for (std::size_t v820 = 0; v820 < v818; ++v820)
                                {
                                    const std::int16_t v826 = std::get<0>(std::get<1>(state.m_graph[v535])[v820]);
                                    const std::int16_t v827 = std::get<1>(std::get<1>(state.m_graph[v535])[v820]);
                                    const double v828 = std::get<2>(std::get<1>(state.m_graph[v535])[v820]);
                                    const bool v829 = std::get<3>(std::get<1>(state.m_graph[v535])[v820]);
                                    const size_t v830 = static_cast<size_t>(v826);
                                    const bool v831 = (0 < v830);
                                    size_t v834;
                                    if (v831)
                                    {
                                        const size_t v832 = static_cast<size_t>(v826);
                                        const size_t v833 = (static_cast<size_t>(v832) - static_cast<size_t>(1));
                                        v834 = v833;
                                    }
                                    else
                                    {
                                        v834 = 0;
                                    }

                                    const size_t v835 = static_cast<size_t>(v827);
                                    const bool v836 = (0 < v835);
                                    size_t v839;
                                    if (v836)
                                    {
                                        const size_t v837 = static_cast<size_t>(v827);
                                        const size_t v838 = (static_cast<size_t>(v837) - static_cast<size_t>(1));
                                        v839 = v838;
                                    }
                                    else
                                    {
                                        v839 = 0;
                                    }

                                    const bool v840 = (v829 == true);
                                    if (v840)
                                    {
                                    }
                                    else
                                    {
                                        const size_t v842 = (static_cast<size_t>(v839) + static_cast<size_t>(1));
                                        const double v844 = state.m_omega[v842][v535];
                                        const double v845 = (v844 * v813);
                                        const double v846 = (v845 * 0x10000000000000p-40);
                                        const double v847 = (-0x10000000000000p-40);
                                        const bool v848 = (v846 < v847);
                                        double v851;
                                        if (v848)
                                        {
                                            const double v849 = (-0x10000000000000p-40);
                                            v851 = v849;
                                        }
                                        else
                                        {
                                            const double v850 = (v845 * 0x10000000000000p-40);
                                            v851 = v850;
                                        }

                                        const bool v852 = (0x10000000000000p-40 < v851);
                                        double v859;
                                        if (v852)
                                        {
                                            v859 = 0x10000000000000p-40;
                                        }
                                        else
                                        {
                                            const double v853 = (v845 * 0x10000000000000p-40);
                                            const double v854 = (-0x10000000000000p-40);
                                            const bool v855 = (v853 < v854);
                                            double v858;
                                            if (v855)
                                            {
                                                const double v856 = (-0x10000000000000p-40);
                                                v858 = v856;
                                            }
                                            else
                                            {
                                                const double v857 = (v845 * 0x10000000000000p-40);
                                                v858 = v857;
                                            }

                                            v859 = v858;
                                        }

                                        const bool v860 = (v859 < 0.0);
                                        double v862;
                                        if (v860)
                                        {
                                            const double v861 = (-v859);
                                            v862 = v861;
                                        }
                                        else
                                        {
                                            v862 = v859;
                                        }

                                        const double v863 = std::floor(v862);
                                        const double v864 = (v862 - v863);
                                        const bool v865 = (0x10000000000000p-53 <= v864);
                                        double v867;
                                        if (v865)
                                        {
                                            const double v866 = (v863 + 1.0);
                                            v867 = v866;
                                        }
                                        else
                                        {
                                            v867 = v863;
                                        }

                                        const bool v868 = (v859 < 0.0);
                                        double v870;
                                        if (v868)
                                        {
                                            const double v869 = (-v867);
                                            v870 = v869;
                                        }
                                        else
                                        {
                                            v870 = v867;
                                        }

                                        const std::int64_t v871 = CodegenInteger::SaturatingFromFloat(v870);
                                        const bool v872 = (static_cast<std::int64_t>(1LL) <= v871);
                                        std::int64_t v873;
                                        if (v872)
                                        {
                                            v873 = v871;
                                        }
                                        else
                                        {
                                            v873 = static_cast<std::int64_t>(1LL);
                                        }

                                        const bool v874 = (v873 <= static_cast<std::int64_t>(4095LL));
                                        std::int64_t v877;
                                        if (v874)
                                        {
                                            const bool v875 = (static_cast<std::int64_t>(1LL) <= v871);
                                            std::int64_t v876;
                                            if (v875)
                                            {
                                                v876 = v871;
                                            }
                                            else
                                            {
                                                v876 = static_cast<std::int64_t>(1LL);
                                            }

                                            v877 = v876;
                                        }
                                        else
                                        {
                                            v877 = static_cast<std::int64_t>(4095LL);
                                        }

                                        const size_t v880 = (static_cast<size_t>(v839) + static_cast<size_t>(1));
                                        const double v882 = state.m_oscillatorPhase[v613][v880][v535];
                                        const double v883 = (v882 * v813);
                                        const bool v884 = (v839 == v834);
                                        const bool v885 = (v884 == true);
                                        std::int64_t v892;
                                        if (v885)
                                        {
                                            v892 = v877;
                                        }
                                        else
                                        {
                                            const size_t v886 = (static_cast<size_t>(v839) + static_cast<size_t>(1));
                                            const std::int64_t v887 = static_cast<std::int64_t>(v886);
                                            const size_t v888 = (static_cast<size_t>(v834) + static_cast<size_t>(1));
                                            const std::int64_t v889 = static_cast<std::int64_t>(v888);
                                            const std::int64_t v890 = (static_cast<std::int64_t>(v877) - static_cast<std::int64_t>(v887));
                                            const std::int64_t v891 = (static_cast<std::int64_t>(v890) + static_cast<std::int64_t>(v889));
                                            v892 = v891;
                                        }

                                        const bool v893 = (v839 == v834);
                                        const bool v894 = (v893 == true);
                                        double v896;
                                        if (v894)
                                        {
                                            v896 = v883;
                                        }
                                        else
                                        {
                                            const double v895 = (v883 + v828);
                                            v896 = v895;
                                        }

                                        const bool v897 = (static_cast<std::int64_t>(0LL) < v892);
                                        bool v898;
                                        if (v897)
                                        {
                                            v898 = true;
                                        }
                                        else
                                        {
                                            v898 = false;
                                        }

                                        bool v918;
                                        size_t v919;
                                        if (v898)
                                        {
                                            const bool v899 = (v892 < static_cast<std::int64_t>(2048LL));
                                            bool v900;
                                            if (v899)
                                            {
                                                v900 = true;
                                            }
                                            else
                                            {
                                                v900 = false;
                                            }

                                            bool v916;
                                            size_t v917;
                                            if (v900)
                                            {
                                                const size_t v901 = static_cast<size_t>(v892);
                                                const size_t v902 = (static_cast<size_t>(v901) - static_cast<size_t>(1));
                                                const size_t v903 = (static_cast<size_t>(v902) + static_cast<size_t>(1));
                                                const float v904 = static_cast<float>(v903);
                                                const float v905 = (v904 / 0x800000p-11f);
                                                const double v906 = static_cast<double>(v905);
                                                const double v907 = (v845 - v906);
                                                const double v908 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                const bool v909 = (v908 < v907);
                                                bool v914;
                                                size_t v915;
                                                if (v909)
                                                {
                                                    v914 = false;
                                                    v915 = size_t{};
                                                }
                                                else
                                                {
                                                    const double v910 = (-v907);
                                                    const bool v911 = (v908 < v910);
                                                    bool v912;
                                                    size_t v913;
                                                    if (v911)
                                                    {
                                                        v912 = false;
                                                        v913 = size_t{};
                                                    }
                                                    else
                                                    {
                                                        v912 = true;
                                                        v913 = v902;
                                                    }

                                                    v914 = v912;
                                                    v915 = v913;
                                                }

                                                v916 = v914;
                                                v917 = v915;
                                            }
                                            else
                                            {
                                                v916 = false;
                                                v917 = size_t{};
                                            }

                                            v918 = v916;
                                            v919 = v917;
                                        }
                                        else
                                        {
                                            v918 = false;
                                            v919 = size_t{};
                                        }

                                        if (v918)
                                        {
                                            const size_t v921 = (static_cast<size_t>(v834) + static_cast<size_t>(1));
                                            const float v923 = state.m_synthesisMagnitude[v921][v535];
                                            const size_t v924 = (static_cast<size_t>(v919) + static_cast<size_t>(1));
                                            [[maybe_unused]] const auto v925 = state.m_transform.m_synthesis.m_components[v924].m_real[v535];
                                            const size_t v926 = (static_cast<size_t>(v919) + static_cast<size_t>(1));
                                            [[maybe_unused]] const auto v927 = state.m_transform.m_synthesis.m_components[v926].m_imag[v535];
                                            const double v928 = std::floor(v896);
                                            const double v929 = (v896 - v928);
                                            const float v930 = static_cast<float>(v929);
                                            const float v931 = (v630 * v923);
                                            const bool v932 = (0.0f <= v930);
                                            bool v933;
                                            if (v932)
                                            {
                                                v933 = true;
                                            }
                                            else
                                            {
                                                v933 = false;
                                            }

                                            const bool v934 = (v930 <= 1.0f);
                                            bool v935;
                                            if (v934)
                                            {
                                                v935 = true;
                                            }
                                            else
                                            {
                                                v935 = false;
                                            }

                                            bool v936;
                                            if (v933)
                                            {
                                                v936 = v935;
                                            }
                                            else
                                            {
                                                v936 = false;
                                            }

                                            const bool v937 = (v936 == true);
                                            float v943;
                                            float v944;
                                            if (v937)
                                            {
                                                const float v938 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v930))[0];
                                                const float v939 = (v931 * v938);
                                                const float v940 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v930))[0];
                                                const float v941 = (v931 * v940);
                                                v943 = v939;
                                                v944 = v941;
                                            }
                                            else
                                            {
                                                const float v942 = (v931 * 0.0f);
                                                v943 = v931;
                                                v944 = v942;
                                            }

                                            const size_t v945 = (static_cast<size_t>(v919) + static_cast<size_t>(1));
                                            const float v946 = (v925 + v943);
                                            state.m_transform.m_synthesis.m_components[v945].m_real[v535] = v946;
                                            const size_t v947 = (static_cast<size_t>(v919) + static_cast<size_t>(1));
                                            const float v948 = (v927 + v944);
                                            state.m_transform.m_synthesis.m_components[v947].m_imag[v535] = v948;
                                        }
                                        else
                                        {
                                        }

                                    }

                                }

                            }

                        }

                    }
                    else
                    {
                        struct loop_v949_Type
                        {
                        };

                        [[maybe_unused]] loop_v949_Type loop_v949;
                        for (std::size_t v950 = 0; v950 < 2047; ++v950)
                        {
                            const size_t v952 = (static_cast<size_t>(v950) + static_cast<size_t>(1));
                            const float v954 = state.m_synthesisMagnitude[v952][v535];
                            const size_t v957 = (static_cast<size_t>(v950) + static_cast<size_t>(1));
                            const double v959 = state.m_oscillatorPhase[v613][v957][v535];
                            const size_t v960 = (static_cast<size_t>(v950) + static_cast<size_t>(1));
                            [[maybe_unused]] const auto v961 = state.m_transform.m_synthesis.m_components[v960].m_real[v535];
                            const size_t v962 = (static_cast<size_t>(v950) + static_cast<size_t>(1));
                            [[maybe_unused]] const auto v963 = state.m_transform.m_synthesis.m_components[v962].m_imag[v535];
                            const double v964 = std::floor(v959);
                            const double v965 = (v959 - v964);
                            const float v966 = static_cast<float>(v965);
                            const float v967 = (v627 * v954);
                            const bool v968 = (0.0f <= v966);
                            bool v969;
                            if (v968)
                            {
                                v969 = true;
                            }
                            else
                            {
                                v969 = false;
                            }

                            const bool v970 = (v966 <= 1.0f);
                            bool v971;
                            if (v970)
                            {
                                v971 = true;
                            }
                            else
                            {
                                v971 = false;
                            }

                            bool v972;
                            if (v969)
                            {
                                v972 = v971;
                            }
                            else
                            {
                                v972 = false;
                            }

                            const bool v973 = (v972 == true);
                            float v979;
                            float v980;
                            if (v973)
                            {
                                const float v974 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v966))[0];
                                const float v975 = (v967 * v974);
                                const float v976 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v966))[0];
                                const float v977 = (v967 * v976);
                                v979 = v975;
                                v980 = v977;
                            }
                            else
                            {
                                const float v978 = (v967 * 0.0f);
                                v979 = v967;
                                v980 = v978;
                            }

                            const size_t v981 = (static_cast<size_t>(v950) + static_cast<size_t>(1));
                            const float v982 = (v961 + v979);
                            state.m_transform.m_synthesis.m_components[v981].m_real[v535] = v982;
                            const size_t v983 = (static_cast<size_t>(v950) + static_cast<size_t>(1));
                            const float v984 = (v963 + v980);
                            state.m_transform.m_synthesis.m_components[v983].m_imag[v535] = v984;
                        }

                        const bool v985 = (v630 == 0.0f);
                        const bool v986 = (v985 == true);
                        if (v986)
                        {
                        }
                        else
                        {
                            const bool v987 = (std::get<0>(std::get<0>(input.m_controls[v535])) == static_cast<std::int64_t>(1LL));
                            if (v987)
                            {
                                const bool v988 = (std::get<1>(std::get<0>(input.m_controls[v535])) == static_cast<std::int64_t>(1LL));
                                if (v988)
                                {
                                    struct loop_v989_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v989_Type loop_v989;
                                    for (std::size_t v990 = 0; v990 < 2047; ++v990)
                                    {
                                        const size_t v992 = (static_cast<size_t>(v990) + static_cast<size_t>(1));
                                        const float v994 = state.m_synthesisMagnitude[v992][v535];
                                        const size_t v997 = (static_cast<size_t>(v990) + static_cast<size_t>(1));
                                        const double v999 = state.m_oscillatorPhase[v613][v997][v535];
                                        const size_t v1000 = (static_cast<size_t>(v990) + static_cast<size_t>(1));
                                        [[maybe_unused]] const auto v1001 = state.m_transform.m_synthesis.m_components[v1000].m_real[v535];
                                        const size_t v1002 = (static_cast<size_t>(v990) + static_cast<size_t>(1));
                                        [[maybe_unused]] const auto v1003 = state.m_transform.m_synthesis.m_components[v1002].m_imag[v535];
                                        const double v1004 = std::floor(v999);
                                        const double v1005 = (v999 - v1004);
                                        const float v1006 = static_cast<float>(v1005);
                                        const float v1007 = (v630 * v994);
                                        const bool v1008 = (0.0f <= v1006);
                                        bool v1009;
                                        if (v1008)
                                        {
                                            v1009 = true;
                                        }
                                        else
                                        {
                                            v1009 = false;
                                        }

                                        const bool v1010 = (v1006 <= 1.0f);
                                        bool v1011;
                                        if (v1010)
                                        {
                                            v1011 = true;
                                        }
                                        else
                                        {
                                            v1011 = false;
                                        }

                                        bool v1012;
                                        if (v1009)
                                        {
                                            v1012 = v1011;
                                        }
                                        else
                                        {
                                            v1012 = false;
                                        }

                                        const bool v1013 = (v1012 == true);
                                        float v1019;
                                        float v1020;
                                        if (v1013)
                                        {
                                            const float v1014 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v1006))[0];
                                            const float v1015 = (v1007 * v1014);
                                            const float v1016 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v1006))[0];
                                            const float v1017 = (v1007 * v1016);
                                            v1019 = v1015;
                                            v1020 = v1017;
                                        }
                                        else
                                        {
                                            const float v1018 = (v1007 * 0.0f);
                                            v1019 = v1007;
                                            v1020 = v1018;
                                        }

                                        const size_t v1021 = (static_cast<size_t>(v990) + static_cast<size_t>(1));
                                        const float v1022 = (v1001 + v1019);
                                        state.m_transform.m_synthesis.m_components[v1021].m_real[v535] = v1022;
                                        const size_t v1023 = (static_cast<size_t>(v990) + static_cast<size_t>(1));
                                        const float v1024 = (v1003 + v1020);
                                        state.m_transform.m_synthesis.m_components[v1023].m_imag[v535] = v1024;
                                    }

                                }
                                else
                                {
                                    const double v1025 = static_cast<double>(std::get<0>(std::get<0>(input.m_controls[v535])));
                                    const double v1026 = static_cast<double>(std::get<1>(std::get<0>(input.m_controls[v535])));
                                    const double v1027 = (v1025 / v1026);
                                    const size_t v1032 = std::get<3>(state.m_graph[v535]);
                                    struct loop_v1033_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v1033_Type loop_v1033;
                                    for (std::size_t v1034 = 0; v1034 < v1032; ++v1034)
                                    {
                                        const std::int16_t v1040 = std::get<0>(std::get<1>(state.m_graph[v535])[v1034]);
                                        const std::int16_t v1041 = std::get<1>(std::get<1>(state.m_graph[v535])[v1034]);
                                        const double v1042 = std::get<2>(std::get<1>(state.m_graph[v535])[v1034]);
                                        const bool v1043 = std::get<3>(std::get<1>(state.m_graph[v535])[v1034]);
                                        const size_t v1044 = static_cast<size_t>(v1040);
                                        const bool v1045 = (0 < v1044);
                                        size_t v1048;
                                        if (v1045)
                                        {
                                            const size_t v1046 = static_cast<size_t>(v1040);
                                            const size_t v1047 = (static_cast<size_t>(v1046) - static_cast<size_t>(1));
                                            v1048 = v1047;
                                        }
                                        else
                                        {
                                            v1048 = 0;
                                        }

                                        const size_t v1049 = static_cast<size_t>(v1041);
                                        const bool v1050 = (0 < v1049);
                                        size_t v1053;
                                        if (v1050)
                                        {
                                            const size_t v1051 = static_cast<size_t>(v1041);
                                            const size_t v1052 = (static_cast<size_t>(v1051) - static_cast<size_t>(1));
                                            v1053 = v1052;
                                        }
                                        else
                                        {
                                            v1053 = 0;
                                        }

                                        const bool v1054 = (v1043 == true);
                                        if (v1054)
                                        {
                                        }
                                        else
                                        {
                                            const size_t v1056 = (static_cast<size_t>(v1053) + static_cast<size_t>(1));
                                            const double v1058 = state.m_omega[v1056][v535];
                                            const double v1059 = (v1058 * v1027);
                                            const double v1060 = (v1059 * 0x10000000000000p-40);
                                            const double v1061 = (-0x10000000000000p-40);
                                            const bool v1062 = (v1060 < v1061);
                                            double v1065;
                                            if (v1062)
                                            {
                                                const double v1063 = (-0x10000000000000p-40);
                                                v1065 = v1063;
                                            }
                                            else
                                            {
                                                const double v1064 = (v1059 * 0x10000000000000p-40);
                                                v1065 = v1064;
                                            }

                                            const bool v1066 = (0x10000000000000p-40 < v1065);
                                            double v1073;
                                            if (v1066)
                                            {
                                                v1073 = 0x10000000000000p-40;
                                            }
                                            else
                                            {
                                                const double v1067 = (v1059 * 0x10000000000000p-40);
                                                const double v1068 = (-0x10000000000000p-40);
                                                const bool v1069 = (v1067 < v1068);
                                                double v1072;
                                                if (v1069)
                                                {
                                                    const double v1070 = (-0x10000000000000p-40);
                                                    v1072 = v1070;
                                                }
                                                else
                                                {
                                                    const double v1071 = (v1059 * 0x10000000000000p-40);
                                                    v1072 = v1071;
                                                }

                                                v1073 = v1072;
                                            }

                                            const bool v1074 = (v1073 < 0.0);
                                            double v1076;
                                            if (v1074)
                                            {
                                                const double v1075 = (-v1073);
                                                v1076 = v1075;
                                            }
                                            else
                                            {
                                                v1076 = v1073;
                                            }

                                            const double v1077 = std::floor(v1076);
                                            const double v1078 = (v1076 - v1077);
                                            const bool v1079 = (0x10000000000000p-53 <= v1078);
                                            double v1081;
                                            if (v1079)
                                            {
                                                const double v1080 = (v1077 + 1.0);
                                                v1081 = v1080;
                                            }
                                            else
                                            {
                                                v1081 = v1077;
                                            }

                                            const bool v1082 = (v1073 < 0.0);
                                            double v1084;
                                            if (v1082)
                                            {
                                                const double v1083 = (-v1081);
                                                v1084 = v1083;
                                            }
                                            else
                                            {
                                                v1084 = v1081;
                                            }

                                            const std::int64_t v1085 = CodegenInteger::SaturatingFromFloat(v1084);
                                            const bool v1086 = (static_cast<std::int64_t>(1LL) <= v1085);
                                            std::int64_t v1087;
                                            if (v1086)
                                            {
                                                v1087 = v1085;
                                            }
                                            else
                                            {
                                                v1087 = static_cast<std::int64_t>(1LL);
                                            }

                                            const bool v1088 = (v1087 <= static_cast<std::int64_t>(4095LL));
                                            std::int64_t v1091;
                                            if (v1088)
                                            {
                                                const bool v1089 = (static_cast<std::int64_t>(1LL) <= v1085);
                                                std::int64_t v1090;
                                                if (v1089)
                                                {
                                                    v1090 = v1085;
                                                }
                                                else
                                                {
                                                    v1090 = static_cast<std::int64_t>(1LL);
                                                }

                                                v1091 = v1090;
                                            }
                                            else
                                            {
                                                v1091 = static_cast<std::int64_t>(4095LL);
                                            }

                                            const size_t v1094 = (static_cast<size_t>(v1053) + static_cast<size_t>(1));
                                            const double v1096 = state.m_oscillatorPhase[v613][v1094][v535];
                                            const double v1097 = (v1096 * v1027);
                                            const bool v1098 = (v1053 == v1048);
                                            const bool v1099 = (v1098 == true);
                                            std::int64_t v1106;
                                            if (v1099)
                                            {
                                                v1106 = v1091;
                                            }
                                            else
                                            {
                                                const size_t v1100 = (static_cast<size_t>(v1053) + static_cast<size_t>(1));
                                                const std::int64_t v1101 = static_cast<std::int64_t>(v1100);
                                                const size_t v1102 = (static_cast<size_t>(v1048) + static_cast<size_t>(1));
                                                const std::int64_t v1103 = static_cast<std::int64_t>(v1102);
                                                const std::int64_t v1104 = (static_cast<std::int64_t>(v1091) - static_cast<std::int64_t>(v1101));
                                                const std::int64_t v1105 = (static_cast<std::int64_t>(v1104) + static_cast<std::int64_t>(v1103));
                                                v1106 = v1105;
                                            }

                                            const bool v1107 = (v1053 == v1048);
                                            const bool v1108 = (v1107 == true);
                                            double v1110;
                                            if (v1108)
                                            {
                                                v1110 = v1097;
                                            }
                                            else
                                            {
                                                const double v1109 = (v1097 + v1042);
                                                v1110 = v1109;
                                            }

                                            const bool v1111 = (static_cast<std::int64_t>(0LL) < v1106);
                                            bool v1112;
                                            if (v1111)
                                            {
                                                v1112 = true;
                                            }
                                            else
                                            {
                                                v1112 = false;
                                            }

                                            bool v1132;
                                            size_t v1133;
                                            if (v1112)
                                            {
                                                const bool v1113 = (v1106 < static_cast<std::int64_t>(2048LL));
                                                bool v1114;
                                                if (v1113)
                                                {
                                                    v1114 = true;
                                                }
                                                else
                                                {
                                                    v1114 = false;
                                                }

                                                bool v1130;
                                                size_t v1131;
                                                if (v1114)
                                                {
                                                    const size_t v1115 = static_cast<size_t>(v1106);
                                                    const size_t v1116 = (static_cast<size_t>(v1115) - static_cast<size_t>(1));
                                                    const size_t v1117 = (static_cast<size_t>(v1116) + static_cast<size_t>(1));
                                                    const float v1118 = static_cast<float>(v1117);
                                                    const float v1119 = (v1118 / 0x800000p-11f);
                                                    const double v1120 = static_cast<double>(v1119);
                                                    const double v1121 = (v1059 - v1120);
                                                    const double v1122 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                    const bool v1123 = (v1122 < v1121);
                                                    bool v1128;
                                                    size_t v1129;
                                                    if (v1123)
                                                    {
                                                        v1128 = false;
                                                        v1129 = size_t{};
                                                    }
                                                    else
                                                    {
                                                        const double v1124 = (-v1121);
                                                        const bool v1125 = (v1122 < v1124);
                                                        bool v1126;
                                                        size_t v1127;
                                                        if (v1125)
                                                        {
                                                            v1126 = false;
                                                            v1127 = size_t{};
                                                        }
                                                        else
                                                        {
                                                            v1126 = true;
                                                            v1127 = v1116;
                                                        }

                                                        v1128 = v1126;
                                                        v1129 = v1127;
                                                    }

                                                    v1130 = v1128;
                                                    v1131 = v1129;
                                                }
                                                else
                                                {
                                                    v1130 = false;
                                                    v1131 = size_t{};
                                                }

                                                v1132 = v1130;
                                                v1133 = v1131;
                                            }
                                            else
                                            {
                                                v1132 = false;
                                                v1133 = size_t{};
                                            }

                                            if (v1132)
                                            {
                                                const size_t v1135 = (static_cast<size_t>(v1048) + static_cast<size_t>(1));
                                                const float v1137 = state.m_synthesisMagnitude[v1135][v535];
                                                const size_t v1138 = (static_cast<size_t>(v1133) + static_cast<size_t>(1));
                                                [[maybe_unused]] const auto v1139 = state.m_transform.m_synthesis.m_components[v1138].m_real[v535];
                                                const size_t v1140 = (static_cast<size_t>(v1133) + static_cast<size_t>(1));
                                                [[maybe_unused]] const auto v1141 = state.m_transform.m_synthesis.m_components[v1140].m_imag[v535];
                                                const double v1142 = std::floor(v1110);
                                                const double v1143 = (v1110 - v1142);
                                                const float v1144 = static_cast<float>(v1143);
                                                const float v1145 = (v630 * v1137);
                                                const bool v1146 = (0.0f <= v1144);
                                                bool v1147;
                                                if (v1146)
                                                {
                                                    v1147 = true;
                                                }
                                                else
                                                {
                                                    v1147 = false;
                                                }

                                                const bool v1148 = (v1144 <= 1.0f);
                                                bool v1149;
                                                if (v1148)
                                                {
                                                    v1149 = true;
                                                }
                                                else
                                                {
                                                    v1149 = false;
                                                }

                                                bool v1150;
                                                if (v1147)
                                                {
                                                    v1150 = v1149;
                                                }
                                                else
                                                {
                                                    v1150 = false;
                                                }

                                                const bool v1151 = (v1150 == true);
                                                float v1157;
                                                float v1158;
                                                if (v1151)
                                                {
                                                    const float v1152 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v1144))[0];
                                                    const float v1153 = (v1145 * v1152);
                                                    const float v1154 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v1144))[0];
                                                    const float v1155 = (v1145 * v1154);
                                                    v1157 = v1153;
                                                    v1158 = v1155;
                                                }
                                                else
                                                {
                                                    const float v1156 = (v1145 * 0.0f);
                                                    v1157 = v1145;
                                                    v1158 = v1156;
                                                }

                                                const size_t v1159 = (static_cast<size_t>(v1133) + static_cast<size_t>(1));
                                                const float v1160 = (v1139 + v1157);
                                                state.m_transform.m_synthesis.m_components[v1159].m_real[v535] = v1160;
                                                const size_t v1161 = (static_cast<size_t>(v1133) + static_cast<size_t>(1));
                                                const float v1162 = (v1141 + v1158);
                                                state.m_transform.m_synthesis.m_components[v1161].m_imag[v535] = v1162;
                                            }
                                            else
                                            {
                                            }

                                        }

                                    }

                                }

                            }
                            else
                            {
                                const double v1163 = static_cast<double>(std::get<0>(std::get<0>(input.m_controls[v535])));
                                const double v1164 = static_cast<double>(std::get<1>(std::get<0>(input.m_controls[v535])));
                                const double v1165 = (v1163 / v1164);
                                const size_t v1170 = std::get<3>(state.m_graph[v535]);
                                struct loop_v1171_Type
                                {
                                };

                                [[maybe_unused]] loop_v1171_Type loop_v1171;
                                for (std::size_t v1172 = 0; v1172 < v1170; ++v1172)
                                {
                                    const std::int16_t v1178 = std::get<0>(std::get<1>(state.m_graph[v535])[v1172]);
                                    const std::int16_t v1179 = std::get<1>(std::get<1>(state.m_graph[v535])[v1172]);
                                    const double v1180 = std::get<2>(std::get<1>(state.m_graph[v535])[v1172]);
                                    const bool v1181 = std::get<3>(std::get<1>(state.m_graph[v535])[v1172]);
                                    const size_t v1182 = static_cast<size_t>(v1178);
                                    const bool v1183 = (0 < v1182);
                                    size_t v1186;
                                    if (v1183)
                                    {
                                        const size_t v1184 = static_cast<size_t>(v1178);
                                        const size_t v1185 = (static_cast<size_t>(v1184) - static_cast<size_t>(1));
                                        v1186 = v1185;
                                    }
                                    else
                                    {
                                        v1186 = 0;
                                    }

                                    const size_t v1187 = static_cast<size_t>(v1179);
                                    const bool v1188 = (0 < v1187);
                                    size_t v1191;
                                    if (v1188)
                                    {
                                        const size_t v1189 = static_cast<size_t>(v1179);
                                        const size_t v1190 = (static_cast<size_t>(v1189) - static_cast<size_t>(1));
                                        v1191 = v1190;
                                    }
                                    else
                                    {
                                        v1191 = 0;
                                    }

                                    const bool v1192 = (v1181 == true);
                                    if (v1192)
                                    {
                                    }
                                    else
                                    {
                                        const size_t v1194 = (static_cast<size_t>(v1191) + static_cast<size_t>(1));
                                        const double v1196 = state.m_omega[v1194][v535];
                                        const double v1197 = (v1196 * v1165);
                                        const double v1198 = (v1197 * 0x10000000000000p-40);
                                        const double v1199 = (-0x10000000000000p-40);
                                        const bool v1200 = (v1198 < v1199);
                                        double v1203;
                                        if (v1200)
                                        {
                                            const double v1201 = (-0x10000000000000p-40);
                                            v1203 = v1201;
                                        }
                                        else
                                        {
                                            const double v1202 = (v1197 * 0x10000000000000p-40);
                                            v1203 = v1202;
                                        }

                                        const bool v1204 = (0x10000000000000p-40 < v1203);
                                        double v1211;
                                        if (v1204)
                                        {
                                            v1211 = 0x10000000000000p-40;
                                        }
                                        else
                                        {
                                            const double v1205 = (v1197 * 0x10000000000000p-40);
                                            const double v1206 = (-0x10000000000000p-40);
                                            const bool v1207 = (v1205 < v1206);
                                            double v1210;
                                            if (v1207)
                                            {
                                                const double v1208 = (-0x10000000000000p-40);
                                                v1210 = v1208;
                                            }
                                            else
                                            {
                                                const double v1209 = (v1197 * 0x10000000000000p-40);
                                                v1210 = v1209;
                                            }

                                            v1211 = v1210;
                                        }

                                        const bool v1212 = (v1211 < 0.0);
                                        double v1214;
                                        if (v1212)
                                        {
                                            const double v1213 = (-v1211);
                                            v1214 = v1213;
                                        }
                                        else
                                        {
                                            v1214 = v1211;
                                        }

                                        const double v1215 = std::floor(v1214);
                                        const double v1216 = (v1214 - v1215);
                                        const bool v1217 = (0x10000000000000p-53 <= v1216);
                                        double v1219;
                                        if (v1217)
                                        {
                                            const double v1218 = (v1215 + 1.0);
                                            v1219 = v1218;
                                        }
                                        else
                                        {
                                            v1219 = v1215;
                                        }

                                        const bool v1220 = (v1211 < 0.0);
                                        double v1222;
                                        if (v1220)
                                        {
                                            const double v1221 = (-v1219);
                                            v1222 = v1221;
                                        }
                                        else
                                        {
                                            v1222 = v1219;
                                        }

                                        const std::int64_t v1223 = CodegenInteger::SaturatingFromFloat(v1222);
                                        const bool v1224 = (static_cast<std::int64_t>(1LL) <= v1223);
                                        std::int64_t v1225;
                                        if (v1224)
                                        {
                                            v1225 = v1223;
                                        }
                                        else
                                        {
                                            v1225 = static_cast<std::int64_t>(1LL);
                                        }

                                        const bool v1226 = (v1225 <= static_cast<std::int64_t>(4095LL));
                                        std::int64_t v1229;
                                        if (v1226)
                                        {
                                            const bool v1227 = (static_cast<std::int64_t>(1LL) <= v1223);
                                            std::int64_t v1228;
                                            if (v1227)
                                            {
                                                v1228 = v1223;
                                            }
                                            else
                                            {
                                                v1228 = static_cast<std::int64_t>(1LL);
                                            }

                                            v1229 = v1228;
                                        }
                                        else
                                        {
                                            v1229 = static_cast<std::int64_t>(4095LL);
                                        }

                                        const size_t v1232 = (static_cast<size_t>(v1191) + static_cast<size_t>(1));
                                        const double v1234 = state.m_oscillatorPhase[v613][v1232][v535];
                                        const double v1235 = (v1234 * v1165);
                                        const bool v1236 = (v1191 == v1186);
                                        const bool v1237 = (v1236 == true);
                                        std::int64_t v1244;
                                        if (v1237)
                                        {
                                            v1244 = v1229;
                                        }
                                        else
                                        {
                                            const size_t v1238 = (static_cast<size_t>(v1191) + static_cast<size_t>(1));
                                            const std::int64_t v1239 = static_cast<std::int64_t>(v1238);
                                            const size_t v1240 = (static_cast<size_t>(v1186) + static_cast<size_t>(1));
                                            const std::int64_t v1241 = static_cast<std::int64_t>(v1240);
                                            const std::int64_t v1242 = (static_cast<std::int64_t>(v1229) - static_cast<std::int64_t>(v1239));
                                            const std::int64_t v1243 = (static_cast<std::int64_t>(v1242) + static_cast<std::int64_t>(v1241));
                                            v1244 = v1243;
                                        }

                                        const bool v1245 = (v1191 == v1186);
                                        const bool v1246 = (v1245 == true);
                                        double v1248;
                                        if (v1246)
                                        {
                                            v1248 = v1235;
                                        }
                                        else
                                        {
                                            const double v1247 = (v1235 + v1180);
                                            v1248 = v1247;
                                        }

                                        const bool v1249 = (static_cast<std::int64_t>(0LL) < v1244);
                                        bool v1250;
                                        if (v1249)
                                        {
                                            v1250 = true;
                                        }
                                        else
                                        {
                                            v1250 = false;
                                        }

                                        bool v1270;
                                        size_t v1271;
                                        if (v1250)
                                        {
                                            const bool v1251 = (v1244 < static_cast<std::int64_t>(2048LL));
                                            bool v1252;
                                            if (v1251)
                                            {
                                                v1252 = true;
                                            }
                                            else
                                            {
                                                v1252 = false;
                                            }

                                            bool v1268;
                                            size_t v1269;
                                            if (v1252)
                                            {
                                                const size_t v1253 = static_cast<size_t>(v1244);
                                                const size_t v1254 = (static_cast<size_t>(v1253) - static_cast<size_t>(1));
                                                const size_t v1255 = (static_cast<size_t>(v1254) + static_cast<size_t>(1));
                                                const float v1256 = static_cast<float>(v1255);
                                                const float v1257 = (v1256 / 0x800000p-11f);
                                                const double v1258 = static_cast<double>(v1257);
                                                const double v1259 = (v1197 - v1258);
                                                const double v1260 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                const bool v1261 = (v1260 < v1259);
                                                bool v1266;
                                                size_t v1267;
                                                if (v1261)
                                                {
                                                    v1266 = false;
                                                    v1267 = size_t{};
                                                }
                                                else
                                                {
                                                    const double v1262 = (-v1259);
                                                    const bool v1263 = (v1260 < v1262);
                                                    bool v1264;
                                                    size_t v1265;
                                                    if (v1263)
                                                    {
                                                        v1264 = false;
                                                        v1265 = size_t{};
                                                    }
                                                    else
                                                    {
                                                        v1264 = true;
                                                        v1265 = v1254;
                                                    }

                                                    v1266 = v1264;
                                                    v1267 = v1265;
                                                }

                                                v1268 = v1266;
                                                v1269 = v1267;
                                            }
                                            else
                                            {
                                                v1268 = false;
                                                v1269 = size_t{};
                                            }

                                            v1270 = v1268;
                                            v1271 = v1269;
                                        }
                                        else
                                        {
                                            v1270 = false;
                                            v1271 = size_t{};
                                        }

                                        if (v1270)
                                        {
                                            const size_t v1273 = (static_cast<size_t>(v1186) + static_cast<size_t>(1));
                                            const float v1275 = state.m_synthesisMagnitude[v1273][v535];
                                            const size_t v1276 = (static_cast<size_t>(v1271) + static_cast<size_t>(1));
                                            [[maybe_unused]] const auto v1277 = state.m_transform.m_synthesis.m_components[v1276].m_real[v535];
                                            const size_t v1278 = (static_cast<size_t>(v1271) + static_cast<size_t>(1));
                                            [[maybe_unused]] const auto v1279 = state.m_transform.m_synthesis.m_components[v1278].m_imag[v535];
                                            const double v1280 = std::floor(v1248);
                                            const double v1281 = (v1248 - v1280);
                                            const float v1282 = static_cast<float>(v1281);
                                            const float v1283 = (v630 * v1275);
                                            const bool v1284 = (0.0f <= v1282);
                                            bool v1285;
                                            if (v1284)
                                            {
                                                v1285 = true;
                                            }
                                            else
                                            {
                                                v1285 = false;
                                            }

                                            const bool v1286 = (v1282 <= 1.0f);
                                            bool v1287;
                                            if (v1286)
                                            {
                                                v1287 = true;
                                            }
                                            else
                                            {
                                                v1287 = false;
                                            }

                                            bool v1288;
                                            if (v1285)
                                            {
                                                v1288 = v1287;
                                            }
                                            else
                                            {
                                                v1288 = false;
                                            }

                                            const bool v1289 = (v1288 == true);
                                            float v1295;
                                            float v1296;
                                            if (v1289)
                                            {
                                                const float v1290 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v1282))[0];
                                                const float v1291 = (v1283 * v1290);
                                                const float v1292 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v1282))[0];
                                                const float v1293 = (v1283 * v1292);
                                                v1295 = v1291;
                                                v1296 = v1293;
                                            }
                                            else
                                            {
                                                const float v1294 = (v1283 * 0.0f);
                                                v1295 = v1283;
                                                v1296 = v1294;
                                            }

                                            const size_t v1297 = (static_cast<size_t>(v1271) + static_cast<size_t>(1));
                                            const float v1298 = (v1277 + v1295);
                                            state.m_transform.m_synthesis.m_components[v1297].m_real[v535] = v1298;
                                            const size_t v1299 = (static_cast<size_t>(v1271) + static_cast<size_t>(1));
                                            const float v1300 = (v1279 + v1296);
                                            state.m_transform.m_synthesis.m_components[v1299].m_imag[v535] = v1300;
                                        }
                                        else
                                        {
                                        }

                                    }

                                }

                            }

                        }

                    }

                }

            }

            state.m_transform.m_synthesis.InverseTransform(state.m_transform.m_output, decltype(state.m_transform.m_synthesis)::x_maxComponents - 1, state.m_transform.m_workspace);
        }
        else
        {
        }

        return loop_v1;
    }

};
