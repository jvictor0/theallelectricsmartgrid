#pragma once

// Generated from DSP.SpectralModel.track. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "SpectralMatcher32.hpp"
struct SpectralTracking32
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
        const size_t v9 = state.m_extraction.m_count;
        const bool v21 = (v9 < input.m_budget);
        size_t v22;
        if (v21)
        {
            v22 = v9;
        }
        else
        {
            v22 = input.m_budget;
        }

        const size_t v40 = state.m_count;
        const bool v44 = (input.m_budget < v9);
        size_t v45;
        if (v44)
        {
            v45 = v9;
        }
        else
        {
            v45 = 0;
        }

        const size_t v46 = (static_cast<size_t>(v45) / static_cast<size_t>(2));
        struct loop_v47_Type
        {
        };

        [[maybe_unused]] loop_v47_Type loop_v47;
        for (std::size_t v48 = 0; v48 < v46; ++v48)
        {
            const size_t v49 = (static_cast<size_t>(v48) + static_cast<size_t>(1));
            const size_t v50 = (static_cast<size_t>(v46) - static_cast<size_t>(v49));
            [[maybe_unused]] size_t loop_v51;
            loop_v51 = v50;
            for (std::size_t v52 = 0; v52 < 12; ++v52)
            {
                const size_t v53 = (static_cast<size_t>(loop_v51) * static_cast<size_t>(2));
                const size_t v54 = (static_cast<size_t>(v53) + static_cast<size_t>(1));
                const bool v55 = (v54 < v45);
                bool v116;
                size_t v117;
                if (v55)
                {
                    const size_t v56 = (static_cast<size_t>(v54) + static_cast<size_t>(1));
                    const bool v57 = (v56 < v45);
                    bool v114;
                    size_t v115;
                    if (v57)
                    {
                        const float v60 = std::get<1>(state.m_extraction.m_peaks.m_entries[v54]);
                        const float v64 = std::get<1>(state.m_extraction.m_peaks.m_entries[v56]);
                        const bool v66 = (v64 < v60);
                        bool v67;
                        if (v66)
                        {
                            v67 = true;
                        }
                        else
                        {
                            v67 = false;
                        }

                        const bool v68 = (v67 == true);
                        size_t v69;
                        if (v68)
                        {
                            v69 = v56;
                        }
                        else
                        {
                            v69 = v54;
                        }

                        const float v72 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v51]);
                        const float v76 = std::get<1>(state.m_extraction.m_peaks.m_entries[v69]);
                        const bool v78 = (v76 < v72);
                        bool v79;
                        if (v78)
                        {
                            v79 = true;
                        }
                        else
                        {
                            v79 = false;
                        }

                        const bool v80 = (v79 == true);
                        bool v90;
                        size_t v91;
                        if (v80)
                        {
                            const float v82 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v51]);
                            const float v83 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v51]);
                            const float v84 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v51]);
                            const float v86 = std::get<0>(state.m_extraction.m_peaks.m_entries[v69]);
                            const float v87 = std::get<1>(state.m_extraction.m_peaks.m_entries[v69]);
                            const float v88 = std::get<2>(state.m_extraction.m_peaks.m_entries[v69]);
                            const size_t v89 = loop_v51;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v89]) = v86;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v89]) = v87;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v89]) = v88;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v69]) = v82;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v69]) = v83;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v69]) = v84;
                            v90 = false;
                            v91 = v69;
                        }
                        else
                        {
                            v90 = true;
                            v91 = loop_v51;
                        }

                        v114 = v90;
                        v115 = v91;
                    }
                    else
                    {
                        const float v94 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v51]);
                        const float v98 = std::get<1>(state.m_extraction.m_peaks.m_entries[v54]);
                        const bool v100 = (v98 < v94);
                        bool v101;
                        if (v100)
                        {
                            v101 = true;
                        }
                        else
                        {
                            v101 = false;
                        }

                        const bool v102 = (v101 == true);
                        bool v112;
                        size_t v113;
                        if (v102)
                        {
                            const float v104 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v51]);
                            const float v105 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v51]);
                            const float v106 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v51]);
                            const float v108 = std::get<0>(state.m_extraction.m_peaks.m_entries[v54]);
                            const float v109 = std::get<1>(state.m_extraction.m_peaks.m_entries[v54]);
                            const float v110 = std::get<2>(state.m_extraction.m_peaks.m_entries[v54]);
                            const size_t v111 = loop_v51;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v111]) = v108;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v111]) = v109;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v111]) = v110;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v54]) = v104;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v54]) = v105;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v54]) = v106;
                            v112 = false;
                            v113 = v54;
                        }
                        else
                        {
                            v112 = true;
                            v113 = loop_v51;
                        }

                        v114 = v112;
                        v115 = v113;
                    }

                    v116 = v114;
                    v117 = v115;
                }
                else
                {
                    v116 = true;
                    v117 = loop_v51;
                }

                loop_v51 = v117;
                if (v116)
                {
                    break;
                }
            }

        }

        struct loop_v118_Type
        {
        };

        [[maybe_unused]] loop_v118_Type loop_v118;
        for (std::size_t v119 = 0; v119 < v45; ++v119)
        {
            const size_t v120 = (static_cast<size_t>(v119) + static_cast<size_t>(1));
            const size_t v121 = (static_cast<size_t>(v45) - static_cast<size_t>(v120));
            const bool v122 = (0 < v121);
            if (v122)
            {
                const float v124 = std::get<0>(state.m_extraction.m_peaks.m_entries[0]);
                const float v125 = std::get<1>(state.m_extraction.m_peaks.m_entries[0]);
                const float v126 = std::get<2>(state.m_extraction.m_peaks.m_entries[0]);
                const float v128 = std::get<0>(state.m_extraction.m_peaks.m_entries[v121]);
                const float v129 = std::get<1>(state.m_extraction.m_peaks.m_entries[v121]);
                const float v130 = std::get<2>(state.m_extraction.m_peaks.m_entries[v121]);
                const size_t v131 = 0;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v131]) = v128;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v131]) = v129;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v131]) = v130;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v121]) = v124;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v121]) = v125;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v121]) = v126;
                [[maybe_unused]] size_t loop_v132;
                loop_v132 = 0;
                for (std::size_t v133 = 0; v133 < 12; ++v133)
                {
                    const size_t v134 = (static_cast<size_t>(loop_v132) * static_cast<size_t>(2));
                    const size_t v135 = (static_cast<size_t>(v134) + static_cast<size_t>(1));
                    const bool v136 = (v135 < v121);
                    bool v197;
                    size_t v198;
                    if (v136)
                    {
                        const size_t v137 = (static_cast<size_t>(v135) + static_cast<size_t>(1));
                        const bool v138 = (v137 < v121);
                        bool v195;
                        size_t v196;
                        if (v138)
                        {
                            const float v141 = std::get<1>(state.m_extraction.m_peaks.m_entries[v135]);
                            const float v145 = std::get<1>(state.m_extraction.m_peaks.m_entries[v137]);
                            const bool v147 = (v145 < v141);
                            bool v148;
                            if (v147)
                            {
                                v148 = true;
                            }
                            else
                            {
                                v148 = false;
                            }

                            const bool v149 = (v148 == true);
                            size_t v150;
                            if (v149)
                            {
                                v150 = v137;
                            }
                            else
                            {
                                v150 = v135;
                            }

                            const float v153 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v132]);
                            const float v157 = std::get<1>(state.m_extraction.m_peaks.m_entries[v150]);
                            const bool v159 = (v157 < v153);
                            bool v160;
                            if (v159)
                            {
                                v160 = true;
                            }
                            else
                            {
                                v160 = false;
                            }

                            const bool v161 = (v160 == true);
                            bool v171;
                            size_t v172;
                            if (v161)
                            {
                                const float v163 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v132]);
                                const float v164 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v132]);
                                const float v165 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v132]);
                                const float v167 = std::get<0>(state.m_extraction.m_peaks.m_entries[v150]);
                                const float v168 = std::get<1>(state.m_extraction.m_peaks.m_entries[v150]);
                                const float v169 = std::get<2>(state.m_extraction.m_peaks.m_entries[v150]);
                                const size_t v170 = loop_v132;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v170]) = v167;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v170]) = v168;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v170]) = v169;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v150]) = v163;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v150]) = v164;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v150]) = v165;
                                v171 = false;
                                v172 = v150;
                            }
                            else
                            {
                                v171 = true;
                                v172 = loop_v132;
                            }

                            v195 = v171;
                            v196 = v172;
                        }
                        else
                        {
                            const float v175 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v132]);
                            const float v179 = std::get<1>(state.m_extraction.m_peaks.m_entries[v135]);
                            const bool v181 = (v179 < v175);
                            bool v182;
                            if (v181)
                            {
                                v182 = true;
                            }
                            else
                            {
                                v182 = false;
                            }

                            const bool v183 = (v182 == true);
                            bool v193;
                            size_t v194;
                            if (v183)
                            {
                                const float v185 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v132]);
                                const float v186 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v132]);
                                const float v187 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v132]);
                                const float v189 = std::get<0>(state.m_extraction.m_peaks.m_entries[v135]);
                                const float v190 = std::get<1>(state.m_extraction.m_peaks.m_entries[v135]);
                                const float v191 = std::get<2>(state.m_extraction.m_peaks.m_entries[v135]);
                                const size_t v192 = loop_v132;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v192]) = v189;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v192]) = v190;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v192]) = v191;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v135]) = v185;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v135]) = v186;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v135]) = v187;
                                v193 = false;
                                v194 = v135;
                            }
                            else
                            {
                                v193 = true;
                                v194 = loop_v132;
                            }

                            v195 = v193;
                            v196 = v194;
                        }

                        v197 = v195;
                        v198 = v196;
                    }
                    else
                    {
                        v197 = true;
                        v198 = loop_v132;
                    }

                    loop_v132 = v198;
                    if (v197)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v199 = (static_cast<size_t>(v22) / static_cast<size_t>(2));
        struct loop_v200_Type
        {
        };

        [[maybe_unused]] loop_v200_Type loop_v200;
        for (std::size_t v201 = 0; v201 < v199; ++v201)
        {
            const size_t v202 = (static_cast<size_t>(v201) + static_cast<size_t>(1));
            const size_t v203 = (static_cast<size_t>(v199) - static_cast<size_t>(v202));
            [[maybe_unused]] size_t loop_v204;
            loop_v204 = v203;
            for (std::size_t v205 = 0; v205 < 12; ++v205)
            {
                const size_t v206 = (static_cast<size_t>(loop_v204) * static_cast<size_t>(2));
                const size_t v207 = (static_cast<size_t>(v206) + static_cast<size_t>(1));
                const bool v208 = (v207 < v22);
                bool v269;
                size_t v270;
                if (v208)
                {
                    const size_t v209 = (static_cast<size_t>(v207) + static_cast<size_t>(1));
                    const bool v210 = (v209 < v22);
                    bool v267;
                    size_t v268;
                    if (v210)
                    {
                        const float v212 = std::get<0>(state.m_extraction.m_peaks.m_entries[v207]);
                        const float v216 = std::get<0>(state.m_extraction.m_peaks.m_entries[v209]);
                        const bool v219 = (v212 < v216);
                        bool v220;
                        if (v219)
                        {
                            v220 = true;
                        }
                        else
                        {
                            v220 = false;
                        }

                        const bool v221 = (v220 == true);
                        size_t v222;
                        if (v221)
                        {
                            v222 = v209;
                        }
                        else
                        {
                            v222 = v207;
                        }

                        const float v224 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v204]);
                        const float v228 = std::get<0>(state.m_extraction.m_peaks.m_entries[v222]);
                        const bool v231 = (v224 < v228);
                        bool v232;
                        if (v231)
                        {
                            v232 = true;
                        }
                        else
                        {
                            v232 = false;
                        }

                        const bool v233 = (v232 == true);
                        bool v243;
                        size_t v244;
                        if (v233)
                        {
                            const float v235 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v204]);
                            const float v236 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v204]);
                            const float v237 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v204]);
                            const float v239 = std::get<0>(state.m_extraction.m_peaks.m_entries[v222]);
                            const float v240 = std::get<1>(state.m_extraction.m_peaks.m_entries[v222]);
                            const float v241 = std::get<2>(state.m_extraction.m_peaks.m_entries[v222]);
                            const size_t v242 = loop_v204;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v242]) = v239;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v242]) = v240;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v242]) = v241;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v222]) = v235;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v222]) = v236;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v222]) = v237;
                            v243 = false;
                            v244 = v222;
                        }
                        else
                        {
                            v243 = true;
                            v244 = loop_v204;
                        }

                        v267 = v243;
                        v268 = v244;
                    }
                    else
                    {
                        const float v246 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v204]);
                        const float v250 = std::get<0>(state.m_extraction.m_peaks.m_entries[v207]);
                        const bool v253 = (v246 < v250);
                        bool v254;
                        if (v253)
                        {
                            v254 = true;
                        }
                        else
                        {
                            v254 = false;
                        }

                        const bool v255 = (v254 == true);
                        bool v265;
                        size_t v266;
                        if (v255)
                        {
                            const float v257 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v204]);
                            const float v258 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v204]);
                            const float v259 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v204]);
                            const float v261 = std::get<0>(state.m_extraction.m_peaks.m_entries[v207]);
                            const float v262 = std::get<1>(state.m_extraction.m_peaks.m_entries[v207]);
                            const float v263 = std::get<2>(state.m_extraction.m_peaks.m_entries[v207]);
                            const size_t v264 = loop_v204;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v264]) = v261;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v264]) = v262;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v264]) = v263;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v207]) = v257;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v207]) = v258;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v207]) = v259;
                            v265 = false;
                            v266 = v207;
                        }
                        else
                        {
                            v265 = true;
                            v266 = loop_v204;
                        }

                        v267 = v265;
                        v268 = v266;
                    }

                    v269 = v267;
                    v270 = v268;
                }
                else
                {
                    v269 = true;
                    v270 = loop_v204;
                }

                loop_v204 = v270;
                if (v269)
                {
                    break;
                }
            }

        }

        struct loop_v271_Type
        {
        };

        [[maybe_unused]] loop_v271_Type loop_v271;
        for (std::size_t v272 = 0; v272 < v22; ++v272)
        {
            const size_t v273 = (static_cast<size_t>(v272) + static_cast<size_t>(1));
            const size_t v274 = (static_cast<size_t>(v22) - static_cast<size_t>(v273));
            const bool v275 = (0 < v274);
            if (v275)
            {
                const float v277 = std::get<0>(state.m_extraction.m_peaks.m_entries[0]);
                const float v278 = std::get<1>(state.m_extraction.m_peaks.m_entries[0]);
                const float v279 = std::get<2>(state.m_extraction.m_peaks.m_entries[0]);
                const float v281 = std::get<0>(state.m_extraction.m_peaks.m_entries[v274]);
                const float v282 = std::get<1>(state.m_extraction.m_peaks.m_entries[v274]);
                const float v283 = std::get<2>(state.m_extraction.m_peaks.m_entries[v274]);
                const size_t v284 = 0;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v284]) = v281;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v284]) = v282;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v284]) = v283;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v274]) = v277;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v274]) = v278;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v274]) = v279;
                [[maybe_unused]] size_t loop_v285;
                loop_v285 = 0;
                for (std::size_t v286 = 0; v286 < 12; ++v286)
                {
                    const size_t v287 = (static_cast<size_t>(loop_v285) * static_cast<size_t>(2));
                    const size_t v288 = (static_cast<size_t>(v287) + static_cast<size_t>(1));
                    const bool v289 = (v288 < v274);
                    bool v350;
                    size_t v351;
                    if (v289)
                    {
                        const size_t v290 = (static_cast<size_t>(v288) + static_cast<size_t>(1));
                        const bool v291 = (v290 < v274);
                        bool v348;
                        size_t v349;
                        if (v291)
                        {
                            const float v293 = std::get<0>(state.m_extraction.m_peaks.m_entries[v288]);
                            const float v297 = std::get<0>(state.m_extraction.m_peaks.m_entries[v290]);
                            const bool v300 = (v293 < v297);
                            bool v301;
                            if (v300)
                            {
                                v301 = true;
                            }
                            else
                            {
                                v301 = false;
                            }

                            const bool v302 = (v301 == true);
                            size_t v303;
                            if (v302)
                            {
                                v303 = v290;
                            }
                            else
                            {
                                v303 = v288;
                            }

                            const float v305 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v285]);
                            const float v309 = std::get<0>(state.m_extraction.m_peaks.m_entries[v303]);
                            const bool v312 = (v305 < v309);
                            bool v313;
                            if (v312)
                            {
                                v313 = true;
                            }
                            else
                            {
                                v313 = false;
                            }

                            const bool v314 = (v313 == true);
                            bool v324;
                            size_t v325;
                            if (v314)
                            {
                                const float v316 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v285]);
                                const float v317 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v285]);
                                const float v318 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v285]);
                                const float v320 = std::get<0>(state.m_extraction.m_peaks.m_entries[v303]);
                                const float v321 = std::get<1>(state.m_extraction.m_peaks.m_entries[v303]);
                                const float v322 = std::get<2>(state.m_extraction.m_peaks.m_entries[v303]);
                                const size_t v323 = loop_v285;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v323]) = v320;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v323]) = v321;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v323]) = v322;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v303]) = v316;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v303]) = v317;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v303]) = v318;
                                v324 = false;
                                v325 = v303;
                            }
                            else
                            {
                                v324 = true;
                                v325 = loop_v285;
                            }

                            v348 = v324;
                            v349 = v325;
                        }
                        else
                        {
                            const float v327 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v285]);
                            const float v331 = std::get<0>(state.m_extraction.m_peaks.m_entries[v288]);
                            const bool v334 = (v327 < v331);
                            bool v335;
                            if (v334)
                            {
                                v335 = true;
                            }
                            else
                            {
                                v335 = false;
                            }

                            const bool v336 = (v335 == true);
                            bool v346;
                            size_t v347;
                            if (v336)
                            {
                                const float v338 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v285]);
                                const float v339 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v285]);
                                const float v340 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v285]);
                                const float v342 = std::get<0>(state.m_extraction.m_peaks.m_entries[v288]);
                                const float v343 = std::get<1>(state.m_extraction.m_peaks.m_entries[v288]);
                                const float v344 = std::get<2>(state.m_extraction.m_peaks.m_entries[v288]);
                                const size_t v345 = loop_v285;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v345]) = v342;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v345]) = v343;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v345]) = v344;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v288]) = v338;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v288]) = v339;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v288]) = v340;
                                v346 = false;
                                v347 = v288;
                            }
                            else
                            {
                                v346 = true;
                                v347 = loop_v285;
                            }

                            v348 = v346;
                            v349 = v347;
                        }

                        v350 = v348;
                        v351 = v349;
                    }
                    else
                    {
                        v350 = true;
                        v351 = loop_v285;
                    }

                    loop_v285 = v351;
                    if (v350)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v352 = (static_cast<size_t>(v40) / static_cast<size_t>(2));
        struct loop_v353_Type
        {
        };

        [[maybe_unused]] loop_v353_Type loop_v353;
        for (std::size_t v354 = 0; v354 < v352; ++v354)
        {
            const size_t v355 = (static_cast<size_t>(v354) + static_cast<size_t>(1));
            const size_t v356 = (static_cast<size_t>(v352) - static_cast<size_t>(v355));
            [[maybe_unused]] size_t loop_v357;
            loop_v357 = v356;
            for (std::size_t v358 = 0; v358 < 12; ++v358)
            {
                const size_t v359 = (static_cast<size_t>(loop_v357) * static_cast<size_t>(2));
                const size_t v360 = (static_cast<size_t>(v359) + static_cast<size_t>(1));
                const bool v361 = (v360 < v40);
                bool v482;
                size_t v483;
                if (v361)
                {
                    const size_t v362 = (static_cast<size_t>(v360) + static_cast<size_t>(1));
                    const bool v363 = (v362 < v40);
                    bool v480;
                    size_t v481;
                    if (v363)
                    {
                        const float v366 = std::get<1>(state.m_atoms.m_entries[v360]);
                        const float v376 = std::get<1>(state.m_atoms.m_entries[v362]);
                        const bool v384 = (v366 < v376);
                        bool v385;
                        if (v384)
                        {
                            v385 = true;
                        }
                        else
                        {
                            v385 = false;
                        }

                        const bool v386 = (v385 == true);
                        size_t v387;
                        if (v386)
                        {
                            v387 = v362;
                        }
                        else
                        {
                            v387 = v360;
                        }

                        const float v390 = std::get<1>(state.m_atoms.m_entries[loop_v357]);
                        const float v400 = std::get<1>(state.m_atoms.m_entries[v387]);
                        const bool v408 = (v390 < v400);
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
                        bool v432;
                        size_t v433;
                        if (v410)
                        {
                            const float v412 = std::get<0>(state.m_atoms.m_entries[loop_v357]);
                            const float v413 = std::get<1>(state.m_atoms.m_entries[loop_v357]);
                            const float v414 = std::get<2>(state.m_atoms.m_entries[loop_v357]);
                            const float v415 = std::get<3>(state.m_atoms.m_entries[loop_v357]);
                            const float v416 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v357]));
                            const size_t v417 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v357]));
                            const float v418 = std::get<5>(state.m_atoms.m_entries[loop_v357]);
                            const float v419 = std::get<6>(state.m_atoms.m_entries[loop_v357]);
                            const double v420 = std::get<7>(state.m_atoms.m_entries[loop_v357]);
                            const float v422 = std::get<0>(state.m_atoms.m_entries[v387]);
                            const float v423 = std::get<1>(state.m_atoms.m_entries[v387]);
                            const float v424 = std::get<2>(state.m_atoms.m_entries[v387]);
                            const float v425 = std::get<3>(state.m_atoms.m_entries[v387]);
                            const float v426 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v387]));
                            const size_t v427 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v387]));
                            const float v428 = std::get<5>(state.m_atoms.m_entries[v387]);
                            const float v429 = std::get<6>(state.m_atoms.m_entries[v387]);
                            const double v430 = std::get<7>(state.m_atoms.m_entries[v387]);
                            const size_t v431 = loop_v357;
                            std::get<0>(state.m_atoms.m_entries[v431]) = v422;
                            std::get<1>(state.m_atoms.m_entries[v431]) = v423;
                            std::get<2>(state.m_atoms.m_entries[v431]) = v424;
                            std::get<3>(state.m_atoms.m_entries[v431]) = v425;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v431])) = v426;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v431])) = v427;
                            std::get<5>(state.m_atoms.m_entries[v431]) = v428;
                            std::get<6>(state.m_atoms.m_entries[v431]) = v429;
                            std::get<7>(state.m_atoms.m_entries[v431]) = v430;
                            std::get<0>(state.m_atoms.m_entries[v387]) = v412;
                            std::get<1>(state.m_atoms.m_entries[v387]) = v413;
                            std::get<2>(state.m_atoms.m_entries[v387]) = v414;
                            std::get<3>(state.m_atoms.m_entries[v387]) = v415;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v387])) = v416;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v387])) = v417;
                            std::get<5>(state.m_atoms.m_entries[v387]) = v418;
                            std::get<6>(state.m_atoms.m_entries[v387]) = v419;
                            std::get<7>(state.m_atoms.m_entries[v387]) = v420;
                            v432 = false;
                            v433 = v387;
                        }
                        else
                        {
                            v432 = true;
                            v433 = loop_v357;
                        }

                        v480 = v432;
                        v481 = v433;
                    }
                    else
                    {
                        const float v436 = std::get<1>(state.m_atoms.m_entries[loop_v357]);
                        const float v446 = std::get<1>(state.m_atoms.m_entries[v360]);
                        const bool v454 = (v436 < v446);
                        bool v455;
                        if (v454)
                        {
                            v455 = true;
                        }
                        else
                        {
                            v455 = false;
                        }

                        const bool v456 = (v455 == true);
                        bool v478;
                        size_t v479;
                        if (v456)
                        {
                            const float v458 = std::get<0>(state.m_atoms.m_entries[loop_v357]);
                            const float v459 = std::get<1>(state.m_atoms.m_entries[loop_v357]);
                            const float v460 = std::get<2>(state.m_atoms.m_entries[loop_v357]);
                            const float v461 = std::get<3>(state.m_atoms.m_entries[loop_v357]);
                            const float v462 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v357]));
                            const size_t v463 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v357]));
                            const float v464 = std::get<5>(state.m_atoms.m_entries[loop_v357]);
                            const float v465 = std::get<6>(state.m_atoms.m_entries[loop_v357]);
                            const double v466 = std::get<7>(state.m_atoms.m_entries[loop_v357]);
                            const float v468 = std::get<0>(state.m_atoms.m_entries[v360]);
                            const float v469 = std::get<1>(state.m_atoms.m_entries[v360]);
                            const float v470 = std::get<2>(state.m_atoms.m_entries[v360]);
                            const float v471 = std::get<3>(state.m_atoms.m_entries[v360]);
                            const float v472 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v360]));
                            const size_t v473 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v360]));
                            const float v474 = std::get<5>(state.m_atoms.m_entries[v360]);
                            const float v475 = std::get<6>(state.m_atoms.m_entries[v360]);
                            const double v476 = std::get<7>(state.m_atoms.m_entries[v360]);
                            const size_t v477 = loop_v357;
                            std::get<0>(state.m_atoms.m_entries[v477]) = v468;
                            std::get<1>(state.m_atoms.m_entries[v477]) = v469;
                            std::get<2>(state.m_atoms.m_entries[v477]) = v470;
                            std::get<3>(state.m_atoms.m_entries[v477]) = v471;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v477])) = v472;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v477])) = v473;
                            std::get<5>(state.m_atoms.m_entries[v477]) = v474;
                            std::get<6>(state.m_atoms.m_entries[v477]) = v475;
                            std::get<7>(state.m_atoms.m_entries[v477]) = v476;
                            std::get<0>(state.m_atoms.m_entries[v360]) = v458;
                            std::get<1>(state.m_atoms.m_entries[v360]) = v459;
                            std::get<2>(state.m_atoms.m_entries[v360]) = v460;
                            std::get<3>(state.m_atoms.m_entries[v360]) = v461;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v360])) = v462;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v360])) = v463;
                            std::get<5>(state.m_atoms.m_entries[v360]) = v464;
                            std::get<6>(state.m_atoms.m_entries[v360]) = v465;
                            std::get<7>(state.m_atoms.m_entries[v360]) = v466;
                            v478 = false;
                            v479 = v360;
                        }
                        else
                        {
                            v478 = true;
                            v479 = loop_v357;
                        }

                        v480 = v478;
                        v481 = v479;
                    }

                    v482 = v480;
                    v483 = v481;
                }
                else
                {
                    v482 = true;
                    v483 = loop_v357;
                }

                loop_v357 = v483;
                if (v482)
                {
                    break;
                }
            }

        }

        struct loop_v484_Type
        {
        };

        [[maybe_unused]] loop_v484_Type loop_v484;
        for (std::size_t v485 = 0; v485 < v40; ++v485)
        {
            const size_t v486 = (static_cast<size_t>(v485) + static_cast<size_t>(1));
            const size_t v487 = (static_cast<size_t>(v40) - static_cast<size_t>(v486));
            const bool v488 = (0 < v487);
            if (v488)
            {
                const float v490 = std::get<0>(state.m_atoms.m_entries[0]);
                const float v491 = std::get<1>(state.m_atoms.m_entries[0]);
                const float v492 = std::get<2>(state.m_atoms.m_entries[0]);
                const float v493 = std::get<3>(state.m_atoms.m_entries[0]);
                const float v494 = std::get<0>(std::get<4>(state.m_atoms.m_entries[0]));
                const size_t v495 = std::get<1>(std::get<4>(state.m_atoms.m_entries[0]));
                const float v496 = std::get<5>(state.m_atoms.m_entries[0]);
                const float v497 = std::get<6>(state.m_atoms.m_entries[0]);
                const double v498 = std::get<7>(state.m_atoms.m_entries[0]);
                const float v500 = std::get<0>(state.m_atoms.m_entries[v487]);
                const float v501 = std::get<1>(state.m_atoms.m_entries[v487]);
                const float v502 = std::get<2>(state.m_atoms.m_entries[v487]);
                const float v503 = std::get<3>(state.m_atoms.m_entries[v487]);
                const float v504 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v487]));
                const size_t v505 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v487]));
                const float v506 = std::get<5>(state.m_atoms.m_entries[v487]);
                const float v507 = std::get<6>(state.m_atoms.m_entries[v487]);
                const double v508 = std::get<7>(state.m_atoms.m_entries[v487]);
                const size_t v509 = 0;
                std::get<0>(state.m_atoms.m_entries[v509]) = v500;
                std::get<1>(state.m_atoms.m_entries[v509]) = v501;
                std::get<2>(state.m_atoms.m_entries[v509]) = v502;
                std::get<3>(state.m_atoms.m_entries[v509]) = v503;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v509])) = v504;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v509])) = v505;
                std::get<5>(state.m_atoms.m_entries[v509]) = v506;
                std::get<6>(state.m_atoms.m_entries[v509]) = v507;
                std::get<7>(state.m_atoms.m_entries[v509]) = v508;
                std::get<0>(state.m_atoms.m_entries[v487]) = v490;
                std::get<1>(state.m_atoms.m_entries[v487]) = v491;
                std::get<2>(state.m_atoms.m_entries[v487]) = v492;
                std::get<3>(state.m_atoms.m_entries[v487]) = v493;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v487])) = v494;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v487])) = v495;
                std::get<5>(state.m_atoms.m_entries[v487]) = v496;
                std::get<6>(state.m_atoms.m_entries[v487]) = v497;
                std::get<7>(state.m_atoms.m_entries[v487]) = v498;
                [[maybe_unused]] size_t loop_v510;
                loop_v510 = 0;
                for (std::size_t v511 = 0; v511 < 12; ++v511)
                {
                    const size_t v512 = (static_cast<size_t>(loop_v510) * static_cast<size_t>(2));
                    const size_t v513 = (static_cast<size_t>(v512) + static_cast<size_t>(1));
                    const bool v514 = (v513 < v487);
                    bool v635;
                    size_t v636;
                    if (v514)
                    {
                        const size_t v515 = (static_cast<size_t>(v513) + static_cast<size_t>(1));
                        const bool v516 = (v515 < v487);
                        bool v633;
                        size_t v634;
                        if (v516)
                        {
                            const float v519 = std::get<1>(state.m_atoms.m_entries[v513]);
                            const float v529 = std::get<1>(state.m_atoms.m_entries[v515]);
                            const bool v537 = (v519 < v529);
                            bool v538;
                            if (v537)
                            {
                                v538 = true;
                            }
                            else
                            {
                                v538 = false;
                            }

                            const bool v539 = (v538 == true);
                            size_t v540;
                            if (v539)
                            {
                                v540 = v515;
                            }
                            else
                            {
                                v540 = v513;
                            }

                            const float v543 = std::get<1>(state.m_atoms.m_entries[loop_v510]);
                            const float v553 = std::get<1>(state.m_atoms.m_entries[v540]);
                            const bool v561 = (v543 < v553);
                            bool v562;
                            if (v561)
                            {
                                v562 = true;
                            }
                            else
                            {
                                v562 = false;
                            }

                            const bool v563 = (v562 == true);
                            bool v585;
                            size_t v586;
                            if (v563)
                            {
                                const float v565 = std::get<0>(state.m_atoms.m_entries[loop_v510]);
                                const float v566 = std::get<1>(state.m_atoms.m_entries[loop_v510]);
                                const float v567 = std::get<2>(state.m_atoms.m_entries[loop_v510]);
                                const float v568 = std::get<3>(state.m_atoms.m_entries[loop_v510]);
                                const float v569 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v510]));
                                const size_t v570 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v510]));
                                const float v571 = std::get<5>(state.m_atoms.m_entries[loop_v510]);
                                const float v572 = std::get<6>(state.m_atoms.m_entries[loop_v510]);
                                const double v573 = std::get<7>(state.m_atoms.m_entries[loop_v510]);
                                const float v575 = std::get<0>(state.m_atoms.m_entries[v540]);
                                const float v576 = std::get<1>(state.m_atoms.m_entries[v540]);
                                const float v577 = std::get<2>(state.m_atoms.m_entries[v540]);
                                const float v578 = std::get<3>(state.m_atoms.m_entries[v540]);
                                const float v579 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v540]));
                                const size_t v580 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v540]));
                                const float v581 = std::get<5>(state.m_atoms.m_entries[v540]);
                                const float v582 = std::get<6>(state.m_atoms.m_entries[v540]);
                                const double v583 = std::get<7>(state.m_atoms.m_entries[v540]);
                                const size_t v584 = loop_v510;
                                std::get<0>(state.m_atoms.m_entries[v584]) = v575;
                                std::get<1>(state.m_atoms.m_entries[v584]) = v576;
                                std::get<2>(state.m_atoms.m_entries[v584]) = v577;
                                std::get<3>(state.m_atoms.m_entries[v584]) = v578;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v584])) = v579;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v584])) = v580;
                                std::get<5>(state.m_atoms.m_entries[v584]) = v581;
                                std::get<6>(state.m_atoms.m_entries[v584]) = v582;
                                std::get<7>(state.m_atoms.m_entries[v584]) = v583;
                                std::get<0>(state.m_atoms.m_entries[v540]) = v565;
                                std::get<1>(state.m_atoms.m_entries[v540]) = v566;
                                std::get<2>(state.m_atoms.m_entries[v540]) = v567;
                                std::get<3>(state.m_atoms.m_entries[v540]) = v568;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v540])) = v569;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v540])) = v570;
                                std::get<5>(state.m_atoms.m_entries[v540]) = v571;
                                std::get<6>(state.m_atoms.m_entries[v540]) = v572;
                                std::get<7>(state.m_atoms.m_entries[v540]) = v573;
                                v585 = false;
                                v586 = v540;
                            }
                            else
                            {
                                v585 = true;
                                v586 = loop_v510;
                            }

                            v633 = v585;
                            v634 = v586;
                        }
                        else
                        {
                            const float v589 = std::get<1>(state.m_atoms.m_entries[loop_v510]);
                            const float v599 = std::get<1>(state.m_atoms.m_entries[v513]);
                            const bool v607 = (v589 < v599);
                            bool v608;
                            if (v607)
                            {
                                v608 = true;
                            }
                            else
                            {
                                v608 = false;
                            }

                            const bool v609 = (v608 == true);
                            bool v631;
                            size_t v632;
                            if (v609)
                            {
                                const float v611 = std::get<0>(state.m_atoms.m_entries[loop_v510]);
                                const float v612 = std::get<1>(state.m_atoms.m_entries[loop_v510]);
                                const float v613 = std::get<2>(state.m_atoms.m_entries[loop_v510]);
                                const float v614 = std::get<3>(state.m_atoms.m_entries[loop_v510]);
                                const float v615 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v510]));
                                const size_t v616 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v510]));
                                const float v617 = std::get<5>(state.m_atoms.m_entries[loop_v510]);
                                const float v618 = std::get<6>(state.m_atoms.m_entries[loop_v510]);
                                const double v619 = std::get<7>(state.m_atoms.m_entries[loop_v510]);
                                const float v621 = std::get<0>(state.m_atoms.m_entries[v513]);
                                const float v622 = std::get<1>(state.m_atoms.m_entries[v513]);
                                const float v623 = std::get<2>(state.m_atoms.m_entries[v513]);
                                const float v624 = std::get<3>(state.m_atoms.m_entries[v513]);
                                const float v625 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v513]));
                                const size_t v626 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v513]));
                                const float v627 = std::get<5>(state.m_atoms.m_entries[v513]);
                                const float v628 = std::get<6>(state.m_atoms.m_entries[v513]);
                                const double v629 = std::get<7>(state.m_atoms.m_entries[v513]);
                                const size_t v630 = loop_v510;
                                std::get<0>(state.m_atoms.m_entries[v630]) = v621;
                                std::get<1>(state.m_atoms.m_entries[v630]) = v622;
                                std::get<2>(state.m_atoms.m_entries[v630]) = v623;
                                std::get<3>(state.m_atoms.m_entries[v630]) = v624;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v630])) = v625;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v630])) = v626;
                                std::get<5>(state.m_atoms.m_entries[v630]) = v627;
                                std::get<6>(state.m_atoms.m_entries[v630]) = v628;
                                std::get<7>(state.m_atoms.m_entries[v630]) = v629;
                                std::get<0>(state.m_atoms.m_entries[v513]) = v611;
                                std::get<1>(state.m_atoms.m_entries[v513]) = v612;
                                std::get<2>(state.m_atoms.m_entries[v513]) = v613;
                                std::get<3>(state.m_atoms.m_entries[v513]) = v614;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v513])) = v615;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v513])) = v616;
                                std::get<5>(state.m_atoms.m_entries[v513]) = v617;
                                std::get<6>(state.m_atoms.m_entries[v513]) = v618;
                                std::get<7>(state.m_atoms.m_entries[v513]) = v619;
                                v631 = false;
                                v632 = v513;
                            }
                            else
                            {
                                v631 = true;
                                v632 = loop_v510;
                            }

                            v633 = v631;
                            v634 = v632;
                        }

                        v635 = v633;
                        v636 = v634;
                    }
                    else
                    {
                        v635 = true;
                        v636 = loop_v510;
                    }

                    loop_v510 = v636;
                    if (v635)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        struct loop_v637_Type
        {
        };

        [[maybe_unused]] loop_v637_Type loop_v637;
        for (std::size_t v638 = 0; v638 < v40; ++v638)
        {
            const float v661 = std::get<1>(state.m_atoms.m_entries[v638]);
            const float v664 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v638]));
            const size_t v665 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v638]));
            const float v667 = std::get<6>(state.m_atoms.m_entries[v638]);
            const double v669 = static_cast<double>(input.m_density[v665]);
            const bool v670 = (0x119799812dea11p-92 <= v669);
            double v672;
            if (v670)
            {
                const double v671 = static_cast<double>(input.m_density[v665]);
                v672 = v671;
            }
            else
            {
                v672 = 0x119799812dea11p-92;
            }

            const bool v673 = (v665 < 3);
            size_t v675;
            if (v673)
            {
                const size_t v674 = (static_cast<size_t>(v665) + static_cast<size_t>(1));
                v675 = v674;
            }
            else
            {
                v675 = 0;
            }

            const double v676 = static_cast<double>(input.m_density[v675]);
            const bool v677 = (0x119799812dea11p-92 <= v676);
            double v682;
            if (v677)
            {
                const bool v678 = (v665 < 3);
                size_t v680;
                if (v678)
                {
                    const size_t v679 = (static_cast<size_t>(v665) + static_cast<size_t>(1));
                    v680 = v679;
                }
                else
                {
                    v680 = 0;
                }

                const double v681 = static_cast<double>(input.m_density[v680]);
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
                const double v686 = static_cast<double>(v664);
                const double v687 = (v682 / v672);
                const double v688 = std::log(v687);
                const double v689 = (v686 * v688);
                const double v690 = std::exp(v689);
                const double v691 = (v672 * v690);
                const float v692 = static_cast<float>(v691);
                v693 = v692;
            }

            std::get<0>(state.m_matcher.m_atoms[v638]) = v661;
            std::get<1>(state.m_matcher.m_atoms[v638]) = v667;
            std::get<2>(state.m_matcher.m_atoms[v638]) = v693;
        }

        struct loop_v694_Type
        {
        };

        [[maybe_unused]] loop_v694_Type loop_v694;
        for (std::size_t v695 = 0; v695 < v22; ++v695)
        {
            const float v717 = std::get<0>(state.m_extraction.m_peaks.m_entries[v695]);
            const float v718 = std::get<1>(state.m_extraction.m_peaks.m_entries[v695]);
            const double v720 = static_cast<double>(v717);
            const double v721 = std::log2(v720);
            const float v722 = static_cast<float>(v721);
            std::get<0>(state.m_matcher.m_peaks[v695]) = v722;
            std::get<1>(state.m_matcher.m_peaks[v695]) = v718;
            const bool v723 = false;
            state.m_claimed[v695] = v723;
        }

        SpectralMatcher32::Input v724;
        v724.m_atoms = v40;
        v724.m_peaks = v22;
        SpectralMatcher32::Process(state.m_matcher, v724);
        struct loop_v725_Type
        {
        };

        [[maybe_unused]] loop_v725_Type loop_v725;
        for (std::size_t v726 = 0; v726 < v40; ++v726)
        {
            const float v748 = std::get<0>(state.m_atoms.m_entries[v726]);
            const float v749 = std::get<1>(state.m_atoms.m_entries[v726]);
            const float v751 = std::get<3>(state.m_atoms.m_entries[v726]);
            const float v752 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v726]));
            const size_t v753 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v726]));
            const float v754 = std::get<5>(state.m_atoms.m_entries[v726]);
            const float v755 = std::get<6>(state.m_atoms.m_entries[v726]);
            const double v756 = std::get<7>(state.m_atoms.m_entries[v726]);
            const size_t v778 = state.m_matcher.m_assignment[v726];
            const bool v779 = (v778 < v22);
            if (v779)
            {
                const float v801 = std::get<0>(state.m_extraction.m_peaks.m_entries[v778]);
                const float v802 = std::get<1>(state.m_extraction.m_peaks.m_entries[v778]);
                const float v803 = std::get<2>(state.m_extraction.m_peaks.m_entries[v778]);
                const float v825 = std::get<0>(state.m_matcher.m_peaks[v778]);
                const bool v827 = true;
                state.m_claimed[v778] = v827;
                const bool v828 = (v755 <= v802);
                float v895;
                float v896;
                float v897;
                float v898;
                size_t v899;
                if (v828)
                {
                    const float v829 = (v825 + 0xa00000p-20f);
                    const bool v830 = (v829 <= 0.0f);
                    float v885;
                    if (v830)
                    {
                        const double v831 = static_cast<double>(input.m_linearFrequency[0]);
                        const bool v832 = (0x119799812dea11p-92 <= v831);
                        double v834;
                        if (v832)
                        {
                            const double v833 = static_cast<double>(input.m_linearFrequency[0]);
                            v834 = v833;
                        }
                        else
                        {
                            v834 = 0x119799812dea11p-92;
                        }

                        const float v835 = static_cast<float>(v834);
                        v885 = v835;
                    }
                    else
                    {
                        const float v836 = (v825 + 0xa00000p-20f);
                        const bool v837 = (0xc00000p-21f < v836);
                        float v884;
                        if (v837)
                        {
                            const double v838 = static_cast<double>(input.m_linearFrequency[3]);
                            const bool v839 = (0x119799812dea11p-92 <= v838);
                            double v841;
                            if (v839)
                            {
                                const double v840 = static_cast<double>(input.m_linearFrequency[3]);
                                v841 = v840;
                            }
                            else
                            {
                                v841 = 0x119799812dea11p-92;
                            }

                            const float v842 = static_cast<float>(v841);
                            v884 = v842;
                        }
                        else
                        {
                            const float v843 = (v825 + 0xa00000p-20f);
                            const bool v844 = (v843 <= 0x800000p-22f);
                            float v857;
                            size_t v858;
                            if (v844)
                            {
                                const float v845 = (v825 + 0xa00000p-20f);
                                const float v846 = (v845 / 0x800000p-22f);
                                v857 = v846;
                                v858 = 0;
                            }
                            else
                            {
                                const float v847 = (v825 + 0xa00000p-20f);
                                const bool v848 = (v847 <= 0x800000p-21f);
                                float v855;
                                size_t v856;
                                if (v848)
                                {
                                    const float v849 = (v825 + 0xa00000p-20f);
                                    const float v850 = (v849 - 0x800000p-22f);
                                    const float v851 = (v850 / 0x800000p-22f);
                                    v855 = v851;
                                    v856 = 1;
                                }
                                else
                                {
                                    const float v852 = (v825 + 0xa00000p-20f);
                                    const float v853 = (v852 - 0x800000p-21f);
                                    const float v854 = (v853 / 0x800000p-22f);
                                    v855 = v854;
                                    v856 = 2;
                                }

                                v857 = v855;
                                v858 = v856;
                            }

                            const double v859 = static_cast<double>(input.m_linearFrequency[v858]);
                            const bool v860 = (0x119799812dea11p-92 <= v859);
                            double v862;
                            if (v860)
                            {
                                const double v861 = static_cast<double>(input.m_linearFrequency[v858]);
                                v862 = v861;
                            }
                            else
                            {
                                v862 = 0x119799812dea11p-92;
                            }

                            const bool v863 = (v858 < 3);
                            size_t v865;
                            if (v863)
                            {
                                const size_t v864 = (static_cast<size_t>(v858) + static_cast<size_t>(1));
                                v865 = v864;
                            }
                            else
                            {
                                v865 = 0;
                            }

                            const double v866 = static_cast<double>(input.m_linearFrequency[v865]);
                            const bool v867 = (0x119799812dea11p-92 <= v866);
                            double v872;
                            if (v867)
                            {
                                const bool v868 = (v858 < 3);
                                size_t v870;
                                if (v868)
                                {
                                    const size_t v869 = (static_cast<size_t>(v858) + static_cast<size_t>(1));
                                    v870 = v869;
                                }
                                else
                                {
                                    v870 = 0;
                                }

                                const double v871 = static_cast<double>(input.m_linearFrequency[v870]);
                                v872 = v871;
                            }
                            else
                            {
                                v872 = 0x119799812dea11p-92;
                            }

                            const bool v873 = (v862 == v872);
                            const bool v874 = (v873 == true);
                            float v883;
                            if (v874)
                            {
                                const float v875 = static_cast<float>(v862);
                                v883 = v875;
                            }
                            else
                            {
                                const double v876 = static_cast<double>(v857);
                                const double v877 = (v872 / v862);
                                const double v878 = std::log(v877);
                                const double v879 = (v876 * v878);
                                const double v880 = std::exp(v879);
                                const double v881 = (v862 * v880);
                                const float v882 = static_cast<float>(v881);
                                v883 = v882;
                            }

                            v884 = v883;
                        }

                        v885 = v884;
                    }

                    const float v886 = (v825 + 0xa00000p-20f);
                    const float v887 = (v886 * v885);
                    const float v888 = (v887 * 0x800000p-21f);
                    const float v889 = std::floor(v888);
                    const double v890 = static_cast<double>(v889);
                    const std::int64_t v891 = CodegenInteger::SaturatingFromFloat(v890);
                    const std::int64_t v892 = CodegenInteger::FloorMod(v891, static_cast<std::int64_t>(4LL));
                    const float v893 = (v888 - v889);
                    const size_t v894 = static_cast<size_t>(v892);
                    v895 = v801;
                    v896 = v825;
                    v897 = v803;
                    v898 = v893;
                    v899 = v894;
                }
                else
                {
                    v895 = v748;
                    v896 = v749;
                    v897 = v751;
                    v898 = v752;
                    v899 = v753;
                }

                const double v900 = static_cast<double>(input.m_portamento[v899]);
                const bool v901 = (0x119799812dea11p-92 <= v900);
                double v903;
                if (v901)
                {
                    const double v902 = static_cast<double>(input.m_portamento[v899]);
                    v903 = v902;
                }
                else
                {
                    v903 = 0x119799812dea11p-92;
                }

                const bool v904 = (v899 < 3);
                size_t v906;
                if (v904)
                {
                    const size_t v905 = (static_cast<size_t>(v899) + static_cast<size_t>(1));
                    v906 = v905;
                }
                else
                {
                    v906 = 0;
                }

                const double v907 = static_cast<double>(input.m_portamento[v906]);
                const bool v908 = (0x119799812dea11p-92 <= v907);
                double v913;
                if (v908)
                {
                    const bool v909 = (v899 < 3);
                    size_t v911;
                    if (v909)
                    {
                        const size_t v910 = (static_cast<size_t>(v899) + static_cast<size_t>(1));
                        v911 = v910;
                    }
                    else
                    {
                        v911 = 0;
                    }

                    const double v912 = static_cast<double>(input.m_portamento[v911]);
                    v913 = v912;
                }
                else
                {
                    v913 = 0x119799812dea11p-92;
                }

                const bool v914 = (v903 == v913);
                const bool v915 = (v914 == true);
                float v924;
                if (v915)
                {
                    const float v916 = static_cast<float>(v903);
                    v924 = v916;
                }
                else
                {
                    const double v917 = static_cast<double>(v898);
                    const double v918 = (v913 / v903);
                    const double v919 = std::log(v918);
                    const double v920 = (v917 * v919);
                    const double v921 = std::exp(v920);
                    const double v922 = (v903 * v921);
                    const float v923 = static_cast<float>(v922);
                    v924 = v923;
                }

                const float v925 = (v895 - v754);
                const float v926 = (v924 * v925);
                const float v927 = (v754 + v926);
                const bool v928 = (v755 < v802);
                float v979;
                if (v928)
                {
                    const double v929 = static_cast<double>(input.m_attack[v899]);
                    const bool v930 = (0x119799812dea11p-92 <= v929);
                    double v932;
                    if (v930)
                    {
                        const double v931 = static_cast<double>(input.m_attack[v899]);
                        v932 = v931;
                    }
                    else
                    {
                        v932 = 0x119799812dea11p-92;
                    }

                    const bool v933 = (v899 < 3);
                    size_t v935;
                    if (v933)
                    {
                        const size_t v934 = (static_cast<size_t>(v899) + static_cast<size_t>(1));
                        v935 = v934;
                    }
                    else
                    {
                        v935 = 0;
                    }

                    const double v936 = static_cast<double>(input.m_attack[v935]);
                    const bool v937 = (0x119799812dea11p-92 <= v936);
                    double v942;
                    if (v937)
                    {
                        const bool v938 = (v899 < 3);
                        size_t v940;
                        if (v938)
                        {
                            const size_t v939 = (static_cast<size_t>(v899) + static_cast<size_t>(1));
                            v940 = v939;
                        }
                        else
                        {
                            v940 = 0;
                        }

                        const double v941 = static_cast<double>(input.m_attack[v940]);
                        v942 = v941;
                    }
                    else
                    {
                        v942 = 0x119799812dea11p-92;
                    }

                    const bool v943 = (v932 == v942);
                    const bool v944 = (v943 == true);
                    float v953;
                    if (v944)
                    {
                        const float v945 = static_cast<float>(v932);
                        v953 = v945;
                    }
                    else
                    {
                        const double v946 = static_cast<double>(v898);
                        const double v947 = (v942 / v932);
                        const double v948 = std::log(v947);
                        const double v949 = (v946 * v948);
                        const double v950 = std::exp(v949);
                        const double v951 = (v932 * v950);
                        const float v952 = static_cast<float>(v951);
                        v953 = v952;
                    }

                    v979 = v953;
                }
                else
                {
                    const double v954 = static_cast<double>(input.m_decay[v899]);
                    const bool v955 = (0x119799812dea11p-92 <= v954);
                    double v957;
                    if (v955)
                    {
                        const double v956 = static_cast<double>(input.m_decay[v899]);
                        v957 = v956;
                    }
                    else
                    {
                        v957 = 0x119799812dea11p-92;
                    }

                    const bool v958 = (v899 < 3);
                    size_t v960;
                    if (v958)
                    {
                        const size_t v959 = (static_cast<size_t>(v899) + static_cast<size_t>(1));
                        v960 = v959;
                    }
                    else
                    {
                        v960 = 0;
                    }

                    const double v961 = static_cast<double>(input.m_decay[v960]);
                    const bool v962 = (0x119799812dea11p-92 <= v961);
                    double v967;
                    if (v962)
                    {
                        const bool v963 = (v899 < 3);
                        size_t v965;
                        if (v963)
                        {
                            const size_t v964 = (static_cast<size_t>(v899) + static_cast<size_t>(1));
                            v965 = v964;
                        }
                        else
                        {
                            v965 = 0;
                        }

                        const double v966 = static_cast<double>(input.m_decay[v965]);
                        v967 = v966;
                    }
                    else
                    {
                        v967 = 0x119799812dea11p-92;
                    }

                    const bool v968 = (v957 == v967);
                    const bool v969 = (v968 == true);
                    float v978;
                    if (v969)
                    {
                        const float v970 = static_cast<float>(v957);
                        v978 = v970;
                    }
                    else
                    {
                        const double v971 = static_cast<double>(v898);
                        const double v972 = (v967 / v957);
                        const double v973 = std::log(v972);
                        const double v974 = (v971 * v973);
                        const double v975 = std::exp(v974);
                        const double v976 = (v957 * v975);
                        const float v977 = static_cast<float>(v976);
                        v978 = v977;
                    }

                    v979 = v978;
                }

                const float v980 = (v802 - v755);
                const float v981 = (v979 * v980);
                const float v982 = (v755 + v981);
                std::get<0>(state.m_atoms.m_entries[v726]) = v895;
                std::get<1>(state.m_atoms.m_entries[v726]) = v896;
                std::get<2>(state.m_atoms.m_entries[v726]) = v802;
                std::get<3>(state.m_atoms.m_entries[v726]) = v897;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v726])) = v898;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v726])) = v899;
                std::get<5>(state.m_atoms.m_entries[v726]) = v927;
                std::get<6>(state.m_atoms.m_entries[v726]) = v982;
                std::get<7>(state.m_atoms.m_entries[v726]) = v756;
            }
            else
            {
                const float v1006 = std::get<2>(state.m_matcher.m_atoms[v726]);
                const float v1007 = (v749 + v1006);
                struct loop_v1008_Type
                {
                    bool m_fst;
                    size_t m_snd;
                };

                [[maybe_unused]] loop_v1008_Type loop_v1008;
                loop_v1008.m_fst = false;
                loop_v1008.m_snd = 0;
                for (std::size_t v1009 = 0; v1009 < v22; ++v1009)
                {
                    const bool v1010 = (loop_v1008.m_snd < 256);
                    bool v1061;
                    bool v1062;
                    size_t v1063;
                    if (v1010)
                    {
                        const float v1032 = std::get<0>(state.m_matcher.m_peaks[loop_v1008.m_snd]);
                        const float v1033 = std::get<1>(state.m_matcher.m_peaks[loop_v1008.m_snd]);
                        const bool v1034 = (v1007 < v1032);
                        bool v1058;
                        bool v1059;
                        size_t v1060;
                        if (v1034)
                        {
                            v1058 = true;
                            v1059 = false;
                            v1060 = loop_v1008.m_snd;
                        }
                        else
                        {
                            const float v1035 = (v1032 - v749);
                            const bool v1036 = (v1035 < 0.0f);
                            float v1038;
                            if (v1036)
                            {
                                const float v1037 = (-v1035);
                                v1038 = v1037;
                            }
                            else
                            {
                                v1038 = v1035;
                            }

                            const bool v1039 = (v1006 < v1038);
                            bool v1040;
                            if (v1039)
                            {
                                v1040 = true;
                            }
                            else
                            {
                                v1040 = false;
                            }

                            bool v1044;
                            if (v1040)
                            {
                                v1044 = true;
                            }
                            else
                            {
                                const float v1041 = (v1033 / v755);
                                const bool v1042 = (v1041 < 0x83126fp-33f);
                                bool v1043;
                                if (v1042)
                                {
                                    v1043 = true;
                                }
                                else
                                {
                                    v1043 = false;
                                }

                                v1044 = v1043;
                            }

                            const bool v1045 = (v1044 == true);
                            float v1052;
                            if (v1045)
                            {
                                const float v1046 = (-1.0f);
                                v1052 = v1046;
                            }
                            else
                            {
                                const bool v1047 = (v1006 <= 0.0f);
                                float v1051;
                                if (v1047)
                                {
                                    v1051 = v1033;
                                }
                                else
                                {
                                    const float v1048 = (v1038 / v1006);
                                    const float v1049 = (1.0f - v1048);
                                    const float v1050 = (v1033 * v1049);
                                    v1051 = v1050;
                                }

                                v1052 = v1051;
                            }

                            const bool v1053 = (v755 < v1052);
                            bool v1055;
                            bool v1056;
                            size_t v1057;
                            if (v1053)
                            {
                                v1055 = true;
                                v1056 = true;
                                v1057 = loop_v1008.m_snd;
                            }
                            else
                            {
                                const size_t v1054 = (static_cast<size_t>(loop_v1008.m_snd) + static_cast<size_t>(1));
                                v1055 = false;
                                v1056 = false;
                                v1057 = v1054;
                            }

                            v1058 = v1055;
                            v1059 = v1056;
                            v1060 = v1057;
                        }

                        v1061 = v1058;
                        v1062 = v1059;
                        v1063 = v1060;
                    }
                    else
                    {
                        v1061 = true;
                        v1062 = false;
                        v1063 = loop_v1008.m_snd;
                    }

                    loop_v1008.m_fst = v1062;
                    loop_v1008.m_snd = v1063;
                    if (v1061)
                    {
                        break;
                    }
                }

                const bool v1064 = (loop_v1008.m_fst == true);
                float v1121;
                float v1122;
                if (v1064)
                {
                    v1121 = v754;
                    v1122 = 0.0f;
                }
                else
                {
                    const double v1065 = static_cast<double>(input.m_portamento[v753]);
                    const bool v1066 = (0x119799812dea11p-92 <= v1065);
                    double v1068;
                    if (v1066)
                    {
                        const double v1067 = static_cast<double>(input.m_portamento[v753]);
                        v1068 = v1067;
                    }
                    else
                    {
                        v1068 = 0x119799812dea11p-92;
                    }

                    const bool v1069 = (v753 < 3);
                    size_t v1071;
                    if (v1069)
                    {
                        const size_t v1070 = (static_cast<size_t>(v753) + static_cast<size_t>(1));
                        v1071 = v1070;
                    }
                    else
                    {
                        v1071 = 0;
                    }

                    const double v1072 = static_cast<double>(input.m_portamento[v1071]);
                    const bool v1073 = (0x119799812dea11p-92 <= v1072);
                    double v1078;
                    if (v1073)
                    {
                        const bool v1074 = (v753 < 3);
                        size_t v1076;
                        if (v1074)
                        {
                            const size_t v1075 = (static_cast<size_t>(v753) + static_cast<size_t>(1));
                            v1076 = v1075;
                        }
                        else
                        {
                            v1076 = 0;
                        }

                        const double v1077 = static_cast<double>(input.m_portamento[v1076]);
                        v1078 = v1077;
                    }
                    else
                    {
                        v1078 = 0x119799812dea11p-92;
                    }

                    const bool v1079 = (v1068 == v1078);
                    const bool v1080 = (v1079 == true);
                    float v1089;
                    if (v1080)
                    {
                        const float v1081 = static_cast<float>(v1068);
                        v1089 = v1081;
                    }
                    else
                    {
                        const double v1082 = static_cast<double>(v752);
                        const double v1083 = (v1078 / v1068);
                        const double v1084 = std::log(v1083);
                        const double v1085 = (v1082 * v1084);
                        const double v1086 = std::exp(v1085);
                        const double v1087 = (v1068 * v1086);
                        const float v1088 = static_cast<float>(v1087);
                        v1089 = v1088;
                    }

                    const float v1090 = (v748 - v754);
                    const float v1091 = (v1089 * v1090);
                    const float v1092 = (v754 + v1091);
                    const double v1093 = static_cast<double>(input.m_decay[v753]);
                    const bool v1094 = (0x119799812dea11p-92 <= v1093);
                    double v1096;
                    if (v1094)
                    {
                        const double v1095 = static_cast<double>(input.m_decay[v753]);
                        v1096 = v1095;
                    }
                    else
                    {
                        v1096 = 0x119799812dea11p-92;
                    }

                    const bool v1097 = (v753 < 3);
                    size_t v1099;
                    if (v1097)
                    {
                        const size_t v1098 = (static_cast<size_t>(v753) + static_cast<size_t>(1));
                        v1099 = v1098;
                    }
                    else
                    {
                        v1099 = 0;
                    }

                    const double v1100 = static_cast<double>(input.m_decay[v1099]);
                    const bool v1101 = (0x119799812dea11p-92 <= v1100);
                    double v1106;
                    if (v1101)
                    {
                        const bool v1102 = (v753 < 3);
                        size_t v1104;
                        if (v1102)
                        {
                            const size_t v1103 = (static_cast<size_t>(v753) + static_cast<size_t>(1));
                            v1104 = v1103;
                        }
                        else
                        {
                            v1104 = 0;
                        }

                        const double v1105 = static_cast<double>(input.m_decay[v1104]);
                        v1106 = v1105;
                    }
                    else
                    {
                        v1106 = 0x119799812dea11p-92;
                    }

                    const bool v1107 = (v1096 == v1106);
                    const bool v1108 = (v1107 == true);
                    float v1117;
                    if (v1108)
                    {
                        const float v1109 = static_cast<float>(v1096);
                        v1117 = v1109;
                    }
                    else
                    {
                        const double v1110 = static_cast<double>(v752);
                        const double v1111 = (v1106 / v1096);
                        const double v1112 = std::log(v1111);
                        const double v1113 = (v1110 * v1112);
                        const double v1114 = std::exp(v1113);
                        const double v1115 = (v1096 * v1114);
                        const float v1116 = static_cast<float>(v1115);
                        v1117 = v1116;
                    }

                    const float v1118 = (0.0f - v755);
                    const float v1119 = (v1117 * v1118);
                    const float v1120 = (v755 + v1119);
                    v1121 = v1092;
                    v1122 = v1120;
                }

                const float v1123 = 0.0f;
                std::get<0>(state.m_atoms.m_entries[v726]) = v748;
                std::get<1>(state.m_atoms.m_entries[v726]) = v749;
                std::get<2>(state.m_atoms.m_entries[v726]) = v1123;
                std::get<3>(state.m_atoms.m_entries[v726]) = v751;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v726])) = v752;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v726])) = v753;
                std::get<5>(state.m_atoms.m_entries[v726]) = v1121;
                std::get<6>(state.m_atoms.m_entries[v726]) = v1122;
                std::get<7>(state.m_atoms.m_entries[v726]) = v756;
            }

        }

        [[maybe_unused]] size_t loop_v1124;
        loop_v1124 = v40;
        for (std::size_t v1125 = 0; v1125 < v22; ++v1125)
        {
            const float v1147 = std::get<0>(state.m_extraction.m_peaks.m_entries[v1125]);
            const float v1148 = std::get<1>(state.m_extraction.m_peaks.m_entries[v1125]);
            const float v1149 = std::get<2>(state.m_extraction.m_peaks.m_entries[v1125]);
            const bool v1171 = state.m_claimed[v1125];
            const bool v1172 = !v1171;
            bool v1175;
            if (v1172)
            {
                const bool v1173 = (0xa7c5acp-40f <= v1148);
                bool v1174;
                if (v1173)
                {
                    v1174 = true;
                }
                else
                {
                    v1174 = false;
                }

                v1175 = v1174;
            }
            else
            {
                v1175 = false;
            }

            const bool v1176 = (v1175 == true);
            size_t v1329;
            if (v1176)
            {
                const bool v1177 = (loop_v1124 < 512);
                size_t v1328;
                if (v1177)
                {
                    const float v1199 = std::get<0>(state.m_matcher.m_peaks[v1125]);
                    const float v1201 = (v1199 + 0xa00000p-20f);
                    const bool v1202 = (v1201 <= 0.0f);
                    float v1257;
                    if (v1202)
                    {
                        const double v1203 = static_cast<double>(input.m_linearFrequency[0]);
                        const bool v1204 = (0x119799812dea11p-92 <= v1203);
                        double v1206;
                        if (v1204)
                        {
                            const double v1205 = static_cast<double>(input.m_linearFrequency[0]);
                            v1206 = v1205;
                        }
                        else
                        {
                            v1206 = 0x119799812dea11p-92;
                        }

                        const float v1207 = static_cast<float>(v1206);
                        v1257 = v1207;
                    }
                    else
                    {
                        const float v1208 = (v1199 + 0xa00000p-20f);
                        const bool v1209 = (0xc00000p-21f < v1208);
                        float v1256;
                        if (v1209)
                        {
                            const double v1210 = static_cast<double>(input.m_linearFrequency[3]);
                            const bool v1211 = (0x119799812dea11p-92 <= v1210);
                            double v1213;
                            if (v1211)
                            {
                                const double v1212 = static_cast<double>(input.m_linearFrequency[3]);
                                v1213 = v1212;
                            }
                            else
                            {
                                v1213 = 0x119799812dea11p-92;
                            }

                            const float v1214 = static_cast<float>(v1213);
                            v1256 = v1214;
                        }
                        else
                        {
                            const float v1215 = (v1199 + 0xa00000p-20f);
                            const bool v1216 = (v1215 <= 0x800000p-22f);
                            float v1229;
                            size_t v1230;
                            if (v1216)
                            {
                                const float v1217 = (v1199 + 0xa00000p-20f);
                                const float v1218 = (v1217 / 0x800000p-22f);
                                v1229 = v1218;
                                v1230 = 0;
                            }
                            else
                            {
                                const float v1219 = (v1199 + 0xa00000p-20f);
                                const bool v1220 = (v1219 <= 0x800000p-21f);
                                float v1227;
                                size_t v1228;
                                if (v1220)
                                {
                                    const float v1221 = (v1199 + 0xa00000p-20f);
                                    const float v1222 = (v1221 - 0x800000p-22f);
                                    const float v1223 = (v1222 / 0x800000p-22f);
                                    v1227 = v1223;
                                    v1228 = 1;
                                }
                                else
                                {
                                    const float v1224 = (v1199 + 0xa00000p-20f);
                                    const float v1225 = (v1224 - 0x800000p-21f);
                                    const float v1226 = (v1225 / 0x800000p-22f);
                                    v1227 = v1226;
                                    v1228 = 2;
                                }

                                v1229 = v1227;
                                v1230 = v1228;
                            }

                            const double v1231 = static_cast<double>(input.m_linearFrequency[v1230]);
                            const bool v1232 = (0x119799812dea11p-92 <= v1231);
                            double v1234;
                            if (v1232)
                            {
                                const double v1233 = static_cast<double>(input.m_linearFrequency[v1230]);
                                v1234 = v1233;
                            }
                            else
                            {
                                v1234 = 0x119799812dea11p-92;
                            }

                            const bool v1235 = (v1230 < 3);
                            size_t v1237;
                            if (v1235)
                            {
                                const size_t v1236 = (static_cast<size_t>(v1230) + static_cast<size_t>(1));
                                v1237 = v1236;
                            }
                            else
                            {
                                v1237 = 0;
                            }

                            const double v1238 = static_cast<double>(input.m_linearFrequency[v1237]);
                            const bool v1239 = (0x119799812dea11p-92 <= v1238);
                            double v1244;
                            if (v1239)
                            {
                                const bool v1240 = (v1230 < 3);
                                size_t v1242;
                                if (v1240)
                                {
                                    const size_t v1241 = (static_cast<size_t>(v1230) + static_cast<size_t>(1));
                                    v1242 = v1241;
                                }
                                else
                                {
                                    v1242 = 0;
                                }

                                const double v1243 = static_cast<double>(input.m_linearFrequency[v1242]);
                                v1244 = v1243;
                            }
                            else
                            {
                                v1244 = 0x119799812dea11p-92;
                            }

                            const bool v1245 = (v1234 == v1244);
                            const bool v1246 = (v1245 == true);
                            float v1255;
                            if (v1246)
                            {
                                const float v1247 = static_cast<float>(v1234);
                                v1255 = v1247;
                            }
                            else
                            {
                                const double v1248 = static_cast<double>(v1229);
                                const double v1249 = (v1244 / v1234);
                                const double v1250 = std::log(v1249);
                                const double v1251 = (v1248 * v1250);
                                const double v1252 = std::exp(v1251);
                                const double v1253 = (v1234 * v1252);
                                const float v1254 = static_cast<float>(v1253);
                                v1255 = v1254;
                            }

                            v1256 = v1255;
                        }

                        v1257 = v1256;
                    }

                    const float v1258 = (v1199 + 0xa00000p-20f);
                    const float v1259 = (v1258 * v1257);
                    const float v1260 = (v1259 * 0x800000p-21f);
                    const float v1261 = std::floor(v1260);
                    const double v1262 = static_cast<double>(v1261);
                    const std::int64_t v1263 = CodegenInteger::SaturatingFromFloat(v1262);
                    const std::int64_t v1264 = CodegenInteger::FloorMod(v1263, static_cast<std::int64_t>(4LL));
                    const float v1265 = (v1260 - v1261);
                    const size_t v1266 = static_cast<size_t>(v1264);
                    const double v1267 = static_cast<double>(input.m_attack[v1266]);
                    const bool v1268 = (0x119799812dea11p-92 <= v1267);
                    double v1270;
                    if (v1268)
                    {
                        const double v1269 = static_cast<double>(input.m_attack[v1266]);
                        v1270 = v1269;
                    }
                    else
                    {
                        v1270 = 0x119799812dea11p-92;
                    }

                    const bool v1271 = (v1266 < 3);
                    size_t v1273;
                    if (v1271)
                    {
                        const size_t v1272 = (static_cast<size_t>(v1266) + static_cast<size_t>(1));
                        v1273 = v1272;
                    }
                    else
                    {
                        v1273 = 0;
                    }

                    const double v1274 = static_cast<double>(input.m_attack[v1273]);
                    const bool v1275 = (0x119799812dea11p-92 <= v1274);
                    double v1280;
                    if (v1275)
                    {
                        const bool v1276 = (v1266 < 3);
                        size_t v1278;
                        if (v1276)
                        {
                            const size_t v1277 = (static_cast<size_t>(v1266) + static_cast<size_t>(1));
                            v1278 = v1277;
                        }
                        else
                        {
                            v1278 = 0;
                        }

                        const double v1279 = static_cast<double>(input.m_attack[v1278]);
                        v1280 = v1279;
                    }
                    else
                    {
                        v1280 = 0x119799812dea11p-92;
                    }

                    const bool v1281 = (v1270 == v1280);
                    const bool v1282 = (v1281 == true);
                    float v1291;
                    if (v1282)
                    {
                        const float v1283 = static_cast<float>(v1270);
                        v1291 = v1283;
                    }
                    else
                    {
                        const double v1284 = static_cast<double>(v1265);
                        const double v1285 = (v1280 / v1270);
                        const double v1286 = std::log(v1285);
                        const double v1287 = (v1284 * v1286);
                        const double v1288 = std::exp(v1287);
                        const double v1289 = (v1270 * v1288);
                        const float v1290 = static_cast<float>(v1289);
                        v1291 = v1290;
                    }

                    const float v1292 = (v1148 - 0.0f);
                    const float v1293 = (v1291 * v1292);
                    const float v1294 = (0.0f + v1293);
                    const bool v1295 = (0xa7c5acp-40f <= v1294);
                    float v1324;
                    if (v1295)
                    {
                        const double v1296 = static_cast<double>(input.m_attack[v1266]);
                        const bool v1297 = (0x119799812dea11p-92 <= v1296);
                        double v1299;
                        if (v1297)
                        {
                            const double v1298 = static_cast<double>(input.m_attack[v1266]);
                            v1299 = v1298;
                        }
                        else
                        {
                            v1299 = 0x119799812dea11p-92;
                        }

                        const bool v1300 = (v1266 < 3);
                        size_t v1302;
                        if (v1300)
                        {
                            const size_t v1301 = (static_cast<size_t>(v1266) + static_cast<size_t>(1));
                            v1302 = v1301;
                        }
                        else
                        {
                            v1302 = 0;
                        }

                        const double v1303 = static_cast<double>(input.m_attack[v1302]);
                        const bool v1304 = (0x119799812dea11p-92 <= v1303);
                        double v1309;
                        if (v1304)
                        {
                            const bool v1305 = (v1266 < 3);
                            size_t v1307;
                            if (v1305)
                            {
                                const size_t v1306 = (static_cast<size_t>(v1266) + static_cast<size_t>(1));
                                v1307 = v1306;
                            }
                            else
                            {
                                v1307 = 0;
                            }

                            const double v1308 = static_cast<double>(input.m_attack[v1307]);
                            v1309 = v1308;
                        }
                        else
                        {
                            v1309 = 0x119799812dea11p-92;
                        }

                        const bool v1310 = (v1299 == v1309);
                        const bool v1311 = (v1310 == true);
                        float v1320;
                        if (v1311)
                        {
                            const float v1312 = static_cast<float>(v1299);
                            v1320 = v1312;
                        }
                        else
                        {
                            const double v1313 = static_cast<double>(v1265);
                            const double v1314 = (v1309 / v1299);
                            const double v1315 = std::log(v1314);
                            const double v1316 = (v1313 * v1315);
                            const double v1317 = std::exp(v1316);
                            const double v1318 = (v1299 * v1317);
                            const float v1319 = static_cast<float>(v1318);
                            v1320 = v1319;
                        }

                        const float v1321 = (v1148 - 0.0f);
                        const float v1322 = (v1320 * v1321);
                        const float v1323 = (0.0f + v1322);
                        v1324 = v1323;
                    }
                    else
                    {
                        v1324 = 0xa7c5acp-40f;
                    }

                    const size_t v1325 = loop_v1124;
                    const double v1326 = 0.0;
                    std::get<0>(state.m_atoms.m_entries[v1325]) = v1147;
                    std::get<1>(state.m_atoms.m_entries[v1325]) = v1199;
                    std::get<2>(state.m_atoms.m_entries[v1325]) = v1148;
                    std::get<3>(state.m_atoms.m_entries[v1325]) = v1149;
                    std::get<0>(std::get<4>(state.m_atoms.m_entries[v1325])) = v1265;
                    std::get<1>(std::get<4>(state.m_atoms.m_entries[v1325])) = v1266;
                    std::get<5>(state.m_atoms.m_entries[v1325]) = v1147;
                    std::get<6>(state.m_atoms.m_entries[v1325]) = v1324;
                    std::get<7>(state.m_atoms.m_entries[v1325]) = v1326;
                    const size_t v1327 = (static_cast<size_t>(loop_v1124) + static_cast<size_t>(1));
                    v1328 = v1327;
                }
                else
                {
                    v1328 = loop_v1124;
                }

                v1329 = v1328;
            }
            else
            {
                v1329 = loop_v1124;
            }

            loop_v1124 = v1329;
        }

        const size_t v1330 = (static_cast<size_t>(loop_v1124) / static_cast<size_t>(2));
        struct loop_v1331_Type
        {
        };

        [[maybe_unused]] loop_v1331_Type loop_v1331;
        for (std::size_t v1332 = 0; v1332 < v1330; ++v1332)
        {
            const size_t v1333 = (static_cast<size_t>(v1332) + static_cast<size_t>(1));
            const size_t v1334 = (static_cast<size_t>(v1330) - static_cast<size_t>(v1333));
            [[maybe_unused]] size_t loop_v1335;
            loop_v1335 = v1334;
            for (std::size_t v1336 = 0; v1336 < 12; ++v1336)
            {
                const size_t v1337 = (static_cast<size_t>(loop_v1335) * static_cast<size_t>(2));
                const size_t v1338 = (static_cast<size_t>(v1337) + static_cast<size_t>(1));
                const bool v1339 = (v1338 < loop_v1124);
                bool v1484;
                size_t v1485;
                if (v1339)
                {
                    const size_t v1340 = (static_cast<size_t>(v1338) + static_cast<size_t>(1));
                    const bool v1341 = (v1340 < loop_v1124);
                    bool v1482;
                    size_t v1483;
                    if (v1341)
                    {
                        const float v1350 = std::get<6>(state.m_atoms.m_entries[v1338]);
                        const float v1360 = std::get<6>(state.m_atoms.m_entries[v1340]);
                        const double v1362 = static_cast<double>(v1350);
                        const bool v1363 = std::isfinite(v1362);
                        const bool v1364 = (v1363 == true);
                        bool v1371;
                        if (v1364)
                        {
                            const double v1365 = static_cast<double>(v1360);
                            const bool v1366 = std::isfinite(v1365);
                            const bool v1367 = !v1366;
                            bool v1370;
                            if (v1367)
                            {
                                v1370 = true;
                            }
                            else
                            {
                                const bool v1368 = (v1360 < v1350);
                                bool v1369;
                                if (v1368)
                                {
                                    v1369 = true;
                                }
                                else
                                {
                                    v1369 = false;
                                }

                                v1370 = v1369;
                            }

                            v1371 = v1370;
                        }
                        else
                        {
                            v1371 = false;
                        }

                        const bool v1372 = (v1371 == true);
                        size_t v1373;
                        if (v1372)
                        {
                            v1373 = v1340;
                        }
                        else
                        {
                            v1373 = v1338;
                        }

                        const float v1382 = std::get<6>(state.m_atoms.m_entries[loop_v1335]);
                        const float v1392 = std::get<6>(state.m_atoms.m_entries[v1373]);
                        const double v1394 = static_cast<double>(v1382);
                        const bool v1395 = std::isfinite(v1394);
                        const bool v1396 = (v1395 == true);
                        bool v1403;
                        if (v1396)
                        {
                            const double v1397 = static_cast<double>(v1392);
                            const bool v1398 = std::isfinite(v1397);
                            const bool v1399 = !v1398;
                            bool v1402;
                            if (v1399)
                            {
                                v1402 = true;
                            }
                            else
                            {
                                const bool v1400 = (v1392 < v1382);
                                bool v1401;
                                if (v1400)
                                {
                                    v1401 = true;
                                }
                                else
                                {
                                    v1401 = false;
                                }

                                v1402 = v1401;
                            }

                            v1403 = v1402;
                        }
                        else
                        {
                            v1403 = false;
                        }

                        const bool v1404 = (v1403 == true);
                        bool v1426;
                        size_t v1427;
                        if (v1404)
                        {
                            const float v1406 = std::get<0>(state.m_atoms.m_entries[loop_v1335]);
                            const float v1407 = std::get<1>(state.m_atoms.m_entries[loop_v1335]);
                            const float v1408 = std::get<2>(state.m_atoms.m_entries[loop_v1335]);
                            const float v1409 = std::get<3>(state.m_atoms.m_entries[loop_v1335]);
                            const float v1410 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1335]));
                            const size_t v1411 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1335]));
                            const float v1412 = std::get<5>(state.m_atoms.m_entries[loop_v1335]);
                            const float v1413 = std::get<6>(state.m_atoms.m_entries[loop_v1335]);
                            const double v1414 = std::get<7>(state.m_atoms.m_entries[loop_v1335]);
                            const float v1416 = std::get<0>(state.m_atoms.m_entries[v1373]);
                            const float v1417 = std::get<1>(state.m_atoms.m_entries[v1373]);
                            const float v1418 = std::get<2>(state.m_atoms.m_entries[v1373]);
                            const float v1419 = std::get<3>(state.m_atoms.m_entries[v1373]);
                            const float v1420 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1373]));
                            const size_t v1421 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1373]));
                            const float v1422 = std::get<5>(state.m_atoms.m_entries[v1373]);
                            const float v1423 = std::get<6>(state.m_atoms.m_entries[v1373]);
                            const double v1424 = std::get<7>(state.m_atoms.m_entries[v1373]);
                            const size_t v1425 = loop_v1335;
                            std::get<0>(state.m_atoms.m_entries[v1425]) = v1416;
                            std::get<1>(state.m_atoms.m_entries[v1425]) = v1417;
                            std::get<2>(state.m_atoms.m_entries[v1425]) = v1418;
                            std::get<3>(state.m_atoms.m_entries[v1425]) = v1419;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1425])) = v1420;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1425])) = v1421;
                            std::get<5>(state.m_atoms.m_entries[v1425]) = v1422;
                            std::get<6>(state.m_atoms.m_entries[v1425]) = v1423;
                            std::get<7>(state.m_atoms.m_entries[v1425]) = v1424;
                            std::get<0>(state.m_atoms.m_entries[v1373]) = v1406;
                            std::get<1>(state.m_atoms.m_entries[v1373]) = v1407;
                            std::get<2>(state.m_atoms.m_entries[v1373]) = v1408;
                            std::get<3>(state.m_atoms.m_entries[v1373]) = v1409;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1373])) = v1410;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1373])) = v1411;
                            std::get<5>(state.m_atoms.m_entries[v1373]) = v1412;
                            std::get<6>(state.m_atoms.m_entries[v1373]) = v1413;
                            std::get<7>(state.m_atoms.m_entries[v1373]) = v1414;
                            v1426 = false;
                            v1427 = v1373;
                        }
                        else
                        {
                            v1426 = true;
                            v1427 = loop_v1335;
                        }

                        v1482 = v1426;
                        v1483 = v1427;
                    }
                    else
                    {
                        const float v1436 = std::get<6>(state.m_atoms.m_entries[loop_v1335]);
                        const float v1446 = std::get<6>(state.m_atoms.m_entries[v1338]);
                        const double v1448 = static_cast<double>(v1436);
                        const bool v1449 = std::isfinite(v1448);
                        const bool v1450 = (v1449 == true);
                        bool v1457;
                        if (v1450)
                        {
                            const double v1451 = static_cast<double>(v1446);
                            const bool v1452 = std::isfinite(v1451);
                            const bool v1453 = !v1452;
                            bool v1456;
                            if (v1453)
                            {
                                v1456 = true;
                            }
                            else
                            {
                                const bool v1454 = (v1446 < v1436);
                                bool v1455;
                                if (v1454)
                                {
                                    v1455 = true;
                                }
                                else
                                {
                                    v1455 = false;
                                }

                                v1456 = v1455;
                            }

                            v1457 = v1456;
                        }
                        else
                        {
                            v1457 = false;
                        }

                        const bool v1458 = (v1457 == true);
                        bool v1480;
                        size_t v1481;
                        if (v1458)
                        {
                            const float v1460 = std::get<0>(state.m_atoms.m_entries[loop_v1335]);
                            const float v1461 = std::get<1>(state.m_atoms.m_entries[loop_v1335]);
                            const float v1462 = std::get<2>(state.m_atoms.m_entries[loop_v1335]);
                            const float v1463 = std::get<3>(state.m_atoms.m_entries[loop_v1335]);
                            const float v1464 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1335]));
                            const size_t v1465 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1335]));
                            const float v1466 = std::get<5>(state.m_atoms.m_entries[loop_v1335]);
                            const float v1467 = std::get<6>(state.m_atoms.m_entries[loop_v1335]);
                            const double v1468 = std::get<7>(state.m_atoms.m_entries[loop_v1335]);
                            const float v1470 = std::get<0>(state.m_atoms.m_entries[v1338]);
                            const float v1471 = std::get<1>(state.m_atoms.m_entries[v1338]);
                            const float v1472 = std::get<2>(state.m_atoms.m_entries[v1338]);
                            const float v1473 = std::get<3>(state.m_atoms.m_entries[v1338]);
                            const float v1474 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1338]));
                            const size_t v1475 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1338]));
                            const float v1476 = std::get<5>(state.m_atoms.m_entries[v1338]);
                            const float v1477 = std::get<6>(state.m_atoms.m_entries[v1338]);
                            const double v1478 = std::get<7>(state.m_atoms.m_entries[v1338]);
                            const size_t v1479 = loop_v1335;
                            std::get<0>(state.m_atoms.m_entries[v1479]) = v1470;
                            std::get<1>(state.m_atoms.m_entries[v1479]) = v1471;
                            std::get<2>(state.m_atoms.m_entries[v1479]) = v1472;
                            std::get<3>(state.m_atoms.m_entries[v1479]) = v1473;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1479])) = v1474;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1479])) = v1475;
                            std::get<5>(state.m_atoms.m_entries[v1479]) = v1476;
                            std::get<6>(state.m_atoms.m_entries[v1479]) = v1477;
                            std::get<7>(state.m_atoms.m_entries[v1479]) = v1478;
                            std::get<0>(state.m_atoms.m_entries[v1338]) = v1460;
                            std::get<1>(state.m_atoms.m_entries[v1338]) = v1461;
                            std::get<2>(state.m_atoms.m_entries[v1338]) = v1462;
                            std::get<3>(state.m_atoms.m_entries[v1338]) = v1463;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1338])) = v1464;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1338])) = v1465;
                            std::get<5>(state.m_atoms.m_entries[v1338]) = v1466;
                            std::get<6>(state.m_atoms.m_entries[v1338]) = v1467;
                            std::get<7>(state.m_atoms.m_entries[v1338]) = v1468;
                            v1480 = false;
                            v1481 = v1338;
                        }
                        else
                        {
                            v1480 = true;
                            v1481 = loop_v1335;
                        }

                        v1482 = v1480;
                        v1483 = v1481;
                    }

                    v1484 = v1482;
                    v1485 = v1483;
                }
                else
                {
                    v1484 = true;
                    v1485 = loop_v1335;
                }

                loop_v1335 = v1485;
                if (v1484)
                {
                    break;
                }
            }

        }

        const size_t v1486 = loop_v1124;
        struct loop_v1487_Type
        {
        };

        [[maybe_unused]] loop_v1487_Type loop_v1487;
        for (std::size_t v1488 = 0; v1488 < v1486; ++v1488)
        {
            const size_t v1489 = (static_cast<size_t>(v1488) + static_cast<size_t>(1));
            const size_t v1490 = (static_cast<size_t>(loop_v1124) - static_cast<size_t>(v1489));
            const bool v1491 = (0 < v1490);
            if (v1491)
            {
                const float v1493 = std::get<0>(state.m_atoms.m_entries[0]);
                const float v1494 = std::get<1>(state.m_atoms.m_entries[0]);
                const float v1495 = std::get<2>(state.m_atoms.m_entries[0]);
                const float v1496 = std::get<3>(state.m_atoms.m_entries[0]);
                const float v1497 = std::get<0>(std::get<4>(state.m_atoms.m_entries[0]));
                const size_t v1498 = std::get<1>(std::get<4>(state.m_atoms.m_entries[0]));
                const float v1499 = std::get<5>(state.m_atoms.m_entries[0]);
                const float v1500 = std::get<6>(state.m_atoms.m_entries[0]);
                const double v1501 = std::get<7>(state.m_atoms.m_entries[0]);
                const float v1503 = std::get<0>(state.m_atoms.m_entries[v1490]);
                const float v1504 = std::get<1>(state.m_atoms.m_entries[v1490]);
                const float v1505 = std::get<2>(state.m_atoms.m_entries[v1490]);
                const float v1506 = std::get<3>(state.m_atoms.m_entries[v1490]);
                const float v1507 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1490]));
                const size_t v1508 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1490]));
                const float v1509 = std::get<5>(state.m_atoms.m_entries[v1490]);
                const float v1510 = std::get<6>(state.m_atoms.m_entries[v1490]);
                const double v1511 = std::get<7>(state.m_atoms.m_entries[v1490]);
                const size_t v1512 = 0;
                std::get<0>(state.m_atoms.m_entries[v1512]) = v1503;
                std::get<1>(state.m_atoms.m_entries[v1512]) = v1504;
                std::get<2>(state.m_atoms.m_entries[v1512]) = v1505;
                std::get<3>(state.m_atoms.m_entries[v1512]) = v1506;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1512])) = v1507;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1512])) = v1508;
                std::get<5>(state.m_atoms.m_entries[v1512]) = v1509;
                std::get<6>(state.m_atoms.m_entries[v1512]) = v1510;
                std::get<7>(state.m_atoms.m_entries[v1512]) = v1511;
                std::get<0>(state.m_atoms.m_entries[v1490]) = v1493;
                std::get<1>(state.m_atoms.m_entries[v1490]) = v1494;
                std::get<2>(state.m_atoms.m_entries[v1490]) = v1495;
                std::get<3>(state.m_atoms.m_entries[v1490]) = v1496;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1490])) = v1497;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1490])) = v1498;
                std::get<5>(state.m_atoms.m_entries[v1490]) = v1499;
                std::get<6>(state.m_atoms.m_entries[v1490]) = v1500;
                std::get<7>(state.m_atoms.m_entries[v1490]) = v1501;
                [[maybe_unused]] size_t loop_v1513;
                loop_v1513 = 0;
                for (std::size_t v1514 = 0; v1514 < 12; ++v1514)
                {
                    const size_t v1515 = (static_cast<size_t>(loop_v1513) * static_cast<size_t>(2));
                    const size_t v1516 = (static_cast<size_t>(v1515) + static_cast<size_t>(1));
                    const bool v1517 = (v1516 < v1490);
                    bool v1662;
                    size_t v1663;
                    if (v1517)
                    {
                        const size_t v1518 = (static_cast<size_t>(v1516) + static_cast<size_t>(1));
                        const bool v1519 = (v1518 < v1490);
                        bool v1660;
                        size_t v1661;
                        if (v1519)
                        {
                            const float v1528 = std::get<6>(state.m_atoms.m_entries[v1516]);
                            const float v1538 = std::get<6>(state.m_atoms.m_entries[v1518]);
                            const double v1540 = static_cast<double>(v1528);
                            const bool v1541 = std::isfinite(v1540);
                            const bool v1542 = (v1541 == true);
                            bool v1549;
                            if (v1542)
                            {
                                const double v1543 = static_cast<double>(v1538);
                                const bool v1544 = std::isfinite(v1543);
                                const bool v1545 = !v1544;
                                bool v1548;
                                if (v1545)
                                {
                                    v1548 = true;
                                }
                                else
                                {
                                    const bool v1546 = (v1538 < v1528);
                                    bool v1547;
                                    if (v1546)
                                    {
                                        v1547 = true;
                                    }
                                    else
                                    {
                                        v1547 = false;
                                    }

                                    v1548 = v1547;
                                }

                                v1549 = v1548;
                            }
                            else
                            {
                                v1549 = false;
                            }

                            const bool v1550 = (v1549 == true);
                            size_t v1551;
                            if (v1550)
                            {
                                v1551 = v1518;
                            }
                            else
                            {
                                v1551 = v1516;
                            }

                            const float v1560 = std::get<6>(state.m_atoms.m_entries[loop_v1513]);
                            const float v1570 = std::get<6>(state.m_atoms.m_entries[v1551]);
                            const double v1572 = static_cast<double>(v1560);
                            const bool v1573 = std::isfinite(v1572);
                            const bool v1574 = (v1573 == true);
                            bool v1581;
                            if (v1574)
                            {
                                const double v1575 = static_cast<double>(v1570);
                                const bool v1576 = std::isfinite(v1575);
                                const bool v1577 = !v1576;
                                bool v1580;
                                if (v1577)
                                {
                                    v1580 = true;
                                }
                                else
                                {
                                    const bool v1578 = (v1570 < v1560);
                                    bool v1579;
                                    if (v1578)
                                    {
                                        v1579 = true;
                                    }
                                    else
                                    {
                                        v1579 = false;
                                    }

                                    v1580 = v1579;
                                }

                                v1581 = v1580;
                            }
                            else
                            {
                                v1581 = false;
                            }

                            const bool v1582 = (v1581 == true);
                            bool v1604;
                            size_t v1605;
                            if (v1582)
                            {
                                const float v1584 = std::get<0>(state.m_atoms.m_entries[loop_v1513]);
                                const float v1585 = std::get<1>(state.m_atoms.m_entries[loop_v1513]);
                                const float v1586 = std::get<2>(state.m_atoms.m_entries[loop_v1513]);
                                const float v1587 = std::get<3>(state.m_atoms.m_entries[loop_v1513]);
                                const float v1588 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1513]));
                                const size_t v1589 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1513]));
                                const float v1590 = std::get<5>(state.m_atoms.m_entries[loop_v1513]);
                                const float v1591 = std::get<6>(state.m_atoms.m_entries[loop_v1513]);
                                const double v1592 = std::get<7>(state.m_atoms.m_entries[loop_v1513]);
                                const float v1594 = std::get<0>(state.m_atoms.m_entries[v1551]);
                                const float v1595 = std::get<1>(state.m_atoms.m_entries[v1551]);
                                const float v1596 = std::get<2>(state.m_atoms.m_entries[v1551]);
                                const float v1597 = std::get<3>(state.m_atoms.m_entries[v1551]);
                                const float v1598 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1551]));
                                const size_t v1599 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1551]));
                                const float v1600 = std::get<5>(state.m_atoms.m_entries[v1551]);
                                const float v1601 = std::get<6>(state.m_atoms.m_entries[v1551]);
                                const double v1602 = std::get<7>(state.m_atoms.m_entries[v1551]);
                                const size_t v1603 = loop_v1513;
                                std::get<0>(state.m_atoms.m_entries[v1603]) = v1594;
                                std::get<1>(state.m_atoms.m_entries[v1603]) = v1595;
                                std::get<2>(state.m_atoms.m_entries[v1603]) = v1596;
                                std::get<3>(state.m_atoms.m_entries[v1603]) = v1597;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1603])) = v1598;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1603])) = v1599;
                                std::get<5>(state.m_atoms.m_entries[v1603]) = v1600;
                                std::get<6>(state.m_atoms.m_entries[v1603]) = v1601;
                                std::get<7>(state.m_atoms.m_entries[v1603]) = v1602;
                                std::get<0>(state.m_atoms.m_entries[v1551]) = v1584;
                                std::get<1>(state.m_atoms.m_entries[v1551]) = v1585;
                                std::get<2>(state.m_atoms.m_entries[v1551]) = v1586;
                                std::get<3>(state.m_atoms.m_entries[v1551]) = v1587;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1551])) = v1588;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1551])) = v1589;
                                std::get<5>(state.m_atoms.m_entries[v1551]) = v1590;
                                std::get<6>(state.m_atoms.m_entries[v1551]) = v1591;
                                std::get<7>(state.m_atoms.m_entries[v1551]) = v1592;
                                v1604 = false;
                                v1605 = v1551;
                            }
                            else
                            {
                                v1604 = true;
                                v1605 = loop_v1513;
                            }

                            v1660 = v1604;
                            v1661 = v1605;
                        }
                        else
                        {
                            const float v1614 = std::get<6>(state.m_atoms.m_entries[loop_v1513]);
                            const float v1624 = std::get<6>(state.m_atoms.m_entries[v1516]);
                            const double v1626 = static_cast<double>(v1614);
                            const bool v1627 = std::isfinite(v1626);
                            const bool v1628 = (v1627 == true);
                            bool v1635;
                            if (v1628)
                            {
                                const double v1629 = static_cast<double>(v1624);
                                const bool v1630 = std::isfinite(v1629);
                                const bool v1631 = !v1630;
                                bool v1634;
                                if (v1631)
                                {
                                    v1634 = true;
                                }
                                else
                                {
                                    const bool v1632 = (v1624 < v1614);
                                    bool v1633;
                                    if (v1632)
                                    {
                                        v1633 = true;
                                    }
                                    else
                                    {
                                        v1633 = false;
                                    }

                                    v1634 = v1633;
                                }

                                v1635 = v1634;
                            }
                            else
                            {
                                v1635 = false;
                            }

                            const bool v1636 = (v1635 == true);
                            bool v1658;
                            size_t v1659;
                            if (v1636)
                            {
                                const float v1638 = std::get<0>(state.m_atoms.m_entries[loop_v1513]);
                                const float v1639 = std::get<1>(state.m_atoms.m_entries[loop_v1513]);
                                const float v1640 = std::get<2>(state.m_atoms.m_entries[loop_v1513]);
                                const float v1641 = std::get<3>(state.m_atoms.m_entries[loop_v1513]);
                                const float v1642 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1513]));
                                const size_t v1643 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1513]));
                                const float v1644 = std::get<5>(state.m_atoms.m_entries[loop_v1513]);
                                const float v1645 = std::get<6>(state.m_atoms.m_entries[loop_v1513]);
                                const double v1646 = std::get<7>(state.m_atoms.m_entries[loop_v1513]);
                                const float v1648 = std::get<0>(state.m_atoms.m_entries[v1516]);
                                const float v1649 = std::get<1>(state.m_atoms.m_entries[v1516]);
                                const float v1650 = std::get<2>(state.m_atoms.m_entries[v1516]);
                                const float v1651 = std::get<3>(state.m_atoms.m_entries[v1516]);
                                const float v1652 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1516]));
                                const size_t v1653 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1516]));
                                const float v1654 = std::get<5>(state.m_atoms.m_entries[v1516]);
                                const float v1655 = std::get<6>(state.m_atoms.m_entries[v1516]);
                                const double v1656 = std::get<7>(state.m_atoms.m_entries[v1516]);
                                const size_t v1657 = loop_v1513;
                                std::get<0>(state.m_atoms.m_entries[v1657]) = v1648;
                                std::get<1>(state.m_atoms.m_entries[v1657]) = v1649;
                                std::get<2>(state.m_atoms.m_entries[v1657]) = v1650;
                                std::get<3>(state.m_atoms.m_entries[v1657]) = v1651;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1657])) = v1652;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1657])) = v1653;
                                std::get<5>(state.m_atoms.m_entries[v1657]) = v1654;
                                std::get<6>(state.m_atoms.m_entries[v1657]) = v1655;
                                std::get<7>(state.m_atoms.m_entries[v1657]) = v1656;
                                std::get<0>(state.m_atoms.m_entries[v1516]) = v1638;
                                std::get<1>(state.m_atoms.m_entries[v1516]) = v1639;
                                std::get<2>(state.m_atoms.m_entries[v1516]) = v1640;
                                std::get<3>(state.m_atoms.m_entries[v1516]) = v1641;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1516])) = v1642;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1516])) = v1643;
                                std::get<5>(state.m_atoms.m_entries[v1516]) = v1644;
                                std::get<6>(state.m_atoms.m_entries[v1516]) = v1645;
                                std::get<7>(state.m_atoms.m_entries[v1516]) = v1646;
                                v1658 = false;
                                v1659 = v1516;
                            }
                            else
                            {
                                v1658 = true;
                                v1659 = loop_v1513;
                            }

                            v1660 = v1658;
                            v1661 = v1659;
                        }

                        v1662 = v1660;
                        v1663 = v1661;
                    }
                    else
                    {
                        v1662 = true;
                        v1663 = loop_v1513;
                    }

                    loop_v1513 = v1663;
                    if (v1662)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const bool v1664 = (loop_v1124 < input.m_budget);
        size_t v1665;
        if (v1664)
        {
            v1665 = loop_v1124;
        }
        else
        {
            v1665 = input.m_budget;
        }

        [[maybe_unused]] size_t loop_v1666;
        loop_v1666 = 0;
        for (std::size_t v1667 = 0; v1667 < v1665; ++v1667)
        {
            const bool v1668 = (loop_v1666 < 256);
            bool v1708;
            size_t v1709;
            if (v1668)
            {
                const float v1697 = std::get<6>(state.m_atoms.m_entries[loop_v1666]);
                const double v1699 = static_cast<double>(v1697);
                const bool v1700 = std::isfinite(v1699);
                bool v1703;
                if (v1700)
                {
                    const bool v1701 = (0xa7c5acp-40f <= v1697);
                    bool v1702;
                    if (v1701)
                    {
                        v1702 = true;
                    }
                    else
                    {
                        v1702 = false;
                    }

                    v1703 = v1702;
                }
                else
                {
                    v1703 = false;
                }

                const bool v1704 = (v1703 == true);
                bool v1706;
                size_t v1707;
                if (v1704)
                {
                    const size_t v1705 = (static_cast<size_t>(loop_v1666) + static_cast<size_t>(1));
                    v1706 = false;
                    v1707 = v1705;
                }
                else
                {
                    v1706 = true;
                    v1707 = loop_v1666;
                }

                v1708 = v1706;
                v1709 = v1707;
            }
            else
            {
                v1708 = true;
                v1709 = loop_v1666;
            }

            loop_v1666 = v1709;
            if (v1708)
            {
                break;
            }
        }

        const size_t v1710 = loop_v1666;
        state.m_count = v1710;
    }

};
