#pragma once

// Generated from PhaseTime.InverseRuntime.writeFloat. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct TimeWarpInverseWrite
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    template<typename State>
    static void Process(State& state, double input_m_phase, double input_m_time)
    {
        [[maybe_unused]] const auto v0 = state.LoadPrevious();
        [[maybe_unused]] const auto v1 = state.GridResolution();
        [[maybe_unused]] const auto v2 = state.LoadHighest();
        [[maybe_unused]] const auto v3 = state.CapacityMinusOne();
        double v4;
        double v5;
        if (v0.m_present)
        {
            v4 = v0.m_value.m_phase;
            v5 = v0.m_value.m_time;
        }
        else
        {
            v4 = input_m_phase;
            v5 = input_m_time;
        }

        const double v6 = (v4 * v1);
        const double v7 = (input_m_phase * v1);
        const bool v8 = (v0.m_present == true);
        double v9;
        double v10;
        if (v8)
        {
            v9 = v4;
            v10 = v5;
        }
        else
        {
            v9 = input_m_phase;
            v10 = input_m_time;
        }

        state.StorePreviousObservation(v9, v10);
        state.StoreObservation(input_m_phase, input_m_time);
        const bool v11 = (v0.m_present == true);
        if (v11)
        {
            const bool v12 = (v4 < input_m_phase);
            bool v13;
            if (v12)
            {
                v13 = true;
            }
            else
            {
                v13 = false;
            }

            const bool v14 = (v13 == true);
            if (v14)
            {
                [[maybe_unused]] const auto v15 = state.HasForward();
                const bool v16 = (v15 == true);
                if (v16)
                {
                    [[maybe_unused]] const auto v17 = state.IsDescending();
                    const bool v18 = (v17 == true);
                    if (v18)
                    {
                        const bool v19 = (v2.m_present == true);
                        bool v31;
                        if (v19)
                        {
                            std::int64_t v20;
                            if (v2.m_present)
                            {
                                v20 = v2.m_value;
                            }
                            else
                            {
                                v20 = static_cast<std::int64_t>(0LL);
                            }

                            const std::int64_t v21 = (static_cast<std::int64_t>(v20) - static_cast<std::int64_t>(v3));
                            const double v22 = std::floor(v6);
                            const std::int64_t v23 = static_cast<std::int64_t>(v22);
                            const bool v24 = (v21 <= v23);
                            bool v30;
                            if (v24)
                            {
                                const double v25 = std::floor(v6);
                                const std::int64_t v26 = static_cast<std::int64_t>(v25);
                                std::int64_t v27;
                                if (v2.m_present)
                                {
                                    v27 = v2.m_value;
                                }
                                else
                                {
                                    v27 = static_cast<std::int64_t>(0LL);
                                }

                                const bool v28 = (v26 <= v27);
                                bool v29;
                                if (v28)
                                {
                                    v29 = true;
                                }
                                else
                                {
                                    v29 = false;
                                }

                                v30 = v29;
                            }
                            else
                            {
                                v30 = false;
                            }

                            v31 = v30;
                        }
                        else
                        {
                            v31 = false;
                        }

                        const double v32 = std::floor(v6);
                        const std::int64_t v33 = static_cast<std::int64_t>(v32);
                        const double v34 = static_cast<double>(v33);
                        const bool v35 = (v6 == v34);
                        const bool v36 = (v35 == true);
                        if (v36)
                        {
                        }
                        else
                        {
                            state.BeginWrite();
                            const double v37 = std::floor(v6);
                            const std::int64_t v38 = static_cast<std::int64_t>(v37);
                            [[maybe_unused]] const auto v39 = state.LoadBase(v38);
                            [[maybe_unused]] const auto v40 = state.LoadSeed();
                            bool v47;
                            if (v40.m_present)
                            {
                                const double v41 = std::floor(v6);
                                const std::int64_t v42 = static_cast<std::int64_t>(v41);
                                const bool v43 = (v40.m_value.m_index == v42);
                                bool v46;
                                if (v43)
                                {
                                    const bool v44 = (v6 < v40.m_value.m_phase);
                                    bool v45;
                                    if (v44)
                                    {
                                        v45 = true;
                                    }
                                    else
                                    {
                                        v45 = false;
                                    }

                                    v46 = v45;
                                }
                                else
                                {
                                    v46 = false;
                                }

                                v47 = v46;
                            }
                            else
                            {
                                v47 = false;
                            }

                            const bool v48 = !v31;
                            bool v50;
                            if (v48)
                            {
                                v50 = true;
                            }
                            else
                            {
                                const bool v49 = !v39.m_present;
                                v50 = v49;
                            }

                            bool v51;
                            if (v50)
                            {
                                v51 = true;
                            }
                            else
                            {
                                v51 = v47;
                            }

                            const bool v52 = (v51 == true);
                            if (v52)
                            {
                                [[maybe_unused]] const auto v53 = state.LoadSeed();
                                if (v53.m_present)
                                {
                                    state.ClearIndex(v53.m_value.m_index);
                                }
                                else
                                {
                                }

                                [[maybe_unused]] const auto v54 = state.LoadSeed();
                                if (v54.m_present)
                                {
                                    const double v55 = std::floor(v6);
                                    const std::int64_t v56 = static_cast<std::int64_t>(v55);
                                    [[maybe_unused]] const auto v57 = state.SameSlot(v54.m_value.m_index, v56);
                                    const bool v58 = (v57 == true);
                                    if (v58)
                                    {
                                        state.ClearSeed();
                                    }
                                    else
                                    {
                                    }

                                }
                                else
                                {
                                }

                                const double v59 = std::floor(v6);
                                const std::int64_t v60 = static_cast<std::int64_t>(v59);
                                state.PutCell(v60, v5, false, v5);
                                const double v61 = std::floor(v6);
                                const std::int64_t v62 = static_cast<std::int64_t>(v61);
                                state.StoreSeed(v6, v62);
                            }
                            else
                            {
                                const double v63 = std::floor(v6);
                                const std::int64_t v64 = static_cast<std::int64_t>(v63);
                                [[maybe_unused]] const auto v65 = state.LoadFallback(v64);
                                const bool v66 = (v65.m_present == true);
                                if (v66)
                                {
                                    if (v39.m_present)
                                    {
                                        const double v67 = std::floor(v6);
                                        const std::int64_t v68 = static_cast<std::int64_t>(v67);
                                        [[maybe_unused]] const auto v69 = state.LoadCut(v68);
                                        [[maybe_unused]] const auto v70 = state.LoadFrontier();
                                        bool v82;
                                        if (v69.m_present)
                                        {
                                            bool v81;
                                            if (v70.m_present)
                                            {
                                                const double v71 = std::floor(v6);
                                                const std::int64_t v72 = static_cast<std::int64_t>(v71);
                                                const std::int64_t v73 = (static_cast<std::int64_t>(v72) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                                const double v74 = static_cast<double>(v73);
                                                const bool v75 = (v70.m_value.m_phase <= v74);
                                                bool v76;
                                                if (v75)
                                                {
                                                    v76 = true;
                                                }
                                                else
                                                {
                                                    v76 = false;
                                                }

                                                bool v80;
                                                if (v76)
                                                {
                                                    const bool v77 = (v6 < v69.m_value);
                                                    bool v78;
                                                    if (v77)
                                                    {
                                                        v78 = true;
                                                    }
                                                    else
                                                    {
                                                        v78 = false;
                                                    }

                                                    const bool v79 = !v78;
                                                    v80 = v79;
                                                }
                                                else
                                                {
                                                    v80 = false;
                                                }

                                                v81 = v80;
                                            }
                                            else
                                            {
                                                v81 = false;
                                            }

                                            v82 = v81;
                                        }
                                        else
                                        {
                                            v82 = false;
                                        }

                                        const bool v83 = (v82 == true);
                                        if (v83)
                                        {
                                            const double v84 = std::floor(v6);
                                            const std::int64_t v85 = static_cast<std::int64_t>(v84);
                                            const double v86 = (v39.m_value - v39.m_value);
                                            const float v87 = static_cast<float>(v86);
                                            state.PutEndDelta(v85, false, v87);
                                        }
                                        else
                                        {
                                            bool v90;
                                            if (v69.m_present)
                                            {
                                                const bool v88 = (v69.m_value < v6);
                                                bool v89;
                                                if (v88)
                                                {
                                                    v89 = true;
                                                }
                                                else
                                                {
                                                    v89 = false;
                                                }

                                                v90 = v89;
                                            }
                                            else
                                            {
                                                v90 = false;
                                            }

                                            const bool v91 = (v90 == true);
                                            if (v91)
                                            {
                                                state.IncrementIslands();
                                                const double v92 = std::floor(v6);
                                                const std::int64_t v93 = static_cast<std::int64_t>(v92);
                                                const double v94 = (v5 - v39.m_value);
                                                const float v95 = static_cast<float>(v94);
                                                state.PutReplacement(v93, v6, v95);
                                            }
                                            else
                                            {
                                                const double v96 = std::floor(v6);
                                                const std::int64_t v97 = static_cast<std::int64_t>(v96);
                                                const double v98 = (v5 - v39.m_value);
                                                const float v99 = static_cast<float>(v98);
                                                state.PutReplacement(v97, v6, v99);
                                            }

                                        }

                                    }
                                    else
                                    {
                                    }

                                }
                                else
                                {
                                }

                            }

                            state.StoreFrontier(v6, v5);
                            state.EndWrite();
                        }

                    }
                    else
                    {
                    }

                }
                else
                {
                    const bool v100 = (v2.m_present == true);
                    bool v112;
                    if (v100)
                    {
                        std::int64_t v101;
                        if (v2.m_present)
                        {
                            v101 = v2.m_value;
                        }
                        else
                        {
                            v101 = static_cast<std::int64_t>(0LL);
                        }

                        const std::int64_t v102 = (static_cast<std::int64_t>(v101) - static_cast<std::int64_t>(v3));
                        const double v103 = std::floor(v6);
                        const std::int64_t v104 = static_cast<std::int64_t>(v103);
                        const bool v105 = (v102 <= v104);
                        bool v111;
                        if (v105)
                        {
                            const double v106 = std::floor(v6);
                            const std::int64_t v107 = static_cast<std::int64_t>(v106);
                            std::int64_t v108;
                            if (v2.m_present)
                            {
                                v108 = v2.m_value;
                            }
                            else
                            {
                                v108 = static_cast<std::int64_t>(0LL);
                            }

                            const bool v109 = (v107 <= v108);
                            bool v110;
                            if (v109)
                            {
                                v110 = true;
                            }
                            else
                            {
                                v110 = false;
                            }

                            v111 = v110;
                        }
                        else
                        {
                            v111 = false;
                        }

                        v112 = v111;
                    }
                    else
                    {
                        v112 = false;
                    }

                    const double v113 = std::floor(v6);
                    const std::int64_t v114 = static_cast<std::int64_t>(v113);
                    const double v115 = static_cast<double>(v114);
                    const bool v116 = (v6 == v115);
                    const bool v117 = (v116 == true);
                    if (v117)
                    {
                    }
                    else
                    {
                        state.BeginWrite();
                        const double v118 = std::floor(v6);
                        const std::int64_t v119 = static_cast<std::int64_t>(v118);
                        [[maybe_unused]] const auto v120 = state.LoadBase(v119);
                        [[maybe_unused]] const auto v121 = state.LoadSeed();
                        bool v128;
                        if (v121.m_present)
                        {
                            const double v122 = std::floor(v6);
                            const std::int64_t v123 = static_cast<std::int64_t>(v122);
                            const bool v124 = (v121.m_value.m_index == v123);
                            bool v127;
                            if (v124)
                            {
                                const bool v125 = (v6 < v121.m_value.m_phase);
                                bool v126;
                                if (v125)
                                {
                                    v126 = true;
                                }
                                else
                                {
                                    v126 = false;
                                }

                                v127 = v126;
                            }
                            else
                            {
                                v127 = false;
                            }

                            v128 = v127;
                        }
                        else
                        {
                            v128 = false;
                        }

                        const bool v129 = !v112;
                        bool v131;
                        if (v129)
                        {
                            v131 = true;
                        }
                        else
                        {
                            const bool v130 = !v120.m_present;
                            v131 = v130;
                        }

                        bool v132;
                        if (v131)
                        {
                            v132 = true;
                        }
                        else
                        {
                            v132 = v128;
                        }

                        const bool v133 = (v132 == true);
                        if (v133)
                        {
                            [[maybe_unused]] const auto v134 = state.LoadSeed();
                            if (v134.m_present)
                            {
                                state.ClearIndex(v134.m_value.m_index);
                            }
                            else
                            {
                            }

                            [[maybe_unused]] const auto v135 = state.LoadSeed();
                            if (v135.m_present)
                            {
                                const double v136 = std::floor(v6);
                                const std::int64_t v137 = static_cast<std::int64_t>(v136);
                                [[maybe_unused]] const auto v138 = state.SameSlot(v135.m_value.m_index, v137);
                                const bool v139 = (v138 == true);
                                if (v139)
                                {
                                    state.ClearSeed();
                                }
                                else
                                {
                                }

                            }
                            else
                            {
                            }

                            const double v140 = std::floor(v6);
                            const std::int64_t v141 = static_cast<std::int64_t>(v140);
                            state.PutCell(v141, v5, false, v5);
                            const double v142 = std::floor(v6);
                            const std::int64_t v143 = static_cast<std::int64_t>(v142);
                            state.StoreSeed(v6, v143);
                        }
                        else
                        {
                            const double v144 = std::floor(v6);
                            const std::int64_t v145 = static_cast<std::int64_t>(v144);
                            [[maybe_unused]] const auto v146 = state.LoadFallback(v145);
                            const bool v147 = (v146.m_present == true);
                            if (v147)
                            {
                                if (v120.m_present)
                                {
                                    const double v148 = std::floor(v6);
                                    const std::int64_t v149 = static_cast<std::int64_t>(v148);
                                    [[maybe_unused]] const auto v150 = state.LoadCut(v149);
                                    [[maybe_unused]] const auto v151 = state.LoadFrontier();
                                    bool v163;
                                    if (v150.m_present)
                                    {
                                        bool v162;
                                        if (v151.m_present)
                                        {
                                            const double v152 = std::floor(v6);
                                            const std::int64_t v153 = static_cast<std::int64_t>(v152);
                                            const std::int64_t v154 = (static_cast<std::int64_t>(v153) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                            const double v155 = static_cast<double>(v154);
                                            const bool v156 = (v151.m_value.m_phase <= v155);
                                            bool v157;
                                            if (v156)
                                            {
                                                v157 = true;
                                            }
                                            else
                                            {
                                                v157 = false;
                                            }

                                            bool v161;
                                            if (v157)
                                            {
                                                const bool v158 = (v6 < v150.m_value);
                                                bool v159;
                                                if (v158)
                                                {
                                                    v159 = true;
                                                }
                                                else
                                                {
                                                    v159 = false;
                                                }

                                                const bool v160 = !v159;
                                                v161 = v160;
                                            }
                                            else
                                            {
                                                v161 = false;
                                            }

                                            v162 = v161;
                                        }
                                        else
                                        {
                                            v162 = false;
                                        }

                                        v163 = v162;
                                    }
                                    else
                                    {
                                        v163 = false;
                                    }

                                    const bool v164 = (v163 == true);
                                    if (v164)
                                    {
                                        const double v165 = std::floor(v6);
                                        const std::int64_t v166 = static_cast<std::int64_t>(v165);
                                        const double v167 = (v120.m_value - v120.m_value);
                                        const float v168 = static_cast<float>(v167);
                                        state.PutEndDelta(v166, false, v168);
                                    }
                                    else
                                    {
                                        bool v171;
                                        if (v150.m_present)
                                        {
                                            const bool v169 = (v150.m_value < v6);
                                            bool v170;
                                            if (v169)
                                            {
                                                v170 = true;
                                            }
                                            else
                                            {
                                                v170 = false;
                                            }

                                            v171 = v170;
                                        }
                                        else
                                        {
                                            v171 = false;
                                        }

                                        const bool v172 = (v171 == true);
                                        if (v172)
                                        {
                                            state.IncrementIslands();
                                            const double v173 = std::floor(v6);
                                            const std::int64_t v174 = static_cast<std::int64_t>(v173);
                                            const double v175 = (v5 - v120.m_value);
                                            const float v176 = static_cast<float>(v175);
                                            state.PutReplacement(v174, v6, v176);
                                        }
                                        else
                                        {
                                            const double v177 = std::floor(v6);
                                            const std::int64_t v178 = static_cast<std::int64_t>(v177);
                                            const double v179 = (v5 - v120.m_value);
                                            const float v180 = static_cast<float>(v179);
                                            state.PutReplacement(v178, v6, v180);
                                        }

                                    }

                                }
                                else
                                {
                                }

                            }
                            else
                            {
                            }

                        }

                        state.StoreFrontier(v6, v5);
                        state.EndWrite();
                    }

                }

                const double v181 = std::ceil(v6);
                const std::int64_t v182 = static_cast<std::int64_t>(v181);
                const double v183 = std::floor(v7);
                const std::int64_t v184 = static_cast<std::int64_t>(v183);
                const bool v185 = (v182 <= v184);
                if (v185)
                {
                    const std::int64_t v186 = (static_cast<std::int64_t>(v184) - static_cast<std::int64_t>(v182));
                    const std::int64_t v187 = (static_cast<std::int64_t>(v186) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                    const size_t v188 = static_cast<size_t>(v187);
                    [[maybe_unused]] std::int64_t loop_v189;
                    loop_v189 = v182;
                    for (std::size_t v190 = 0; v190 < v188; ++v190)
                    {
                        const std::int64_t v191 = (static_cast<std::int64_t>(v184) - static_cast<std::int64_t>(loop_v189));
                        const std::int64_t v192 = (static_cast<std::int64_t>(v191) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                        const bool v193 = (static_cast<std::int64_t>(0LL) < v192);
                        bool v248;
                        std::int64_t v249;
                        if (v193)
                        {
                            const std::int64_t v194 = static_cast<std::int64_t>(8);
                            const bool v195 = (v192 <= v194);
                            std::int64_t v196;
                            if (v195)
                            {
                                v196 = v192;
                            }
                            else
                            {
                                v196 = v194;
                            }

                            const std::int64_t v197 = (static_cast<std::int64_t>(v196) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                            const size_t v198 = static_cast<size_t>(v197);
                            const size_t v199 = (static_cast<size_t>(v198) + static_cast<size_t>(1));
                            std::array<double, 8> v200;
                            for (std::size_t v201 = 0; v201 < v199; ++v201)
                            {
                                const std::int64_t v202 = static_cast<std::int64_t>(v201);
                                const std::int64_t v203 = (static_cast<std::int64_t>(loop_v189) + static_cast<std::int64_t>(v202));
                                const double v204 = static_cast<double>(v203);
                                const double v205 = (v204 - v6);
                                const double v206 = (v7 - v6);
                                const double v207 = (v205 / v206);
                                const double v208 = (input_m_time - v5);
                                const double v209 = (v207 * v208);
                                const double v210 = (v5 + v209);
                                v200[v201] = v210;
                            }

                            state.BeginWrite();
                            const double v211 = static_cast<double>(loop_v189);
                            const bool v212 = (v6 < v211);
                            bool v213;
                            if (v212)
                            {
                                v213 = true;
                            }
                            else
                            {
                                v213 = false;
                            }

                            const bool v214 = (v213 == true);
                            if (v214)
                            {
                                const std::int64_t v215 = (static_cast<std::int64_t>(loop_v189) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                [[maybe_unused]] const auto v216 = state.LoadFallback(v215);
                                const bool v217 = !v216.m_present;
                                const bool v218 = (v217 == true);
                                if (v218)
                                {
                                    const std::int64_t v219 = (static_cast<std::int64_t>(loop_v189) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                    state.PutFallback(v219, v200[0]);
                                }
                                else
                                {
                                    const std::int64_t v220 = (static_cast<std::int64_t>(loop_v189) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                    [[maybe_unused]] const auto v221 = state.LoadCut(v220);
                                    const bool v222 = (v221.m_present == true);
                                    if (v222)
                                    {
                                        const std::int64_t v223 = (static_cast<std::int64_t>(loop_v189) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                        [[maybe_unused]] const auto v224 = state.LoadBase(v223);
                                        if (v224.m_present)
                                        {
                                            const std::int64_t v225 = (static_cast<std::int64_t>(loop_v189) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                            const double v226 = (v200[0] - v224.m_value);
                                            const float v227 = static_cast<float>(v226);
                                            state.PutEndDelta(v225, true, v227);
                                        }
                                        else
                                        {
                                            const std::int64_t v228 = (static_cast<std::int64_t>(loop_v189) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                            const double v229 = (v200[0] - v200[0]);
                                            const float v230 = static_cast<float>(v229);
                                            state.PutEndDelta(v228, false, v230);
                                        }

                                    }
                                    else
                                    {
                                    }

                                }

                            }
                            else
                            {
                            }

                            struct loop_v231_Type
                            {
                            };

                            [[maybe_unused]] loop_v231_Type loop_v231;
                            for (std::size_t v232 = 0; v232 < v198; ++v232)
                            {
                                const size_t v233 = (static_cast<size_t>(v232) + static_cast<size_t>(1));
                                [[maybe_unused]] const auto v234 = state.LoadSeed();
                                if (v234.m_present)
                                {
                                    const std::int64_t v235 = static_cast<std::int64_t>(v232);
                                    const std::int64_t v236 = (static_cast<std::int64_t>(loop_v189) + static_cast<std::int64_t>(v235));
                                    [[maybe_unused]] const auto v237 = state.SameSlot(v234.m_value.m_index, v236);
                                    const bool v238 = (v237 == true);
                                    if (v238)
                                    {
                                        state.ClearSeed();
                                    }
                                    else
                                    {
                                    }

                                }
                                else
                                {
                                }

                                const std::int64_t v239 = static_cast<std::int64_t>(v232);
                                const std::int64_t v240 = (static_cast<std::int64_t>(loop_v189) + static_cast<std::int64_t>(v239));
                                state.PutCell(v240, v200[v232], true, v200[v233]);
                            }

                            const std::int64_t v241 = static_cast<std::int64_t>(v198);
                            const std::int64_t v242 = (static_cast<std::int64_t>(loop_v189) + static_cast<std::int64_t>(v241));
                            [[maybe_unused]] const auto v243 = state.LoadSeed();
                            if (v243.m_present)
                            {
                                [[maybe_unused]] const auto v244 = state.SameSlot(v243.m_value.m_index, v242);
                                const bool v245 = (v244 == true);
                                if (v245)
                                {
                                    state.ClearSeed();
                                }
                                else
                                {
                                }

                            }
                            else
                            {
                            }

                            state.PutCell(v242, v200[v198], false, v200[v198]);
                            const double v246 = static_cast<double>(v242);
                            state.StoreFrontier(v246, v200[v198]);
                            state.EndWrite();
                            const std::int64_t v247 = (static_cast<std::int64_t>(loop_v189) + static_cast<std::int64_t>(v196));
                            v248 = false;
                            v249 = v247;
                        }
                        else
                        {
                            v248 = true;
                            v249 = loop_v189;
                        }

                        loop_v189 = v249;
                        if (v248)
                        {
                            break;
                        }
                    }

                }
                else
                {
                }

                const bool v250 = (v2.m_present == true);
                std::int64_t v255;
                if (v250)
                {
                    std::int64_t v251;
                    if (v2.m_present)
                    {
                        v251 = v2.m_value;
                    }
                    else
                    {
                        v251 = static_cast<std::int64_t>(0LL);
                    }

                    const bool v252 = (v251 <= v184);
                    std::int64_t v254;
                    if (v252)
                    {
                        v254 = v184;
                    }
                    else
                    {
                        std::int64_t v253;
                        if (v2.m_present)
                        {
                            v253 = v2.m_value;
                        }
                        else
                        {
                            v253 = static_cast<std::int64_t>(0LL);
                        }

                        v254 = v253;
                    }

                    v255 = v254;
                }
                else
                {
                    v255 = v184;
                }

                state.StoreHighest(v255);
                const std::int64_t v256 = (static_cast<std::int64_t>(v255) - static_cast<std::int64_t>(v3));
                const double v257 = static_cast<double>(v256);
                const double v258 = (v257 / v1);
                state.StoreOldest(v258);
                state.BeginWrite();
                state.StoreFrontier(v7, input_m_time);
                state.EndWrite();
                state.StoreDirection(true, false);
            }
            else
            {
                const bool v259 = (input_m_phase < v4);
                bool v260;
                if (v259)
                {
                    v260 = true;
                }
                else
                {
                    v260 = false;
                }

                const bool v261 = (v260 == true);
                if (v261)
                {
                    state.MarkDescending();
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

};
