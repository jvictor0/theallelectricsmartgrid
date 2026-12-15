#pragma once

// Generated from DSP.Tests.PartialMachineKernels.tracking. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "FourierStorage.hpp"
#include "SpectralMatcher32.hpp"
struct TestPartialTracking
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        size_t m_budget;
        std::array<float, 4> m_linearFrequency;
        std::array<float, 4> m_attack;
        std::array<float, 4> m_decay;
        std::array<float, 4> m_portamento;
        std::array<float, 4> m_density;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const size_t v0 = state.m_extraction.m_count;
        const bool v1 = (v0 < input.m_budget);
        size_t v2;
        if (v1)
        {
            v2 = v0;
        }
        else
        {
            v2 = input.m_budget;
        }

        const size_t v3 = state.m_count;
        const bool v4 = (input.m_budget < v0);
        size_t v5;
        if (v4)
        {
            v5 = v0;
        }
        else
        {
            v5 = 0;
        }

        const size_t v6 = (static_cast<size_t>(v5) / static_cast<size_t>(2));
        struct loop_v7_Type
        {
        };

        [[maybe_unused]] loop_v7_Type loop_v7;
        for (std::size_t v8 = 0; v8 < v6; ++v8)
        {
            const size_t v9 = (static_cast<size_t>(v8) + static_cast<size_t>(1));
            const size_t v10 = (static_cast<size_t>(v6) - static_cast<size_t>(v9));
            [[maybe_unused]] size_t loop_v11;
            loop_v11 = v10;
            for (std::size_t v12 = 0; v12 < 12; ++v12)
            {
                const size_t v13 = (static_cast<size_t>(loop_v11) * static_cast<size_t>(2));
                const size_t v14 = (static_cast<size_t>(v13) + static_cast<size_t>(1));
                const bool v15 = (v14 < v5);
                bool v76;
                size_t v77;
                if (v15)
                {
                    const size_t v16 = (static_cast<size_t>(v14) + static_cast<size_t>(1));
                    const bool v17 = (v16 < v5);
                    bool v74;
                    size_t v75;
                    if (v17)
                    {
                        const float v20 = std::get<1>(state.m_extraction.m_peaks.m_entries[v14]);
                        const float v24 = std::get<1>(state.m_extraction.m_peaks.m_entries[v16]);
                        const bool v26 = (v24 < v20);
                        bool v27;
                        if (v26)
                        {
                            v27 = true;
                        }
                        else
                        {
                            v27 = false;
                        }

                        const bool v28 = (v27 == true);
                        size_t v29;
                        if (v28)
                        {
                            v29 = v16;
                        }
                        else
                        {
                            v29 = v14;
                        }

                        const float v32 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v11]);
                        const float v36 = std::get<1>(state.m_extraction.m_peaks.m_entries[v29]);
                        const bool v38 = (v36 < v32);
                        bool v39;
                        if (v38)
                        {
                            v39 = true;
                        }
                        else
                        {
                            v39 = false;
                        }

                        const bool v40 = (v39 == true);
                        bool v50;
                        size_t v51;
                        if (v40)
                        {
                            const float v42 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v11]);
                            const float v43 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v11]);
                            const float v44 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v11]);
                            const float v46 = std::get<0>(state.m_extraction.m_peaks.m_entries[v29]);
                            const float v47 = std::get<1>(state.m_extraction.m_peaks.m_entries[v29]);
                            const float v48 = std::get<2>(state.m_extraction.m_peaks.m_entries[v29]);
                            const size_t v49 = loop_v11;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v49]) = v46;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v49]) = v47;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v49]) = v48;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v29]) = v42;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v29]) = v43;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v29]) = v44;
                            v50 = false;
                            v51 = v29;
                        }
                        else
                        {
                            v50 = true;
                            v51 = loop_v11;
                        }

                        v74 = v50;
                        v75 = v51;
                    }
                    else
                    {
                        const float v54 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v11]);
                        const float v58 = std::get<1>(state.m_extraction.m_peaks.m_entries[v14]);
                        const bool v60 = (v58 < v54);
                        bool v61;
                        if (v60)
                        {
                            v61 = true;
                        }
                        else
                        {
                            v61 = false;
                        }

                        const bool v62 = (v61 == true);
                        bool v72;
                        size_t v73;
                        if (v62)
                        {
                            const float v64 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v11]);
                            const float v65 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v11]);
                            const float v66 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v11]);
                            const float v68 = std::get<0>(state.m_extraction.m_peaks.m_entries[v14]);
                            const float v69 = std::get<1>(state.m_extraction.m_peaks.m_entries[v14]);
                            const float v70 = std::get<2>(state.m_extraction.m_peaks.m_entries[v14]);
                            const size_t v71 = loop_v11;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v71]) = v68;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v71]) = v69;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v71]) = v70;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v14]) = v64;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v14]) = v65;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v14]) = v66;
                            v72 = false;
                            v73 = v14;
                        }
                        else
                        {
                            v72 = true;
                            v73 = loop_v11;
                        }

                        v74 = v72;
                        v75 = v73;
                    }

                    v76 = v74;
                    v77 = v75;
                }
                else
                {
                    v76 = true;
                    v77 = loop_v11;
                }

                loop_v11 = v77;
                if (v76)
                {
                    break;
                }
            }

        }

        struct loop_v78_Type
        {
        };

        [[maybe_unused]] loop_v78_Type loop_v78;
        for (std::size_t v79 = 0; v79 < v5; ++v79)
        {
            const size_t v80 = (static_cast<size_t>(v79) + static_cast<size_t>(1));
            const size_t v81 = (static_cast<size_t>(v5) - static_cast<size_t>(v80));
            const bool v82 = (0 < v81);
            if (v82)
            {
                const float v84 = std::get<0>(state.m_extraction.m_peaks.m_entries[0]);
                const float v85 = std::get<1>(state.m_extraction.m_peaks.m_entries[0]);
                const float v86 = std::get<2>(state.m_extraction.m_peaks.m_entries[0]);
                const float v88 = std::get<0>(state.m_extraction.m_peaks.m_entries[v81]);
                const float v89 = std::get<1>(state.m_extraction.m_peaks.m_entries[v81]);
                const float v90 = std::get<2>(state.m_extraction.m_peaks.m_entries[v81]);
                const size_t v91 = 0;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v91]) = v88;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v91]) = v89;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v91]) = v90;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v81]) = v84;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v81]) = v85;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v81]) = v86;
                [[maybe_unused]] size_t loop_v92;
                loop_v92 = 0;
                for (std::size_t v93 = 0; v93 < 12; ++v93)
                {
                    const size_t v94 = (static_cast<size_t>(loop_v92) * static_cast<size_t>(2));
                    const size_t v95 = (static_cast<size_t>(v94) + static_cast<size_t>(1));
                    const bool v96 = (v95 < v81);
                    bool v157;
                    size_t v158;
                    if (v96)
                    {
                        const size_t v97 = (static_cast<size_t>(v95) + static_cast<size_t>(1));
                        const bool v98 = (v97 < v81);
                        bool v155;
                        size_t v156;
                        if (v98)
                        {
                            const float v101 = std::get<1>(state.m_extraction.m_peaks.m_entries[v95]);
                            const float v105 = std::get<1>(state.m_extraction.m_peaks.m_entries[v97]);
                            const bool v107 = (v105 < v101);
                            bool v108;
                            if (v107)
                            {
                                v108 = true;
                            }
                            else
                            {
                                v108 = false;
                            }

                            const bool v109 = (v108 == true);
                            size_t v110;
                            if (v109)
                            {
                                v110 = v97;
                            }
                            else
                            {
                                v110 = v95;
                            }

                            const float v113 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v92]);
                            const float v117 = std::get<1>(state.m_extraction.m_peaks.m_entries[v110]);
                            const bool v119 = (v117 < v113);
                            bool v120;
                            if (v119)
                            {
                                v120 = true;
                            }
                            else
                            {
                                v120 = false;
                            }

                            const bool v121 = (v120 == true);
                            bool v131;
                            size_t v132;
                            if (v121)
                            {
                                const float v123 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v92]);
                                const float v124 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v92]);
                                const float v125 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v92]);
                                const float v127 = std::get<0>(state.m_extraction.m_peaks.m_entries[v110]);
                                const float v128 = std::get<1>(state.m_extraction.m_peaks.m_entries[v110]);
                                const float v129 = std::get<2>(state.m_extraction.m_peaks.m_entries[v110]);
                                const size_t v130 = loop_v92;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v130]) = v127;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v130]) = v128;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v130]) = v129;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v110]) = v123;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v110]) = v124;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v110]) = v125;
                                v131 = false;
                                v132 = v110;
                            }
                            else
                            {
                                v131 = true;
                                v132 = loop_v92;
                            }

                            v155 = v131;
                            v156 = v132;
                        }
                        else
                        {
                            const float v135 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v92]);
                            const float v139 = std::get<1>(state.m_extraction.m_peaks.m_entries[v95]);
                            const bool v141 = (v139 < v135);
                            bool v142;
                            if (v141)
                            {
                                v142 = true;
                            }
                            else
                            {
                                v142 = false;
                            }

                            const bool v143 = (v142 == true);
                            bool v153;
                            size_t v154;
                            if (v143)
                            {
                                const float v145 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v92]);
                                const float v146 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v92]);
                                const float v147 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v92]);
                                const float v149 = std::get<0>(state.m_extraction.m_peaks.m_entries[v95]);
                                const float v150 = std::get<1>(state.m_extraction.m_peaks.m_entries[v95]);
                                const float v151 = std::get<2>(state.m_extraction.m_peaks.m_entries[v95]);
                                const size_t v152 = loop_v92;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v152]) = v149;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v152]) = v150;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v152]) = v151;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v95]) = v145;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v95]) = v146;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v95]) = v147;
                                v153 = false;
                                v154 = v95;
                            }
                            else
                            {
                                v153 = true;
                                v154 = loop_v92;
                            }

                            v155 = v153;
                            v156 = v154;
                        }

                        v157 = v155;
                        v158 = v156;
                    }
                    else
                    {
                        v157 = true;
                        v158 = loop_v92;
                    }

                    loop_v92 = v158;
                    if (v157)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v159 = (static_cast<size_t>(v2) / static_cast<size_t>(2));
        struct loop_v160_Type
        {
        };

        [[maybe_unused]] loop_v160_Type loop_v160;
        for (std::size_t v161 = 0; v161 < v159; ++v161)
        {
            const size_t v162 = (static_cast<size_t>(v161) + static_cast<size_t>(1));
            const size_t v163 = (static_cast<size_t>(v159) - static_cast<size_t>(v162));
            [[maybe_unused]] size_t loop_v164;
            loop_v164 = v163;
            for (std::size_t v165 = 0; v165 < 12; ++v165)
            {
                const size_t v166 = (static_cast<size_t>(loop_v164) * static_cast<size_t>(2));
                const size_t v167 = (static_cast<size_t>(v166) + static_cast<size_t>(1));
                const bool v168 = (v167 < v2);
                bool v229;
                size_t v230;
                if (v168)
                {
                    const size_t v169 = (static_cast<size_t>(v167) + static_cast<size_t>(1));
                    const bool v170 = (v169 < v2);
                    bool v227;
                    size_t v228;
                    if (v170)
                    {
                        const float v172 = std::get<0>(state.m_extraction.m_peaks.m_entries[v167]);
                        const float v176 = std::get<0>(state.m_extraction.m_peaks.m_entries[v169]);
                        const bool v179 = (v172 < v176);
                        bool v180;
                        if (v179)
                        {
                            v180 = true;
                        }
                        else
                        {
                            v180 = false;
                        }

                        const bool v181 = (v180 == true);
                        size_t v182;
                        if (v181)
                        {
                            v182 = v169;
                        }
                        else
                        {
                            v182 = v167;
                        }

                        const float v184 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v164]);
                        const float v188 = std::get<0>(state.m_extraction.m_peaks.m_entries[v182]);
                        const bool v191 = (v184 < v188);
                        bool v192;
                        if (v191)
                        {
                            v192 = true;
                        }
                        else
                        {
                            v192 = false;
                        }

                        const bool v193 = (v192 == true);
                        bool v203;
                        size_t v204;
                        if (v193)
                        {
                            const float v195 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v164]);
                            const float v196 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v164]);
                            const float v197 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v164]);
                            const float v199 = std::get<0>(state.m_extraction.m_peaks.m_entries[v182]);
                            const float v200 = std::get<1>(state.m_extraction.m_peaks.m_entries[v182]);
                            const float v201 = std::get<2>(state.m_extraction.m_peaks.m_entries[v182]);
                            const size_t v202 = loop_v164;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v202]) = v199;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v202]) = v200;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v202]) = v201;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v182]) = v195;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v182]) = v196;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v182]) = v197;
                            v203 = false;
                            v204 = v182;
                        }
                        else
                        {
                            v203 = true;
                            v204 = loop_v164;
                        }

                        v227 = v203;
                        v228 = v204;
                    }
                    else
                    {
                        const float v206 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v164]);
                        const float v210 = std::get<0>(state.m_extraction.m_peaks.m_entries[v167]);
                        const bool v213 = (v206 < v210);
                        bool v214;
                        if (v213)
                        {
                            v214 = true;
                        }
                        else
                        {
                            v214 = false;
                        }

                        const bool v215 = (v214 == true);
                        bool v225;
                        size_t v226;
                        if (v215)
                        {
                            const float v217 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v164]);
                            const float v218 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v164]);
                            const float v219 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v164]);
                            const float v221 = std::get<0>(state.m_extraction.m_peaks.m_entries[v167]);
                            const float v222 = std::get<1>(state.m_extraction.m_peaks.m_entries[v167]);
                            const float v223 = std::get<2>(state.m_extraction.m_peaks.m_entries[v167]);
                            const size_t v224 = loop_v164;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v224]) = v221;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v224]) = v222;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v224]) = v223;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v167]) = v217;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v167]) = v218;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v167]) = v219;
                            v225 = false;
                            v226 = v167;
                        }
                        else
                        {
                            v225 = true;
                            v226 = loop_v164;
                        }

                        v227 = v225;
                        v228 = v226;
                    }

                    v229 = v227;
                    v230 = v228;
                }
                else
                {
                    v229 = true;
                    v230 = loop_v164;
                }

                loop_v164 = v230;
                if (v229)
                {
                    break;
                }
            }

        }

        struct loop_v231_Type
        {
        };

        [[maybe_unused]] loop_v231_Type loop_v231;
        for (std::size_t v232 = 0; v232 < v2; ++v232)
        {
            const size_t v233 = (static_cast<size_t>(v232) + static_cast<size_t>(1));
            const size_t v234 = (static_cast<size_t>(v2) - static_cast<size_t>(v233));
            const bool v235 = (0 < v234);
            if (v235)
            {
                const float v237 = std::get<0>(state.m_extraction.m_peaks.m_entries[0]);
                const float v238 = std::get<1>(state.m_extraction.m_peaks.m_entries[0]);
                const float v239 = std::get<2>(state.m_extraction.m_peaks.m_entries[0]);
                const float v241 = std::get<0>(state.m_extraction.m_peaks.m_entries[v234]);
                const float v242 = std::get<1>(state.m_extraction.m_peaks.m_entries[v234]);
                const float v243 = std::get<2>(state.m_extraction.m_peaks.m_entries[v234]);
                const size_t v244 = 0;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v244]) = v241;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v244]) = v242;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v244]) = v243;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v234]) = v237;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v234]) = v238;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v234]) = v239;
                [[maybe_unused]] size_t loop_v245;
                loop_v245 = 0;
                for (std::size_t v246 = 0; v246 < 12; ++v246)
                {
                    const size_t v247 = (static_cast<size_t>(loop_v245) * static_cast<size_t>(2));
                    const size_t v248 = (static_cast<size_t>(v247) + static_cast<size_t>(1));
                    const bool v249 = (v248 < v234);
                    bool v310;
                    size_t v311;
                    if (v249)
                    {
                        const size_t v250 = (static_cast<size_t>(v248) + static_cast<size_t>(1));
                        const bool v251 = (v250 < v234);
                        bool v308;
                        size_t v309;
                        if (v251)
                        {
                            const float v253 = std::get<0>(state.m_extraction.m_peaks.m_entries[v248]);
                            const float v257 = std::get<0>(state.m_extraction.m_peaks.m_entries[v250]);
                            const bool v260 = (v253 < v257);
                            bool v261;
                            if (v260)
                            {
                                v261 = true;
                            }
                            else
                            {
                                v261 = false;
                            }

                            const bool v262 = (v261 == true);
                            size_t v263;
                            if (v262)
                            {
                                v263 = v250;
                            }
                            else
                            {
                                v263 = v248;
                            }

                            const float v265 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v245]);
                            const float v269 = std::get<0>(state.m_extraction.m_peaks.m_entries[v263]);
                            const bool v272 = (v265 < v269);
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
                            bool v284;
                            size_t v285;
                            if (v274)
                            {
                                const float v276 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v245]);
                                const float v277 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v245]);
                                const float v278 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v245]);
                                const float v280 = std::get<0>(state.m_extraction.m_peaks.m_entries[v263]);
                                const float v281 = std::get<1>(state.m_extraction.m_peaks.m_entries[v263]);
                                const float v282 = std::get<2>(state.m_extraction.m_peaks.m_entries[v263]);
                                const size_t v283 = loop_v245;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v283]) = v280;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v283]) = v281;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v283]) = v282;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v263]) = v276;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v263]) = v277;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v263]) = v278;
                                v284 = false;
                                v285 = v263;
                            }
                            else
                            {
                                v284 = true;
                                v285 = loop_v245;
                            }

                            v308 = v284;
                            v309 = v285;
                        }
                        else
                        {
                            const float v287 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v245]);
                            const float v291 = std::get<0>(state.m_extraction.m_peaks.m_entries[v248]);
                            const bool v294 = (v287 < v291);
                            bool v295;
                            if (v294)
                            {
                                v295 = true;
                            }
                            else
                            {
                                v295 = false;
                            }

                            const bool v296 = (v295 == true);
                            bool v306;
                            size_t v307;
                            if (v296)
                            {
                                const float v298 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v245]);
                                const float v299 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v245]);
                                const float v300 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v245]);
                                const float v302 = std::get<0>(state.m_extraction.m_peaks.m_entries[v248]);
                                const float v303 = std::get<1>(state.m_extraction.m_peaks.m_entries[v248]);
                                const float v304 = std::get<2>(state.m_extraction.m_peaks.m_entries[v248]);
                                const size_t v305 = loop_v245;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v305]) = v302;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v305]) = v303;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v305]) = v304;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v248]) = v298;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v248]) = v299;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v248]) = v300;
                                v306 = false;
                                v307 = v248;
                            }
                            else
                            {
                                v306 = true;
                                v307 = loop_v245;
                            }

                            v308 = v306;
                            v309 = v307;
                        }

                        v310 = v308;
                        v311 = v309;
                    }
                    else
                    {
                        v310 = true;
                        v311 = loop_v245;
                    }

                    loop_v245 = v311;
                    if (v310)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v312 = (static_cast<size_t>(v3) / static_cast<size_t>(2));
        struct loop_v313_Type
        {
        };

        [[maybe_unused]] loop_v313_Type loop_v313;
        for (std::size_t v314 = 0; v314 < v312; ++v314)
        {
            const size_t v315 = (static_cast<size_t>(v314) + static_cast<size_t>(1));
            const size_t v316 = (static_cast<size_t>(v312) - static_cast<size_t>(v315));
            [[maybe_unused]] size_t loop_v317;
            loop_v317 = v316;
            for (std::size_t v318 = 0; v318 < 12; ++v318)
            {
                const size_t v319 = (static_cast<size_t>(loop_v317) * static_cast<size_t>(2));
                const size_t v320 = (static_cast<size_t>(v319) + static_cast<size_t>(1));
                const bool v321 = (v320 < v3);
                bool v442;
                size_t v443;
                if (v321)
                {
                    const size_t v322 = (static_cast<size_t>(v320) + static_cast<size_t>(1));
                    const bool v323 = (v322 < v3);
                    bool v440;
                    size_t v441;
                    if (v323)
                    {
                        const float v326 = std::get<1>(state.m_atoms.m_entries[v320]);
                        const float v336 = std::get<1>(state.m_atoms.m_entries[v322]);
                        const bool v344 = (v326 < v336);
                        bool v345;
                        if (v344)
                        {
                            v345 = true;
                        }
                        else
                        {
                            v345 = false;
                        }

                        const bool v346 = (v345 == true);
                        size_t v347;
                        if (v346)
                        {
                            v347 = v322;
                        }
                        else
                        {
                            v347 = v320;
                        }

                        const float v350 = std::get<1>(state.m_atoms.m_entries[loop_v317]);
                        const float v360 = std::get<1>(state.m_atoms.m_entries[v347]);
                        const bool v368 = (v350 < v360);
                        bool v369;
                        if (v368)
                        {
                            v369 = true;
                        }
                        else
                        {
                            v369 = false;
                        }

                        const bool v370 = (v369 == true);
                        bool v392;
                        size_t v393;
                        if (v370)
                        {
                            const float v372 = std::get<0>(state.m_atoms.m_entries[loop_v317]);
                            const float v373 = std::get<1>(state.m_atoms.m_entries[loop_v317]);
                            const float v374 = std::get<2>(state.m_atoms.m_entries[loop_v317]);
                            const float v375 = std::get<3>(state.m_atoms.m_entries[loop_v317]);
                            const float v376 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v317]));
                            const size_t v377 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v317]));
                            const float v378 = std::get<5>(state.m_atoms.m_entries[loop_v317]);
                            const float v379 = std::get<6>(state.m_atoms.m_entries[loop_v317]);
                            const double v380 = std::get<7>(state.m_atoms.m_entries[loop_v317]);
                            const float v382 = std::get<0>(state.m_atoms.m_entries[v347]);
                            const float v383 = std::get<1>(state.m_atoms.m_entries[v347]);
                            const float v384 = std::get<2>(state.m_atoms.m_entries[v347]);
                            const float v385 = std::get<3>(state.m_atoms.m_entries[v347]);
                            const float v386 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v347]));
                            const size_t v387 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v347]));
                            const float v388 = std::get<5>(state.m_atoms.m_entries[v347]);
                            const float v389 = std::get<6>(state.m_atoms.m_entries[v347]);
                            const double v390 = std::get<7>(state.m_atoms.m_entries[v347]);
                            const size_t v391 = loop_v317;
                            std::get<0>(state.m_atoms.m_entries[v391]) = v382;
                            std::get<1>(state.m_atoms.m_entries[v391]) = v383;
                            std::get<2>(state.m_atoms.m_entries[v391]) = v384;
                            std::get<3>(state.m_atoms.m_entries[v391]) = v385;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v391])) = v386;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v391])) = v387;
                            std::get<5>(state.m_atoms.m_entries[v391]) = v388;
                            std::get<6>(state.m_atoms.m_entries[v391]) = v389;
                            std::get<7>(state.m_atoms.m_entries[v391]) = v390;
                            std::get<0>(state.m_atoms.m_entries[v347]) = v372;
                            std::get<1>(state.m_atoms.m_entries[v347]) = v373;
                            std::get<2>(state.m_atoms.m_entries[v347]) = v374;
                            std::get<3>(state.m_atoms.m_entries[v347]) = v375;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v347])) = v376;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v347])) = v377;
                            std::get<5>(state.m_atoms.m_entries[v347]) = v378;
                            std::get<6>(state.m_atoms.m_entries[v347]) = v379;
                            std::get<7>(state.m_atoms.m_entries[v347]) = v380;
                            v392 = false;
                            v393 = v347;
                        }
                        else
                        {
                            v392 = true;
                            v393 = loop_v317;
                        }

                        v440 = v392;
                        v441 = v393;
                    }
                    else
                    {
                        const float v396 = std::get<1>(state.m_atoms.m_entries[loop_v317]);
                        const float v406 = std::get<1>(state.m_atoms.m_entries[v320]);
                        const bool v414 = (v396 < v406);
                        bool v415;
                        if (v414)
                        {
                            v415 = true;
                        }
                        else
                        {
                            v415 = false;
                        }

                        const bool v416 = (v415 == true);
                        bool v438;
                        size_t v439;
                        if (v416)
                        {
                            const float v418 = std::get<0>(state.m_atoms.m_entries[loop_v317]);
                            const float v419 = std::get<1>(state.m_atoms.m_entries[loop_v317]);
                            const float v420 = std::get<2>(state.m_atoms.m_entries[loop_v317]);
                            const float v421 = std::get<3>(state.m_atoms.m_entries[loop_v317]);
                            const float v422 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v317]));
                            const size_t v423 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v317]));
                            const float v424 = std::get<5>(state.m_atoms.m_entries[loop_v317]);
                            const float v425 = std::get<6>(state.m_atoms.m_entries[loop_v317]);
                            const double v426 = std::get<7>(state.m_atoms.m_entries[loop_v317]);
                            const float v428 = std::get<0>(state.m_atoms.m_entries[v320]);
                            const float v429 = std::get<1>(state.m_atoms.m_entries[v320]);
                            const float v430 = std::get<2>(state.m_atoms.m_entries[v320]);
                            const float v431 = std::get<3>(state.m_atoms.m_entries[v320]);
                            const float v432 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v320]));
                            const size_t v433 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v320]));
                            const float v434 = std::get<5>(state.m_atoms.m_entries[v320]);
                            const float v435 = std::get<6>(state.m_atoms.m_entries[v320]);
                            const double v436 = std::get<7>(state.m_atoms.m_entries[v320]);
                            const size_t v437 = loop_v317;
                            std::get<0>(state.m_atoms.m_entries[v437]) = v428;
                            std::get<1>(state.m_atoms.m_entries[v437]) = v429;
                            std::get<2>(state.m_atoms.m_entries[v437]) = v430;
                            std::get<3>(state.m_atoms.m_entries[v437]) = v431;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v437])) = v432;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v437])) = v433;
                            std::get<5>(state.m_atoms.m_entries[v437]) = v434;
                            std::get<6>(state.m_atoms.m_entries[v437]) = v435;
                            std::get<7>(state.m_atoms.m_entries[v437]) = v436;
                            std::get<0>(state.m_atoms.m_entries[v320]) = v418;
                            std::get<1>(state.m_atoms.m_entries[v320]) = v419;
                            std::get<2>(state.m_atoms.m_entries[v320]) = v420;
                            std::get<3>(state.m_atoms.m_entries[v320]) = v421;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v320])) = v422;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v320])) = v423;
                            std::get<5>(state.m_atoms.m_entries[v320]) = v424;
                            std::get<6>(state.m_atoms.m_entries[v320]) = v425;
                            std::get<7>(state.m_atoms.m_entries[v320]) = v426;
                            v438 = false;
                            v439 = v320;
                        }
                        else
                        {
                            v438 = true;
                            v439 = loop_v317;
                        }

                        v440 = v438;
                        v441 = v439;
                    }

                    v442 = v440;
                    v443 = v441;
                }
                else
                {
                    v442 = true;
                    v443 = loop_v317;
                }

                loop_v317 = v443;
                if (v442)
                {
                    break;
                }
            }

        }

        struct loop_v444_Type
        {
        };

        [[maybe_unused]] loop_v444_Type loop_v444;
        for (std::size_t v445 = 0; v445 < v3; ++v445)
        {
            const size_t v446 = (static_cast<size_t>(v445) + static_cast<size_t>(1));
            const size_t v447 = (static_cast<size_t>(v3) - static_cast<size_t>(v446));
            const bool v448 = (0 < v447);
            if (v448)
            {
                const float v450 = std::get<0>(state.m_atoms.m_entries[0]);
                const float v451 = std::get<1>(state.m_atoms.m_entries[0]);
                const float v452 = std::get<2>(state.m_atoms.m_entries[0]);
                const float v453 = std::get<3>(state.m_atoms.m_entries[0]);
                const float v454 = std::get<0>(std::get<4>(state.m_atoms.m_entries[0]));
                const size_t v455 = std::get<1>(std::get<4>(state.m_atoms.m_entries[0]));
                const float v456 = std::get<5>(state.m_atoms.m_entries[0]);
                const float v457 = std::get<6>(state.m_atoms.m_entries[0]);
                const double v458 = std::get<7>(state.m_atoms.m_entries[0]);
                const float v460 = std::get<0>(state.m_atoms.m_entries[v447]);
                const float v461 = std::get<1>(state.m_atoms.m_entries[v447]);
                const float v462 = std::get<2>(state.m_atoms.m_entries[v447]);
                const float v463 = std::get<3>(state.m_atoms.m_entries[v447]);
                const float v464 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v447]));
                const size_t v465 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v447]));
                const float v466 = std::get<5>(state.m_atoms.m_entries[v447]);
                const float v467 = std::get<6>(state.m_atoms.m_entries[v447]);
                const double v468 = std::get<7>(state.m_atoms.m_entries[v447]);
                const size_t v469 = 0;
                std::get<0>(state.m_atoms.m_entries[v469]) = v460;
                std::get<1>(state.m_atoms.m_entries[v469]) = v461;
                std::get<2>(state.m_atoms.m_entries[v469]) = v462;
                std::get<3>(state.m_atoms.m_entries[v469]) = v463;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v469])) = v464;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v469])) = v465;
                std::get<5>(state.m_atoms.m_entries[v469]) = v466;
                std::get<6>(state.m_atoms.m_entries[v469]) = v467;
                std::get<7>(state.m_atoms.m_entries[v469]) = v468;
                std::get<0>(state.m_atoms.m_entries[v447]) = v450;
                std::get<1>(state.m_atoms.m_entries[v447]) = v451;
                std::get<2>(state.m_atoms.m_entries[v447]) = v452;
                std::get<3>(state.m_atoms.m_entries[v447]) = v453;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v447])) = v454;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v447])) = v455;
                std::get<5>(state.m_atoms.m_entries[v447]) = v456;
                std::get<6>(state.m_atoms.m_entries[v447]) = v457;
                std::get<7>(state.m_atoms.m_entries[v447]) = v458;
                [[maybe_unused]] size_t loop_v470;
                loop_v470 = 0;
                for (std::size_t v471 = 0; v471 < 12; ++v471)
                {
                    const size_t v472 = (static_cast<size_t>(loop_v470) * static_cast<size_t>(2));
                    const size_t v473 = (static_cast<size_t>(v472) + static_cast<size_t>(1));
                    const bool v474 = (v473 < v447);
                    bool v595;
                    size_t v596;
                    if (v474)
                    {
                        const size_t v475 = (static_cast<size_t>(v473) + static_cast<size_t>(1));
                        const bool v476 = (v475 < v447);
                        bool v593;
                        size_t v594;
                        if (v476)
                        {
                            const float v479 = std::get<1>(state.m_atoms.m_entries[v473]);
                            const float v489 = std::get<1>(state.m_atoms.m_entries[v475]);
                            const bool v497 = (v479 < v489);
                            bool v498;
                            if (v497)
                            {
                                v498 = true;
                            }
                            else
                            {
                                v498 = false;
                            }

                            const bool v499 = (v498 == true);
                            size_t v500;
                            if (v499)
                            {
                                v500 = v475;
                            }
                            else
                            {
                                v500 = v473;
                            }

                            const float v503 = std::get<1>(state.m_atoms.m_entries[loop_v470]);
                            const float v513 = std::get<1>(state.m_atoms.m_entries[v500]);
                            const bool v521 = (v503 < v513);
                            bool v522;
                            if (v521)
                            {
                                v522 = true;
                            }
                            else
                            {
                                v522 = false;
                            }

                            const bool v523 = (v522 == true);
                            bool v545;
                            size_t v546;
                            if (v523)
                            {
                                const float v525 = std::get<0>(state.m_atoms.m_entries[loop_v470]);
                                const float v526 = std::get<1>(state.m_atoms.m_entries[loop_v470]);
                                const float v527 = std::get<2>(state.m_atoms.m_entries[loop_v470]);
                                const float v528 = std::get<3>(state.m_atoms.m_entries[loop_v470]);
                                const float v529 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v470]));
                                const size_t v530 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v470]));
                                const float v531 = std::get<5>(state.m_atoms.m_entries[loop_v470]);
                                const float v532 = std::get<6>(state.m_atoms.m_entries[loop_v470]);
                                const double v533 = std::get<7>(state.m_atoms.m_entries[loop_v470]);
                                const float v535 = std::get<0>(state.m_atoms.m_entries[v500]);
                                const float v536 = std::get<1>(state.m_atoms.m_entries[v500]);
                                const float v537 = std::get<2>(state.m_atoms.m_entries[v500]);
                                const float v538 = std::get<3>(state.m_atoms.m_entries[v500]);
                                const float v539 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v500]));
                                const size_t v540 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v500]));
                                const float v541 = std::get<5>(state.m_atoms.m_entries[v500]);
                                const float v542 = std::get<6>(state.m_atoms.m_entries[v500]);
                                const double v543 = std::get<7>(state.m_atoms.m_entries[v500]);
                                const size_t v544 = loop_v470;
                                std::get<0>(state.m_atoms.m_entries[v544]) = v535;
                                std::get<1>(state.m_atoms.m_entries[v544]) = v536;
                                std::get<2>(state.m_atoms.m_entries[v544]) = v537;
                                std::get<3>(state.m_atoms.m_entries[v544]) = v538;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v544])) = v539;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v544])) = v540;
                                std::get<5>(state.m_atoms.m_entries[v544]) = v541;
                                std::get<6>(state.m_atoms.m_entries[v544]) = v542;
                                std::get<7>(state.m_atoms.m_entries[v544]) = v543;
                                std::get<0>(state.m_atoms.m_entries[v500]) = v525;
                                std::get<1>(state.m_atoms.m_entries[v500]) = v526;
                                std::get<2>(state.m_atoms.m_entries[v500]) = v527;
                                std::get<3>(state.m_atoms.m_entries[v500]) = v528;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v500])) = v529;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v500])) = v530;
                                std::get<5>(state.m_atoms.m_entries[v500]) = v531;
                                std::get<6>(state.m_atoms.m_entries[v500]) = v532;
                                std::get<7>(state.m_atoms.m_entries[v500]) = v533;
                                v545 = false;
                                v546 = v500;
                            }
                            else
                            {
                                v545 = true;
                                v546 = loop_v470;
                            }

                            v593 = v545;
                            v594 = v546;
                        }
                        else
                        {
                            const float v549 = std::get<1>(state.m_atoms.m_entries[loop_v470]);
                            const float v559 = std::get<1>(state.m_atoms.m_entries[v473]);
                            const bool v567 = (v549 < v559);
                            bool v568;
                            if (v567)
                            {
                                v568 = true;
                            }
                            else
                            {
                                v568 = false;
                            }

                            const bool v569 = (v568 == true);
                            bool v591;
                            size_t v592;
                            if (v569)
                            {
                                const float v571 = std::get<0>(state.m_atoms.m_entries[loop_v470]);
                                const float v572 = std::get<1>(state.m_atoms.m_entries[loop_v470]);
                                const float v573 = std::get<2>(state.m_atoms.m_entries[loop_v470]);
                                const float v574 = std::get<3>(state.m_atoms.m_entries[loop_v470]);
                                const float v575 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v470]));
                                const size_t v576 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v470]));
                                const float v577 = std::get<5>(state.m_atoms.m_entries[loop_v470]);
                                const float v578 = std::get<6>(state.m_atoms.m_entries[loop_v470]);
                                const double v579 = std::get<7>(state.m_atoms.m_entries[loop_v470]);
                                const float v581 = std::get<0>(state.m_atoms.m_entries[v473]);
                                const float v582 = std::get<1>(state.m_atoms.m_entries[v473]);
                                const float v583 = std::get<2>(state.m_atoms.m_entries[v473]);
                                const float v584 = std::get<3>(state.m_atoms.m_entries[v473]);
                                const float v585 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v473]));
                                const size_t v586 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v473]));
                                const float v587 = std::get<5>(state.m_atoms.m_entries[v473]);
                                const float v588 = std::get<6>(state.m_atoms.m_entries[v473]);
                                const double v589 = std::get<7>(state.m_atoms.m_entries[v473]);
                                const size_t v590 = loop_v470;
                                std::get<0>(state.m_atoms.m_entries[v590]) = v581;
                                std::get<1>(state.m_atoms.m_entries[v590]) = v582;
                                std::get<2>(state.m_atoms.m_entries[v590]) = v583;
                                std::get<3>(state.m_atoms.m_entries[v590]) = v584;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v590])) = v585;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v590])) = v586;
                                std::get<5>(state.m_atoms.m_entries[v590]) = v587;
                                std::get<6>(state.m_atoms.m_entries[v590]) = v588;
                                std::get<7>(state.m_atoms.m_entries[v590]) = v589;
                                std::get<0>(state.m_atoms.m_entries[v473]) = v571;
                                std::get<1>(state.m_atoms.m_entries[v473]) = v572;
                                std::get<2>(state.m_atoms.m_entries[v473]) = v573;
                                std::get<3>(state.m_atoms.m_entries[v473]) = v574;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v473])) = v575;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v473])) = v576;
                                std::get<5>(state.m_atoms.m_entries[v473]) = v577;
                                std::get<6>(state.m_atoms.m_entries[v473]) = v578;
                                std::get<7>(state.m_atoms.m_entries[v473]) = v579;
                                v591 = false;
                                v592 = v473;
                            }
                            else
                            {
                                v591 = true;
                                v592 = loop_v470;
                            }

                            v593 = v591;
                            v594 = v592;
                        }

                        v595 = v593;
                        v596 = v594;
                    }
                    else
                    {
                        v595 = true;
                        v596 = loop_v470;
                    }

                    loop_v470 = v596;
                    if (v595)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        struct loop_v597_Type
        {
        };

        [[maybe_unused]] loop_v597_Type loop_v597;
        for (std::size_t v598 = 0; v598 < v3; ++v598)
        {
            const float v600 = std::get<1>(state.m_atoms.m_entries[v598]);
            const float v603 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v598]));
            const size_t v604 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v598]));
            const float v606 = std::get<6>(state.m_atoms.m_entries[v598]);
            const double v608 = static_cast<double>(input.m_density[v604]);
            const bool v609 = (0x119799812dea11p-92 <= v608);
            double v611;
            if (v609)
            {
                const double v610 = static_cast<double>(input.m_density[v604]);
                v611 = v610;
            }
            else
            {
                v611 = 0x119799812dea11p-92;
            }

            const bool v612 = (v604 < 3);
            size_t v614;
            if (v612)
            {
                const size_t v613 = (static_cast<size_t>(v604) + static_cast<size_t>(1));
                v614 = v613;
            }
            else
            {
                v614 = 0;
            }

            const double v615 = static_cast<double>(input.m_density[v614]);
            const bool v616 = (0x119799812dea11p-92 <= v615);
            double v621;
            if (v616)
            {
                const bool v617 = (v604 < 3);
                size_t v619;
                if (v617)
                {
                    const size_t v618 = (static_cast<size_t>(v604) + static_cast<size_t>(1));
                    v619 = v618;
                }
                else
                {
                    v619 = 0;
                }

                const double v620 = static_cast<double>(input.m_density[v619]);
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
                const double v625 = static_cast<double>(v603);
                const double v626 = (v621 / v611);
                const double v627 = std::log(v626);
                const double v628 = (v625 * v627);
                const double v629 = std::exp(v628);
                const double v630 = (v611 * v629);
                const float v631 = static_cast<float>(v630);
                v632 = v631;
            }

            std::get<0>(state.m_matcher.m_atoms[v598]) = v600;
            std::get<1>(state.m_matcher.m_atoms[v598]) = v606;
            std::get<2>(state.m_matcher.m_atoms[v598]) = v632;
        }

        struct loop_v633_Type
        {
        };

        [[maybe_unused]] loop_v633_Type loop_v633;
        for (std::size_t v634 = 0; v634 < v2; ++v634)
        {
            const float v635 = std::get<0>(state.m_extraction.m_peaks.m_entries[v634]);
            const float v636 = std::get<1>(state.m_extraction.m_peaks.m_entries[v634]);
            const double v638 = static_cast<double>(v635);
            const double v639 = std::log2(v638);
            const float v640 = static_cast<float>(v639);
            std::get<0>(state.m_matcher.m_peaks[v634]) = v640;
            std::get<1>(state.m_matcher.m_peaks[v634]) = v636;
            const bool v641 = false;
            state.m_claimed[v634] = v641;
        }

        SpectralMatcher32::Input v642;
        v642.m_atoms = v3;
        v642.m_peaks = v2;
        SpectralMatcher32::Process(state.m_matcher, v642);
        struct loop_v643_Type
        {
        };

        [[maybe_unused]] loop_v643_Type loop_v643;
        for (std::size_t v644 = 0; v644 < v3; ++v644)
        {
            const float v645 = std::get<0>(state.m_atoms.m_entries[v644]);
            const float v646 = std::get<1>(state.m_atoms.m_entries[v644]);
            const float v648 = std::get<3>(state.m_atoms.m_entries[v644]);
            const float v649 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v644]));
            const size_t v650 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v644]));
            const float v651 = std::get<5>(state.m_atoms.m_entries[v644]);
            const float v652 = std::get<6>(state.m_atoms.m_entries[v644]);
            const double v653 = std::get<7>(state.m_atoms.m_entries[v644]);
            const size_t v654 = state.m_matcher.m_assignment[v644];
            const bool v655 = (v654 < v2);
            if (v655)
            {
                const float v656 = std::get<0>(state.m_extraction.m_peaks.m_entries[v654]);
                const float v657 = std::get<1>(state.m_extraction.m_peaks.m_entries[v654]);
                const float v658 = std::get<2>(state.m_extraction.m_peaks.m_entries[v654]);
                const float v659 = std::get<0>(state.m_matcher.m_peaks[v654]);
                const bool v660 = true;
                state.m_claimed[v654] = v660;
                const bool v661 = (v652 <= v657);
                float v728;
                float v729;
                float v730;
                float v731;
                size_t v732;
                if (v661)
                {
                    const float v662 = (v659 + 0xa00000p-20f);
                    const bool v663 = (v662 <= 0.0f);
                    float v718;
                    if (v663)
                    {
                        const double v664 = static_cast<double>(input.m_linearFrequency[0]);
                        const bool v665 = (0x119799812dea11p-92 <= v664);
                        double v667;
                        if (v665)
                        {
                            const double v666 = static_cast<double>(input.m_linearFrequency[0]);
                            v667 = v666;
                        }
                        else
                        {
                            v667 = 0x119799812dea11p-92;
                        }

                        const float v668 = static_cast<float>(v667);
                        v718 = v668;
                    }
                    else
                    {
                        const float v669 = (v659 + 0xa00000p-20f);
                        const bool v670 = (0xc00000p-21f < v669);
                        float v717;
                        if (v670)
                        {
                            const double v671 = static_cast<double>(input.m_linearFrequency[3]);
                            const bool v672 = (0x119799812dea11p-92 <= v671);
                            double v674;
                            if (v672)
                            {
                                const double v673 = static_cast<double>(input.m_linearFrequency[3]);
                                v674 = v673;
                            }
                            else
                            {
                                v674 = 0x119799812dea11p-92;
                            }

                            const float v675 = static_cast<float>(v674);
                            v717 = v675;
                        }
                        else
                        {
                            const float v676 = (v659 + 0xa00000p-20f);
                            const bool v677 = (v676 <= 0x800000p-22f);
                            float v690;
                            size_t v691;
                            if (v677)
                            {
                                const float v678 = (v659 + 0xa00000p-20f);
                                const float v679 = (v678 / 0x800000p-22f);
                                v690 = v679;
                                v691 = 0;
                            }
                            else
                            {
                                const float v680 = (v659 + 0xa00000p-20f);
                                const bool v681 = (v680 <= 0x800000p-21f);
                                float v688;
                                size_t v689;
                                if (v681)
                                {
                                    const float v682 = (v659 + 0xa00000p-20f);
                                    const float v683 = (v682 - 0x800000p-22f);
                                    const float v684 = (v683 / 0x800000p-22f);
                                    v688 = v684;
                                    v689 = 1;
                                }
                                else
                                {
                                    const float v685 = (v659 + 0xa00000p-20f);
                                    const float v686 = (v685 - 0x800000p-21f);
                                    const float v687 = (v686 / 0x800000p-22f);
                                    v688 = v687;
                                    v689 = 2;
                                }

                                v690 = v688;
                                v691 = v689;
                            }

                            const double v692 = static_cast<double>(input.m_linearFrequency[v691]);
                            const bool v693 = (0x119799812dea11p-92 <= v692);
                            double v695;
                            if (v693)
                            {
                                const double v694 = static_cast<double>(input.m_linearFrequency[v691]);
                                v695 = v694;
                            }
                            else
                            {
                                v695 = 0x119799812dea11p-92;
                            }

                            const bool v696 = (v691 < 3);
                            size_t v698;
                            if (v696)
                            {
                                const size_t v697 = (static_cast<size_t>(v691) + static_cast<size_t>(1));
                                v698 = v697;
                            }
                            else
                            {
                                v698 = 0;
                            }

                            const double v699 = static_cast<double>(input.m_linearFrequency[v698]);
                            const bool v700 = (0x119799812dea11p-92 <= v699);
                            double v705;
                            if (v700)
                            {
                                const bool v701 = (v691 < 3);
                                size_t v703;
                                if (v701)
                                {
                                    const size_t v702 = (static_cast<size_t>(v691) + static_cast<size_t>(1));
                                    v703 = v702;
                                }
                                else
                                {
                                    v703 = 0;
                                }

                                const double v704 = static_cast<double>(input.m_linearFrequency[v703]);
                                v705 = v704;
                            }
                            else
                            {
                                v705 = 0x119799812dea11p-92;
                            }

                            const bool v706 = (v695 == v705);
                            const bool v707 = (v706 == true);
                            float v716;
                            if (v707)
                            {
                                const float v708 = static_cast<float>(v695);
                                v716 = v708;
                            }
                            else
                            {
                                const double v709 = static_cast<double>(v690);
                                const double v710 = (v705 / v695);
                                const double v711 = std::log(v710);
                                const double v712 = (v709 * v711);
                                const double v713 = std::exp(v712);
                                const double v714 = (v695 * v713);
                                const float v715 = static_cast<float>(v714);
                                v716 = v715;
                            }

                            v717 = v716;
                        }

                        v718 = v717;
                    }

                    const float v719 = (v659 + 0xa00000p-20f);
                    const float v720 = (v719 * v718);
                    const float v721 = (v720 * 0x800000p-21f);
                    const float v722 = std::floor(v721);
                    const double v723 = static_cast<double>(v722);
                    const std::int64_t v724 = CodegenInteger::SaturatingFromFloat(v723);
                    const std::int64_t v725 = CodegenInteger::FloorMod(v724, static_cast<std::int64_t>(4LL));
                    const float v726 = (v721 - v722);
                    const size_t v727 = static_cast<size_t>(v725);
                    v728 = v656;
                    v729 = v659;
                    v730 = v658;
                    v731 = v726;
                    v732 = v727;
                }
                else
                {
                    v728 = v645;
                    v729 = v646;
                    v730 = v648;
                    v731 = v649;
                    v732 = v650;
                }

                const double v733 = static_cast<double>(input.m_portamento[v732]);
                const bool v734 = (0x119799812dea11p-92 <= v733);
                double v736;
                if (v734)
                {
                    const double v735 = static_cast<double>(input.m_portamento[v732]);
                    v736 = v735;
                }
                else
                {
                    v736 = 0x119799812dea11p-92;
                }

                const bool v737 = (v732 < 3);
                size_t v739;
                if (v737)
                {
                    const size_t v738 = (static_cast<size_t>(v732) + static_cast<size_t>(1));
                    v739 = v738;
                }
                else
                {
                    v739 = 0;
                }

                const double v740 = static_cast<double>(input.m_portamento[v739]);
                const bool v741 = (0x119799812dea11p-92 <= v740);
                double v746;
                if (v741)
                {
                    const bool v742 = (v732 < 3);
                    size_t v744;
                    if (v742)
                    {
                        const size_t v743 = (static_cast<size_t>(v732) + static_cast<size_t>(1));
                        v744 = v743;
                    }
                    else
                    {
                        v744 = 0;
                    }

                    const double v745 = static_cast<double>(input.m_portamento[v744]);
                    v746 = v745;
                }
                else
                {
                    v746 = 0x119799812dea11p-92;
                }

                const bool v747 = (v736 == v746);
                const bool v748 = (v747 == true);
                float v757;
                if (v748)
                {
                    const float v749 = static_cast<float>(v736);
                    v757 = v749;
                }
                else
                {
                    const double v750 = static_cast<double>(v731);
                    const double v751 = (v746 / v736);
                    const double v752 = std::log(v751);
                    const double v753 = (v750 * v752);
                    const double v754 = std::exp(v753);
                    const double v755 = (v736 * v754);
                    const float v756 = static_cast<float>(v755);
                    v757 = v756;
                }

                const float v758 = (v728 - v651);
                const float v759 = (v757 * v758);
                const float v760 = (v651 + v759);
                const bool v761 = (v652 < v657);
                float v812;
                if (v761)
                {
                    const double v762 = static_cast<double>(input.m_attack[v732]);
                    const bool v763 = (0x119799812dea11p-92 <= v762);
                    double v765;
                    if (v763)
                    {
                        const double v764 = static_cast<double>(input.m_attack[v732]);
                        v765 = v764;
                    }
                    else
                    {
                        v765 = 0x119799812dea11p-92;
                    }

                    const bool v766 = (v732 < 3);
                    size_t v768;
                    if (v766)
                    {
                        const size_t v767 = (static_cast<size_t>(v732) + static_cast<size_t>(1));
                        v768 = v767;
                    }
                    else
                    {
                        v768 = 0;
                    }

                    const double v769 = static_cast<double>(input.m_attack[v768]);
                    const bool v770 = (0x119799812dea11p-92 <= v769);
                    double v775;
                    if (v770)
                    {
                        const bool v771 = (v732 < 3);
                        size_t v773;
                        if (v771)
                        {
                            const size_t v772 = (static_cast<size_t>(v732) + static_cast<size_t>(1));
                            v773 = v772;
                        }
                        else
                        {
                            v773 = 0;
                        }

                        const double v774 = static_cast<double>(input.m_attack[v773]);
                        v775 = v774;
                    }
                    else
                    {
                        v775 = 0x119799812dea11p-92;
                    }

                    const bool v776 = (v765 == v775);
                    const bool v777 = (v776 == true);
                    float v786;
                    if (v777)
                    {
                        const float v778 = static_cast<float>(v765);
                        v786 = v778;
                    }
                    else
                    {
                        const double v779 = static_cast<double>(v731);
                        const double v780 = (v775 / v765);
                        const double v781 = std::log(v780);
                        const double v782 = (v779 * v781);
                        const double v783 = std::exp(v782);
                        const double v784 = (v765 * v783);
                        const float v785 = static_cast<float>(v784);
                        v786 = v785;
                    }

                    v812 = v786;
                }
                else
                {
                    const double v787 = static_cast<double>(input.m_decay[v732]);
                    const bool v788 = (0x119799812dea11p-92 <= v787);
                    double v790;
                    if (v788)
                    {
                        const double v789 = static_cast<double>(input.m_decay[v732]);
                        v790 = v789;
                    }
                    else
                    {
                        v790 = 0x119799812dea11p-92;
                    }

                    const bool v791 = (v732 < 3);
                    size_t v793;
                    if (v791)
                    {
                        const size_t v792 = (static_cast<size_t>(v732) + static_cast<size_t>(1));
                        v793 = v792;
                    }
                    else
                    {
                        v793 = 0;
                    }

                    const double v794 = static_cast<double>(input.m_decay[v793]);
                    const bool v795 = (0x119799812dea11p-92 <= v794);
                    double v800;
                    if (v795)
                    {
                        const bool v796 = (v732 < 3);
                        size_t v798;
                        if (v796)
                        {
                            const size_t v797 = (static_cast<size_t>(v732) + static_cast<size_t>(1));
                            v798 = v797;
                        }
                        else
                        {
                            v798 = 0;
                        }

                        const double v799 = static_cast<double>(input.m_decay[v798]);
                        v800 = v799;
                    }
                    else
                    {
                        v800 = 0x119799812dea11p-92;
                    }

                    const bool v801 = (v790 == v800);
                    const bool v802 = (v801 == true);
                    float v811;
                    if (v802)
                    {
                        const float v803 = static_cast<float>(v790);
                        v811 = v803;
                    }
                    else
                    {
                        const double v804 = static_cast<double>(v731);
                        const double v805 = (v800 / v790);
                        const double v806 = std::log(v805);
                        const double v807 = (v804 * v806);
                        const double v808 = std::exp(v807);
                        const double v809 = (v790 * v808);
                        const float v810 = static_cast<float>(v809);
                        v811 = v810;
                    }

                    v812 = v811;
                }

                const float v813 = (v657 - v652);
                const float v814 = (v812 * v813);
                const float v815 = (v652 + v814);
                std::get<0>(state.m_atoms.m_entries[v644]) = v728;
                std::get<1>(state.m_atoms.m_entries[v644]) = v729;
                std::get<2>(state.m_atoms.m_entries[v644]) = v657;
                std::get<3>(state.m_atoms.m_entries[v644]) = v730;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v644])) = v731;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v644])) = v732;
                std::get<5>(state.m_atoms.m_entries[v644]) = v760;
                std::get<6>(state.m_atoms.m_entries[v644]) = v815;
                std::get<7>(state.m_atoms.m_entries[v644]) = v653;
            }
            else
            {
                const float v816 = std::get<2>(state.m_matcher.m_atoms[v644]);
                const float v817 = (v646 + v816);
                struct loop_v818_Type
                {
                    bool m_fst;
                    size_t m_snd;
                };

                [[maybe_unused]] loop_v818_Type loop_v818;
                loop_v818.m_fst = false;
                loop_v818.m_snd = 0;
                for (std::size_t v819 = 0; v819 < v2; ++v819)
                {
                    const bool v820 = (loop_v818.m_snd < 256);
                    bool v850;
                    bool v851;
                    size_t v852;
                    if (v820)
                    {
                        const float v821 = std::get<0>(state.m_matcher.m_peaks[loop_v818.m_snd]);
                        const float v822 = std::get<1>(state.m_matcher.m_peaks[loop_v818.m_snd]);
                        const bool v823 = (v817 < v821);
                        bool v847;
                        bool v848;
                        size_t v849;
                        if (v823)
                        {
                            v847 = true;
                            v848 = false;
                            v849 = loop_v818.m_snd;
                        }
                        else
                        {
                            const float v824 = (v821 - v646);
                            const bool v825 = (v824 < 0.0f);
                            float v827;
                            if (v825)
                            {
                                const float v826 = (-v824);
                                v827 = v826;
                            }
                            else
                            {
                                v827 = v824;
                            }

                            const bool v828 = (v816 < v827);
                            bool v829;
                            if (v828)
                            {
                                v829 = true;
                            }
                            else
                            {
                                v829 = false;
                            }

                            bool v833;
                            if (v829)
                            {
                                v833 = true;
                            }
                            else
                            {
                                const float v830 = (v822 / v652);
                                const bool v831 = (v830 < 0x83126fp-33f);
                                bool v832;
                                if (v831)
                                {
                                    v832 = true;
                                }
                                else
                                {
                                    v832 = false;
                                }

                                v833 = v832;
                            }

                            const bool v834 = (v833 == true);
                            float v841;
                            if (v834)
                            {
                                const float v835 = (-1.0f);
                                v841 = v835;
                            }
                            else
                            {
                                const bool v836 = (v816 <= 0.0f);
                                float v840;
                                if (v836)
                                {
                                    v840 = v822;
                                }
                                else
                                {
                                    const float v837 = (v827 / v816);
                                    const float v838 = (1.0f - v837);
                                    const float v839 = (v822 * v838);
                                    v840 = v839;
                                }

                                v841 = v840;
                            }

                            const bool v842 = (v652 < v841);
                            bool v844;
                            bool v845;
                            size_t v846;
                            if (v842)
                            {
                                v844 = true;
                                v845 = true;
                                v846 = loop_v818.m_snd;
                            }
                            else
                            {
                                const size_t v843 = (static_cast<size_t>(loop_v818.m_snd) + static_cast<size_t>(1));
                                v844 = false;
                                v845 = false;
                                v846 = v843;
                            }

                            v847 = v844;
                            v848 = v845;
                            v849 = v846;
                        }

                        v850 = v847;
                        v851 = v848;
                        v852 = v849;
                    }
                    else
                    {
                        v850 = true;
                        v851 = false;
                        v852 = loop_v818.m_snd;
                    }

                    loop_v818.m_fst = v851;
                    loop_v818.m_snd = v852;
                    if (v850)
                    {
                        break;
                    }
                }

                const bool v853 = (loop_v818.m_fst == true);
                float v910;
                float v911;
                if (v853)
                {
                    v910 = v651;
                    v911 = 0.0f;
                }
                else
                {
                    const double v854 = static_cast<double>(input.m_portamento[v650]);
                    const bool v855 = (0x119799812dea11p-92 <= v854);
                    double v857;
                    if (v855)
                    {
                        const double v856 = static_cast<double>(input.m_portamento[v650]);
                        v857 = v856;
                    }
                    else
                    {
                        v857 = 0x119799812dea11p-92;
                    }

                    const bool v858 = (v650 < 3);
                    size_t v860;
                    if (v858)
                    {
                        const size_t v859 = (static_cast<size_t>(v650) + static_cast<size_t>(1));
                        v860 = v859;
                    }
                    else
                    {
                        v860 = 0;
                    }

                    const double v861 = static_cast<double>(input.m_portamento[v860]);
                    const bool v862 = (0x119799812dea11p-92 <= v861);
                    double v867;
                    if (v862)
                    {
                        const bool v863 = (v650 < 3);
                        size_t v865;
                        if (v863)
                        {
                            const size_t v864 = (static_cast<size_t>(v650) + static_cast<size_t>(1));
                            v865 = v864;
                        }
                        else
                        {
                            v865 = 0;
                        }

                        const double v866 = static_cast<double>(input.m_portamento[v865]);
                        v867 = v866;
                    }
                    else
                    {
                        v867 = 0x119799812dea11p-92;
                    }

                    const bool v868 = (v857 == v867);
                    const bool v869 = (v868 == true);
                    float v878;
                    if (v869)
                    {
                        const float v870 = static_cast<float>(v857);
                        v878 = v870;
                    }
                    else
                    {
                        const double v871 = static_cast<double>(v649);
                        const double v872 = (v867 / v857);
                        const double v873 = std::log(v872);
                        const double v874 = (v871 * v873);
                        const double v875 = std::exp(v874);
                        const double v876 = (v857 * v875);
                        const float v877 = static_cast<float>(v876);
                        v878 = v877;
                    }

                    const float v879 = (v645 - v651);
                    const float v880 = (v878 * v879);
                    const float v881 = (v651 + v880);
                    const double v882 = static_cast<double>(input.m_decay[v650]);
                    const bool v883 = (0x119799812dea11p-92 <= v882);
                    double v885;
                    if (v883)
                    {
                        const double v884 = static_cast<double>(input.m_decay[v650]);
                        v885 = v884;
                    }
                    else
                    {
                        v885 = 0x119799812dea11p-92;
                    }

                    const bool v886 = (v650 < 3);
                    size_t v888;
                    if (v886)
                    {
                        const size_t v887 = (static_cast<size_t>(v650) + static_cast<size_t>(1));
                        v888 = v887;
                    }
                    else
                    {
                        v888 = 0;
                    }

                    const double v889 = static_cast<double>(input.m_decay[v888]);
                    const bool v890 = (0x119799812dea11p-92 <= v889);
                    double v895;
                    if (v890)
                    {
                        const bool v891 = (v650 < 3);
                        size_t v893;
                        if (v891)
                        {
                            const size_t v892 = (static_cast<size_t>(v650) + static_cast<size_t>(1));
                            v893 = v892;
                        }
                        else
                        {
                            v893 = 0;
                        }

                        const double v894 = static_cast<double>(input.m_decay[v893]);
                        v895 = v894;
                    }
                    else
                    {
                        v895 = 0x119799812dea11p-92;
                    }

                    const bool v896 = (v885 == v895);
                    const bool v897 = (v896 == true);
                    float v906;
                    if (v897)
                    {
                        const float v898 = static_cast<float>(v885);
                        v906 = v898;
                    }
                    else
                    {
                        const double v899 = static_cast<double>(v649);
                        const double v900 = (v895 / v885);
                        const double v901 = std::log(v900);
                        const double v902 = (v899 * v901);
                        const double v903 = std::exp(v902);
                        const double v904 = (v885 * v903);
                        const float v905 = static_cast<float>(v904);
                        v906 = v905;
                    }

                    const float v907 = (0.0f - v652);
                    const float v908 = (v906 * v907);
                    const float v909 = (v652 + v908);
                    v910 = v881;
                    v911 = v909;
                }

                const float v912 = 0.0f;
                std::get<0>(state.m_atoms.m_entries[v644]) = v645;
                std::get<1>(state.m_atoms.m_entries[v644]) = v646;
                std::get<2>(state.m_atoms.m_entries[v644]) = v912;
                std::get<3>(state.m_atoms.m_entries[v644]) = v648;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v644])) = v649;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v644])) = v650;
                std::get<5>(state.m_atoms.m_entries[v644]) = v910;
                std::get<6>(state.m_atoms.m_entries[v644]) = v911;
                std::get<7>(state.m_atoms.m_entries[v644]) = v653;
            }

        }

        [[maybe_unused]] size_t loop_v913;
        loop_v913 = v3;
        for (std::size_t v914 = 0; v914 < v2; ++v914)
        {
            const float v915 = std::get<0>(state.m_extraction.m_peaks.m_entries[v914]);
            const float v916 = std::get<1>(state.m_extraction.m_peaks.m_entries[v914]);
            const float v917 = std::get<2>(state.m_extraction.m_peaks.m_entries[v914]);
            const bool v918 = state.m_claimed[v914];
            const bool v919 = !v918;
            bool v922;
            if (v919)
            {
                const bool v920 = (0xa7c5acp-40f <= v916);
                bool v921;
                if (v920)
                {
                    v921 = true;
                }
                else
                {
                    v921 = false;
                }

                v922 = v921;
            }
            else
            {
                v922 = false;
            }

            const bool v923 = (v922 == true);
            size_t v1054;
            if (v923)
            {
                const bool v924 = (loop_v913 < 512);
                size_t v1053;
                if (v924)
                {
                    const float v925 = std::get<0>(state.m_matcher.m_peaks[v914]);
                    const float v926 = (v925 + 0xa00000p-20f);
                    const bool v927 = (v926 <= 0.0f);
                    float v982;
                    if (v927)
                    {
                        const double v928 = static_cast<double>(input.m_linearFrequency[0]);
                        const bool v929 = (0x119799812dea11p-92 <= v928);
                        double v931;
                        if (v929)
                        {
                            const double v930 = static_cast<double>(input.m_linearFrequency[0]);
                            v931 = v930;
                        }
                        else
                        {
                            v931 = 0x119799812dea11p-92;
                        }

                        const float v932 = static_cast<float>(v931);
                        v982 = v932;
                    }
                    else
                    {
                        const float v933 = (v925 + 0xa00000p-20f);
                        const bool v934 = (0xc00000p-21f < v933);
                        float v981;
                        if (v934)
                        {
                            const double v935 = static_cast<double>(input.m_linearFrequency[3]);
                            const bool v936 = (0x119799812dea11p-92 <= v935);
                            double v938;
                            if (v936)
                            {
                                const double v937 = static_cast<double>(input.m_linearFrequency[3]);
                                v938 = v937;
                            }
                            else
                            {
                                v938 = 0x119799812dea11p-92;
                            }

                            const float v939 = static_cast<float>(v938);
                            v981 = v939;
                        }
                        else
                        {
                            const float v940 = (v925 + 0xa00000p-20f);
                            const bool v941 = (v940 <= 0x800000p-22f);
                            float v954;
                            size_t v955;
                            if (v941)
                            {
                                const float v942 = (v925 + 0xa00000p-20f);
                                const float v943 = (v942 / 0x800000p-22f);
                                v954 = v943;
                                v955 = 0;
                            }
                            else
                            {
                                const float v944 = (v925 + 0xa00000p-20f);
                                const bool v945 = (v944 <= 0x800000p-21f);
                                float v952;
                                size_t v953;
                                if (v945)
                                {
                                    const float v946 = (v925 + 0xa00000p-20f);
                                    const float v947 = (v946 - 0x800000p-22f);
                                    const float v948 = (v947 / 0x800000p-22f);
                                    v952 = v948;
                                    v953 = 1;
                                }
                                else
                                {
                                    const float v949 = (v925 + 0xa00000p-20f);
                                    const float v950 = (v949 - 0x800000p-21f);
                                    const float v951 = (v950 / 0x800000p-22f);
                                    v952 = v951;
                                    v953 = 2;
                                }

                                v954 = v952;
                                v955 = v953;
                            }

                            const double v956 = static_cast<double>(input.m_linearFrequency[v955]);
                            const bool v957 = (0x119799812dea11p-92 <= v956);
                            double v959;
                            if (v957)
                            {
                                const double v958 = static_cast<double>(input.m_linearFrequency[v955]);
                                v959 = v958;
                            }
                            else
                            {
                                v959 = 0x119799812dea11p-92;
                            }

                            const bool v960 = (v955 < 3);
                            size_t v962;
                            if (v960)
                            {
                                const size_t v961 = (static_cast<size_t>(v955) + static_cast<size_t>(1));
                                v962 = v961;
                            }
                            else
                            {
                                v962 = 0;
                            }

                            const double v963 = static_cast<double>(input.m_linearFrequency[v962]);
                            const bool v964 = (0x119799812dea11p-92 <= v963);
                            double v969;
                            if (v964)
                            {
                                const bool v965 = (v955 < 3);
                                size_t v967;
                                if (v965)
                                {
                                    const size_t v966 = (static_cast<size_t>(v955) + static_cast<size_t>(1));
                                    v967 = v966;
                                }
                                else
                                {
                                    v967 = 0;
                                }

                                const double v968 = static_cast<double>(input.m_linearFrequency[v967]);
                                v969 = v968;
                            }
                            else
                            {
                                v969 = 0x119799812dea11p-92;
                            }

                            const bool v970 = (v959 == v969);
                            const bool v971 = (v970 == true);
                            float v980;
                            if (v971)
                            {
                                const float v972 = static_cast<float>(v959);
                                v980 = v972;
                            }
                            else
                            {
                                const double v973 = static_cast<double>(v954);
                                const double v974 = (v969 / v959);
                                const double v975 = std::log(v974);
                                const double v976 = (v973 * v975);
                                const double v977 = std::exp(v976);
                                const double v978 = (v959 * v977);
                                const float v979 = static_cast<float>(v978);
                                v980 = v979;
                            }

                            v981 = v980;
                        }

                        v982 = v981;
                    }

                    const float v983 = (v925 + 0xa00000p-20f);
                    const float v984 = (v983 * v982);
                    const float v985 = (v984 * 0x800000p-21f);
                    const float v986 = std::floor(v985);
                    const double v987 = static_cast<double>(v986);
                    const std::int64_t v988 = CodegenInteger::SaturatingFromFloat(v987);
                    const std::int64_t v989 = CodegenInteger::FloorMod(v988, static_cast<std::int64_t>(4LL));
                    const float v990 = (v985 - v986);
                    const size_t v991 = static_cast<size_t>(v989);
                    const double v992 = static_cast<double>(input.m_attack[v991]);
                    const bool v993 = (0x119799812dea11p-92 <= v992);
                    double v995;
                    if (v993)
                    {
                        const double v994 = static_cast<double>(input.m_attack[v991]);
                        v995 = v994;
                    }
                    else
                    {
                        v995 = 0x119799812dea11p-92;
                    }

                    const bool v996 = (v991 < 3);
                    size_t v998;
                    if (v996)
                    {
                        const size_t v997 = (static_cast<size_t>(v991) + static_cast<size_t>(1));
                        v998 = v997;
                    }
                    else
                    {
                        v998 = 0;
                    }

                    const double v999 = static_cast<double>(input.m_attack[v998]);
                    const bool v1000 = (0x119799812dea11p-92 <= v999);
                    double v1005;
                    if (v1000)
                    {
                        const bool v1001 = (v991 < 3);
                        size_t v1003;
                        if (v1001)
                        {
                            const size_t v1002 = (static_cast<size_t>(v991) + static_cast<size_t>(1));
                            v1003 = v1002;
                        }
                        else
                        {
                            v1003 = 0;
                        }

                        const double v1004 = static_cast<double>(input.m_attack[v1003]);
                        v1005 = v1004;
                    }
                    else
                    {
                        v1005 = 0x119799812dea11p-92;
                    }

                    const bool v1006 = (v995 == v1005);
                    const bool v1007 = (v1006 == true);
                    float v1016;
                    if (v1007)
                    {
                        const float v1008 = static_cast<float>(v995);
                        v1016 = v1008;
                    }
                    else
                    {
                        const double v1009 = static_cast<double>(v990);
                        const double v1010 = (v1005 / v995);
                        const double v1011 = std::log(v1010);
                        const double v1012 = (v1009 * v1011);
                        const double v1013 = std::exp(v1012);
                        const double v1014 = (v995 * v1013);
                        const float v1015 = static_cast<float>(v1014);
                        v1016 = v1015;
                    }

                    const float v1017 = (v916 - 0.0f);
                    const float v1018 = (v1016 * v1017);
                    const float v1019 = (0.0f + v1018);
                    const bool v1020 = (0xa7c5acp-40f <= v1019);
                    float v1049;
                    if (v1020)
                    {
                        const double v1021 = static_cast<double>(input.m_attack[v991]);
                        const bool v1022 = (0x119799812dea11p-92 <= v1021);
                        double v1024;
                        if (v1022)
                        {
                            const double v1023 = static_cast<double>(input.m_attack[v991]);
                            v1024 = v1023;
                        }
                        else
                        {
                            v1024 = 0x119799812dea11p-92;
                        }

                        const bool v1025 = (v991 < 3);
                        size_t v1027;
                        if (v1025)
                        {
                            const size_t v1026 = (static_cast<size_t>(v991) + static_cast<size_t>(1));
                            v1027 = v1026;
                        }
                        else
                        {
                            v1027 = 0;
                        }

                        const double v1028 = static_cast<double>(input.m_attack[v1027]);
                        const bool v1029 = (0x119799812dea11p-92 <= v1028);
                        double v1034;
                        if (v1029)
                        {
                            const bool v1030 = (v991 < 3);
                            size_t v1032;
                            if (v1030)
                            {
                                const size_t v1031 = (static_cast<size_t>(v991) + static_cast<size_t>(1));
                                v1032 = v1031;
                            }
                            else
                            {
                                v1032 = 0;
                            }

                            const double v1033 = static_cast<double>(input.m_attack[v1032]);
                            v1034 = v1033;
                        }
                        else
                        {
                            v1034 = 0x119799812dea11p-92;
                        }

                        const bool v1035 = (v1024 == v1034);
                        const bool v1036 = (v1035 == true);
                        float v1045;
                        if (v1036)
                        {
                            const float v1037 = static_cast<float>(v1024);
                            v1045 = v1037;
                        }
                        else
                        {
                            const double v1038 = static_cast<double>(v990);
                            const double v1039 = (v1034 / v1024);
                            const double v1040 = std::log(v1039);
                            const double v1041 = (v1038 * v1040);
                            const double v1042 = std::exp(v1041);
                            const double v1043 = (v1024 * v1042);
                            const float v1044 = static_cast<float>(v1043);
                            v1045 = v1044;
                        }

                        const float v1046 = (v916 - 0.0f);
                        const float v1047 = (v1045 * v1046);
                        const float v1048 = (0.0f + v1047);
                        v1049 = v1048;
                    }
                    else
                    {
                        v1049 = 0xa7c5acp-40f;
                    }

                    const size_t v1050 = loop_v913;
                    const double v1051 = 0.0;
                    std::get<0>(state.m_atoms.m_entries[v1050]) = v915;
                    std::get<1>(state.m_atoms.m_entries[v1050]) = v925;
                    std::get<2>(state.m_atoms.m_entries[v1050]) = v916;
                    std::get<3>(state.m_atoms.m_entries[v1050]) = v917;
                    std::get<0>(std::get<4>(state.m_atoms.m_entries[v1050])) = v990;
                    std::get<1>(std::get<4>(state.m_atoms.m_entries[v1050])) = v991;
                    std::get<5>(state.m_atoms.m_entries[v1050]) = v915;
                    std::get<6>(state.m_atoms.m_entries[v1050]) = v1049;
                    std::get<7>(state.m_atoms.m_entries[v1050]) = v1051;
                    const size_t v1052 = (static_cast<size_t>(loop_v913) + static_cast<size_t>(1));
                    v1053 = v1052;
                }
                else
                {
                    v1053 = loop_v913;
                }

                v1054 = v1053;
            }
            else
            {
                v1054 = loop_v913;
            }

            loop_v913 = v1054;
        }

        const size_t v1055 = (static_cast<size_t>(loop_v913) / static_cast<size_t>(2));
        struct loop_v1056_Type
        {
        };

        [[maybe_unused]] loop_v1056_Type loop_v1056;
        for (std::size_t v1057 = 0; v1057 < v1055; ++v1057)
        {
            const size_t v1058 = (static_cast<size_t>(v1057) + static_cast<size_t>(1));
            const size_t v1059 = (static_cast<size_t>(v1055) - static_cast<size_t>(v1058));
            [[maybe_unused]] size_t loop_v1060;
            loop_v1060 = v1059;
            for (std::size_t v1061 = 0; v1061 < 12; ++v1061)
            {
                const size_t v1062 = (static_cast<size_t>(loop_v1060) * static_cast<size_t>(2));
                const size_t v1063 = (static_cast<size_t>(v1062) + static_cast<size_t>(1));
                const bool v1064 = (v1063 < loop_v913);
                bool v1209;
                size_t v1210;
                if (v1064)
                {
                    const size_t v1065 = (static_cast<size_t>(v1063) + static_cast<size_t>(1));
                    const bool v1066 = (v1065 < loop_v913);
                    bool v1207;
                    size_t v1208;
                    if (v1066)
                    {
                        const float v1075 = std::get<6>(state.m_atoms.m_entries[v1063]);
                        const float v1085 = std::get<6>(state.m_atoms.m_entries[v1065]);
                        const double v1087 = static_cast<double>(v1075);
                        const bool v1088 = std::isfinite(v1087);
                        const bool v1089 = (v1088 == true);
                        bool v1096;
                        if (v1089)
                        {
                            const double v1090 = static_cast<double>(v1085);
                            const bool v1091 = std::isfinite(v1090);
                            const bool v1092 = !v1091;
                            bool v1095;
                            if (v1092)
                            {
                                v1095 = true;
                            }
                            else
                            {
                                const bool v1093 = (v1085 < v1075);
                                bool v1094;
                                if (v1093)
                                {
                                    v1094 = true;
                                }
                                else
                                {
                                    v1094 = false;
                                }

                                v1095 = v1094;
                            }

                            v1096 = v1095;
                        }
                        else
                        {
                            v1096 = false;
                        }

                        const bool v1097 = (v1096 == true);
                        size_t v1098;
                        if (v1097)
                        {
                            v1098 = v1065;
                        }
                        else
                        {
                            v1098 = v1063;
                        }

                        const float v1107 = std::get<6>(state.m_atoms.m_entries[loop_v1060]);
                        const float v1117 = std::get<6>(state.m_atoms.m_entries[v1098]);
                        const double v1119 = static_cast<double>(v1107);
                        const bool v1120 = std::isfinite(v1119);
                        const bool v1121 = (v1120 == true);
                        bool v1128;
                        if (v1121)
                        {
                            const double v1122 = static_cast<double>(v1117);
                            const bool v1123 = std::isfinite(v1122);
                            const bool v1124 = !v1123;
                            bool v1127;
                            if (v1124)
                            {
                                v1127 = true;
                            }
                            else
                            {
                                const bool v1125 = (v1117 < v1107);
                                bool v1126;
                                if (v1125)
                                {
                                    v1126 = true;
                                }
                                else
                                {
                                    v1126 = false;
                                }

                                v1127 = v1126;
                            }

                            v1128 = v1127;
                        }
                        else
                        {
                            v1128 = false;
                        }

                        const bool v1129 = (v1128 == true);
                        bool v1151;
                        size_t v1152;
                        if (v1129)
                        {
                            const float v1131 = std::get<0>(state.m_atoms.m_entries[loop_v1060]);
                            const float v1132 = std::get<1>(state.m_atoms.m_entries[loop_v1060]);
                            const float v1133 = std::get<2>(state.m_atoms.m_entries[loop_v1060]);
                            const float v1134 = std::get<3>(state.m_atoms.m_entries[loop_v1060]);
                            const float v1135 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1060]));
                            const size_t v1136 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1060]));
                            const float v1137 = std::get<5>(state.m_atoms.m_entries[loop_v1060]);
                            const float v1138 = std::get<6>(state.m_atoms.m_entries[loop_v1060]);
                            const double v1139 = std::get<7>(state.m_atoms.m_entries[loop_v1060]);
                            const float v1141 = std::get<0>(state.m_atoms.m_entries[v1098]);
                            const float v1142 = std::get<1>(state.m_atoms.m_entries[v1098]);
                            const float v1143 = std::get<2>(state.m_atoms.m_entries[v1098]);
                            const float v1144 = std::get<3>(state.m_atoms.m_entries[v1098]);
                            const float v1145 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1098]));
                            const size_t v1146 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1098]));
                            const float v1147 = std::get<5>(state.m_atoms.m_entries[v1098]);
                            const float v1148 = std::get<6>(state.m_atoms.m_entries[v1098]);
                            const double v1149 = std::get<7>(state.m_atoms.m_entries[v1098]);
                            const size_t v1150 = loop_v1060;
                            std::get<0>(state.m_atoms.m_entries[v1150]) = v1141;
                            std::get<1>(state.m_atoms.m_entries[v1150]) = v1142;
                            std::get<2>(state.m_atoms.m_entries[v1150]) = v1143;
                            std::get<3>(state.m_atoms.m_entries[v1150]) = v1144;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1150])) = v1145;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1150])) = v1146;
                            std::get<5>(state.m_atoms.m_entries[v1150]) = v1147;
                            std::get<6>(state.m_atoms.m_entries[v1150]) = v1148;
                            std::get<7>(state.m_atoms.m_entries[v1150]) = v1149;
                            std::get<0>(state.m_atoms.m_entries[v1098]) = v1131;
                            std::get<1>(state.m_atoms.m_entries[v1098]) = v1132;
                            std::get<2>(state.m_atoms.m_entries[v1098]) = v1133;
                            std::get<3>(state.m_atoms.m_entries[v1098]) = v1134;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1098])) = v1135;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1098])) = v1136;
                            std::get<5>(state.m_atoms.m_entries[v1098]) = v1137;
                            std::get<6>(state.m_atoms.m_entries[v1098]) = v1138;
                            std::get<7>(state.m_atoms.m_entries[v1098]) = v1139;
                            v1151 = false;
                            v1152 = v1098;
                        }
                        else
                        {
                            v1151 = true;
                            v1152 = loop_v1060;
                        }

                        v1207 = v1151;
                        v1208 = v1152;
                    }
                    else
                    {
                        const float v1161 = std::get<6>(state.m_atoms.m_entries[loop_v1060]);
                        const float v1171 = std::get<6>(state.m_atoms.m_entries[v1063]);
                        const double v1173 = static_cast<double>(v1161);
                        const bool v1174 = std::isfinite(v1173);
                        const bool v1175 = (v1174 == true);
                        bool v1182;
                        if (v1175)
                        {
                            const double v1176 = static_cast<double>(v1171);
                            const bool v1177 = std::isfinite(v1176);
                            const bool v1178 = !v1177;
                            bool v1181;
                            if (v1178)
                            {
                                v1181 = true;
                            }
                            else
                            {
                                const bool v1179 = (v1171 < v1161);
                                bool v1180;
                                if (v1179)
                                {
                                    v1180 = true;
                                }
                                else
                                {
                                    v1180 = false;
                                }

                                v1181 = v1180;
                            }

                            v1182 = v1181;
                        }
                        else
                        {
                            v1182 = false;
                        }

                        const bool v1183 = (v1182 == true);
                        bool v1205;
                        size_t v1206;
                        if (v1183)
                        {
                            const float v1185 = std::get<0>(state.m_atoms.m_entries[loop_v1060]);
                            const float v1186 = std::get<1>(state.m_atoms.m_entries[loop_v1060]);
                            const float v1187 = std::get<2>(state.m_atoms.m_entries[loop_v1060]);
                            const float v1188 = std::get<3>(state.m_atoms.m_entries[loop_v1060]);
                            const float v1189 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1060]));
                            const size_t v1190 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1060]));
                            const float v1191 = std::get<5>(state.m_atoms.m_entries[loop_v1060]);
                            const float v1192 = std::get<6>(state.m_atoms.m_entries[loop_v1060]);
                            const double v1193 = std::get<7>(state.m_atoms.m_entries[loop_v1060]);
                            const float v1195 = std::get<0>(state.m_atoms.m_entries[v1063]);
                            const float v1196 = std::get<1>(state.m_atoms.m_entries[v1063]);
                            const float v1197 = std::get<2>(state.m_atoms.m_entries[v1063]);
                            const float v1198 = std::get<3>(state.m_atoms.m_entries[v1063]);
                            const float v1199 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1063]));
                            const size_t v1200 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1063]));
                            const float v1201 = std::get<5>(state.m_atoms.m_entries[v1063]);
                            const float v1202 = std::get<6>(state.m_atoms.m_entries[v1063]);
                            const double v1203 = std::get<7>(state.m_atoms.m_entries[v1063]);
                            const size_t v1204 = loop_v1060;
                            std::get<0>(state.m_atoms.m_entries[v1204]) = v1195;
                            std::get<1>(state.m_atoms.m_entries[v1204]) = v1196;
                            std::get<2>(state.m_atoms.m_entries[v1204]) = v1197;
                            std::get<3>(state.m_atoms.m_entries[v1204]) = v1198;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1204])) = v1199;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1204])) = v1200;
                            std::get<5>(state.m_atoms.m_entries[v1204]) = v1201;
                            std::get<6>(state.m_atoms.m_entries[v1204]) = v1202;
                            std::get<7>(state.m_atoms.m_entries[v1204]) = v1203;
                            std::get<0>(state.m_atoms.m_entries[v1063]) = v1185;
                            std::get<1>(state.m_atoms.m_entries[v1063]) = v1186;
                            std::get<2>(state.m_atoms.m_entries[v1063]) = v1187;
                            std::get<3>(state.m_atoms.m_entries[v1063]) = v1188;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1063])) = v1189;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1063])) = v1190;
                            std::get<5>(state.m_atoms.m_entries[v1063]) = v1191;
                            std::get<6>(state.m_atoms.m_entries[v1063]) = v1192;
                            std::get<7>(state.m_atoms.m_entries[v1063]) = v1193;
                            v1205 = false;
                            v1206 = v1063;
                        }
                        else
                        {
                            v1205 = true;
                            v1206 = loop_v1060;
                        }

                        v1207 = v1205;
                        v1208 = v1206;
                    }

                    v1209 = v1207;
                    v1210 = v1208;
                }
                else
                {
                    v1209 = true;
                    v1210 = loop_v1060;
                }

                loop_v1060 = v1210;
                if (v1209)
                {
                    break;
                }
            }

        }

        const size_t v1211 = loop_v913;
        struct loop_v1212_Type
        {
        };

        [[maybe_unused]] loop_v1212_Type loop_v1212;
        for (std::size_t v1213 = 0; v1213 < v1211; ++v1213)
        {
            const size_t v1214 = (static_cast<size_t>(v1213) + static_cast<size_t>(1));
            const size_t v1215 = (static_cast<size_t>(loop_v913) - static_cast<size_t>(v1214));
            const bool v1216 = (0 < v1215);
            if (v1216)
            {
                const float v1218 = std::get<0>(state.m_atoms.m_entries[0]);
                const float v1219 = std::get<1>(state.m_atoms.m_entries[0]);
                const float v1220 = std::get<2>(state.m_atoms.m_entries[0]);
                const float v1221 = std::get<3>(state.m_atoms.m_entries[0]);
                const float v1222 = std::get<0>(std::get<4>(state.m_atoms.m_entries[0]));
                const size_t v1223 = std::get<1>(std::get<4>(state.m_atoms.m_entries[0]));
                const float v1224 = std::get<5>(state.m_atoms.m_entries[0]);
                const float v1225 = std::get<6>(state.m_atoms.m_entries[0]);
                const double v1226 = std::get<7>(state.m_atoms.m_entries[0]);
                const float v1228 = std::get<0>(state.m_atoms.m_entries[v1215]);
                const float v1229 = std::get<1>(state.m_atoms.m_entries[v1215]);
                const float v1230 = std::get<2>(state.m_atoms.m_entries[v1215]);
                const float v1231 = std::get<3>(state.m_atoms.m_entries[v1215]);
                const float v1232 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1215]));
                const size_t v1233 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1215]));
                const float v1234 = std::get<5>(state.m_atoms.m_entries[v1215]);
                const float v1235 = std::get<6>(state.m_atoms.m_entries[v1215]);
                const double v1236 = std::get<7>(state.m_atoms.m_entries[v1215]);
                const size_t v1237 = 0;
                std::get<0>(state.m_atoms.m_entries[v1237]) = v1228;
                std::get<1>(state.m_atoms.m_entries[v1237]) = v1229;
                std::get<2>(state.m_atoms.m_entries[v1237]) = v1230;
                std::get<3>(state.m_atoms.m_entries[v1237]) = v1231;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1237])) = v1232;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1237])) = v1233;
                std::get<5>(state.m_atoms.m_entries[v1237]) = v1234;
                std::get<6>(state.m_atoms.m_entries[v1237]) = v1235;
                std::get<7>(state.m_atoms.m_entries[v1237]) = v1236;
                std::get<0>(state.m_atoms.m_entries[v1215]) = v1218;
                std::get<1>(state.m_atoms.m_entries[v1215]) = v1219;
                std::get<2>(state.m_atoms.m_entries[v1215]) = v1220;
                std::get<3>(state.m_atoms.m_entries[v1215]) = v1221;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1215])) = v1222;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1215])) = v1223;
                std::get<5>(state.m_atoms.m_entries[v1215]) = v1224;
                std::get<6>(state.m_atoms.m_entries[v1215]) = v1225;
                std::get<7>(state.m_atoms.m_entries[v1215]) = v1226;
                [[maybe_unused]] size_t loop_v1238;
                loop_v1238 = 0;
                for (std::size_t v1239 = 0; v1239 < 12; ++v1239)
                {
                    const size_t v1240 = (static_cast<size_t>(loop_v1238) * static_cast<size_t>(2));
                    const size_t v1241 = (static_cast<size_t>(v1240) + static_cast<size_t>(1));
                    const bool v1242 = (v1241 < v1215);
                    bool v1387;
                    size_t v1388;
                    if (v1242)
                    {
                        const size_t v1243 = (static_cast<size_t>(v1241) + static_cast<size_t>(1));
                        const bool v1244 = (v1243 < v1215);
                        bool v1385;
                        size_t v1386;
                        if (v1244)
                        {
                            const float v1253 = std::get<6>(state.m_atoms.m_entries[v1241]);
                            const float v1263 = std::get<6>(state.m_atoms.m_entries[v1243]);
                            const double v1265 = static_cast<double>(v1253);
                            const bool v1266 = std::isfinite(v1265);
                            const bool v1267 = (v1266 == true);
                            bool v1274;
                            if (v1267)
                            {
                                const double v1268 = static_cast<double>(v1263);
                                const bool v1269 = std::isfinite(v1268);
                                const bool v1270 = !v1269;
                                bool v1273;
                                if (v1270)
                                {
                                    v1273 = true;
                                }
                                else
                                {
                                    const bool v1271 = (v1263 < v1253);
                                    bool v1272;
                                    if (v1271)
                                    {
                                        v1272 = true;
                                    }
                                    else
                                    {
                                        v1272 = false;
                                    }

                                    v1273 = v1272;
                                }

                                v1274 = v1273;
                            }
                            else
                            {
                                v1274 = false;
                            }

                            const bool v1275 = (v1274 == true);
                            size_t v1276;
                            if (v1275)
                            {
                                v1276 = v1243;
                            }
                            else
                            {
                                v1276 = v1241;
                            }

                            const float v1285 = std::get<6>(state.m_atoms.m_entries[loop_v1238]);
                            const float v1295 = std::get<6>(state.m_atoms.m_entries[v1276]);
                            const double v1297 = static_cast<double>(v1285);
                            const bool v1298 = std::isfinite(v1297);
                            const bool v1299 = (v1298 == true);
                            bool v1306;
                            if (v1299)
                            {
                                const double v1300 = static_cast<double>(v1295);
                                const bool v1301 = std::isfinite(v1300);
                                const bool v1302 = !v1301;
                                bool v1305;
                                if (v1302)
                                {
                                    v1305 = true;
                                }
                                else
                                {
                                    const bool v1303 = (v1295 < v1285);
                                    bool v1304;
                                    if (v1303)
                                    {
                                        v1304 = true;
                                    }
                                    else
                                    {
                                        v1304 = false;
                                    }

                                    v1305 = v1304;
                                }

                                v1306 = v1305;
                            }
                            else
                            {
                                v1306 = false;
                            }

                            const bool v1307 = (v1306 == true);
                            bool v1329;
                            size_t v1330;
                            if (v1307)
                            {
                                const float v1309 = std::get<0>(state.m_atoms.m_entries[loop_v1238]);
                                const float v1310 = std::get<1>(state.m_atoms.m_entries[loop_v1238]);
                                const float v1311 = std::get<2>(state.m_atoms.m_entries[loop_v1238]);
                                const float v1312 = std::get<3>(state.m_atoms.m_entries[loop_v1238]);
                                const float v1313 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1238]));
                                const size_t v1314 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1238]));
                                const float v1315 = std::get<5>(state.m_atoms.m_entries[loop_v1238]);
                                const float v1316 = std::get<6>(state.m_atoms.m_entries[loop_v1238]);
                                const double v1317 = std::get<7>(state.m_atoms.m_entries[loop_v1238]);
                                const float v1319 = std::get<0>(state.m_atoms.m_entries[v1276]);
                                const float v1320 = std::get<1>(state.m_atoms.m_entries[v1276]);
                                const float v1321 = std::get<2>(state.m_atoms.m_entries[v1276]);
                                const float v1322 = std::get<3>(state.m_atoms.m_entries[v1276]);
                                const float v1323 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1276]));
                                const size_t v1324 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1276]));
                                const float v1325 = std::get<5>(state.m_atoms.m_entries[v1276]);
                                const float v1326 = std::get<6>(state.m_atoms.m_entries[v1276]);
                                const double v1327 = std::get<7>(state.m_atoms.m_entries[v1276]);
                                const size_t v1328 = loop_v1238;
                                std::get<0>(state.m_atoms.m_entries[v1328]) = v1319;
                                std::get<1>(state.m_atoms.m_entries[v1328]) = v1320;
                                std::get<2>(state.m_atoms.m_entries[v1328]) = v1321;
                                std::get<3>(state.m_atoms.m_entries[v1328]) = v1322;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1328])) = v1323;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1328])) = v1324;
                                std::get<5>(state.m_atoms.m_entries[v1328]) = v1325;
                                std::get<6>(state.m_atoms.m_entries[v1328]) = v1326;
                                std::get<7>(state.m_atoms.m_entries[v1328]) = v1327;
                                std::get<0>(state.m_atoms.m_entries[v1276]) = v1309;
                                std::get<1>(state.m_atoms.m_entries[v1276]) = v1310;
                                std::get<2>(state.m_atoms.m_entries[v1276]) = v1311;
                                std::get<3>(state.m_atoms.m_entries[v1276]) = v1312;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1276])) = v1313;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1276])) = v1314;
                                std::get<5>(state.m_atoms.m_entries[v1276]) = v1315;
                                std::get<6>(state.m_atoms.m_entries[v1276]) = v1316;
                                std::get<7>(state.m_atoms.m_entries[v1276]) = v1317;
                                v1329 = false;
                                v1330 = v1276;
                            }
                            else
                            {
                                v1329 = true;
                                v1330 = loop_v1238;
                            }

                            v1385 = v1329;
                            v1386 = v1330;
                        }
                        else
                        {
                            const float v1339 = std::get<6>(state.m_atoms.m_entries[loop_v1238]);
                            const float v1349 = std::get<6>(state.m_atoms.m_entries[v1241]);
                            const double v1351 = static_cast<double>(v1339);
                            const bool v1352 = std::isfinite(v1351);
                            const bool v1353 = (v1352 == true);
                            bool v1360;
                            if (v1353)
                            {
                                const double v1354 = static_cast<double>(v1349);
                                const bool v1355 = std::isfinite(v1354);
                                const bool v1356 = !v1355;
                                bool v1359;
                                if (v1356)
                                {
                                    v1359 = true;
                                }
                                else
                                {
                                    const bool v1357 = (v1349 < v1339);
                                    bool v1358;
                                    if (v1357)
                                    {
                                        v1358 = true;
                                    }
                                    else
                                    {
                                        v1358 = false;
                                    }

                                    v1359 = v1358;
                                }

                                v1360 = v1359;
                            }
                            else
                            {
                                v1360 = false;
                            }

                            const bool v1361 = (v1360 == true);
                            bool v1383;
                            size_t v1384;
                            if (v1361)
                            {
                                const float v1363 = std::get<0>(state.m_atoms.m_entries[loop_v1238]);
                                const float v1364 = std::get<1>(state.m_atoms.m_entries[loop_v1238]);
                                const float v1365 = std::get<2>(state.m_atoms.m_entries[loop_v1238]);
                                const float v1366 = std::get<3>(state.m_atoms.m_entries[loop_v1238]);
                                const float v1367 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1238]));
                                const size_t v1368 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1238]));
                                const float v1369 = std::get<5>(state.m_atoms.m_entries[loop_v1238]);
                                const float v1370 = std::get<6>(state.m_atoms.m_entries[loop_v1238]);
                                const double v1371 = std::get<7>(state.m_atoms.m_entries[loop_v1238]);
                                const float v1373 = std::get<0>(state.m_atoms.m_entries[v1241]);
                                const float v1374 = std::get<1>(state.m_atoms.m_entries[v1241]);
                                const float v1375 = std::get<2>(state.m_atoms.m_entries[v1241]);
                                const float v1376 = std::get<3>(state.m_atoms.m_entries[v1241]);
                                const float v1377 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1241]));
                                const size_t v1378 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1241]));
                                const float v1379 = std::get<5>(state.m_atoms.m_entries[v1241]);
                                const float v1380 = std::get<6>(state.m_atoms.m_entries[v1241]);
                                const double v1381 = std::get<7>(state.m_atoms.m_entries[v1241]);
                                const size_t v1382 = loop_v1238;
                                std::get<0>(state.m_atoms.m_entries[v1382]) = v1373;
                                std::get<1>(state.m_atoms.m_entries[v1382]) = v1374;
                                std::get<2>(state.m_atoms.m_entries[v1382]) = v1375;
                                std::get<3>(state.m_atoms.m_entries[v1382]) = v1376;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1382])) = v1377;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1382])) = v1378;
                                std::get<5>(state.m_atoms.m_entries[v1382]) = v1379;
                                std::get<6>(state.m_atoms.m_entries[v1382]) = v1380;
                                std::get<7>(state.m_atoms.m_entries[v1382]) = v1381;
                                std::get<0>(state.m_atoms.m_entries[v1241]) = v1363;
                                std::get<1>(state.m_atoms.m_entries[v1241]) = v1364;
                                std::get<2>(state.m_atoms.m_entries[v1241]) = v1365;
                                std::get<3>(state.m_atoms.m_entries[v1241]) = v1366;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1241])) = v1367;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1241])) = v1368;
                                std::get<5>(state.m_atoms.m_entries[v1241]) = v1369;
                                std::get<6>(state.m_atoms.m_entries[v1241]) = v1370;
                                std::get<7>(state.m_atoms.m_entries[v1241]) = v1371;
                                v1383 = false;
                                v1384 = v1241;
                            }
                            else
                            {
                                v1383 = true;
                                v1384 = loop_v1238;
                            }

                            v1385 = v1383;
                            v1386 = v1384;
                        }

                        v1387 = v1385;
                        v1388 = v1386;
                    }
                    else
                    {
                        v1387 = true;
                        v1388 = loop_v1238;
                    }

                    loop_v1238 = v1388;
                    if (v1387)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const bool v1389 = (loop_v913 < input.m_budget);
        size_t v1390;
        if (v1389)
        {
            v1390 = loop_v913;
        }
        else
        {
            v1390 = input.m_budget;
        }

        [[maybe_unused]] size_t loop_v1391;
        loop_v1391 = 0;
        for (std::size_t v1392 = 0; v1392 < v1390; ++v1392)
        {
            const bool v1393 = (loop_v1391 < 256);
            bool v1412;
            size_t v1413;
            if (v1393)
            {
                const float v1401 = std::get<6>(state.m_atoms.m_entries[loop_v1391]);
                const double v1403 = static_cast<double>(v1401);
                const bool v1404 = std::isfinite(v1403);
                bool v1407;
                if (v1404)
                {
                    const bool v1405 = (0xa7c5acp-40f <= v1401);
                    bool v1406;
                    if (v1405)
                    {
                        v1406 = true;
                    }
                    else
                    {
                        v1406 = false;
                    }

                    v1407 = v1406;
                }
                else
                {
                    v1407 = false;
                }

                const bool v1408 = (v1407 == true);
                bool v1410;
                size_t v1411;
                if (v1408)
                {
                    const size_t v1409 = (static_cast<size_t>(loop_v1391) + static_cast<size_t>(1));
                    v1410 = false;
                    v1411 = v1409;
                }
                else
                {
                    v1410 = true;
                    v1411 = loop_v1391;
                }

                v1412 = v1410;
                v1413 = v1411;
            }
            else
            {
                v1412 = true;
                v1413 = loop_v1391;
            }

            loop_v1391 = v1413;
            if (v1412)
            {
                break;
            }
        }

        const size_t v1414 = loop_v1391;
        state.m_count = v1414;
    }

};
