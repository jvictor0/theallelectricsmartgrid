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
        const size_t v5 = state.m_extraction.m_count;
        const bool v17 = (v5 < input.m_budget);
        size_t v18;
        if (v17)
        {
            v18 = v5;
        }
        else
        {
            v18 = input.m_budget;
        }

        const size_t v32 = state.m_count;
        const bool v36 = (input.m_budget < v5);
        size_t v37;
        if (v36)
        {
            v37 = v5;
        }
        else
        {
            v37 = 0;
        }

        const size_t v38 = (static_cast<size_t>(v37) / static_cast<size_t>(2));
        struct loop_v39_Type
        {
        };

        [[maybe_unused]] loop_v39_Type loop_v39;
        for (std::size_t v40 = 0; v40 < v38; ++v40)
        {
            const size_t v41 = (static_cast<size_t>(v40) + static_cast<size_t>(1));
            const size_t v42 = (static_cast<size_t>(v38) - static_cast<size_t>(v41));
            [[maybe_unused]] size_t loop_v43;
            loop_v43 = v42;
            for (std::size_t v44 = 0; v44 < 12; ++v44)
            {
                const size_t v45 = (static_cast<size_t>(loop_v43) * static_cast<size_t>(2));
                const size_t v46 = (static_cast<size_t>(v45) + static_cast<size_t>(1));
                const bool v47 = (v46 < v37);
                bool v108;
                size_t v109;
                if (v47)
                {
                    const size_t v48 = (static_cast<size_t>(v46) + static_cast<size_t>(1));
                    const bool v49 = (v48 < v37);
                    bool v106;
                    size_t v107;
                    if (v49)
                    {
                        const float v52 = std::get<1>(state.m_extraction.m_peaks.m_entries[v46]);
                        const float v56 = std::get<1>(state.m_extraction.m_peaks.m_entries[v48]);
                        const bool v58 = (v56 < v52);
                        bool v59;
                        if (v58)
                        {
                            v59 = true;
                        }
                        else
                        {
                            v59 = false;
                        }

                        const bool v60 = (v59 == true);
                        size_t v61;
                        if (v60)
                        {
                            v61 = v48;
                        }
                        else
                        {
                            v61 = v46;
                        }

                        const float v64 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v43]);
                        const float v68 = std::get<1>(state.m_extraction.m_peaks.m_entries[v61]);
                        const bool v70 = (v68 < v64);
                        bool v71;
                        if (v70)
                        {
                            v71 = true;
                        }
                        else
                        {
                            v71 = false;
                        }

                        const bool v72 = (v71 == true);
                        bool v82;
                        size_t v83;
                        if (v72)
                        {
                            const float v74 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v43]);
                            const float v75 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v43]);
                            const float v76 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v43]);
                            const float v78 = std::get<0>(state.m_extraction.m_peaks.m_entries[v61]);
                            const float v79 = std::get<1>(state.m_extraction.m_peaks.m_entries[v61]);
                            const float v80 = std::get<2>(state.m_extraction.m_peaks.m_entries[v61]);
                            const size_t v81 = loop_v43;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v81]) = v78;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v81]) = v79;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v81]) = v80;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v61]) = v74;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v61]) = v75;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v61]) = v76;
                            v82 = false;
                            v83 = v61;
                        }
                        else
                        {
                            v82 = true;
                            v83 = loop_v43;
                        }

                        v106 = v82;
                        v107 = v83;
                    }
                    else
                    {
                        const float v86 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v43]);
                        const float v90 = std::get<1>(state.m_extraction.m_peaks.m_entries[v46]);
                        const bool v92 = (v90 < v86);
                        bool v93;
                        if (v92)
                        {
                            v93 = true;
                        }
                        else
                        {
                            v93 = false;
                        }

                        const bool v94 = (v93 == true);
                        bool v104;
                        size_t v105;
                        if (v94)
                        {
                            const float v96 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v43]);
                            const float v97 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v43]);
                            const float v98 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v43]);
                            const float v100 = std::get<0>(state.m_extraction.m_peaks.m_entries[v46]);
                            const float v101 = std::get<1>(state.m_extraction.m_peaks.m_entries[v46]);
                            const float v102 = std::get<2>(state.m_extraction.m_peaks.m_entries[v46]);
                            const size_t v103 = loop_v43;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v103]) = v100;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v103]) = v101;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v103]) = v102;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v46]) = v96;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v46]) = v97;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v46]) = v98;
                            v104 = false;
                            v105 = v46;
                        }
                        else
                        {
                            v104 = true;
                            v105 = loop_v43;
                        }

                        v106 = v104;
                        v107 = v105;
                    }

                    v108 = v106;
                    v109 = v107;
                }
                else
                {
                    v108 = true;
                    v109 = loop_v43;
                }

                loop_v43 = v109;
                if (v108)
                {
                    break;
                }
            }

        }

        struct loop_v110_Type
        {
        };

        [[maybe_unused]] loop_v110_Type loop_v110;
        for (std::size_t v111 = 0; v111 < v37; ++v111)
        {
            const size_t v112 = (static_cast<size_t>(v111) + static_cast<size_t>(1));
            const size_t v113 = (static_cast<size_t>(v37) - static_cast<size_t>(v112));
            const bool v114 = (0 < v113);
            if (v114)
            {
                const float v116 = std::get<0>(state.m_extraction.m_peaks.m_entries[0]);
                const float v117 = std::get<1>(state.m_extraction.m_peaks.m_entries[0]);
                const float v118 = std::get<2>(state.m_extraction.m_peaks.m_entries[0]);
                const float v120 = std::get<0>(state.m_extraction.m_peaks.m_entries[v113]);
                const float v121 = std::get<1>(state.m_extraction.m_peaks.m_entries[v113]);
                const float v122 = std::get<2>(state.m_extraction.m_peaks.m_entries[v113]);
                const size_t v123 = 0;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v123]) = v120;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v123]) = v121;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v123]) = v122;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v113]) = v116;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v113]) = v117;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v113]) = v118;
                [[maybe_unused]] size_t loop_v124;
                loop_v124 = 0;
                for (std::size_t v125 = 0; v125 < 12; ++v125)
                {
                    const size_t v126 = (static_cast<size_t>(loop_v124) * static_cast<size_t>(2));
                    const size_t v127 = (static_cast<size_t>(v126) + static_cast<size_t>(1));
                    const bool v128 = (v127 < v113);
                    bool v189;
                    size_t v190;
                    if (v128)
                    {
                        const size_t v129 = (static_cast<size_t>(v127) + static_cast<size_t>(1));
                        const bool v130 = (v129 < v113);
                        bool v187;
                        size_t v188;
                        if (v130)
                        {
                            const float v133 = std::get<1>(state.m_extraction.m_peaks.m_entries[v127]);
                            const float v137 = std::get<1>(state.m_extraction.m_peaks.m_entries[v129]);
                            const bool v139 = (v137 < v133);
                            bool v140;
                            if (v139)
                            {
                                v140 = true;
                            }
                            else
                            {
                                v140 = false;
                            }

                            const bool v141 = (v140 == true);
                            size_t v142;
                            if (v141)
                            {
                                v142 = v129;
                            }
                            else
                            {
                                v142 = v127;
                            }

                            const float v145 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v124]);
                            const float v149 = std::get<1>(state.m_extraction.m_peaks.m_entries[v142]);
                            const bool v151 = (v149 < v145);
                            bool v152;
                            if (v151)
                            {
                                v152 = true;
                            }
                            else
                            {
                                v152 = false;
                            }

                            const bool v153 = (v152 == true);
                            bool v163;
                            size_t v164;
                            if (v153)
                            {
                                const float v155 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v124]);
                                const float v156 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v124]);
                                const float v157 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v124]);
                                const float v159 = std::get<0>(state.m_extraction.m_peaks.m_entries[v142]);
                                const float v160 = std::get<1>(state.m_extraction.m_peaks.m_entries[v142]);
                                const float v161 = std::get<2>(state.m_extraction.m_peaks.m_entries[v142]);
                                const size_t v162 = loop_v124;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v162]) = v159;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v162]) = v160;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v162]) = v161;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v142]) = v155;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v142]) = v156;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v142]) = v157;
                                v163 = false;
                                v164 = v142;
                            }
                            else
                            {
                                v163 = true;
                                v164 = loop_v124;
                            }

                            v187 = v163;
                            v188 = v164;
                        }
                        else
                        {
                            const float v167 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v124]);
                            const float v171 = std::get<1>(state.m_extraction.m_peaks.m_entries[v127]);
                            const bool v173 = (v171 < v167);
                            bool v174;
                            if (v173)
                            {
                                v174 = true;
                            }
                            else
                            {
                                v174 = false;
                            }

                            const bool v175 = (v174 == true);
                            bool v185;
                            size_t v186;
                            if (v175)
                            {
                                const float v177 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v124]);
                                const float v178 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v124]);
                                const float v179 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v124]);
                                const float v181 = std::get<0>(state.m_extraction.m_peaks.m_entries[v127]);
                                const float v182 = std::get<1>(state.m_extraction.m_peaks.m_entries[v127]);
                                const float v183 = std::get<2>(state.m_extraction.m_peaks.m_entries[v127]);
                                const size_t v184 = loop_v124;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v184]) = v181;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v184]) = v182;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v184]) = v183;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v127]) = v177;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v127]) = v178;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v127]) = v179;
                                v185 = false;
                                v186 = v127;
                            }
                            else
                            {
                                v185 = true;
                                v186 = loop_v124;
                            }

                            v187 = v185;
                            v188 = v186;
                        }

                        v189 = v187;
                        v190 = v188;
                    }
                    else
                    {
                        v189 = true;
                        v190 = loop_v124;
                    }

                    loop_v124 = v190;
                    if (v189)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v191 = (static_cast<size_t>(v18) / static_cast<size_t>(2));
        struct loop_v192_Type
        {
        };

        [[maybe_unused]] loop_v192_Type loop_v192;
        for (std::size_t v193 = 0; v193 < v191; ++v193)
        {
            const size_t v194 = (static_cast<size_t>(v193) + static_cast<size_t>(1));
            const size_t v195 = (static_cast<size_t>(v191) - static_cast<size_t>(v194));
            [[maybe_unused]] size_t loop_v196;
            loop_v196 = v195;
            for (std::size_t v197 = 0; v197 < 12; ++v197)
            {
                const size_t v198 = (static_cast<size_t>(loop_v196) * static_cast<size_t>(2));
                const size_t v199 = (static_cast<size_t>(v198) + static_cast<size_t>(1));
                const bool v200 = (v199 < v18);
                bool v261;
                size_t v262;
                if (v200)
                {
                    const size_t v201 = (static_cast<size_t>(v199) + static_cast<size_t>(1));
                    const bool v202 = (v201 < v18);
                    bool v259;
                    size_t v260;
                    if (v202)
                    {
                        const float v204 = std::get<0>(state.m_extraction.m_peaks.m_entries[v199]);
                        const float v208 = std::get<0>(state.m_extraction.m_peaks.m_entries[v201]);
                        const bool v211 = (v204 < v208);
                        bool v212;
                        if (v211)
                        {
                            v212 = true;
                        }
                        else
                        {
                            v212 = false;
                        }

                        const bool v213 = (v212 == true);
                        size_t v214;
                        if (v213)
                        {
                            v214 = v201;
                        }
                        else
                        {
                            v214 = v199;
                        }

                        const float v216 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v196]);
                        const float v220 = std::get<0>(state.m_extraction.m_peaks.m_entries[v214]);
                        const bool v223 = (v216 < v220);
                        bool v224;
                        if (v223)
                        {
                            v224 = true;
                        }
                        else
                        {
                            v224 = false;
                        }

                        const bool v225 = (v224 == true);
                        bool v235;
                        size_t v236;
                        if (v225)
                        {
                            const float v227 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v196]);
                            const float v228 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v196]);
                            const float v229 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v196]);
                            const float v231 = std::get<0>(state.m_extraction.m_peaks.m_entries[v214]);
                            const float v232 = std::get<1>(state.m_extraction.m_peaks.m_entries[v214]);
                            const float v233 = std::get<2>(state.m_extraction.m_peaks.m_entries[v214]);
                            const size_t v234 = loop_v196;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v234]) = v231;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v234]) = v232;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v234]) = v233;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v214]) = v227;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v214]) = v228;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v214]) = v229;
                            v235 = false;
                            v236 = v214;
                        }
                        else
                        {
                            v235 = true;
                            v236 = loop_v196;
                        }

                        v259 = v235;
                        v260 = v236;
                    }
                    else
                    {
                        const float v238 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v196]);
                        const float v242 = std::get<0>(state.m_extraction.m_peaks.m_entries[v199]);
                        const bool v245 = (v238 < v242);
                        bool v246;
                        if (v245)
                        {
                            v246 = true;
                        }
                        else
                        {
                            v246 = false;
                        }

                        const bool v247 = (v246 == true);
                        bool v257;
                        size_t v258;
                        if (v247)
                        {
                            const float v249 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v196]);
                            const float v250 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v196]);
                            const float v251 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v196]);
                            const float v253 = std::get<0>(state.m_extraction.m_peaks.m_entries[v199]);
                            const float v254 = std::get<1>(state.m_extraction.m_peaks.m_entries[v199]);
                            const float v255 = std::get<2>(state.m_extraction.m_peaks.m_entries[v199]);
                            const size_t v256 = loop_v196;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v256]) = v253;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v256]) = v254;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v256]) = v255;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v199]) = v249;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v199]) = v250;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v199]) = v251;
                            v257 = false;
                            v258 = v199;
                        }
                        else
                        {
                            v257 = true;
                            v258 = loop_v196;
                        }

                        v259 = v257;
                        v260 = v258;
                    }

                    v261 = v259;
                    v262 = v260;
                }
                else
                {
                    v261 = true;
                    v262 = loop_v196;
                }

                loop_v196 = v262;
                if (v261)
                {
                    break;
                }
            }

        }

        struct loop_v263_Type
        {
        };

        [[maybe_unused]] loop_v263_Type loop_v263;
        for (std::size_t v264 = 0; v264 < v18; ++v264)
        {
            const size_t v265 = (static_cast<size_t>(v264) + static_cast<size_t>(1));
            const size_t v266 = (static_cast<size_t>(v18) - static_cast<size_t>(v265));
            const bool v267 = (0 < v266);
            if (v267)
            {
                const float v269 = std::get<0>(state.m_extraction.m_peaks.m_entries[0]);
                const float v270 = std::get<1>(state.m_extraction.m_peaks.m_entries[0]);
                const float v271 = std::get<2>(state.m_extraction.m_peaks.m_entries[0]);
                const float v273 = std::get<0>(state.m_extraction.m_peaks.m_entries[v266]);
                const float v274 = std::get<1>(state.m_extraction.m_peaks.m_entries[v266]);
                const float v275 = std::get<2>(state.m_extraction.m_peaks.m_entries[v266]);
                const size_t v276 = 0;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v276]) = v273;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v276]) = v274;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v276]) = v275;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v266]) = v269;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v266]) = v270;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v266]) = v271;
                [[maybe_unused]] size_t loop_v277;
                loop_v277 = 0;
                for (std::size_t v278 = 0; v278 < 12; ++v278)
                {
                    const size_t v279 = (static_cast<size_t>(loop_v277) * static_cast<size_t>(2));
                    const size_t v280 = (static_cast<size_t>(v279) + static_cast<size_t>(1));
                    const bool v281 = (v280 < v266);
                    bool v342;
                    size_t v343;
                    if (v281)
                    {
                        const size_t v282 = (static_cast<size_t>(v280) + static_cast<size_t>(1));
                        const bool v283 = (v282 < v266);
                        bool v340;
                        size_t v341;
                        if (v283)
                        {
                            const float v285 = std::get<0>(state.m_extraction.m_peaks.m_entries[v280]);
                            const float v289 = std::get<0>(state.m_extraction.m_peaks.m_entries[v282]);
                            const bool v292 = (v285 < v289);
                            bool v293;
                            if (v292)
                            {
                                v293 = true;
                            }
                            else
                            {
                                v293 = false;
                            }

                            const bool v294 = (v293 == true);
                            size_t v295;
                            if (v294)
                            {
                                v295 = v282;
                            }
                            else
                            {
                                v295 = v280;
                            }

                            const float v297 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v277]);
                            const float v301 = std::get<0>(state.m_extraction.m_peaks.m_entries[v295]);
                            const bool v304 = (v297 < v301);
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
                            bool v316;
                            size_t v317;
                            if (v306)
                            {
                                const float v308 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v277]);
                                const float v309 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v277]);
                                const float v310 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v277]);
                                const float v312 = std::get<0>(state.m_extraction.m_peaks.m_entries[v295]);
                                const float v313 = std::get<1>(state.m_extraction.m_peaks.m_entries[v295]);
                                const float v314 = std::get<2>(state.m_extraction.m_peaks.m_entries[v295]);
                                const size_t v315 = loop_v277;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v315]) = v312;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v315]) = v313;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v315]) = v314;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v295]) = v308;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v295]) = v309;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v295]) = v310;
                                v316 = false;
                                v317 = v295;
                            }
                            else
                            {
                                v316 = true;
                                v317 = loop_v277;
                            }

                            v340 = v316;
                            v341 = v317;
                        }
                        else
                        {
                            const float v319 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v277]);
                            const float v323 = std::get<0>(state.m_extraction.m_peaks.m_entries[v280]);
                            const bool v326 = (v319 < v323);
                            bool v327;
                            if (v326)
                            {
                                v327 = true;
                            }
                            else
                            {
                                v327 = false;
                            }

                            const bool v328 = (v327 == true);
                            bool v338;
                            size_t v339;
                            if (v328)
                            {
                                const float v330 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v277]);
                                const float v331 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v277]);
                                const float v332 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v277]);
                                const float v334 = std::get<0>(state.m_extraction.m_peaks.m_entries[v280]);
                                const float v335 = std::get<1>(state.m_extraction.m_peaks.m_entries[v280]);
                                const float v336 = std::get<2>(state.m_extraction.m_peaks.m_entries[v280]);
                                const size_t v337 = loop_v277;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v337]) = v334;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v337]) = v335;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v337]) = v336;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v280]) = v330;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v280]) = v331;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v280]) = v332;
                                v338 = false;
                                v339 = v280;
                            }
                            else
                            {
                                v338 = true;
                                v339 = loop_v277;
                            }

                            v340 = v338;
                            v341 = v339;
                        }

                        v342 = v340;
                        v343 = v341;
                    }
                    else
                    {
                        v342 = true;
                        v343 = loop_v277;
                    }

                    loop_v277 = v343;
                    if (v342)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v344 = (static_cast<size_t>(v32) / static_cast<size_t>(2));
        struct loop_v345_Type
        {
        };

        [[maybe_unused]] loop_v345_Type loop_v345;
        for (std::size_t v346 = 0; v346 < v344; ++v346)
        {
            const size_t v347 = (static_cast<size_t>(v346) + static_cast<size_t>(1));
            const size_t v348 = (static_cast<size_t>(v344) - static_cast<size_t>(v347));
            [[maybe_unused]] size_t loop_v349;
            loop_v349 = v348;
            for (std::size_t v350 = 0; v350 < 12; ++v350)
            {
                const size_t v351 = (static_cast<size_t>(loop_v349) * static_cast<size_t>(2));
                const size_t v352 = (static_cast<size_t>(v351) + static_cast<size_t>(1));
                const bool v353 = (v352 < v32);
                bool v474;
                size_t v475;
                if (v353)
                {
                    const size_t v354 = (static_cast<size_t>(v352) + static_cast<size_t>(1));
                    const bool v355 = (v354 < v32);
                    bool v472;
                    size_t v473;
                    if (v355)
                    {
                        const float v358 = std::get<1>(state.m_atoms.m_entries[v352]);
                        const float v368 = std::get<1>(state.m_atoms.m_entries[v354]);
                        const bool v376 = (v358 < v368);
                        bool v377;
                        if (v376)
                        {
                            v377 = true;
                        }
                        else
                        {
                            v377 = false;
                        }

                        const bool v378 = (v377 == true);
                        size_t v379;
                        if (v378)
                        {
                            v379 = v354;
                        }
                        else
                        {
                            v379 = v352;
                        }

                        const float v382 = std::get<1>(state.m_atoms.m_entries[loop_v349]);
                        const float v392 = std::get<1>(state.m_atoms.m_entries[v379]);
                        const bool v400 = (v382 < v392);
                        bool v401;
                        if (v400)
                        {
                            v401 = true;
                        }
                        else
                        {
                            v401 = false;
                        }

                        const bool v402 = (v401 == true);
                        bool v424;
                        size_t v425;
                        if (v402)
                        {
                            const float v404 = std::get<0>(state.m_atoms.m_entries[loop_v349]);
                            const float v405 = std::get<1>(state.m_atoms.m_entries[loop_v349]);
                            const float v406 = std::get<2>(state.m_atoms.m_entries[loop_v349]);
                            const float v407 = std::get<3>(state.m_atoms.m_entries[loop_v349]);
                            const float v408 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v349]));
                            const size_t v409 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v349]));
                            const float v410 = std::get<5>(state.m_atoms.m_entries[loop_v349]);
                            const float v411 = std::get<6>(state.m_atoms.m_entries[loop_v349]);
                            const double v412 = std::get<7>(state.m_atoms.m_entries[loop_v349]);
                            const float v414 = std::get<0>(state.m_atoms.m_entries[v379]);
                            const float v415 = std::get<1>(state.m_atoms.m_entries[v379]);
                            const float v416 = std::get<2>(state.m_atoms.m_entries[v379]);
                            const float v417 = std::get<3>(state.m_atoms.m_entries[v379]);
                            const float v418 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v379]));
                            const size_t v419 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v379]));
                            const float v420 = std::get<5>(state.m_atoms.m_entries[v379]);
                            const float v421 = std::get<6>(state.m_atoms.m_entries[v379]);
                            const double v422 = std::get<7>(state.m_atoms.m_entries[v379]);
                            const size_t v423 = loop_v349;
                            std::get<0>(state.m_atoms.m_entries[v423]) = v414;
                            std::get<1>(state.m_atoms.m_entries[v423]) = v415;
                            std::get<2>(state.m_atoms.m_entries[v423]) = v416;
                            std::get<3>(state.m_atoms.m_entries[v423]) = v417;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v423])) = v418;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v423])) = v419;
                            std::get<5>(state.m_atoms.m_entries[v423]) = v420;
                            std::get<6>(state.m_atoms.m_entries[v423]) = v421;
                            std::get<7>(state.m_atoms.m_entries[v423]) = v422;
                            std::get<0>(state.m_atoms.m_entries[v379]) = v404;
                            std::get<1>(state.m_atoms.m_entries[v379]) = v405;
                            std::get<2>(state.m_atoms.m_entries[v379]) = v406;
                            std::get<3>(state.m_atoms.m_entries[v379]) = v407;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v379])) = v408;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v379])) = v409;
                            std::get<5>(state.m_atoms.m_entries[v379]) = v410;
                            std::get<6>(state.m_atoms.m_entries[v379]) = v411;
                            std::get<7>(state.m_atoms.m_entries[v379]) = v412;
                            v424 = false;
                            v425 = v379;
                        }
                        else
                        {
                            v424 = true;
                            v425 = loop_v349;
                        }

                        v472 = v424;
                        v473 = v425;
                    }
                    else
                    {
                        const float v428 = std::get<1>(state.m_atoms.m_entries[loop_v349]);
                        const float v438 = std::get<1>(state.m_atoms.m_entries[v352]);
                        const bool v446 = (v428 < v438);
                        bool v447;
                        if (v446)
                        {
                            v447 = true;
                        }
                        else
                        {
                            v447 = false;
                        }

                        const bool v448 = (v447 == true);
                        bool v470;
                        size_t v471;
                        if (v448)
                        {
                            const float v450 = std::get<0>(state.m_atoms.m_entries[loop_v349]);
                            const float v451 = std::get<1>(state.m_atoms.m_entries[loop_v349]);
                            const float v452 = std::get<2>(state.m_atoms.m_entries[loop_v349]);
                            const float v453 = std::get<3>(state.m_atoms.m_entries[loop_v349]);
                            const float v454 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v349]));
                            const size_t v455 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v349]));
                            const float v456 = std::get<5>(state.m_atoms.m_entries[loop_v349]);
                            const float v457 = std::get<6>(state.m_atoms.m_entries[loop_v349]);
                            const double v458 = std::get<7>(state.m_atoms.m_entries[loop_v349]);
                            const float v460 = std::get<0>(state.m_atoms.m_entries[v352]);
                            const float v461 = std::get<1>(state.m_atoms.m_entries[v352]);
                            const float v462 = std::get<2>(state.m_atoms.m_entries[v352]);
                            const float v463 = std::get<3>(state.m_atoms.m_entries[v352]);
                            const float v464 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v352]));
                            const size_t v465 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v352]));
                            const float v466 = std::get<5>(state.m_atoms.m_entries[v352]);
                            const float v467 = std::get<6>(state.m_atoms.m_entries[v352]);
                            const double v468 = std::get<7>(state.m_atoms.m_entries[v352]);
                            const size_t v469 = loop_v349;
                            std::get<0>(state.m_atoms.m_entries[v469]) = v460;
                            std::get<1>(state.m_atoms.m_entries[v469]) = v461;
                            std::get<2>(state.m_atoms.m_entries[v469]) = v462;
                            std::get<3>(state.m_atoms.m_entries[v469]) = v463;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v469])) = v464;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v469])) = v465;
                            std::get<5>(state.m_atoms.m_entries[v469]) = v466;
                            std::get<6>(state.m_atoms.m_entries[v469]) = v467;
                            std::get<7>(state.m_atoms.m_entries[v469]) = v468;
                            std::get<0>(state.m_atoms.m_entries[v352]) = v450;
                            std::get<1>(state.m_atoms.m_entries[v352]) = v451;
                            std::get<2>(state.m_atoms.m_entries[v352]) = v452;
                            std::get<3>(state.m_atoms.m_entries[v352]) = v453;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v352])) = v454;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v352])) = v455;
                            std::get<5>(state.m_atoms.m_entries[v352]) = v456;
                            std::get<6>(state.m_atoms.m_entries[v352]) = v457;
                            std::get<7>(state.m_atoms.m_entries[v352]) = v458;
                            v470 = false;
                            v471 = v352;
                        }
                        else
                        {
                            v470 = true;
                            v471 = loop_v349;
                        }

                        v472 = v470;
                        v473 = v471;
                    }

                    v474 = v472;
                    v475 = v473;
                }
                else
                {
                    v474 = true;
                    v475 = loop_v349;
                }

                loop_v349 = v475;
                if (v474)
                {
                    break;
                }
            }

        }

        struct loop_v476_Type
        {
        };

        [[maybe_unused]] loop_v476_Type loop_v476;
        for (std::size_t v477 = 0; v477 < v32; ++v477)
        {
            const size_t v478 = (static_cast<size_t>(v477) + static_cast<size_t>(1));
            const size_t v479 = (static_cast<size_t>(v32) - static_cast<size_t>(v478));
            const bool v480 = (0 < v479);
            if (v480)
            {
                const float v482 = std::get<0>(state.m_atoms.m_entries[0]);
                const float v483 = std::get<1>(state.m_atoms.m_entries[0]);
                const float v484 = std::get<2>(state.m_atoms.m_entries[0]);
                const float v485 = std::get<3>(state.m_atoms.m_entries[0]);
                const float v486 = std::get<0>(std::get<4>(state.m_atoms.m_entries[0]));
                const size_t v487 = std::get<1>(std::get<4>(state.m_atoms.m_entries[0]));
                const float v488 = std::get<5>(state.m_atoms.m_entries[0]);
                const float v489 = std::get<6>(state.m_atoms.m_entries[0]);
                const double v490 = std::get<7>(state.m_atoms.m_entries[0]);
                const float v492 = std::get<0>(state.m_atoms.m_entries[v479]);
                const float v493 = std::get<1>(state.m_atoms.m_entries[v479]);
                const float v494 = std::get<2>(state.m_atoms.m_entries[v479]);
                const float v495 = std::get<3>(state.m_atoms.m_entries[v479]);
                const float v496 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v479]));
                const size_t v497 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v479]));
                const float v498 = std::get<5>(state.m_atoms.m_entries[v479]);
                const float v499 = std::get<6>(state.m_atoms.m_entries[v479]);
                const double v500 = std::get<7>(state.m_atoms.m_entries[v479]);
                const size_t v501 = 0;
                std::get<0>(state.m_atoms.m_entries[v501]) = v492;
                std::get<1>(state.m_atoms.m_entries[v501]) = v493;
                std::get<2>(state.m_atoms.m_entries[v501]) = v494;
                std::get<3>(state.m_atoms.m_entries[v501]) = v495;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v501])) = v496;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v501])) = v497;
                std::get<5>(state.m_atoms.m_entries[v501]) = v498;
                std::get<6>(state.m_atoms.m_entries[v501]) = v499;
                std::get<7>(state.m_atoms.m_entries[v501]) = v500;
                std::get<0>(state.m_atoms.m_entries[v479]) = v482;
                std::get<1>(state.m_atoms.m_entries[v479]) = v483;
                std::get<2>(state.m_atoms.m_entries[v479]) = v484;
                std::get<3>(state.m_atoms.m_entries[v479]) = v485;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v479])) = v486;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v479])) = v487;
                std::get<5>(state.m_atoms.m_entries[v479]) = v488;
                std::get<6>(state.m_atoms.m_entries[v479]) = v489;
                std::get<7>(state.m_atoms.m_entries[v479]) = v490;
                [[maybe_unused]] size_t loop_v502;
                loop_v502 = 0;
                for (std::size_t v503 = 0; v503 < 12; ++v503)
                {
                    const size_t v504 = (static_cast<size_t>(loop_v502) * static_cast<size_t>(2));
                    const size_t v505 = (static_cast<size_t>(v504) + static_cast<size_t>(1));
                    const bool v506 = (v505 < v479);
                    bool v627;
                    size_t v628;
                    if (v506)
                    {
                        const size_t v507 = (static_cast<size_t>(v505) + static_cast<size_t>(1));
                        const bool v508 = (v507 < v479);
                        bool v625;
                        size_t v626;
                        if (v508)
                        {
                            const float v511 = std::get<1>(state.m_atoms.m_entries[v505]);
                            const float v521 = std::get<1>(state.m_atoms.m_entries[v507]);
                            const bool v529 = (v511 < v521);
                            bool v530;
                            if (v529)
                            {
                                v530 = true;
                            }
                            else
                            {
                                v530 = false;
                            }

                            const bool v531 = (v530 == true);
                            size_t v532;
                            if (v531)
                            {
                                v532 = v507;
                            }
                            else
                            {
                                v532 = v505;
                            }

                            const float v535 = std::get<1>(state.m_atoms.m_entries[loop_v502]);
                            const float v545 = std::get<1>(state.m_atoms.m_entries[v532]);
                            const bool v553 = (v535 < v545);
                            bool v554;
                            if (v553)
                            {
                                v554 = true;
                            }
                            else
                            {
                                v554 = false;
                            }

                            const bool v555 = (v554 == true);
                            bool v577;
                            size_t v578;
                            if (v555)
                            {
                                const float v557 = std::get<0>(state.m_atoms.m_entries[loop_v502]);
                                const float v558 = std::get<1>(state.m_atoms.m_entries[loop_v502]);
                                const float v559 = std::get<2>(state.m_atoms.m_entries[loop_v502]);
                                const float v560 = std::get<3>(state.m_atoms.m_entries[loop_v502]);
                                const float v561 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v502]));
                                const size_t v562 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v502]));
                                const float v563 = std::get<5>(state.m_atoms.m_entries[loop_v502]);
                                const float v564 = std::get<6>(state.m_atoms.m_entries[loop_v502]);
                                const double v565 = std::get<7>(state.m_atoms.m_entries[loop_v502]);
                                const float v567 = std::get<0>(state.m_atoms.m_entries[v532]);
                                const float v568 = std::get<1>(state.m_atoms.m_entries[v532]);
                                const float v569 = std::get<2>(state.m_atoms.m_entries[v532]);
                                const float v570 = std::get<3>(state.m_atoms.m_entries[v532]);
                                const float v571 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v532]));
                                const size_t v572 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v532]));
                                const float v573 = std::get<5>(state.m_atoms.m_entries[v532]);
                                const float v574 = std::get<6>(state.m_atoms.m_entries[v532]);
                                const double v575 = std::get<7>(state.m_atoms.m_entries[v532]);
                                const size_t v576 = loop_v502;
                                std::get<0>(state.m_atoms.m_entries[v576]) = v567;
                                std::get<1>(state.m_atoms.m_entries[v576]) = v568;
                                std::get<2>(state.m_atoms.m_entries[v576]) = v569;
                                std::get<3>(state.m_atoms.m_entries[v576]) = v570;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v576])) = v571;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v576])) = v572;
                                std::get<5>(state.m_atoms.m_entries[v576]) = v573;
                                std::get<6>(state.m_atoms.m_entries[v576]) = v574;
                                std::get<7>(state.m_atoms.m_entries[v576]) = v575;
                                std::get<0>(state.m_atoms.m_entries[v532]) = v557;
                                std::get<1>(state.m_atoms.m_entries[v532]) = v558;
                                std::get<2>(state.m_atoms.m_entries[v532]) = v559;
                                std::get<3>(state.m_atoms.m_entries[v532]) = v560;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v532])) = v561;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v532])) = v562;
                                std::get<5>(state.m_atoms.m_entries[v532]) = v563;
                                std::get<6>(state.m_atoms.m_entries[v532]) = v564;
                                std::get<7>(state.m_atoms.m_entries[v532]) = v565;
                                v577 = false;
                                v578 = v532;
                            }
                            else
                            {
                                v577 = true;
                                v578 = loop_v502;
                            }

                            v625 = v577;
                            v626 = v578;
                        }
                        else
                        {
                            const float v581 = std::get<1>(state.m_atoms.m_entries[loop_v502]);
                            const float v591 = std::get<1>(state.m_atoms.m_entries[v505]);
                            const bool v599 = (v581 < v591);
                            bool v600;
                            if (v599)
                            {
                                v600 = true;
                            }
                            else
                            {
                                v600 = false;
                            }

                            const bool v601 = (v600 == true);
                            bool v623;
                            size_t v624;
                            if (v601)
                            {
                                const float v603 = std::get<0>(state.m_atoms.m_entries[loop_v502]);
                                const float v604 = std::get<1>(state.m_atoms.m_entries[loop_v502]);
                                const float v605 = std::get<2>(state.m_atoms.m_entries[loop_v502]);
                                const float v606 = std::get<3>(state.m_atoms.m_entries[loop_v502]);
                                const float v607 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v502]));
                                const size_t v608 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v502]));
                                const float v609 = std::get<5>(state.m_atoms.m_entries[loop_v502]);
                                const float v610 = std::get<6>(state.m_atoms.m_entries[loop_v502]);
                                const double v611 = std::get<7>(state.m_atoms.m_entries[loop_v502]);
                                const float v613 = std::get<0>(state.m_atoms.m_entries[v505]);
                                const float v614 = std::get<1>(state.m_atoms.m_entries[v505]);
                                const float v615 = std::get<2>(state.m_atoms.m_entries[v505]);
                                const float v616 = std::get<3>(state.m_atoms.m_entries[v505]);
                                const float v617 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v505]));
                                const size_t v618 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v505]));
                                const float v619 = std::get<5>(state.m_atoms.m_entries[v505]);
                                const float v620 = std::get<6>(state.m_atoms.m_entries[v505]);
                                const double v621 = std::get<7>(state.m_atoms.m_entries[v505]);
                                const size_t v622 = loop_v502;
                                std::get<0>(state.m_atoms.m_entries[v622]) = v613;
                                std::get<1>(state.m_atoms.m_entries[v622]) = v614;
                                std::get<2>(state.m_atoms.m_entries[v622]) = v615;
                                std::get<3>(state.m_atoms.m_entries[v622]) = v616;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v622])) = v617;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v622])) = v618;
                                std::get<5>(state.m_atoms.m_entries[v622]) = v619;
                                std::get<6>(state.m_atoms.m_entries[v622]) = v620;
                                std::get<7>(state.m_atoms.m_entries[v622]) = v621;
                                std::get<0>(state.m_atoms.m_entries[v505]) = v603;
                                std::get<1>(state.m_atoms.m_entries[v505]) = v604;
                                std::get<2>(state.m_atoms.m_entries[v505]) = v605;
                                std::get<3>(state.m_atoms.m_entries[v505]) = v606;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v505])) = v607;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v505])) = v608;
                                std::get<5>(state.m_atoms.m_entries[v505]) = v609;
                                std::get<6>(state.m_atoms.m_entries[v505]) = v610;
                                std::get<7>(state.m_atoms.m_entries[v505]) = v611;
                                v623 = false;
                                v624 = v505;
                            }
                            else
                            {
                                v623 = true;
                                v624 = loop_v502;
                            }

                            v625 = v623;
                            v626 = v624;
                        }

                        v627 = v625;
                        v628 = v626;
                    }
                    else
                    {
                        v627 = true;
                        v628 = loop_v502;
                    }

                    loop_v502 = v628;
                    if (v627)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        struct loop_v629_Type
        {
        };

        [[maybe_unused]] loop_v629_Type loop_v629;
        for (std::size_t v630 = 0; v630 < v32; ++v630)
        {
            const float v649 = std::get<1>(state.m_atoms.m_entries[v630]);
            const float v652 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v630]));
            const size_t v653 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v630]));
            const float v655 = std::get<6>(state.m_atoms.m_entries[v630]);
            const double v657 = static_cast<double>(input.m_density[v653]);
            const bool v658 = (0x119799812dea11p-92 <= v657);
            double v660;
            if (v658)
            {
                const double v659 = static_cast<double>(input.m_density[v653]);
                v660 = v659;
            }
            else
            {
                v660 = 0x119799812dea11p-92;
            }

            const bool v661 = (v653 < 3);
            size_t v663;
            if (v661)
            {
                const size_t v662 = (static_cast<size_t>(v653) + static_cast<size_t>(1));
                v663 = v662;
            }
            else
            {
                v663 = 0;
            }

            const double v664 = static_cast<double>(input.m_density[v663]);
            const bool v665 = (0x119799812dea11p-92 <= v664);
            double v670;
            if (v665)
            {
                const bool v666 = (v653 < 3);
                size_t v668;
                if (v666)
                {
                    const size_t v667 = (static_cast<size_t>(v653) + static_cast<size_t>(1));
                    v668 = v667;
                }
                else
                {
                    v668 = 0;
                }

                const double v669 = static_cast<double>(input.m_density[v668]);
                v670 = v669;
            }
            else
            {
                v670 = 0x119799812dea11p-92;
            }

            const bool v671 = (v660 == v670);
            const bool v672 = (v671 == true);
            float v681;
            if (v672)
            {
                const float v673 = static_cast<float>(v660);
                v681 = v673;
            }
            else
            {
                const double v674 = static_cast<double>(v652);
                const double v675 = (v670 / v660);
                const double v676 = std::log(v675);
                const double v677 = (v674 * v676);
                const double v678 = std::exp(v677);
                const double v679 = (v660 * v678);
                const float v680 = static_cast<float>(v679);
                v681 = v680;
            }

            std::get<0>(state.m_matcher.m_atoms[v630]) = v649;
            std::get<1>(state.m_matcher.m_atoms[v630]) = v655;
            std::get<2>(state.m_matcher.m_atoms[v630]) = v681;
        }

        struct loop_v682_Type
        {
        };

        [[maybe_unused]] loop_v682_Type loop_v682;
        for (std::size_t v683 = 0; v683 < v18; ++v683)
        {
            const float v701 = std::get<0>(state.m_extraction.m_peaks.m_entries[v683]);
            const float v702 = std::get<1>(state.m_extraction.m_peaks.m_entries[v683]);
            const double v704 = static_cast<double>(v701);
            const double v705 = std::log2(v704);
            const float v706 = static_cast<float>(v705);
            std::get<0>(state.m_matcher.m_peaks[v683]) = v706;
            std::get<1>(state.m_matcher.m_peaks[v683]) = v702;
            const bool v707 = false;
            state.m_claimed[v683] = v707;
        }

        SpectralMatcher32::Input v708;
        v708.m_atoms = v32;
        v708.m_peaks = v18;
        SpectralMatcher32::Process(state.m_matcher, v708);
        struct loop_v709_Type
        {
        };

        [[maybe_unused]] loop_v709_Type loop_v709;
        for (std::size_t v710 = 0; v710 < v32; ++v710)
        {
            const float v728 = std::get<0>(state.m_atoms.m_entries[v710]);
            const float v729 = std::get<1>(state.m_atoms.m_entries[v710]);
            const float v731 = std::get<3>(state.m_atoms.m_entries[v710]);
            const float v732 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v710]));
            const size_t v733 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v710]));
            const float v734 = std::get<5>(state.m_atoms.m_entries[v710]);
            const float v735 = std::get<6>(state.m_atoms.m_entries[v710]);
            const double v736 = std::get<7>(state.m_atoms.m_entries[v710]);
            const size_t v754 = state.m_matcher.m_assignment[v710];
            const bool v755 = (v754 < v18);
            if (v755)
            {
                const float v773 = std::get<0>(state.m_extraction.m_peaks.m_entries[v754]);
                const float v774 = std::get<1>(state.m_extraction.m_peaks.m_entries[v754]);
                const float v775 = std::get<2>(state.m_extraction.m_peaks.m_entries[v754]);
                const float v793 = std::get<0>(state.m_matcher.m_peaks[v754]);
                const bool v795 = true;
                state.m_claimed[v754] = v795;
                const bool v796 = (v735 <= v774);
                float v863;
                float v864;
                float v865;
                float v866;
                size_t v867;
                if (v796)
                {
                    const float v797 = (v793 + 0xa00000p-20f);
                    const bool v798 = (v797 <= 0.0f);
                    float v853;
                    if (v798)
                    {
                        const double v799 = static_cast<double>(input.m_linearFrequency[0]);
                        const bool v800 = (0x119799812dea11p-92 <= v799);
                        double v802;
                        if (v800)
                        {
                            const double v801 = static_cast<double>(input.m_linearFrequency[0]);
                            v802 = v801;
                        }
                        else
                        {
                            v802 = 0x119799812dea11p-92;
                        }

                        const float v803 = static_cast<float>(v802);
                        v853 = v803;
                    }
                    else
                    {
                        const float v804 = (v793 + 0xa00000p-20f);
                        const bool v805 = (0xc00000p-21f < v804);
                        float v852;
                        if (v805)
                        {
                            const double v806 = static_cast<double>(input.m_linearFrequency[3]);
                            const bool v807 = (0x119799812dea11p-92 <= v806);
                            double v809;
                            if (v807)
                            {
                                const double v808 = static_cast<double>(input.m_linearFrequency[3]);
                                v809 = v808;
                            }
                            else
                            {
                                v809 = 0x119799812dea11p-92;
                            }

                            const float v810 = static_cast<float>(v809);
                            v852 = v810;
                        }
                        else
                        {
                            const float v811 = (v793 + 0xa00000p-20f);
                            const bool v812 = (v811 <= 0x800000p-22f);
                            float v825;
                            size_t v826;
                            if (v812)
                            {
                                const float v813 = (v793 + 0xa00000p-20f);
                                const float v814 = (v813 / 0x800000p-22f);
                                v825 = v814;
                                v826 = 0;
                            }
                            else
                            {
                                const float v815 = (v793 + 0xa00000p-20f);
                                const bool v816 = (v815 <= 0x800000p-21f);
                                float v823;
                                size_t v824;
                                if (v816)
                                {
                                    const float v817 = (v793 + 0xa00000p-20f);
                                    const float v818 = (v817 - 0x800000p-22f);
                                    const float v819 = (v818 / 0x800000p-22f);
                                    v823 = v819;
                                    v824 = 1;
                                }
                                else
                                {
                                    const float v820 = (v793 + 0xa00000p-20f);
                                    const float v821 = (v820 - 0x800000p-21f);
                                    const float v822 = (v821 / 0x800000p-22f);
                                    v823 = v822;
                                    v824 = 2;
                                }

                                v825 = v823;
                                v826 = v824;
                            }

                            const double v827 = static_cast<double>(input.m_linearFrequency[v826]);
                            const bool v828 = (0x119799812dea11p-92 <= v827);
                            double v830;
                            if (v828)
                            {
                                const double v829 = static_cast<double>(input.m_linearFrequency[v826]);
                                v830 = v829;
                            }
                            else
                            {
                                v830 = 0x119799812dea11p-92;
                            }

                            const bool v831 = (v826 < 3);
                            size_t v833;
                            if (v831)
                            {
                                const size_t v832 = (static_cast<size_t>(v826) + static_cast<size_t>(1));
                                v833 = v832;
                            }
                            else
                            {
                                v833 = 0;
                            }

                            const double v834 = static_cast<double>(input.m_linearFrequency[v833]);
                            const bool v835 = (0x119799812dea11p-92 <= v834);
                            double v840;
                            if (v835)
                            {
                                const bool v836 = (v826 < 3);
                                size_t v838;
                                if (v836)
                                {
                                    const size_t v837 = (static_cast<size_t>(v826) + static_cast<size_t>(1));
                                    v838 = v837;
                                }
                                else
                                {
                                    v838 = 0;
                                }

                                const double v839 = static_cast<double>(input.m_linearFrequency[v838]);
                                v840 = v839;
                            }
                            else
                            {
                                v840 = 0x119799812dea11p-92;
                            }

                            const bool v841 = (v830 == v840);
                            const bool v842 = (v841 == true);
                            float v851;
                            if (v842)
                            {
                                const float v843 = static_cast<float>(v830);
                                v851 = v843;
                            }
                            else
                            {
                                const double v844 = static_cast<double>(v825);
                                const double v845 = (v840 / v830);
                                const double v846 = std::log(v845);
                                const double v847 = (v844 * v846);
                                const double v848 = std::exp(v847);
                                const double v849 = (v830 * v848);
                                const float v850 = static_cast<float>(v849);
                                v851 = v850;
                            }

                            v852 = v851;
                        }

                        v853 = v852;
                    }

                    const float v854 = (v793 + 0xa00000p-20f);
                    const float v855 = (v854 * v853);
                    const float v856 = (v855 * 0x800000p-21f);
                    const float v857 = std::floor(v856);
                    const double v858 = static_cast<double>(v857);
                    const std::int64_t v859 = CodegenInteger::SaturatingFromFloat(v858);
                    const std::int64_t v860 = CodegenInteger::FloorMod(v859, static_cast<std::int64_t>(4LL));
                    const float v861 = (v856 - v857);
                    const size_t v862 = static_cast<size_t>(v860);
                    v863 = v773;
                    v864 = v793;
                    v865 = v775;
                    v866 = v861;
                    v867 = v862;
                }
                else
                {
                    v863 = v728;
                    v864 = v729;
                    v865 = v731;
                    v866 = v732;
                    v867 = v733;
                }

                const double v868 = static_cast<double>(input.m_portamento[v867]);
                const bool v869 = (0x119799812dea11p-92 <= v868);
                double v871;
                if (v869)
                {
                    const double v870 = static_cast<double>(input.m_portamento[v867]);
                    v871 = v870;
                }
                else
                {
                    v871 = 0x119799812dea11p-92;
                }

                const bool v872 = (v867 < 3);
                size_t v874;
                if (v872)
                {
                    const size_t v873 = (static_cast<size_t>(v867) + static_cast<size_t>(1));
                    v874 = v873;
                }
                else
                {
                    v874 = 0;
                }

                const double v875 = static_cast<double>(input.m_portamento[v874]);
                const bool v876 = (0x119799812dea11p-92 <= v875);
                double v881;
                if (v876)
                {
                    const bool v877 = (v867 < 3);
                    size_t v879;
                    if (v877)
                    {
                        const size_t v878 = (static_cast<size_t>(v867) + static_cast<size_t>(1));
                        v879 = v878;
                    }
                    else
                    {
                        v879 = 0;
                    }

                    const double v880 = static_cast<double>(input.m_portamento[v879]);
                    v881 = v880;
                }
                else
                {
                    v881 = 0x119799812dea11p-92;
                }

                const bool v882 = (v871 == v881);
                const bool v883 = (v882 == true);
                float v892;
                if (v883)
                {
                    const float v884 = static_cast<float>(v871);
                    v892 = v884;
                }
                else
                {
                    const double v885 = static_cast<double>(v866);
                    const double v886 = (v881 / v871);
                    const double v887 = std::log(v886);
                    const double v888 = (v885 * v887);
                    const double v889 = std::exp(v888);
                    const double v890 = (v871 * v889);
                    const float v891 = static_cast<float>(v890);
                    v892 = v891;
                }

                const float v893 = (v863 - v734);
                const float v894 = (v892 * v893);
                const float v895 = (v734 + v894);
                const bool v896 = (v735 < v774);
                float v947;
                if (v896)
                {
                    const double v897 = static_cast<double>(input.m_attack[v867]);
                    const bool v898 = (0x119799812dea11p-92 <= v897);
                    double v900;
                    if (v898)
                    {
                        const double v899 = static_cast<double>(input.m_attack[v867]);
                        v900 = v899;
                    }
                    else
                    {
                        v900 = 0x119799812dea11p-92;
                    }

                    const bool v901 = (v867 < 3);
                    size_t v903;
                    if (v901)
                    {
                        const size_t v902 = (static_cast<size_t>(v867) + static_cast<size_t>(1));
                        v903 = v902;
                    }
                    else
                    {
                        v903 = 0;
                    }

                    const double v904 = static_cast<double>(input.m_attack[v903]);
                    const bool v905 = (0x119799812dea11p-92 <= v904);
                    double v910;
                    if (v905)
                    {
                        const bool v906 = (v867 < 3);
                        size_t v908;
                        if (v906)
                        {
                            const size_t v907 = (static_cast<size_t>(v867) + static_cast<size_t>(1));
                            v908 = v907;
                        }
                        else
                        {
                            v908 = 0;
                        }

                        const double v909 = static_cast<double>(input.m_attack[v908]);
                        v910 = v909;
                    }
                    else
                    {
                        v910 = 0x119799812dea11p-92;
                    }

                    const bool v911 = (v900 == v910);
                    const bool v912 = (v911 == true);
                    float v921;
                    if (v912)
                    {
                        const float v913 = static_cast<float>(v900);
                        v921 = v913;
                    }
                    else
                    {
                        const double v914 = static_cast<double>(v866);
                        const double v915 = (v910 / v900);
                        const double v916 = std::log(v915);
                        const double v917 = (v914 * v916);
                        const double v918 = std::exp(v917);
                        const double v919 = (v900 * v918);
                        const float v920 = static_cast<float>(v919);
                        v921 = v920;
                    }

                    v947 = v921;
                }
                else
                {
                    const double v922 = static_cast<double>(input.m_decay[v867]);
                    const bool v923 = (0x119799812dea11p-92 <= v922);
                    double v925;
                    if (v923)
                    {
                        const double v924 = static_cast<double>(input.m_decay[v867]);
                        v925 = v924;
                    }
                    else
                    {
                        v925 = 0x119799812dea11p-92;
                    }

                    const bool v926 = (v867 < 3);
                    size_t v928;
                    if (v926)
                    {
                        const size_t v927 = (static_cast<size_t>(v867) + static_cast<size_t>(1));
                        v928 = v927;
                    }
                    else
                    {
                        v928 = 0;
                    }

                    const double v929 = static_cast<double>(input.m_decay[v928]);
                    const bool v930 = (0x119799812dea11p-92 <= v929);
                    double v935;
                    if (v930)
                    {
                        const bool v931 = (v867 < 3);
                        size_t v933;
                        if (v931)
                        {
                            const size_t v932 = (static_cast<size_t>(v867) + static_cast<size_t>(1));
                            v933 = v932;
                        }
                        else
                        {
                            v933 = 0;
                        }

                        const double v934 = static_cast<double>(input.m_decay[v933]);
                        v935 = v934;
                    }
                    else
                    {
                        v935 = 0x119799812dea11p-92;
                    }

                    const bool v936 = (v925 == v935);
                    const bool v937 = (v936 == true);
                    float v946;
                    if (v937)
                    {
                        const float v938 = static_cast<float>(v925);
                        v946 = v938;
                    }
                    else
                    {
                        const double v939 = static_cast<double>(v866);
                        const double v940 = (v935 / v925);
                        const double v941 = std::log(v940);
                        const double v942 = (v939 * v941);
                        const double v943 = std::exp(v942);
                        const double v944 = (v925 * v943);
                        const float v945 = static_cast<float>(v944);
                        v946 = v945;
                    }

                    v947 = v946;
                }

                const float v948 = (v774 - v735);
                const float v949 = (v947 * v948);
                const float v950 = (v735 + v949);
                std::get<0>(state.m_atoms.m_entries[v710]) = v863;
                std::get<1>(state.m_atoms.m_entries[v710]) = v864;
                std::get<2>(state.m_atoms.m_entries[v710]) = v774;
                std::get<3>(state.m_atoms.m_entries[v710]) = v865;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v710])) = v866;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v710])) = v867;
                std::get<5>(state.m_atoms.m_entries[v710]) = v895;
                std::get<6>(state.m_atoms.m_entries[v710]) = v950;
                std::get<7>(state.m_atoms.m_entries[v710]) = v736;
            }
            else
            {
                const float v970 = std::get<2>(state.m_matcher.m_atoms[v710]);
                const float v971 = (v729 + v970);
                struct loop_v972_Type
                {
                    bool m_fst;
                    size_t m_snd;
                };

                [[maybe_unused]] loop_v972_Type loop_v972;
                loop_v972.m_fst = false;
                loop_v972.m_snd = 0;
                for (std::size_t v973 = 0; v973 < v18; ++v973)
                {
                    const bool v974 = (loop_v972.m_snd < 256);
                    bool v1021;
                    bool v1022;
                    size_t v1023;
                    if (v974)
                    {
                        const float v992 = std::get<0>(state.m_matcher.m_peaks[loop_v972.m_snd]);
                        const float v993 = std::get<1>(state.m_matcher.m_peaks[loop_v972.m_snd]);
                        const bool v994 = (v971 < v992);
                        bool v1018;
                        bool v1019;
                        size_t v1020;
                        if (v994)
                        {
                            v1018 = true;
                            v1019 = false;
                            v1020 = loop_v972.m_snd;
                        }
                        else
                        {
                            const float v995 = (v992 - v729);
                            const bool v996 = (v995 < 0.0f);
                            float v998;
                            if (v996)
                            {
                                const float v997 = (-v995);
                                v998 = v997;
                            }
                            else
                            {
                                v998 = v995;
                            }

                            const bool v999 = (v970 < v998);
                            bool v1000;
                            if (v999)
                            {
                                v1000 = true;
                            }
                            else
                            {
                                v1000 = false;
                            }

                            bool v1004;
                            if (v1000)
                            {
                                v1004 = true;
                            }
                            else
                            {
                                const float v1001 = (v993 / v735);
                                const bool v1002 = (v1001 < 0x83126fp-33f);
                                bool v1003;
                                if (v1002)
                                {
                                    v1003 = true;
                                }
                                else
                                {
                                    v1003 = false;
                                }

                                v1004 = v1003;
                            }

                            const bool v1005 = (v1004 == true);
                            float v1012;
                            if (v1005)
                            {
                                const float v1006 = (-1.0f);
                                v1012 = v1006;
                            }
                            else
                            {
                                const bool v1007 = (v970 <= 0.0f);
                                float v1011;
                                if (v1007)
                                {
                                    v1011 = v993;
                                }
                                else
                                {
                                    const float v1008 = (v998 / v970);
                                    const float v1009 = (1.0f - v1008);
                                    const float v1010 = (v993 * v1009);
                                    v1011 = v1010;
                                }

                                v1012 = v1011;
                            }

                            const bool v1013 = (v735 < v1012);
                            bool v1015;
                            bool v1016;
                            size_t v1017;
                            if (v1013)
                            {
                                v1015 = true;
                                v1016 = true;
                                v1017 = loop_v972.m_snd;
                            }
                            else
                            {
                                const size_t v1014 = (static_cast<size_t>(loop_v972.m_snd) + static_cast<size_t>(1));
                                v1015 = false;
                                v1016 = false;
                                v1017 = v1014;
                            }

                            v1018 = v1015;
                            v1019 = v1016;
                            v1020 = v1017;
                        }

                        v1021 = v1018;
                        v1022 = v1019;
                        v1023 = v1020;
                    }
                    else
                    {
                        v1021 = true;
                        v1022 = false;
                        v1023 = loop_v972.m_snd;
                    }

                    loop_v972.m_fst = v1022;
                    loop_v972.m_snd = v1023;
                    if (v1021)
                    {
                        break;
                    }
                }

                const bool v1024 = (loop_v972.m_fst == true);
                float v1081;
                float v1082;
                if (v1024)
                {
                    v1081 = v734;
                    v1082 = 0.0f;
                }
                else
                {
                    const double v1025 = static_cast<double>(input.m_portamento[v733]);
                    const bool v1026 = (0x119799812dea11p-92 <= v1025);
                    double v1028;
                    if (v1026)
                    {
                        const double v1027 = static_cast<double>(input.m_portamento[v733]);
                        v1028 = v1027;
                    }
                    else
                    {
                        v1028 = 0x119799812dea11p-92;
                    }

                    const bool v1029 = (v733 < 3);
                    size_t v1031;
                    if (v1029)
                    {
                        const size_t v1030 = (static_cast<size_t>(v733) + static_cast<size_t>(1));
                        v1031 = v1030;
                    }
                    else
                    {
                        v1031 = 0;
                    }

                    const double v1032 = static_cast<double>(input.m_portamento[v1031]);
                    const bool v1033 = (0x119799812dea11p-92 <= v1032);
                    double v1038;
                    if (v1033)
                    {
                        const bool v1034 = (v733 < 3);
                        size_t v1036;
                        if (v1034)
                        {
                            const size_t v1035 = (static_cast<size_t>(v733) + static_cast<size_t>(1));
                            v1036 = v1035;
                        }
                        else
                        {
                            v1036 = 0;
                        }

                        const double v1037 = static_cast<double>(input.m_portamento[v1036]);
                        v1038 = v1037;
                    }
                    else
                    {
                        v1038 = 0x119799812dea11p-92;
                    }

                    const bool v1039 = (v1028 == v1038);
                    const bool v1040 = (v1039 == true);
                    float v1049;
                    if (v1040)
                    {
                        const float v1041 = static_cast<float>(v1028);
                        v1049 = v1041;
                    }
                    else
                    {
                        const double v1042 = static_cast<double>(v732);
                        const double v1043 = (v1038 / v1028);
                        const double v1044 = std::log(v1043);
                        const double v1045 = (v1042 * v1044);
                        const double v1046 = std::exp(v1045);
                        const double v1047 = (v1028 * v1046);
                        const float v1048 = static_cast<float>(v1047);
                        v1049 = v1048;
                    }

                    const float v1050 = (v728 - v734);
                    const float v1051 = (v1049 * v1050);
                    const float v1052 = (v734 + v1051);
                    const double v1053 = static_cast<double>(input.m_decay[v733]);
                    const bool v1054 = (0x119799812dea11p-92 <= v1053);
                    double v1056;
                    if (v1054)
                    {
                        const double v1055 = static_cast<double>(input.m_decay[v733]);
                        v1056 = v1055;
                    }
                    else
                    {
                        v1056 = 0x119799812dea11p-92;
                    }

                    const bool v1057 = (v733 < 3);
                    size_t v1059;
                    if (v1057)
                    {
                        const size_t v1058 = (static_cast<size_t>(v733) + static_cast<size_t>(1));
                        v1059 = v1058;
                    }
                    else
                    {
                        v1059 = 0;
                    }

                    const double v1060 = static_cast<double>(input.m_decay[v1059]);
                    const bool v1061 = (0x119799812dea11p-92 <= v1060);
                    double v1066;
                    if (v1061)
                    {
                        const bool v1062 = (v733 < 3);
                        size_t v1064;
                        if (v1062)
                        {
                            const size_t v1063 = (static_cast<size_t>(v733) + static_cast<size_t>(1));
                            v1064 = v1063;
                        }
                        else
                        {
                            v1064 = 0;
                        }

                        const double v1065 = static_cast<double>(input.m_decay[v1064]);
                        v1066 = v1065;
                    }
                    else
                    {
                        v1066 = 0x119799812dea11p-92;
                    }

                    const bool v1067 = (v1056 == v1066);
                    const bool v1068 = (v1067 == true);
                    float v1077;
                    if (v1068)
                    {
                        const float v1069 = static_cast<float>(v1056);
                        v1077 = v1069;
                    }
                    else
                    {
                        const double v1070 = static_cast<double>(v732);
                        const double v1071 = (v1066 / v1056);
                        const double v1072 = std::log(v1071);
                        const double v1073 = (v1070 * v1072);
                        const double v1074 = std::exp(v1073);
                        const double v1075 = (v1056 * v1074);
                        const float v1076 = static_cast<float>(v1075);
                        v1077 = v1076;
                    }

                    const float v1078 = (0.0f - v735);
                    const float v1079 = (v1077 * v1078);
                    const float v1080 = (v735 + v1079);
                    v1081 = v1052;
                    v1082 = v1080;
                }

                const float v1083 = 0.0f;
                std::get<0>(state.m_atoms.m_entries[v710]) = v728;
                std::get<1>(state.m_atoms.m_entries[v710]) = v729;
                std::get<2>(state.m_atoms.m_entries[v710]) = v1083;
                std::get<3>(state.m_atoms.m_entries[v710]) = v731;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v710])) = v732;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v710])) = v733;
                std::get<5>(state.m_atoms.m_entries[v710]) = v1081;
                std::get<6>(state.m_atoms.m_entries[v710]) = v1082;
                std::get<7>(state.m_atoms.m_entries[v710]) = v736;
            }

        }

        [[maybe_unused]] size_t loop_v1084;
        loop_v1084 = v32;
        for (std::size_t v1085 = 0; v1085 < v18; ++v1085)
        {
            const float v1103 = std::get<0>(state.m_extraction.m_peaks.m_entries[v1085]);
            const float v1104 = std::get<1>(state.m_extraction.m_peaks.m_entries[v1085]);
            const float v1105 = std::get<2>(state.m_extraction.m_peaks.m_entries[v1085]);
            const bool v1123 = state.m_claimed[v1085];
            const bool v1124 = !v1123;
            bool v1127;
            if (v1124)
            {
                const bool v1125 = (0xa7c5acp-40f <= v1104);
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
            else
            {
                v1127 = false;
            }

            const bool v1128 = (v1127 == true);
            size_t v1277;
            if (v1128)
            {
                const bool v1129 = (loop_v1084 < 512);
                size_t v1276;
                if (v1129)
                {
                    const float v1147 = std::get<0>(state.m_matcher.m_peaks[v1085]);
                    const float v1149 = (v1147 + 0xa00000p-20f);
                    const bool v1150 = (v1149 <= 0.0f);
                    float v1205;
                    if (v1150)
                    {
                        const double v1151 = static_cast<double>(input.m_linearFrequency[0]);
                        const bool v1152 = (0x119799812dea11p-92 <= v1151);
                        double v1154;
                        if (v1152)
                        {
                            const double v1153 = static_cast<double>(input.m_linearFrequency[0]);
                            v1154 = v1153;
                        }
                        else
                        {
                            v1154 = 0x119799812dea11p-92;
                        }

                        const float v1155 = static_cast<float>(v1154);
                        v1205 = v1155;
                    }
                    else
                    {
                        const float v1156 = (v1147 + 0xa00000p-20f);
                        const bool v1157 = (0xc00000p-21f < v1156);
                        float v1204;
                        if (v1157)
                        {
                            const double v1158 = static_cast<double>(input.m_linearFrequency[3]);
                            const bool v1159 = (0x119799812dea11p-92 <= v1158);
                            double v1161;
                            if (v1159)
                            {
                                const double v1160 = static_cast<double>(input.m_linearFrequency[3]);
                                v1161 = v1160;
                            }
                            else
                            {
                                v1161 = 0x119799812dea11p-92;
                            }

                            const float v1162 = static_cast<float>(v1161);
                            v1204 = v1162;
                        }
                        else
                        {
                            const float v1163 = (v1147 + 0xa00000p-20f);
                            const bool v1164 = (v1163 <= 0x800000p-22f);
                            float v1177;
                            size_t v1178;
                            if (v1164)
                            {
                                const float v1165 = (v1147 + 0xa00000p-20f);
                                const float v1166 = (v1165 / 0x800000p-22f);
                                v1177 = v1166;
                                v1178 = 0;
                            }
                            else
                            {
                                const float v1167 = (v1147 + 0xa00000p-20f);
                                const bool v1168 = (v1167 <= 0x800000p-21f);
                                float v1175;
                                size_t v1176;
                                if (v1168)
                                {
                                    const float v1169 = (v1147 + 0xa00000p-20f);
                                    const float v1170 = (v1169 - 0x800000p-22f);
                                    const float v1171 = (v1170 / 0x800000p-22f);
                                    v1175 = v1171;
                                    v1176 = 1;
                                }
                                else
                                {
                                    const float v1172 = (v1147 + 0xa00000p-20f);
                                    const float v1173 = (v1172 - 0x800000p-21f);
                                    const float v1174 = (v1173 / 0x800000p-22f);
                                    v1175 = v1174;
                                    v1176 = 2;
                                }

                                v1177 = v1175;
                                v1178 = v1176;
                            }

                            const double v1179 = static_cast<double>(input.m_linearFrequency[v1178]);
                            const bool v1180 = (0x119799812dea11p-92 <= v1179);
                            double v1182;
                            if (v1180)
                            {
                                const double v1181 = static_cast<double>(input.m_linearFrequency[v1178]);
                                v1182 = v1181;
                            }
                            else
                            {
                                v1182 = 0x119799812dea11p-92;
                            }

                            const bool v1183 = (v1178 < 3);
                            size_t v1185;
                            if (v1183)
                            {
                                const size_t v1184 = (static_cast<size_t>(v1178) + static_cast<size_t>(1));
                                v1185 = v1184;
                            }
                            else
                            {
                                v1185 = 0;
                            }

                            const double v1186 = static_cast<double>(input.m_linearFrequency[v1185]);
                            const bool v1187 = (0x119799812dea11p-92 <= v1186);
                            double v1192;
                            if (v1187)
                            {
                                const bool v1188 = (v1178 < 3);
                                size_t v1190;
                                if (v1188)
                                {
                                    const size_t v1189 = (static_cast<size_t>(v1178) + static_cast<size_t>(1));
                                    v1190 = v1189;
                                }
                                else
                                {
                                    v1190 = 0;
                                }

                                const double v1191 = static_cast<double>(input.m_linearFrequency[v1190]);
                                v1192 = v1191;
                            }
                            else
                            {
                                v1192 = 0x119799812dea11p-92;
                            }

                            const bool v1193 = (v1182 == v1192);
                            const bool v1194 = (v1193 == true);
                            float v1203;
                            if (v1194)
                            {
                                const float v1195 = static_cast<float>(v1182);
                                v1203 = v1195;
                            }
                            else
                            {
                                const double v1196 = static_cast<double>(v1177);
                                const double v1197 = (v1192 / v1182);
                                const double v1198 = std::log(v1197);
                                const double v1199 = (v1196 * v1198);
                                const double v1200 = std::exp(v1199);
                                const double v1201 = (v1182 * v1200);
                                const float v1202 = static_cast<float>(v1201);
                                v1203 = v1202;
                            }

                            v1204 = v1203;
                        }

                        v1205 = v1204;
                    }

                    const float v1206 = (v1147 + 0xa00000p-20f);
                    const float v1207 = (v1206 * v1205);
                    const float v1208 = (v1207 * 0x800000p-21f);
                    const float v1209 = std::floor(v1208);
                    const double v1210 = static_cast<double>(v1209);
                    const std::int64_t v1211 = CodegenInteger::SaturatingFromFloat(v1210);
                    const std::int64_t v1212 = CodegenInteger::FloorMod(v1211, static_cast<std::int64_t>(4LL));
                    const float v1213 = (v1208 - v1209);
                    const size_t v1214 = static_cast<size_t>(v1212);
                    const double v1215 = static_cast<double>(input.m_attack[v1214]);
                    const bool v1216 = (0x119799812dea11p-92 <= v1215);
                    double v1218;
                    if (v1216)
                    {
                        const double v1217 = static_cast<double>(input.m_attack[v1214]);
                        v1218 = v1217;
                    }
                    else
                    {
                        v1218 = 0x119799812dea11p-92;
                    }

                    const bool v1219 = (v1214 < 3);
                    size_t v1221;
                    if (v1219)
                    {
                        const size_t v1220 = (static_cast<size_t>(v1214) + static_cast<size_t>(1));
                        v1221 = v1220;
                    }
                    else
                    {
                        v1221 = 0;
                    }

                    const double v1222 = static_cast<double>(input.m_attack[v1221]);
                    const bool v1223 = (0x119799812dea11p-92 <= v1222);
                    double v1228;
                    if (v1223)
                    {
                        const bool v1224 = (v1214 < 3);
                        size_t v1226;
                        if (v1224)
                        {
                            const size_t v1225 = (static_cast<size_t>(v1214) + static_cast<size_t>(1));
                            v1226 = v1225;
                        }
                        else
                        {
                            v1226 = 0;
                        }

                        const double v1227 = static_cast<double>(input.m_attack[v1226]);
                        v1228 = v1227;
                    }
                    else
                    {
                        v1228 = 0x119799812dea11p-92;
                    }

                    const bool v1229 = (v1218 == v1228);
                    const bool v1230 = (v1229 == true);
                    float v1239;
                    if (v1230)
                    {
                        const float v1231 = static_cast<float>(v1218);
                        v1239 = v1231;
                    }
                    else
                    {
                        const double v1232 = static_cast<double>(v1213);
                        const double v1233 = (v1228 / v1218);
                        const double v1234 = std::log(v1233);
                        const double v1235 = (v1232 * v1234);
                        const double v1236 = std::exp(v1235);
                        const double v1237 = (v1218 * v1236);
                        const float v1238 = static_cast<float>(v1237);
                        v1239 = v1238;
                    }

                    const float v1240 = (v1104 - 0.0f);
                    const float v1241 = (v1239 * v1240);
                    const float v1242 = (0.0f + v1241);
                    const bool v1243 = (0xa7c5acp-40f <= v1242);
                    float v1272;
                    if (v1243)
                    {
                        const double v1244 = static_cast<double>(input.m_attack[v1214]);
                        const bool v1245 = (0x119799812dea11p-92 <= v1244);
                        double v1247;
                        if (v1245)
                        {
                            const double v1246 = static_cast<double>(input.m_attack[v1214]);
                            v1247 = v1246;
                        }
                        else
                        {
                            v1247 = 0x119799812dea11p-92;
                        }

                        const bool v1248 = (v1214 < 3);
                        size_t v1250;
                        if (v1248)
                        {
                            const size_t v1249 = (static_cast<size_t>(v1214) + static_cast<size_t>(1));
                            v1250 = v1249;
                        }
                        else
                        {
                            v1250 = 0;
                        }

                        const double v1251 = static_cast<double>(input.m_attack[v1250]);
                        const bool v1252 = (0x119799812dea11p-92 <= v1251);
                        double v1257;
                        if (v1252)
                        {
                            const bool v1253 = (v1214 < 3);
                            size_t v1255;
                            if (v1253)
                            {
                                const size_t v1254 = (static_cast<size_t>(v1214) + static_cast<size_t>(1));
                                v1255 = v1254;
                            }
                            else
                            {
                                v1255 = 0;
                            }

                            const double v1256 = static_cast<double>(input.m_attack[v1255]);
                            v1257 = v1256;
                        }
                        else
                        {
                            v1257 = 0x119799812dea11p-92;
                        }

                        const bool v1258 = (v1247 == v1257);
                        const bool v1259 = (v1258 == true);
                        float v1268;
                        if (v1259)
                        {
                            const float v1260 = static_cast<float>(v1247);
                            v1268 = v1260;
                        }
                        else
                        {
                            const double v1261 = static_cast<double>(v1213);
                            const double v1262 = (v1257 / v1247);
                            const double v1263 = std::log(v1262);
                            const double v1264 = (v1261 * v1263);
                            const double v1265 = std::exp(v1264);
                            const double v1266 = (v1247 * v1265);
                            const float v1267 = static_cast<float>(v1266);
                            v1268 = v1267;
                        }

                        const float v1269 = (v1104 - 0.0f);
                        const float v1270 = (v1268 * v1269);
                        const float v1271 = (0.0f + v1270);
                        v1272 = v1271;
                    }
                    else
                    {
                        v1272 = 0xa7c5acp-40f;
                    }

                    const size_t v1273 = loop_v1084;
                    const double v1274 = 0.0;
                    std::get<0>(state.m_atoms.m_entries[v1273]) = v1103;
                    std::get<1>(state.m_atoms.m_entries[v1273]) = v1147;
                    std::get<2>(state.m_atoms.m_entries[v1273]) = v1104;
                    std::get<3>(state.m_atoms.m_entries[v1273]) = v1105;
                    std::get<0>(std::get<4>(state.m_atoms.m_entries[v1273])) = v1213;
                    std::get<1>(std::get<4>(state.m_atoms.m_entries[v1273])) = v1214;
                    std::get<5>(state.m_atoms.m_entries[v1273]) = v1103;
                    std::get<6>(state.m_atoms.m_entries[v1273]) = v1272;
                    std::get<7>(state.m_atoms.m_entries[v1273]) = v1274;
                    const size_t v1275 = (static_cast<size_t>(loop_v1084) + static_cast<size_t>(1));
                    v1276 = v1275;
                }
                else
                {
                    v1276 = loop_v1084;
                }

                v1277 = v1276;
            }
            else
            {
                v1277 = loop_v1084;
            }

            loop_v1084 = v1277;
        }

        const size_t v1278 = (static_cast<size_t>(loop_v1084) / static_cast<size_t>(2));
        struct loop_v1279_Type
        {
        };

        [[maybe_unused]] loop_v1279_Type loop_v1279;
        for (std::size_t v1280 = 0; v1280 < v1278; ++v1280)
        {
            const size_t v1281 = (static_cast<size_t>(v1280) + static_cast<size_t>(1));
            const size_t v1282 = (static_cast<size_t>(v1278) - static_cast<size_t>(v1281));
            [[maybe_unused]] size_t loop_v1283;
            loop_v1283 = v1282;
            for (std::size_t v1284 = 0; v1284 < 12; ++v1284)
            {
                const size_t v1285 = (static_cast<size_t>(loop_v1283) * static_cast<size_t>(2));
                const size_t v1286 = (static_cast<size_t>(v1285) + static_cast<size_t>(1));
                const bool v1287 = (v1286 < loop_v1084);
                bool v1432;
                size_t v1433;
                if (v1287)
                {
                    const size_t v1288 = (static_cast<size_t>(v1286) + static_cast<size_t>(1));
                    const bool v1289 = (v1288 < loop_v1084);
                    bool v1430;
                    size_t v1431;
                    if (v1289)
                    {
                        const float v1298 = std::get<6>(state.m_atoms.m_entries[v1286]);
                        const float v1308 = std::get<6>(state.m_atoms.m_entries[v1288]);
                        const double v1310 = static_cast<double>(v1298);
                        const bool v1311 = std::isfinite(v1310);
                        const bool v1312 = (v1311 == true);
                        bool v1319;
                        if (v1312)
                        {
                            const double v1313 = static_cast<double>(v1308);
                            const bool v1314 = std::isfinite(v1313);
                            const bool v1315 = !v1314;
                            bool v1318;
                            if (v1315)
                            {
                                v1318 = true;
                            }
                            else
                            {
                                const bool v1316 = (v1308 < v1298);
                                bool v1317;
                                if (v1316)
                                {
                                    v1317 = true;
                                }
                                else
                                {
                                    v1317 = false;
                                }

                                v1318 = v1317;
                            }

                            v1319 = v1318;
                        }
                        else
                        {
                            v1319 = false;
                        }

                        const bool v1320 = (v1319 == true);
                        size_t v1321;
                        if (v1320)
                        {
                            v1321 = v1288;
                        }
                        else
                        {
                            v1321 = v1286;
                        }

                        const float v1330 = std::get<6>(state.m_atoms.m_entries[loop_v1283]);
                        const float v1340 = std::get<6>(state.m_atoms.m_entries[v1321]);
                        const double v1342 = static_cast<double>(v1330);
                        const bool v1343 = std::isfinite(v1342);
                        const bool v1344 = (v1343 == true);
                        bool v1351;
                        if (v1344)
                        {
                            const double v1345 = static_cast<double>(v1340);
                            const bool v1346 = std::isfinite(v1345);
                            const bool v1347 = !v1346;
                            bool v1350;
                            if (v1347)
                            {
                                v1350 = true;
                            }
                            else
                            {
                                const bool v1348 = (v1340 < v1330);
                                bool v1349;
                                if (v1348)
                                {
                                    v1349 = true;
                                }
                                else
                                {
                                    v1349 = false;
                                }

                                v1350 = v1349;
                            }

                            v1351 = v1350;
                        }
                        else
                        {
                            v1351 = false;
                        }

                        const bool v1352 = (v1351 == true);
                        bool v1374;
                        size_t v1375;
                        if (v1352)
                        {
                            const float v1354 = std::get<0>(state.m_atoms.m_entries[loop_v1283]);
                            const float v1355 = std::get<1>(state.m_atoms.m_entries[loop_v1283]);
                            const float v1356 = std::get<2>(state.m_atoms.m_entries[loop_v1283]);
                            const float v1357 = std::get<3>(state.m_atoms.m_entries[loop_v1283]);
                            const float v1358 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1283]));
                            const size_t v1359 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1283]));
                            const float v1360 = std::get<5>(state.m_atoms.m_entries[loop_v1283]);
                            const float v1361 = std::get<6>(state.m_atoms.m_entries[loop_v1283]);
                            const double v1362 = std::get<7>(state.m_atoms.m_entries[loop_v1283]);
                            const float v1364 = std::get<0>(state.m_atoms.m_entries[v1321]);
                            const float v1365 = std::get<1>(state.m_atoms.m_entries[v1321]);
                            const float v1366 = std::get<2>(state.m_atoms.m_entries[v1321]);
                            const float v1367 = std::get<3>(state.m_atoms.m_entries[v1321]);
                            const float v1368 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1321]));
                            const size_t v1369 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1321]));
                            const float v1370 = std::get<5>(state.m_atoms.m_entries[v1321]);
                            const float v1371 = std::get<6>(state.m_atoms.m_entries[v1321]);
                            const double v1372 = std::get<7>(state.m_atoms.m_entries[v1321]);
                            const size_t v1373 = loop_v1283;
                            std::get<0>(state.m_atoms.m_entries[v1373]) = v1364;
                            std::get<1>(state.m_atoms.m_entries[v1373]) = v1365;
                            std::get<2>(state.m_atoms.m_entries[v1373]) = v1366;
                            std::get<3>(state.m_atoms.m_entries[v1373]) = v1367;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1373])) = v1368;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1373])) = v1369;
                            std::get<5>(state.m_atoms.m_entries[v1373]) = v1370;
                            std::get<6>(state.m_atoms.m_entries[v1373]) = v1371;
                            std::get<7>(state.m_atoms.m_entries[v1373]) = v1372;
                            std::get<0>(state.m_atoms.m_entries[v1321]) = v1354;
                            std::get<1>(state.m_atoms.m_entries[v1321]) = v1355;
                            std::get<2>(state.m_atoms.m_entries[v1321]) = v1356;
                            std::get<3>(state.m_atoms.m_entries[v1321]) = v1357;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1321])) = v1358;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1321])) = v1359;
                            std::get<5>(state.m_atoms.m_entries[v1321]) = v1360;
                            std::get<6>(state.m_atoms.m_entries[v1321]) = v1361;
                            std::get<7>(state.m_atoms.m_entries[v1321]) = v1362;
                            v1374 = false;
                            v1375 = v1321;
                        }
                        else
                        {
                            v1374 = true;
                            v1375 = loop_v1283;
                        }

                        v1430 = v1374;
                        v1431 = v1375;
                    }
                    else
                    {
                        const float v1384 = std::get<6>(state.m_atoms.m_entries[loop_v1283]);
                        const float v1394 = std::get<6>(state.m_atoms.m_entries[v1286]);
                        const double v1396 = static_cast<double>(v1384);
                        const bool v1397 = std::isfinite(v1396);
                        const bool v1398 = (v1397 == true);
                        bool v1405;
                        if (v1398)
                        {
                            const double v1399 = static_cast<double>(v1394);
                            const bool v1400 = std::isfinite(v1399);
                            const bool v1401 = !v1400;
                            bool v1404;
                            if (v1401)
                            {
                                v1404 = true;
                            }
                            else
                            {
                                const bool v1402 = (v1394 < v1384);
                                bool v1403;
                                if (v1402)
                                {
                                    v1403 = true;
                                }
                                else
                                {
                                    v1403 = false;
                                }

                                v1404 = v1403;
                            }

                            v1405 = v1404;
                        }
                        else
                        {
                            v1405 = false;
                        }

                        const bool v1406 = (v1405 == true);
                        bool v1428;
                        size_t v1429;
                        if (v1406)
                        {
                            const float v1408 = std::get<0>(state.m_atoms.m_entries[loop_v1283]);
                            const float v1409 = std::get<1>(state.m_atoms.m_entries[loop_v1283]);
                            const float v1410 = std::get<2>(state.m_atoms.m_entries[loop_v1283]);
                            const float v1411 = std::get<3>(state.m_atoms.m_entries[loop_v1283]);
                            const float v1412 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1283]));
                            const size_t v1413 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1283]));
                            const float v1414 = std::get<5>(state.m_atoms.m_entries[loop_v1283]);
                            const float v1415 = std::get<6>(state.m_atoms.m_entries[loop_v1283]);
                            const double v1416 = std::get<7>(state.m_atoms.m_entries[loop_v1283]);
                            const float v1418 = std::get<0>(state.m_atoms.m_entries[v1286]);
                            const float v1419 = std::get<1>(state.m_atoms.m_entries[v1286]);
                            const float v1420 = std::get<2>(state.m_atoms.m_entries[v1286]);
                            const float v1421 = std::get<3>(state.m_atoms.m_entries[v1286]);
                            const float v1422 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1286]));
                            const size_t v1423 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1286]));
                            const float v1424 = std::get<5>(state.m_atoms.m_entries[v1286]);
                            const float v1425 = std::get<6>(state.m_atoms.m_entries[v1286]);
                            const double v1426 = std::get<7>(state.m_atoms.m_entries[v1286]);
                            const size_t v1427 = loop_v1283;
                            std::get<0>(state.m_atoms.m_entries[v1427]) = v1418;
                            std::get<1>(state.m_atoms.m_entries[v1427]) = v1419;
                            std::get<2>(state.m_atoms.m_entries[v1427]) = v1420;
                            std::get<3>(state.m_atoms.m_entries[v1427]) = v1421;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1427])) = v1422;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1427])) = v1423;
                            std::get<5>(state.m_atoms.m_entries[v1427]) = v1424;
                            std::get<6>(state.m_atoms.m_entries[v1427]) = v1425;
                            std::get<7>(state.m_atoms.m_entries[v1427]) = v1426;
                            std::get<0>(state.m_atoms.m_entries[v1286]) = v1408;
                            std::get<1>(state.m_atoms.m_entries[v1286]) = v1409;
                            std::get<2>(state.m_atoms.m_entries[v1286]) = v1410;
                            std::get<3>(state.m_atoms.m_entries[v1286]) = v1411;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1286])) = v1412;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1286])) = v1413;
                            std::get<5>(state.m_atoms.m_entries[v1286]) = v1414;
                            std::get<6>(state.m_atoms.m_entries[v1286]) = v1415;
                            std::get<7>(state.m_atoms.m_entries[v1286]) = v1416;
                            v1428 = false;
                            v1429 = v1286;
                        }
                        else
                        {
                            v1428 = true;
                            v1429 = loop_v1283;
                        }

                        v1430 = v1428;
                        v1431 = v1429;
                    }

                    v1432 = v1430;
                    v1433 = v1431;
                }
                else
                {
                    v1432 = true;
                    v1433 = loop_v1283;
                }

                loop_v1283 = v1433;
                if (v1432)
                {
                    break;
                }
            }

        }

        const size_t v1434 = loop_v1084;
        struct loop_v1435_Type
        {
        };

        [[maybe_unused]] loop_v1435_Type loop_v1435;
        for (std::size_t v1436 = 0; v1436 < v1434; ++v1436)
        {
            const size_t v1437 = (static_cast<size_t>(v1436) + static_cast<size_t>(1));
            const size_t v1438 = (static_cast<size_t>(loop_v1084) - static_cast<size_t>(v1437));
            const bool v1439 = (0 < v1438);
            if (v1439)
            {
                const float v1441 = std::get<0>(state.m_atoms.m_entries[0]);
                const float v1442 = std::get<1>(state.m_atoms.m_entries[0]);
                const float v1443 = std::get<2>(state.m_atoms.m_entries[0]);
                const float v1444 = std::get<3>(state.m_atoms.m_entries[0]);
                const float v1445 = std::get<0>(std::get<4>(state.m_atoms.m_entries[0]));
                const size_t v1446 = std::get<1>(std::get<4>(state.m_atoms.m_entries[0]));
                const float v1447 = std::get<5>(state.m_atoms.m_entries[0]);
                const float v1448 = std::get<6>(state.m_atoms.m_entries[0]);
                const double v1449 = std::get<7>(state.m_atoms.m_entries[0]);
                const float v1451 = std::get<0>(state.m_atoms.m_entries[v1438]);
                const float v1452 = std::get<1>(state.m_atoms.m_entries[v1438]);
                const float v1453 = std::get<2>(state.m_atoms.m_entries[v1438]);
                const float v1454 = std::get<3>(state.m_atoms.m_entries[v1438]);
                const float v1455 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1438]));
                const size_t v1456 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1438]));
                const float v1457 = std::get<5>(state.m_atoms.m_entries[v1438]);
                const float v1458 = std::get<6>(state.m_atoms.m_entries[v1438]);
                const double v1459 = std::get<7>(state.m_atoms.m_entries[v1438]);
                const size_t v1460 = 0;
                std::get<0>(state.m_atoms.m_entries[v1460]) = v1451;
                std::get<1>(state.m_atoms.m_entries[v1460]) = v1452;
                std::get<2>(state.m_atoms.m_entries[v1460]) = v1453;
                std::get<3>(state.m_atoms.m_entries[v1460]) = v1454;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1460])) = v1455;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1460])) = v1456;
                std::get<5>(state.m_atoms.m_entries[v1460]) = v1457;
                std::get<6>(state.m_atoms.m_entries[v1460]) = v1458;
                std::get<7>(state.m_atoms.m_entries[v1460]) = v1459;
                std::get<0>(state.m_atoms.m_entries[v1438]) = v1441;
                std::get<1>(state.m_atoms.m_entries[v1438]) = v1442;
                std::get<2>(state.m_atoms.m_entries[v1438]) = v1443;
                std::get<3>(state.m_atoms.m_entries[v1438]) = v1444;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1438])) = v1445;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1438])) = v1446;
                std::get<5>(state.m_atoms.m_entries[v1438]) = v1447;
                std::get<6>(state.m_atoms.m_entries[v1438]) = v1448;
                std::get<7>(state.m_atoms.m_entries[v1438]) = v1449;
                [[maybe_unused]] size_t loop_v1461;
                loop_v1461 = 0;
                for (std::size_t v1462 = 0; v1462 < 12; ++v1462)
                {
                    const size_t v1463 = (static_cast<size_t>(loop_v1461) * static_cast<size_t>(2));
                    const size_t v1464 = (static_cast<size_t>(v1463) + static_cast<size_t>(1));
                    const bool v1465 = (v1464 < v1438);
                    bool v1610;
                    size_t v1611;
                    if (v1465)
                    {
                        const size_t v1466 = (static_cast<size_t>(v1464) + static_cast<size_t>(1));
                        const bool v1467 = (v1466 < v1438);
                        bool v1608;
                        size_t v1609;
                        if (v1467)
                        {
                            const float v1476 = std::get<6>(state.m_atoms.m_entries[v1464]);
                            const float v1486 = std::get<6>(state.m_atoms.m_entries[v1466]);
                            const double v1488 = static_cast<double>(v1476);
                            const bool v1489 = std::isfinite(v1488);
                            const bool v1490 = (v1489 == true);
                            bool v1497;
                            if (v1490)
                            {
                                const double v1491 = static_cast<double>(v1486);
                                const bool v1492 = std::isfinite(v1491);
                                const bool v1493 = !v1492;
                                bool v1496;
                                if (v1493)
                                {
                                    v1496 = true;
                                }
                                else
                                {
                                    const bool v1494 = (v1486 < v1476);
                                    bool v1495;
                                    if (v1494)
                                    {
                                        v1495 = true;
                                    }
                                    else
                                    {
                                        v1495 = false;
                                    }

                                    v1496 = v1495;
                                }

                                v1497 = v1496;
                            }
                            else
                            {
                                v1497 = false;
                            }

                            const bool v1498 = (v1497 == true);
                            size_t v1499;
                            if (v1498)
                            {
                                v1499 = v1466;
                            }
                            else
                            {
                                v1499 = v1464;
                            }

                            const float v1508 = std::get<6>(state.m_atoms.m_entries[loop_v1461]);
                            const float v1518 = std::get<6>(state.m_atoms.m_entries[v1499]);
                            const double v1520 = static_cast<double>(v1508);
                            const bool v1521 = std::isfinite(v1520);
                            const bool v1522 = (v1521 == true);
                            bool v1529;
                            if (v1522)
                            {
                                const double v1523 = static_cast<double>(v1518);
                                const bool v1524 = std::isfinite(v1523);
                                const bool v1525 = !v1524;
                                bool v1528;
                                if (v1525)
                                {
                                    v1528 = true;
                                }
                                else
                                {
                                    const bool v1526 = (v1518 < v1508);
                                    bool v1527;
                                    if (v1526)
                                    {
                                        v1527 = true;
                                    }
                                    else
                                    {
                                        v1527 = false;
                                    }

                                    v1528 = v1527;
                                }

                                v1529 = v1528;
                            }
                            else
                            {
                                v1529 = false;
                            }

                            const bool v1530 = (v1529 == true);
                            bool v1552;
                            size_t v1553;
                            if (v1530)
                            {
                                const float v1532 = std::get<0>(state.m_atoms.m_entries[loop_v1461]);
                                const float v1533 = std::get<1>(state.m_atoms.m_entries[loop_v1461]);
                                const float v1534 = std::get<2>(state.m_atoms.m_entries[loop_v1461]);
                                const float v1535 = std::get<3>(state.m_atoms.m_entries[loop_v1461]);
                                const float v1536 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1461]));
                                const size_t v1537 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1461]));
                                const float v1538 = std::get<5>(state.m_atoms.m_entries[loop_v1461]);
                                const float v1539 = std::get<6>(state.m_atoms.m_entries[loop_v1461]);
                                const double v1540 = std::get<7>(state.m_atoms.m_entries[loop_v1461]);
                                const float v1542 = std::get<0>(state.m_atoms.m_entries[v1499]);
                                const float v1543 = std::get<1>(state.m_atoms.m_entries[v1499]);
                                const float v1544 = std::get<2>(state.m_atoms.m_entries[v1499]);
                                const float v1545 = std::get<3>(state.m_atoms.m_entries[v1499]);
                                const float v1546 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1499]));
                                const size_t v1547 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1499]));
                                const float v1548 = std::get<5>(state.m_atoms.m_entries[v1499]);
                                const float v1549 = std::get<6>(state.m_atoms.m_entries[v1499]);
                                const double v1550 = std::get<7>(state.m_atoms.m_entries[v1499]);
                                const size_t v1551 = loop_v1461;
                                std::get<0>(state.m_atoms.m_entries[v1551]) = v1542;
                                std::get<1>(state.m_atoms.m_entries[v1551]) = v1543;
                                std::get<2>(state.m_atoms.m_entries[v1551]) = v1544;
                                std::get<3>(state.m_atoms.m_entries[v1551]) = v1545;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1551])) = v1546;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1551])) = v1547;
                                std::get<5>(state.m_atoms.m_entries[v1551]) = v1548;
                                std::get<6>(state.m_atoms.m_entries[v1551]) = v1549;
                                std::get<7>(state.m_atoms.m_entries[v1551]) = v1550;
                                std::get<0>(state.m_atoms.m_entries[v1499]) = v1532;
                                std::get<1>(state.m_atoms.m_entries[v1499]) = v1533;
                                std::get<2>(state.m_atoms.m_entries[v1499]) = v1534;
                                std::get<3>(state.m_atoms.m_entries[v1499]) = v1535;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1499])) = v1536;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1499])) = v1537;
                                std::get<5>(state.m_atoms.m_entries[v1499]) = v1538;
                                std::get<6>(state.m_atoms.m_entries[v1499]) = v1539;
                                std::get<7>(state.m_atoms.m_entries[v1499]) = v1540;
                                v1552 = false;
                                v1553 = v1499;
                            }
                            else
                            {
                                v1552 = true;
                                v1553 = loop_v1461;
                            }

                            v1608 = v1552;
                            v1609 = v1553;
                        }
                        else
                        {
                            const float v1562 = std::get<6>(state.m_atoms.m_entries[loop_v1461]);
                            const float v1572 = std::get<6>(state.m_atoms.m_entries[v1464]);
                            const double v1574 = static_cast<double>(v1562);
                            const bool v1575 = std::isfinite(v1574);
                            const bool v1576 = (v1575 == true);
                            bool v1583;
                            if (v1576)
                            {
                                const double v1577 = static_cast<double>(v1572);
                                const bool v1578 = std::isfinite(v1577);
                                const bool v1579 = !v1578;
                                bool v1582;
                                if (v1579)
                                {
                                    v1582 = true;
                                }
                                else
                                {
                                    const bool v1580 = (v1572 < v1562);
                                    bool v1581;
                                    if (v1580)
                                    {
                                        v1581 = true;
                                    }
                                    else
                                    {
                                        v1581 = false;
                                    }

                                    v1582 = v1581;
                                }

                                v1583 = v1582;
                            }
                            else
                            {
                                v1583 = false;
                            }

                            const bool v1584 = (v1583 == true);
                            bool v1606;
                            size_t v1607;
                            if (v1584)
                            {
                                const float v1586 = std::get<0>(state.m_atoms.m_entries[loop_v1461]);
                                const float v1587 = std::get<1>(state.m_atoms.m_entries[loop_v1461]);
                                const float v1588 = std::get<2>(state.m_atoms.m_entries[loop_v1461]);
                                const float v1589 = std::get<3>(state.m_atoms.m_entries[loop_v1461]);
                                const float v1590 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1461]));
                                const size_t v1591 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1461]));
                                const float v1592 = std::get<5>(state.m_atoms.m_entries[loop_v1461]);
                                const float v1593 = std::get<6>(state.m_atoms.m_entries[loop_v1461]);
                                const double v1594 = std::get<7>(state.m_atoms.m_entries[loop_v1461]);
                                const float v1596 = std::get<0>(state.m_atoms.m_entries[v1464]);
                                const float v1597 = std::get<1>(state.m_atoms.m_entries[v1464]);
                                const float v1598 = std::get<2>(state.m_atoms.m_entries[v1464]);
                                const float v1599 = std::get<3>(state.m_atoms.m_entries[v1464]);
                                const float v1600 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1464]));
                                const size_t v1601 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1464]));
                                const float v1602 = std::get<5>(state.m_atoms.m_entries[v1464]);
                                const float v1603 = std::get<6>(state.m_atoms.m_entries[v1464]);
                                const double v1604 = std::get<7>(state.m_atoms.m_entries[v1464]);
                                const size_t v1605 = loop_v1461;
                                std::get<0>(state.m_atoms.m_entries[v1605]) = v1596;
                                std::get<1>(state.m_atoms.m_entries[v1605]) = v1597;
                                std::get<2>(state.m_atoms.m_entries[v1605]) = v1598;
                                std::get<3>(state.m_atoms.m_entries[v1605]) = v1599;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1605])) = v1600;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1605])) = v1601;
                                std::get<5>(state.m_atoms.m_entries[v1605]) = v1602;
                                std::get<6>(state.m_atoms.m_entries[v1605]) = v1603;
                                std::get<7>(state.m_atoms.m_entries[v1605]) = v1604;
                                std::get<0>(state.m_atoms.m_entries[v1464]) = v1586;
                                std::get<1>(state.m_atoms.m_entries[v1464]) = v1587;
                                std::get<2>(state.m_atoms.m_entries[v1464]) = v1588;
                                std::get<3>(state.m_atoms.m_entries[v1464]) = v1589;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1464])) = v1590;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1464])) = v1591;
                                std::get<5>(state.m_atoms.m_entries[v1464]) = v1592;
                                std::get<6>(state.m_atoms.m_entries[v1464]) = v1593;
                                std::get<7>(state.m_atoms.m_entries[v1464]) = v1594;
                                v1606 = false;
                                v1607 = v1464;
                            }
                            else
                            {
                                v1606 = true;
                                v1607 = loop_v1461;
                            }

                            v1608 = v1606;
                            v1609 = v1607;
                        }

                        v1610 = v1608;
                        v1611 = v1609;
                    }
                    else
                    {
                        v1610 = true;
                        v1611 = loop_v1461;
                    }

                    loop_v1461 = v1611;
                    if (v1610)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const bool v1612 = (loop_v1084 < input.m_budget);
        size_t v1613;
        if (v1612)
        {
            v1613 = loop_v1084;
        }
        else
        {
            v1613 = input.m_budget;
        }

        [[maybe_unused]] size_t loop_v1614;
        loop_v1614 = 0;
        for (std::size_t v1615 = 0; v1615 < v1613; ++v1615)
        {
            const bool v1616 = (loop_v1614 < 256);
            bool v1652;
            size_t v1653;
            if (v1616)
            {
                const float v1641 = std::get<6>(state.m_atoms.m_entries[loop_v1614]);
                const double v1643 = static_cast<double>(v1641);
                const bool v1644 = std::isfinite(v1643);
                bool v1647;
                if (v1644)
                {
                    const bool v1645 = (0xa7c5acp-40f <= v1641);
                    bool v1646;
                    if (v1645)
                    {
                        v1646 = true;
                    }
                    else
                    {
                        v1646 = false;
                    }

                    v1647 = v1646;
                }
                else
                {
                    v1647 = false;
                }

                const bool v1648 = (v1647 == true);
                bool v1650;
                size_t v1651;
                if (v1648)
                {
                    const size_t v1649 = (static_cast<size_t>(loop_v1614) + static_cast<size_t>(1));
                    v1650 = false;
                    v1651 = v1649;
                }
                else
                {
                    v1650 = true;
                    v1651 = loop_v1614;
                }

                v1652 = v1650;
                v1653 = v1651;
            }
            else
            {
                v1652 = true;
                v1653 = loop_v1614;
            }

            loop_v1614 = v1653;
            if (v1652)
            {
                break;
            }
        }

        const size_t v1654 = loop_v1614;
        state.m_count = v1654;
    }

};
