#pragma once

// Generated from DSP.SpectralModel.trackVocoder. Do not edit.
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
struct DeepVocoderTracking32
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        size_t m_budget;
        float m_attack;
        float m_decay;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const size_t v13 = state.m_model.m_count;
        struct loop_v17_Type
        {
        };

        [[maybe_unused]] loop_v17_Type loop_v17;
        for (std::size_t v18 = 0; v18 < v13; ++v18)
        {
            std::get<7>(state.m_model.m_atoms.m_entries[v18]) = v18;
        }

        const size_t v50 = state.m_model.m_extraction.m_count;
        const bool v62 = (v50 < input.m_budget);
        size_t v63;
        if (v62)
        {
            v63 = v50;
        }
        else
        {
            v63 = input.m_budget;
        }

        const size_t v77 = state.m_model.m_count;
        const bool v81 = (input.m_budget < v50);
        size_t v82;
        if (v81)
        {
            v82 = v50;
        }
        else
        {
            v82 = 0;
        }

        const size_t v83 = (static_cast<size_t>(v82) / static_cast<size_t>(2));
        struct loop_v84_Type
        {
        };

        [[maybe_unused]] loop_v84_Type loop_v84;
        for (std::size_t v85 = 0; v85 < v83; ++v85)
        {
            const size_t v86 = (static_cast<size_t>(v85) + static_cast<size_t>(1));
            const size_t v87 = (static_cast<size_t>(v83) - static_cast<size_t>(v86));
            [[maybe_unused]] size_t loop_v88;
            loop_v88 = v87;
            for (std::size_t v89 = 0; v89 < 12; ++v89)
            {
                const size_t v90 = (static_cast<size_t>(loop_v88) * static_cast<size_t>(2));
                const size_t v91 = (static_cast<size_t>(v90) + static_cast<size_t>(1));
                const bool v92 = (v91 < v82);
                bool v153;
                size_t v154;
                if (v92)
                {
                    const size_t v93 = (static_cast<size_t>(v91) + static_cast<size_t>(1));
                    const bool v94 = (v93 < v82);
                    bool v151;
                    size_t v152;
                    if (v94)
                    {
                        const float v97 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v91]);
                        const float v101 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v93]);
                        const bool v103 = (v101 < v97);
                        bool v104;
                        if (v103)
                        {
                            v104 = true;
                        }
                        else
                        {
                            v104 = false;
                        }

                        const bool v105 = (v104 == true);
                        size_t v106;
                        if (v105)
                        {
                            v106 = v93;
                        }
                        else
                        {
                            v106 = v91;
                        }

                        const float v109 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v88]);
                        const float v113 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v106]);
                        const bool v115 = (v113 < v109);
                        bool v116;
                        if (v115)
                        {
                            v116 = true;
                        }
                        else
                        {
                            v116 = false;
                        }

                        const bool v117 = (v116 == true);
                        bool v127;
                        size_t v128;
                        if (v117)
                        {
                            const float v119 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v88]);
                            const float v120 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v88]);
                            const float v121 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[loop_v88]);
                            const float v123 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v106]);
                            const float v124 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v106]);
                            const float v125 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v106]);
                            const size_t v126 = loop_v88;
                            std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v126]) = v123;
                            std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v126]) = v124;
                            std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v126]) = v125;
                            std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v106]) = v119;
                            std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v106]) = v120;
                            std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v106]) = v121;
                            v127 = false;
                            v128 = v106;
                        }
                        else
                        {
                            v127 = true;
                            v128 = loop_v88;
                        }

                        v151 = v127;
                        v152 = v128;
                    }
                    else
                    {
                        const float v131 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v88]);
                        const float v135 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v91]);
                        const bool v137 = (v135 < v131);
                        bool v138;
                        if (v137)
                        {
                            v138 = true;
                        }
                        else
                        {
                            v138 = false;
                        }

                        const bool v139 = (v138 == true);
                        bool v149;
                        size_t v150;
                        if (v139)
                        {
                            const float v141 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v88]);
                            const float v142 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v88]);
                            const float v143 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[loop_v88]);
                            const float v145 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v91]);
                            const float v146 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v91]);
                            const float v147 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v91]);
                            const size_t v148 = loop_v88;
                            std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v148]) = v145;
                            std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v148]) = v146;
                            std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v148]) = v147;
                            std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v91]) = v141;
                            std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v91]) = v142;
                            std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v91]) = v143;
                            v149 = false;
                            v150 = v91;
                        }
                        else
                        {
                            v149 = true;
                            v150 = loop_v88;
                        }

                        v151 = v149;
                        v152 = v150;
                    }

                    v153 = v151;
                    v154 = v152;
                }
                else
                {
                    v153 = true;
                    v154 = loop_v88;
                }

                loop_v88 = v154;
                if (v153)
                {
                    break;
                }
            }

        }

        struct loop_v155_Type
        {
        };

        [[maybe_unused]] loop_v155_Type loop_v155;
        for (std::size_t v156 = 0; v156 < v82; ++v156)
        {
            const size_t v157 = (static_cast<size_t>(v156) + static_cast<size_t>(1));
            const size_t v158 = (static_cast<size_t>(v82) - static_cast<size_t>(v157));
            const bool v159 = (0 < v158);
            if (v159)
            {
                const float v161 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v162 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v163 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v165 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v158]);
                const float v166 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v158]);
                const float v167 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v158]);
                const size_t v168 = 0;
                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v168]) = v165;
                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v168]) = v166;
                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v168]) = v167;
                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v158]) = v161;
                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v158]) = v162;
                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v158]) = v163;
                [[maybe_unused]] size_t loop_v169;
                loop_v169 = 0;
                for (std::size_t v170 = 0; v170 < 12; ++v170)
                {
                    const size_t v171 = (static_cast<size_t>(loop_v169) * static_cast<size_t>(2));
                    const size_t v172 = (static_cast<size_t>(v171) + static_cast<size_t>(1));
                    const bool v173 = (v172 < v158);
                    bool v234;
                    size_t v235;
                    if (v173)
                    {
                        const size_t v174 = (static_cast<size_t>(v172) + static_cast<size_t>(1));
                        const bool v175 = (v174 < v158);
                        bool v232;
                        size_t v233;
                        if (v175)
                        {
                            const float v178 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v172]);
                            const float v182 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v174]);
                            const bool v184 = (v182 < v178);
                            bool v185;
                            if (v184)
                            {
                                v185 = true;
                            }
                            else
                            {
                                v185 = false;
                            }

                            const bool v186 = (v185 == true);
                            size_t v187;
                            if (v186)
                            {
                                v187 = v174;
                            }
                            else
                            {
                                v187 = v172;
                            }

                            const float v190 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v169]);
                            const float v194 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v187]);
                            const bool v196 = (v194 < v190);
                            bool v197;
                            if (v196)
                            {
                                v197 = true;
                            }
                            else
                            {
                                v197 = false;
                            }

                            const bool v198 = (v197 == true);
                            bool v208;
                            size_t v209;
                            if (v198)
                            {
                                const float v200 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v169]);
                                const float v201 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v169]);
                                const float v202 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[loop_v169]);
                                const float v204 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v187]);
                                const float v205 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v187]);
                                const float v206 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v187]);
                                const size_t v207 = loop_v169;
                                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v207]) = v204;
                                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v207]) = v205;
                                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v207]) = v206;
                                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v187]) = v200;
                                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v187]) = v201;
                                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v187]) = v202;
                                v208 = false;
                                v209 = v187;
                            }
                            else
                            {
                                v208 = true;
                                v209 = loop_v169;
                            }

                            v232 = v208;
                            v233 = v209;
                        }
                        else
                        {
                            const float v212 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v169]);
                            const float v216 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v172]);
                            const bool v218 = (v216 < v212);
                            bool v219;
                            if (v218)
                            {
                                v219 = true;
                            }
                            else
                            {
                                v219 = false;
                            }

                            const bool v220 = (v219 == true);
                            bool v230;
                            size_t v231;
                            if (v220)
                            {
                                const float v222 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v169]);
                                const float v223 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v169]);
                                const float v224 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[loop_v169]);
                                const float v226 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v172]);
                                const float v227 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v172]);
                                const float v228 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v172]);
                                const size_t v229 = loop_v169;
                                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v229]) = v226;
                                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v229]) = v227;
                                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v229]) = v228;
                                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v172]) = v222;
                                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v172]) = v223;
                                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v172]) = v224;
                                v230 = false;
                                v231 = v172;
                            }
                            else
                            {
                                v230 = true;
                                v231 = loop_v169;
                            }

                            v232 = v230;
                            v233 = v231;
                        }

                        v234 = v232;
                        v235 = v233;
                    }
                    else
                    {
                        v234 = true;
                        v235 = loop_v169;
                    }

                    loop_v169 = v235;
                    if (v234)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v236 = (static_cast<size_t>(v63) / static_cast<size_t>(2));
        struct loop_v237_Type
        {
        };

        [[maybe_unused]] loop_v237_Type loop_v237;
        for (std::size_t v238 = 0; v238 < v236; ++v238)
        {
            const size_t v239 = (static_cast<size_t>(v238) + static_cast<size_t>(1));
            const size_t v240 = (static_cast<size_t>(v236) - static_cast<size_t>(v239));
            [[maybe_unused]] size_t loop_v241;
            loop_v241 = v240;
            for (std::size_t v242 = 0; v242 < 12; ++v242)
            {
                const size_t v243 = (static_cast<size_t>(loop_v241) * static_cast<size_t>(2));
                const size_t v244 = (static_cast<size_t>(v243) + static_cast<size_t>(1));
                const bool v245 = (v244 < v63);
                bool v306;
                size_t v307;
                if (v245)
                {
                    const size_t v246 = (static_cast<size_t>(v244) + static_cast<size_t>(1));
                    const bool v247 = (v246 < v63);
                    bool v304;
                    size_t v305;
                    if (v247)
                    {
                        const float v249 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v244]);
                        const float v253 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v246]);
                        const bool v256 = (v249 < v253);
                        bool v257;
                        if (v256)
                        {
                            v257 = true;
                        }
                        else
                        {
                            v257 = false;
                        }

                        const bool v258 = (v257 == true);
                        size_t v259;
                        if (v258)
                        {
                            v259 = v246;
                        }
                        else
                        {
                            v259 = v244;
                        }

                        const float v261 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v241]);
                        const float v265 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v259]);
                        const bool v268 = (v261 < v265);
                        bool v269;
                        if (v268)
                        {
                            v269 = true;
                        }
                        else
                        {
                            v269 = false;
                        }

                        const bool v270 = (v269 == true);
                        bool v280;
                        size_t v281;
                        if (v270)
                        {
                            const float v272 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v241]);
                            const float v273 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v241]);
                            const float v274 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[loop_v241]);
                            const float v276 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v259]);
                            const float v277 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v259]);
                            const float v278 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v259]);
                            const size_t v279 = loop_v241;
                            std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v279]) = v276;
                            std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v279]) = v277;
                            std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v279]) = v278;
                            std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v259]) = v272;
                            std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v259]) = v273;
                            std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v259]) = v274;
                            v280 = false;
                            v281 = v259;
                        }
                        else
                        {
                            v280 = true;
                            v281 = loop_v241;
                        }

                        v304 = v280;
                        v305 = v281;
                    }
                    else
                    {
                        const float v283 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v241]);
                        const float v287 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v244]);
                        const bool v290 = (v283 < v287);
                        bool v291;
                        if (v290)
                        {
                            v291 = true;
                        }
                        else
                        {
                            v291 = false;
                        }

                        const bool v292 = (v291 == true);
                        bool v302;
                        size_t v303;
                        if (v292)
                        {
                            const float v294 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v241]);
                            const float v295 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v241]);
                            const float v296 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[loop_v241]);
                            const float v298 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v244]);
                            const float v299 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v244]);
                            const float v300 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v244]);
                            const size_t v301 = loop_v241;
                            std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v301]) = v298;
                            std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v301]) = v299;
                            std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v301]) = v300;
                            std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v244]) = v294;
                            std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v244]) = v295;
                            std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v244]) = v296;
                            v302 = false;
                            v303 = v244;
                        }
                        else
                        {
                            v302 = true;
                            v303 = loop_v241;
                        }

                        v304 = v302;
                        v305 = v303;
                    }

                    v306 = v304;
                    v307 = v305;
                }
                else
                {
                    v306 = true;
                    v307 = loop_v241;
                }

                loop_v241 = v307;
                if (v306)
                {
                    break;
                }
            }

        }

        struct loop_v308_Type
        {
        };

        [[maybe_unused]] loop_v308_Type loop_v308;
        for (std::size_t v309 = 0; v309 < v63; ++v309)
        {
            const size_t v310 = (static_cast<size_t>(v309) + static_cast<size_t>(1));
            const size_t v311 = (static_cast<size_t>(v63) - static_cast<size_t>(v310));
            const bool v312 = (0 < v311);
            if (v312)
            {
                const float v314 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v315 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v316 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v318 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v311]);
                const float v319 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v311]);
                const float v320 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v311]);
                const size_t v321 = 0;
                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v321]) = v318;
                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v321]) = v319;
                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v321]) = v320;
                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v311]) = v314;
                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v311]) = v315;
                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v311]) = v316;
                [[maybe_unused]] size_t loop_v322;
                loop_v322 = 0;
                for (std::size_t v323 = 0; v323 < 12; ++v323)
                {
                    const size_t v324 = (static_cast<size_t>(loop_v322) * static_cast<size_t>(2));
                    const size_t v325 = (static_cast<size_t>(v324) + static_cast<size_t>(1));
                    const bool v326 = (v325 < v311);
                    bool v387;
                    size_t v388;
                    if (v326)
                    {
                        const size_t v327 = (static_cast<size_t>(v325) + static_cast<size_t>(1));
                        const bool v328 = (v327 < v311);
                        bool v385;
                        size_t v386;
                        if (v328)
                        {
                            const float v330 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v325]);
                            const float v334 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v327]);
                            const bool v337 = (v330 < v334);
                            bool v338;
                            if (v337)
                            {
                                v338 = true;
                            }
                            else
                            {
                                v338 = false;
                            }

                            const bool v339 = (v338 == true);
                            size_t v340;
                            if (v339)
                            {
                                v340 = v327;
                            }
                            else
                            {
                                v340 = v325;
                            }

                            const float v342 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v322]);
                            const float v346 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v340]);
                            const bool v349 = (v342 < v346);
                            bool v350;
                            if (v349)
                            {
                                v350 = true;
                            }
                            else
                            {
                                v350 = false;
                            }

                            const bool v351 = (v350 == true);
                            bool v361;
                            size_t v362;
                            if (v351)
                            {
                                const float v353 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v322]);
                                const float v354 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v322]);
                                const float v355 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[loop_v322]);
                                const float v357 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v340]);
                                const float v358 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v340]);
                                const float v359 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v340]);
                                const size_t v360 = loop_v322;
                                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v360]) = v357;
                                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v360]) = v358;
                                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v360]) = v359;
                                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v340]) = v353;
                                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v340]) = v354;
                                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v340]) = v355;
                                v361 = false;
                                v362 = v340;
                            }
                            else
                            {
                                v361 = true;
                                v362 = loop_v322;
                            }

                            v385 = v361;
                            v386 = v362;
                        }
                        else
                        {
                            const float v364 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v322]);
                            const float v368 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v325]);
                            const bool v371 = (v364 < v368);
                            bool v372;
                            if (v371)
                            {
                                v372 = true;
                            }
                            else
                            {
                                v372 = false;
                            }

                            const bool v373 = (v372 == true);
                            bool v383;
                            size_t v384;
                            if (v373)
                            {
                                const float v375 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v322]);
                                const float v376 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v322]);
                                const float v377 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[loop_v322]);
                                const float v379 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v325]);
                                const float v380 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v325]);
                                const float v381 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v325]);
                                const size_t v382 = loop_v322;
                                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v382]) = v379;
                                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v382]) = v380;
                                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v382]) = v381;
                                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v325]) = v375;
                                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v325]) = v376;
                                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v325]) = v377;
                                v383 = false;
                                v384 = v325;
                            }
                            else
                            {
                                v383 = true;
                                v384 = loop_v322;
                            }

                            v385 = v383;
                            v386 = v384;
                        }

                        v387 = v385;
                        v388 = v386;
                    }
                    else
                    {
                        v387 = true;
                        v388 = loop_v322;
                    }

                    loop_v322 = v388;
                    if (v387)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v389 = (static_cast<size_t>(v77) / static_cast<size_t>(2));
        struct loop_v390_Type
        {
        };

        [[maybe_unused]] loop_v390_Type loop_v390;
        for (std::size_t v391 = 0; v391 < v389; ++v391)
        {
            const size_t v392 = (static_cast<size_t>(v391) + static_cast<size_t>(1));
            const size_t v393 = (static_cast<size_t>(v389) - static_cast<size_t>(v392));
            [[maybe_unused]] size_t loop_v394;
            loop_v394 = v393;
            for (std::size_t v395 = 0; v395 < 12; ++v395)
            {
                const size_t v396 = (static_cast<size_t>(loop_v394) * static_cast<size_t>(2));
                const size_t v397 = (static_cast<size_t>(v396) + static_cast<size_t>(1));
                const bool v398 = (v397 < v77);
                bool v519;
                size_t v520;
                if (v398)
                {
                    const size_t v399 = (static_cast<size_t>(v397) + static_cast<size_t>(1));
                    const bool v400 = (v399 < v77);
                    bool v517;
                    size_t v518;
                    if (v400)
                    {
                        const float v403 = std::get<1>(state.m_model.m_atoms.m_entries[v397]);
                        const float v413 = std::get<1>(state.m_model.m_atoms.m_entries[v399]);
                        const bool v421 = (v403 < v413);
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
                        size_t v424;
                        if (v423)
                        {
                            v424 = v399;
                        }
                        else
                        {
                            v424 = v397;
                        }

                        const float v427 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v394]);
                        const float v437 = std::get<1>(state.m_model.m_atoms.m_entries[v424]);
                        const bool v445 = (v427 < v437);
                        bool v446;
                        if (v445)
                        {
                            v446 = true;
                        }
                        else
                        {
                            v446 = false;
                        }

                        const bool v447 = (v446 == true);
                        bool v469;
                        size_t v470;
                        if (v447)
                        {
                            const float v449 = std::get<0>(state.m_model.m_atoms.m_entries[loop_v394]);
                            const float v450 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v394]);
                            const float v451 = std::get<2>(state.m_model.m_atoms.m_entries[loop_v394]);
                            const float v452 = std::get<3>(state.m_model.m_atoms.m_entries[loop_v394]);
                            const float v453 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v394]));
                            const size_t v454 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v394]));
                            const float v455 = std::get<5>(state.m_model.m_atoms.m_entries[loop_v394]);
                            const float v456 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v394]);
                            const size_t v457 = std::get<7>(state.m_model.m_atoms.m_entries[loop_v394]);
                            const float v459 = std::get<0>(state.m_model.m_atoms.m_entries[v424]);
                            const float v460 = std::get<1>(state.m_model.m_atoms.m_entries[v424]);
                            const float v461 = std::get<2>(state.m_model.m_atoms.m_entries[v424]);
                            const float v462 = std::get<3>(state.m_model.m_atoms.m_entries[v424]);
                            const float v463 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v424]));
                            const size_t v464 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v424]));
                            const float v465 = std::get<5>(state.m_model.m_atoms.m_entries[v424]);
                            const float v466 = std::get<6>(state.m_model.m_atoms.m_entries[v424]);
                            const size_t v467 = std::get<7>(state.m_model.m_atoms.m_entries[v424]);
                            const size_t v468 = loop_v394;
                            std::get<0>(state.m_model.m_atoms.m_entries[v468]) = v459;
                            std::get<1>(state.m_model.m_atoms.m_entries[v468]) = v460;
                            std::get<2>(state.m_model.m_atoms.m_entries[v468]) = v461;
                            std::get<3>(state.m_model.m_atoms.m_entries[v468]) = v462;
                            std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v468])) = v463;
                            std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v468])) = v464;
                            std::get<5>(state.m_model.m_atoms.m_entries[v468]) = v465;
                            std::get<6>(state.m_model.m_atoms.m_entries[v468]) = v466;
                            std::get<7>(state.m_model.m_atoms.m_entries[v468]) = v467;
                            std::get<0>(state.m_model.m_atoms.m_entries[v424]) = v449;
                            std::get<1>(state.m_model.m_atoms.m_entries[v424]) = v450;
                            std::get<2>(state.m_model.m_atoms.m_entries[v424]) = v451;
                            std::get<3>(state.m_model.m_atoms.m_entries[v424]) = v452;
                            std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v424])) = v453;
                            std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v424])) = v454;
                            std::get<5>(state.m_model.m_atoms.m_entries[v424]) = v455;
                            std::get<6>(state.m_model.m_atoms.m_entries[v424]) = v456;
                            std::get<7>(state.m_model.m_atoms.m_entries[v424]) = v457;
                            v469 = false;
                            v470 = v424;
                        }
                        else
                        {
                            v469 = true;
                            v470 = loop_v394;
                        }

                        v517 = v469;
                        v518 = v470;
                    }
                    else
                    {
                        const float v473 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v394]);
                        const float v483 = std::get<1>(state.m_model.m_atoms.m_entries[v397]);
                        const bool v491 = (v473 < v483);
                        bool v492;
                        if (v491)
                        {
                            v492 = true;
                        }
                        else
                        {
                            v492 = false;
                        }

                        const bool v493 = (v492 == true);
                        bool v515;
                        size_t v516;
                        if (v493)
                        {
                            const float v495 = std::get<0>(state.m_model.m_atoms.m_entries[loop_v394]);
                            const float v496 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v394]);
                            const float v497 = std::get<2>(state.m_model.m_atoms.m_entries[loop_v394]);
                            const float v498 = std::get<3>(state.m_model.m_atoms.m_entries[loop_v394]);
                            const float v499 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v394]));
                            const size_t v500 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v394]));
                            const float v501 = std::get<5>(state.m_model.m_atoms.m_entries[loop_v394]);
                            const float v502 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v394]);
                            const size_t v503 = std::get<7>(state.m_model.m_atoms.m_entries[loop_v394]);
                            const float v505 = std::get<0>(state.m_model.m_atoms.m_entries[v397]);
                            const float v506 = std::get<1>(state.m_model.m_atoms.m_entries[v397]);
                            const float v507 = std::get<2>(state.m_model.m_atoms.m_entries[v397]);
                            const float v508 = std::get<3>(state.m_model.m_atoms.m_entries[v397]);
                            const float v509 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v397]));
                            const size_t v510 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v397]));
                            const float v511 = std::get<5>(state.m_model.m_atoms.m_entries[v397]);
                            const float v512 = std::get<6>(state.m_model.m_atoms.m_entries[v397]);
                            const size_t v513 = std::get<7>(state.m_model.m_atoms.m_entries[v397]);
                            const size_t v514 = loop_v394;
                            std::get<0>(state.m_model.m_atoms.m_entries[v514]) = v505;
                            std::get<1>(state.m_model.m_atoms.m_entries[v514]) = v506;
                            std::get<2>(state.m_model.m_atoms.m_entries[v514]) = v507;
                            std::get<3>(state.m_model.m_atoms.m_entries[v514]) = v508;
                            std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v514])) = v509;
                            std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v514])) = v510;
                            std::get<5>(state.m_model.m_atoms.m_entries[v514]) = v511;
                            std::get<6>(state.m_model.m_atoms.m_entries[v514]) = v512;
                            std::get<7>(state.m_model.m_atoms.m_entries[v514]) = v513;
                            std::get<0>(state.m_model.m_atoms.m_entries[v397]) = v495;
                            std::get<1>(state.m_model.m_atoms.m_entries[v397]) = v496;
                            std::get<2>(state.m_model.m_atoms.m_entries[v397]) = v497;
                            std::get<3>(state.m_model.m_atoms.m_entries[v397]) = v498;
                            std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v397])) = v499;
                            std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v397])) = v500;
                            std::get<5>(state.m_model.m_atoms.m_entries[v397]) = v501;
                            std::get<6>(state.m_model.m_atoms.m_entries[v397]) = v502;
                            std::get<7>(state.m_model.m_atoms.m_entries[v397]) = v503;
                            v515 = false;
                            v516 = v397;
                        }
                        else
                        {
                            v515 = true;
                            v516 = loop_v394;
                        }

                        v517 = v515;
                        v518 = v516;
                    }

                    v519 = v517;
                    v520 = v518;
                }
                else
                {
                    v519 = true;
                    v520 = loop_v394;
                }

                loop_v394 = v520;
                if (v519)
                {
                    break;
                }
            }

        }

        struct loop_v521_Type
        {
        };

        [[maybe_unused]] loop_v521_Type loop_v521;
        for (std::size_t v522 = 0; v522 < v77; ++v522)
        {
            const size_t v523 = (static_cast<size_t>(v522) + static_cast<size_t>(1));
            const size_t v524 = (static_cast<size_t>(v77) - static_cast<size_t>(v523));
            const bool v525 = (0 < v524);
            if (v525)
            {
                const float v527 = std::get<0>(state.m_model.m_atoms.m_entries[0]);
                const float v528 = std::get<1>(state.m_model.m_atoms.m_entries[0]);
                const float v529 = std::get<2>(state.m_model.m_atoms.m_entries[0]);
                const float v530 = std::get<3>(state.m_model.m_atoms.m_entries[0]);
                const float v531 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[0]));
                const size_t v532 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[0]));
                const float v533 = std::get<5>(state.m_model.m_atoms.m_entries[0]);
                const float v534 = std::get<6>(state.m_model.m_atoms.m_entries[0]);
                const size_t v535 = std::get<7>(state.m_model.m_atoms.m_entries[0]);
                const float v537 = std::get<0>(state.m_model.m_atoms.m_entries[v524]);
                const float v538 = std::get<1>(state.m_model.m_atoms.m_entries[v524]);
                const float v539 = std::get<2>(state.m_model.m_atoms.m_entries[v524]);
                const float v540 = std::get<3>(state.m_model.m_atoms.m_entries[v524]);
                const float v541 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v524]));
                const size_t v542 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v524]));
                const float v543 = std::get<5>(state.m_model.m_atoms.m_entries[v524]);
                const float v544 = std::get<6>(state.m_model.m_atoms.m_entries[v524]);
                const size_t v545 = std::get<7>(state.m_model.m_atoms.m_entries[v524]);
                const size_t v546 = 0;
                std::get<0>(state.m_model.m_atoms.m_entries[v546]) = v537;
                std::get<1>(state.m_model.m_atoms.m_entries[v546]) = v538;
                std::get<2>(state.m_model.m_atoms.m_entries[v546]) = v539;
                std::get<3>(state.m_model.m_atoms.m_entries[v546]) = v540;
                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v546])) = v541;
                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v546])) = v542;
                std::get<5>(state.m_model.m_atoms.m_entries[v546]) = v543;
                std::get<6>(state.m_model.m_atoms.m_entries[v546]) = v544;
                std::get<7>(state.m_model.m_atoms.m_entries[v546]) = v545;
                std::get<0>(state.m_model.m_atoms.m_entries[v524]) = v527;
                std::get<1>(state.m_model.m_atoms.m_entries[v524]) = v528;
                std::get<2>(state.m_model.m_atoms.m_entries[v524]) = v529;
                std::get<3>(state.m_model.m_atoms.m_entries[v524]) = v530;
                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v524])) = v531;
                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v524])) = v532;
                std::get<5>(state.m_model.m_atoms.m_entries[v524]) = v533;
                std::get<6>(state.m_model.m_atoms.m_entries[v524]) = v534;
                std::get<7>(state.m_model.m_atoms.m_entries[v524]) = v535;
                [[maybe_unused]] size_t loop_v547;
                loop_v547 = 0;
                for (std::size_t v548 = 0; v548 < 12; ++v548)
                {
                    const size_t v549 = (static_cast<size_t>(loop_v547) * static_cast<size_t>(2));
                    const size_t v550 = (static_cast<size_t>(v549) + static_cast<size_t>(1));
                    const bool v551 = (v550 < v524);
                    bool v672;
                    size_t v673;
                    if (v551)
                    {
                        const size_t v552 = (static_cast<size_t>(v550) + static_cast<size_t>(1));
                        const bool v553 = (v552 < v524);
                        bool v670;
                        size_t v671;
                        if (v553)
                        {
                            const float v556 = std::get<1>(state.m_model.m_atoms.m_entries[v550]);
                            const float v566 = std::get<1>(state.m_model.m_atoms.m_entries[v552]);
                            const bool v574 = (v556 < v566);
                            bool v575;
                            if (v574)
                            {
                                v575 = true;
                            }
                            else
                            {
                                v575 = false;
                            }

                            const bool v576 = (v575 == true);
                            size_t v577;
                            if (v576)
                            {
                                v577 = v552;
                            }
                            else
                            {
                                v577 = v550;
                            }

                            const float v580 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v547]);
                            const float v590 = std::get<1>(state.m_model.m_atoms.m_entries[v577]);
                            const bool v598 = (v580 < v590);
                            bool v599;
                            if (v598)
                            {
                                v599 = true;
                            }
                            else
                            {
                                v599 = false;
                            }

                            const bool v600 = (v599 == true);
                            bool v622;
                            size_t v623;
                            if (v600)
                            {
                                const float v602 = std::get<0>(state.m_model.m_atoms.m_entries[loop_v547]);
                                const float v603 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v547]);
                                const float v604 = std::get<2>(state.m_model.m_atoms.m_entries[loop_v547]);
                                const float v605 = std::get<3>(state.m_model.m_atoms.m_entries[loop_v547]);
                                const float v606 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v547]));
                                const size_t v607 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v547]));
                                const float v608 = std::get<5>(state.m_model.m_atoms.m_entries[loop_v547]);
                                const float v609 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v547]);
                                const size_t v610 = std::get<7>(state.m_model.m_atoms.m_entries[loop_v547]);
                                const float v612 = std::get<0>(state.m_model.m_atoms.m_entries[v577]);
                                const float v613 = std::get<1>(state.m_model.m_atoms.m_entries[v577]);
                                const float v614 = std::get<2>(state.m_model.m_atoms.m_entries[v577]);
                                const float v615 = std::get<3>(state.m_model.m_atoms.m_entries[v577]);
                                const float v616 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v577]));
                                const size_t v617 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v577]));
                                const float v618 = std::get<5>(state.m_model.m_atoms.m_entries[v577]);
                                const float v619 = std::get<6>(state.m_model.m_atoms.m_entries[v577]);
                                const size_t v620 = std::get<7>(state.m_model.m_atoms.m_entries[v577]);
                                const size_t v621 = loop_v547;
                                std::get<0>(state.m_model.m_atoms.m_entries[v621]) = v612;
                                std::get<1>(state.m_model.m_atoms.m_entries[v621]) = v613;
                                std::get<2>(state.m_model.m_atoms.m_entries[v621]) = v614;
                                std::get<3>(state.m_model.m_atoms.m_entries[v621]) = v615;
                                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v621])) = v616;
                                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v621])) = v617;
                                std::get<5>(state.m_model.m_atoms.m_entries[v621]) = v618;
                                std::get<6>(state.m_model.m_atoms.m_entries[v621]) = v619;
                                std::get<7>(state.m_model.m_atoms.m_entries[v621]) = v620;
                                std::get<0>(state.m_model.m_atoms.m_entries[v577]) = v602;
                                std::get<1>(state.m_model.m_atoms.m_entries[v577]) = v603;
                                std::get<2>(state.m_model.m_atoms.m_entries[v577]) = v604;
                                std::get<3>(state.m_model.m_atoms.m_entries[v577]) = v605;
                                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v577])) = v606;
                                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v577])) = v607;
                                std::get<5>(state.m_model.m_atoms.m_entries[v577]) = v608;
                                std::get<6>(state.m_model.m_atoms.m_entries[v577]) = v609;
                                std::get<7>(state.m_model.m_atoms.m_entries[v577]) = v610;
                                v622 = false;
                                v623 = v577;
                            }
                            else
                            {
                                v622 = true;
                                v623 = loop_v547;
                            }

                            v670 = v622;
                            v671 = v623;
                        }
                        else
                        {
                            const float v626 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v547]);
                            const float v636 = std::get<1>(state.m_model.m_atoms.m_entries[v550]);
                            const bool v644 = (v626 < v636);
                            bool v645;
                            if (v644)
                            {
                                v645 = true;
                            }
                            else
                            {
                                v645 = false;
                            }

                            const bool v646 = (v645 == true);
                            bool v668;
                            size_t v669;
                            if (v646)
                            {
                                const float v648 = std::get<0>(state.m_model.m_atoms.m_entries[loop_v547]);
                                const float v649 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v547]);
                                const float v650 = std::get<2>(state.m_model.m_atoms.m_entries[loop_v547]);
                                const float v651 = std::get<3>(state.m_model.m_atoms.m_entries[loop_v547]);
                                const float v652 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v547]));
                                const size_t v653 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v547]));
                                const float v654 = std::get<5>(state.m_model.m_atoms.m_entries[loop_v547]);
                                const float v655 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v547]);
                                const size_t v656 = std::get<7>(state.m_model.m_atoms.m_entries[loop_v547]);
                                const float v658 = std::get<0>(state.m_model.m_atoms.m_entries[v550]);
                                const float v659 = std::get<1>(state.m_model.m_atoms.m_entries[v550]);
                                const float v660 = std::get<2>(state.m_model.m_atoms.m_entries[v550]);
                                const float v661 = std::get<3>(state.m_model.m_atoms.m_entries[v550]);
                                const float v662 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v550]));
                                const size_t v663 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v550]));
                                const float v664 = std::get<5>(state.m_model.m_atoms.m_entries[v550]);
                                const float v665 = std::get<6>(state.m_model.m_atoms.m_entries[v550]);
                                const size_t v666 = std::get<7>(state.m_model.m_atoms.m_entries[v550]);
                                const size_t v667 = loop_v547;
                                std::get<0>(state.m_model.m_atoms.m_entries[v667]) = v658;
                                std::get<1>(state.m_model.m_atoms.m_entries[v667]) = v659;
                                std::get<2>(state.m_model.m_atoms.m_entries[v667]) = v660;
                                std::get<3>(state.m_model.m_atoms.m_entries[v667]) = v661;
                                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v667])) = v662;
                                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v667])) = v663;
                                std::get<5>(state.m_model.m_atoms.m_entries[v667]) = v664;
                                std::get<6>(state.m_model.m_atoms.m_entries[v667]) = v665;
                                std::get<7>(state.m_model.m_atoms.m_entries[v667]) = v666;
                                std::get<0>(state.m_model.m_atoms.m_entries[v550]) = v648;
                                std::get<1>(state.m_model.m_atoms.m_entries[v550]) = v649;
                                std::get<2>(state.m_model.m_atoms.m_entries[v550]) = v650;
                                std::get<3>(state.m_model.m_atoms.m_entries[v550]) = v651;
                                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v550])) = v652;
                                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v550])) = v653;
                                std::get<5>(state.m_model.m_atoms.m_entries[v550]) = v654;
                                std::get<6>(state.m_model.m_atoms.m_entries[v550]) = v655;
                                std::get<7>(state.m_model.m_atoms.m_entries[v550]) = v656;
                                v668 = false;
                                v669 = v550;
                            }
                            else
                            {
                                v668 = true;
                                v669 = loop_v547;
                            }

                            v670 = v668;
                            v671 = v669;
                        }

                        v672 = v670;
                        v673 = v671;
                    }
                    else
                    {
                        v672 = true;
                        v673 = loop_v547;
                    }

                    loop_v547 = v673;
                    if (v672)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        struct loop_v674_Type
        {
        };

        [[maybe_unused]] loop_v674_Type loop_v674;
        for (std::size_t v675 = 0; v675 < v77; ++v675)
        {
            const float v694 = std::get<1>(state.m_model.m_atoms.m_entries[v675]);
            const float v700 = std::get<6>(state.m_model.m_atoms.m_entries[v675]);
            const float v702 = (1.0f / 0xc00000p-20f);
            std::get<0>(state.m_model.m_matcher.m_atoms[v675]) = v694;
            std::get<1>(state.m_model.m_matcher.m_atoms[v675]) = v700;
            std::get<2>(state.m_model.m_matcher.m_atoms[v675]) = v702;
        }

        struct loop_v703_Type
        {
        };

        [[maybe_unused]] loop_v703_Type loop_v703;
        for (std::size_t v704 = 0; v704 < v63; ++v704)
        {
            const float v722 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v704]);
            const float v723 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v704]);
            const double v725 = static_cast<double>(v722);
            const double v726 = std::log2(v725);
            const float v727 = static_cast<float>(v726);
            std::get<0>(state.m_model.m_matcher.m_peaks[v704]) = v727;
            std::get<1>(state.m_model.m_matcher.m_peaks[v704]) = v723;
            const bool v728 = false;
            state.m_model.m_claimed[v704] = v728;
        }

        SpectralMatcher32::Input v729;
        v729.m_atoms = v77;
        v729.m_peaks = v63;
        SpectralMatcher32::Process(state.m_model.m_matcher, v729);
        struct loop_v730_Type
        {
        };

        [[maybe_unused]] loop_v730_Type loop_v730;
        for (std::size_t v731 = 0; v731 < v77; ++v731)
        {
            const float v749 = std::get<0>(state.m_model.m_atoms.m_entries[v731]);
            const float v750 = std::get<1>(state.m_model.m_atoms.m_entries[v731]);
            const float v752 = std::get<3>(state.m_model.m_atoms.m_entries[v731]);
            const float v753 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v731]));
            const size_t v754 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v731]));
            const float v755 = std::get<5>(state.m_model.m_atoms.m_entries[v731]);
            const float v756 = std::get<6>(state.m_model.m_atoms.m_entries[v731]);
            const size_t v757 = std::get<7>(state.m_model.m_atoms.m_entries[v731]);
            const size_t v775 = state.m_model.m_matcher.m_assignment[v731];
            const bool v776 = (v775 < v63);
            if (v776)
            {
                const float v794 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v775]);
                const float v795 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v775]);
                const float v796 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v775]);
                const float v814 = std::get<0>(state.m_model.m_matcher.m_peaks[v775]);
                const bool v816 = true;
                state.m_model.m_claimed[v775] = v816;
                const bool v817 = (v756 <= v795);
                float v818;
                float v819;
                float v820;
                float v821;
                size_t v822;
                if (v817)
                {
                    v818 = v794;
                    v819 = v814;
                    v820 = v796;
                    v821 = 0.0f;
                    v822 = 0;
                }
                else
                {
                    v818 = v749;
                    v819 = v750;
                    v820 = v752;
                    v821 = v753;
                    v822 = v754;
                }

                const float v823 = (v818 - v755);
                const float v824 = (1.0f * v823);
                const float v825 = (v755 + v824);
                const bool v826 = (v756 < v795);
                float v827;
                if (v826)
                {
                    v827 = input.m_attack;
                }
                else
                {
                    v827 = input.m_decay;
                }

                const float v828 = (v795 - v756);
                const float v829 = (v827 * v828);
                const float v830 = (v756 + v829);
                std::get<0>(state.m_model.m_atoms.m_entries[v731]) = v818;
                std::get<1>(state.m_model.m_atoms.m_entries[v731]) = v819;
                std::get<2>(state.m_model.m_atoms.m_entries[v731]) = v795;
                std::get<3>(state.m_model.m_atoms.m_entries[v731]) = v820;
                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v731])) = v821;
                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v731])) = v822;
                std::get<5>(state.m_model.m_atoms.m_entries[v731]) = v825;
                std::get<6>(state.m_model.m_atoms.m_entries[v731]) = v830;
                std::get<7>(state.m_model.m_atoms.m_entries[v731]) = v757;
            }
            else
            {
                const float v850 = std::get<2>(state.m_model.m_matcher.m_atoms[v731]);
                const float v851 = (v750 + v850);
                struct loop_v852_Type
                {
                    bool m_fst;
                    size_t m_snd;
                };

                [[maybe_unused]] loop_v852_Type loop_v852;
                loop_v852.m_fst = false;
                loop_v852.m_snd = 0;
                for (std::size_t v853 = 0; v853 < v63; ++v853)
                {
                    const bool v854 = (loop_v852.m_snd < 256);
                    bool v901;
                    bool v902;
                    size_t v903;
                    if (v854)
                    {
                        const float v872 = std::get<0>(state.m_model.m_matcher.m_peaks[loop_v852.m_snd]);
                        const float v873 = std::get<1>(state.m_model.m_matcher.m_peaks[loop_v852.m_snd]);
                        const bool v874 = (v851 < v872);
                        bool v898;
                        bool v899;
                        size_t v900;
                        if (v874)
                        {
                            v898 = true;
                            v899 = false;
                            v900 = loop_v852.m_snd;
                        }
                        else
                        {
                            const float v875 = (v872 - v750);
                            const bool v876 = (v875 < 0.0f);
                            float v878;
                            if (v876)
                            {
                                const float v877 = (-v875);
                                v878 = v877;
                            }
                            else
                            {
                                v878 = v875;
                            }

                            const bool v879 = (v850 < v878);
                            bool v880;
                            if (v879)
                            {
                                v880 = true;
                            }
                            else
                            {
                                v880 = false;
                            }

                            bool v884;
                            if (v880)
                            {
                                v884 = true;
                            }
                            else
                            {
                                const float v881 = (v873 / v756);
                                const bool v882 = (v881 < 0x83126fp-33f);
                                bool v883;
                                if (v882)
                                {
                                    v883 = true;
                                }
                                else
                                {
                                    v883 = false;
                                }

                                v884 = v883;
                            }

                            const bool v885 = (v884 == true);
                            float v892;
                            if (v885)
                            {
                                const float v886 = (-1.0f);
                                v892 = v886;
                            }
                            else
                            {
                                const bool v887 = (v850 <= 0.0f);
                                float v891;
                                if (v887)
                                {
                                    v891 = v873;
                                }
                                else
                                {
                                    const float v888 = (v878 / v850);
                                    const float v889 = (1.0f - v888);
                                    const float v890 = (v873 * v889);
                                    v891 = v890;
                                }

                                v892 = v891;
                            }

                            const bool v893 = (v756 < v892);
                            bool v895;
                            bool v896;
                            size_t v897;
                            if (v893)
                            {
                                v895 = true;
                                v896 = true;
                                v897 = loop_v852.m_snd;
                            }
                            else
                            {
                                const size_t v894 = (static_cast<size_t>(loop_v852.m_snd) + static_cast<size_t>(1));
                                v895 = false;
                                v896 = false;
                                v897 = v894;
                            }

                            v898 = v895;
                            v899 = v896;
                            v900 = v897;
                        }

                        v901 = v898;
                        v902 = v899;
                        v903 = v900;
                    }
                    else
                    {
                        v901 = true;
                        v902 = false;
                        v903 = loop_v852.m_snd;
                    }

                    loop_v852.m_fst = v902;
                    loop_v852.m_snd = v903;
                    if (v901)
                    {
                        break;
                    }
                }

                const bool v904 = (loop_v852.m_fst == true);
                float v911;
                float v912;
                if (v904)
                {
                    v911 = v755;
                    v912 = 0.0f;
                }
                else
                {
                    const float v905 = (v749 - v755);
                    const float v906 = (1.0f * v905);
                    const float v907 = (v755 + v906);
                    const float v908 = (0.0f - v756);
                    const float v909 = (input.m_decay * v908);
                    const float v910 = (v756 + v909);
                    v911 = v907;
                    v912 = v910;
                }

                const float v913 = 0.0f;
                std::get<0>(state.m_model.m_atoms.m_entries[v731]) = v749;
                std::get<1>(state.m_model.m_atoms.m_entries[v731]) = v750;
                std::get<2>(state.m_model.m_atoms.m_entries[v731]) = v913;
                std::get<3>(state.m_model.m_atoms.m_entries[v731]) = v752;
                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v731])) = v753;
                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v731])) = v754;
                std::get<5>(state.m_model.m_atoms.m_entries[v731]) = v911;
                std::get<6>(state.m_model.m_atoms.m_entries[v731]) = v912;
                std::get<7>(state.m_model.m_atoms.m_entries[v731]) = v757;
            }

        }

        [[maybe_unused]] size_t loop_v914;
        loop_v914 = v77;
        for (std::size_t v915 = 0; v915 < v63; ++v915)
        {
            const float v933 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v915]);
            const float v934 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v915]);
            const float v935 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v915]);
            const bool v953 = state.m_model.m_claimed[v915];
            const bool v954 = !v953;
            bool v957;
            if (v954)
            {
                const bool v955 = (0xa7c5acp-40f <= v934);
                bool v956;
                if (v955)
                {
                    v956 = true;
                }
                else
                {
                    v956 = false;
                }

                v957 = v956;
            }
            else
            {
                v957 = false;
            }

            const bool v958 = (v957 == true);
            size_t v993;
            if (v958)
            {
                const bool v959 = (loop_v914 < 512);
                size_t v992;
                if (v959)
                {
                    const float v977 = std::get<0>(state.m_model.m_matcher.m_peaks[v915]);
                    const float v979 = (v934 - 0.0f);
                    const float v980 = (input.m_attack * v979);
                    const float v981 = (0.0f + v980);
                    const bool v982 = (0xa7c5acp-40f <= v981);
                    float v986;
                    if (v982)
                    {
                        const float v983 = (v934 - 0.0f);
                        const float v984 = (input.m_attack * v983);
                        const float v985 = (0.0f + v984);
                        v986 = v985;
                    }
                    else
                    {
                        v986 = 0xa7c5acp-40f;
                    }

                    const size_t v987 = loop_v914;
                    const float v988 = 0.0f;
                    const size_t v989 = 0;
                    const size_t v990 = 256;
                    std::get<0>(state.m_model.m_atoms.m_entries[v987]) = v933;
                    std::get<1>(state.m_model.m_atoms.m_entries[v987]) = v977;
                    std::get<2>(state.m_model.m_atoms.m_entries[v987]) = v934;
                    std::get<3>(state.m_model.m_atoms.m_entries[v987]) = v935;
                    std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v987])) = v988;
                    std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v987])) = v989;
                    std::get<5>(state.m_model.m_atoms.m_entries[v987]) = v933;
                    std::get<6>(state.m_model.m_atoms.m_entries[v987]) = v986;
                    std::get<7>(state.m_model.m_atoms.m_entries[v987]) = v990;
                    const size_t v991 = (static_cast<size_t>(loop_v914) + static_cast<size_t>(1));
                    v992 = v991;
                }
                else
                {
                    v992 = loop_v914;
                }

                v993 = v992;
            }
            else
            {
                v993 = loop_v914;
            }

            loop_v914 = v993;
        }

        const size_t v994 = (static_cast<size_t>(loop_v914) / static_cast<size_t>(2));
        struct loop_v995_Type
        {
        };

        [[maybe_unused]] loop_v995_Type loop_v995;
        for (std::size_t v996 = 0; v996 < v994; ++v996)
        {
            const size_t v997 = (static_cast<size_t>(v996) + static_cast<size_t>(1));
            const size_t v998 = (static_cast<size_t>(v994) - static_cast<size_t>(v997));
            [[maybe_unused]] size_t loop_v999;
            loop_v999 = v998;
            for (std::size_t v1000 = 0; v1000 < 12; ++v1000)
            {
                const size_t v1001 = (static_cast<size_t>(loop_v999) * static_cast<size_t>(2));
                const size_t v1002 = (static_cast<size_t>(v1001) + static_cast<size_t>(1));
                const bool v1003 = (v1002 < loop_v914);
                bool v1148;
                size_t v1149;
                if (v1003)
                {
                    const size_t v1004 = (static_cast<size_t>(v1002) + static_cast<size_t>(1));
                    const bool v1005 = (v1004 < loop_v914);
                    bool v1146;
                    size_t v1147;
                    if (v1005)
                    {
                        const float v1014 = std::get<6>(state.m_model.m_atoms.m_entries[v1002]);
                        const float v1024 = std::get<6>(state.m_model.m_atoms.m_entries[v1004]);
                        const double v1026 = static_cast<double>(v1014);
                        const bool v1027 = std::isfinite(v1026);
                        const bool v1028 = (v1027 == true);
                        bool v1035;
                        if (v1028)
                        {
                            const double v1029 = static_cast<double>(v1024);
                            const bool v1030 = std::isfinite(v1029);
                            const bool v1031 = !v1030;
                            bool v1034;
                            if (v1031)
                            {
                                v1034 = true;
                            }
                            else
                            {
                                const bool v1032 = (v1024 < v1014);
                                bool v1033;
                                if (v1032)
                                {
                                    v1033 = true;
                                }
                                else
                                {
                                    v1033 = false;
                                }

                                v1034 = v1033;
                            }

                            v1035 = v1034;
                        }
                        else
                        {
                            v1035 = false;
                        }

                        const bool v1036 = (v1035 == true);
                        size_t v1037;
                        if (v1036)
                        {
                            v1037 = v1004;
                        }
                        else
                        {
                            v1037 = v1002;
                        }

                        const float v1046 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v999]);
                        const float v1056 = std::get<6>(state.m_model.m_atoms.m_entries[v1037]);
                        const double v1058 = static_cast<double>(v1046);
                        const bool v1059 = std::isfinite(v1058);
                        const bool v1060 = (v1059 == true);
                        bool v1067;
                        if (v1060)
                        {
                            const double v1061 = static_cast<double>(v1056);
                            const bool v1062 = std::isfinite(v1061);
                            const bool v1063 = !v1062;
                            bool v1066;
                            if (v1063)
                            {
                                v1066 = true;
                            }
                            else
                            {
                                const bool v1064 = (v1056 < v1046);
                                bool v1065;
                                if (v1064)
                                {
                                    v1065 = true;
                                }
                                else
                                {
                                    v1065 = false;
                                }

                                v1066 = v1065;
                            }

                            v1067 = v1066;
                        }
                        else
                        {
                            v1067 = false;
                        }

                        const bool v1068 = (v1067 == true);
                        bool v1090;
                        size_t v1091;
                        if (v1068)
                        {
                            const float v1070 = std::get<0>(state.m_model.m_atoms.m_entries[loop_v999]);
                            const float v1071 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v999]);
                            const float v1072 = std::get<2>(state.m_model.m_atoms.m_entries[loop_v999]);
                            const float v1073 = std::get<3>(state.m_model.m_atoms.m_entries[loop_v999]);
                            const float v1074 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v999]));
                            const size_t v1075 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v999]));
                            const float v1076 = std::get<5>(state.m_model.m_atoms.m_entries[loop_v999]);
                            const float v1077 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v999]);
                            const size_t v1078 = std::get<7>(state.m_model.m_atoms.m_entries[loop_v999]);
                            const float v1080 = std::get<0>(state.m_model.m_atoms.m_entries[v1037]);
                            const float v1081 = std::get<1>(state.m_model.m_atoms.m_entries[v1037]);
                            const float v1082 = std::get<2>(state.m_model.m_atoms.m_entries[v1037]);
                            const float v1083 = std::get<3>(state.m_model.m_atoms.m_entries[v1037]);
                            const float v1084 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1037]));
                            const size_t v1085 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1037]));
                            const float v1086 = std::get<5>(state.m_model.m_atoms.m_entries[v1037]);
                            const float v1087 = std::get<6>(state.m_model.m_atoms.m_entries[v1037]);
                            const size_t v1088 = std::get<7>(state.m_model.m_atoms.m_entries[v1037]);
                            const size_t v1089 = loop_v999;
                            std::get<0>(state.m_model.m_atoms.m_entries[v1089]) = v1080;
                            std::get<1>(state.m_model.m_atoms.m_entries[v1089]) = v1081;
                            std::get<2>(state.m_model.m_atoms.m_entries[v1089]) = v1082;
                            std::get<3>(state.m_model.m_atoms.m_entries[v1089]) = v1083;
                            std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1089])) = v1084;
                            std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1089])) = v1085;
                            std::get<5>(state.m_model.m_atoms.m_entries[v1089]) = v1086;
                            std::get<6>(state.m_model.m_atoms.m_entries[v1089]) = v1087;
                            std::get<7>(state.m_model.m_atoms.m_entries[v1089]) = v1088;
                            std::get<0>(state.m_model.m_atoms.m_entries[v1037]) = v1070;
                            std::get<1>(state.m_model.m_atoms.m_entries[v1037]) = v1071;
                            std::get<2>(state.m_model.m_atoms.m_entries[v1037]) = v1072;
                            std::get<3>(state.m_model.m_atoms.m_entries[v1037]) = v1073;
                            std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1037])) = v1074;
                            std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1037])) = v1075;
                            std::get<5>(state.m_model.m_atoms.m_entries[v1037]) = v1076;
                            std::get<6>(state.m_model.m_atoms.m_entries[v1037]) = v1077;
                            std::get<7>(state.m_model.m_atoms.m_entries[v1037]) = v1078;
                            v1090 = false;
                            v1091 = v1037;
                        }
                        else
                        {
                            v1090 = true;
                            v1091 = loop_v999;
                        }

                        v1146 = v1090;
                        v1147 = v1091;
                    }
                    else
                    {
                        const float v1100 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v999]);
                        const float v1110 = std::get<6>(state.m_model.m_atoms.m_entries[v1002]);
                        const double v1112 = static_cast<double>(v1100);
                        const bool v1113 = std::isfinite(v1112);
                        const bool v1114 = (v1113 == true);
                        bool v1121;
                        if (v1114)
                        {
                            const double v1115 = static_cast<double>(v1110);
                            const bool v1116 = std::isfinite(v1115);
                            const bool v1117 = !v1116;
                            bool v1120;
                            if (v1117)
                            {
                                v1120 = true;
                            }
                            else
                            {
                                const bool v1118 = (v1110 < v1100);
                                bool v1119;
                                if (v1118)
                                {
                                    v1119 = true;
                                }
                                else
                                {
                                    v1119 = false;
                                }

                                v1120 = v1119;
                            }

                            v1121 = v1120;
                        }
                        else
                        {
                            v1121 = false;
                        }

                        const bool v1122 = (v1121 == true);
                        bool v1144;
                        size_t v1145;
                        if (v1122)
                        {
                            const float v1124 = std::get<0>(state.m_model.m_atoms.m_entries[loop_v999]);
                            const float v1125 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v999]);
                            const float v1126 = std::get<2>(state.m_model.m_atoms.m_entries[loop_v999]);
                            const float v1127 = std::get<3>(state.m_model.m_atoms.m_entries[loop_v999]);
                            const float v1128 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v999]));
                            const size_t v1129 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v999]));
                            const float v1130 = std::get<5>(state.m_model.m_atoms.m_entries[loop_v999]);
                            const float v1131 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v999]);
                            const size_t v1132 = std::get<7>(state.m_model.m_atoms.m_entries[loop_v999]);
                            const float v1134 = std::get<0>(state.m_model.m_atoms.m_entries[v1002]);
                            const float v1135 = std::get<1>(state.m_model.m_atoms.m_entries[v1002]);
                            const float v1136 = std::get<2>(state.m_model.m_atoms.m_entries[v1002]);
                            const float v1137 = std::get<3>(state.m_model.m_atoms.m_entries[v1002]);
                            const float v1138 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1002]));
                            const size_t v1139 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1002]));
                            const float v1140 = std::get<5>(state.m_model.m_atoms.m_entries[v1002]);
                            const float v1141 = std::get<6>(state.m_model.m_atoms.m_entries[v1002]);
                            const size_t v1142 = std::get<7>(state.m_model.m_atoms.m_entries[v1002]);
                            const size_t v1143 = loop_v999;
                            std::get<0>(state.m_model.m_atoms.m_entries[v1143]) = v1134;
                            std::get<1>(state.m_model.m_atoms.m_entries[v1143]) = v1135;
                            std::get<2>(state.m_model.m_atoms.m_entries[v1143]) = v1136;
                            std::get<3>(state.m_model.m_atoms.m_entries[v1143]) = v1137;
                            std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1143])) = v1138;
                            std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1143])) = v1139;
                            std::get<5>(state.m_model.m_atoms.m_entries[v1143]) = v1140;
                            std::get<6>(state.m_model.m_atoms.m_entries[v1143]) = v1141;
                            std::get<7>(state.m_model.m_atoms.m_entries[v1143]) = v1142;
                            std::get<0>(state.m_model.m_atoms.m_entries[v1002]) = v1124;
                            std::get<1>(state.m_model.m_atoms.m_entries[v1002]) = v1125;
                            std::get<2>(state.m_model.m_atoms.m_entries[v1002]) = v1126;
                            std::get<3>(state.m_model.m_atoms.m_entries[v1002]) = v1127;
                            std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1002])) = v1128;
                            std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1002])) = v1129;
                            std::get<5>(state.m_model.m_atoms.m_entries[v1002]) = v1130;
                            std::get<6>(state.m_model.m_atoms.m_entries[v1002]) = v1131;
                            std::get<7>(state.m_model.m_atoms.m_entries[v1002]) = v1132;
                            v1144 = false;
                            v1145 = v1002;
                        }
                        else
                        {
                            v1144 = true;
                            v1145 = loop_v999;
                        }

                        v1146 = v1144;
                        v1147 = v1145;
                    }

                    v1148 = v1146;
                    v1149 = v1147;
                }
                else
                {
                    v1148 = true;
                    v1149 = loop_v999;
                }

                loop_v999 = v1149;
                if (v1148)
                {
                    break;
                }
            }

        }

        const size_t v1150 = loop_v914;
        struct loop_v1151_Type
        {
        };

        [[maybe_unused]] loop_v1151_Type loop_v1151;
        for (std::size_t v1152 = 0; v1152 < v1150; ++v1152)
        {
            const size_t v1153 = (static_cast<size_t>(v1152) + static_cast<size_t>(1));
            const size_t v1154 = (static_cast<size_t>(loop_v914) - static_cast<size_t>(v1153));
            const bool v1155 = (0 < v1154);
            if (v1155)
            {
                const float v1157 = std::get<0>(state.m_model.m_atoms.m_entries[0]);
                const float v1158 = std::get<1>(state.m_model.m_atoms.m_entries[0]);
                const float v1159 = std::get<2>(state.m_model.m_atoms.m_entries[0]);
                const float v1160 = std::get<3>(state.m_model.m_atoms.m_entries[0]);
                const float v1161 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[0]));
                const size_t v1162 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[0]));
                const float v1163 = std::get<5>(state.m_model.m_atoms.m_entries[0]);
                const float v1164 = std::get<6>(state.m_model.m_atoms.m_entries[0]);
                const size_t v1165 = std::get<7>(state.m_model.m_atoms.m_entries[0]);
                const float v1167 = std::get<0>(state.m_model.m_atoms.m_entries[v1154]);
                const float v1168 = std::get<1>(state.m_model.m_atoms.m_entries[v1154]);
                const float v1169 = std::get<2>(state.m_model.m_atoms.m_entries[v1154]);
                const float v1170 = std::get<3>(state.m_model.m_atoms.m_entries[v1154]);
                const float v1171 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1154]));
                const size_t v1172 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1154]));
                const float v1173 = std::get<5>(state.m_model.m_atoms.m_entries[v1154]);
                const float v1174 = std::get<6>(state.m_model.m_atoms.m_entries[v1154]);
                const size_t v1175 = std::get<7>(state.m_model.m_atoms.m_entries[v1154]);
                const size_t v1176 = 0;
                std::get<0>(state.m_model.m_atoms.m_entries[v1176]) = v1167;
                std::get<1>(state.m_model.m_atoms.m_entries[v1176]) = v1168;
                std::get<2>(state.m_model.m_atoms.m_entries[v1176]) = v1169;
                std::get<3>(state.m_model.m_atoms.m_entries[v1176]) = v1170;
                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1176])) = v1171;
                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1176])) = v1172;
                std::get<5>(state.m_model.m_atoms.m_entries[v1176]) = v1173;
                std::get<6>(state.m_model.m_atoms.m_entries[v1176]) = v1174;
                std::get<7>(state.m_model.m_atoms.m_entries[v1176]) = v1175;
                std::get<0>(state.m_model.m_atoms.m_entries[v1154]) = v1157;
                std::get<1>(state.m_model.m_atoms.m_entries[v1154]) = v1158;
                std::get<2>(state.m_model.m_atoms.m_entries[v1154]) = v1159;
                std::get<3>(state.m_model.m_atoms.m_entries[v1154]) = v1160;
                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1154])) = v1161;
                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1154])) = v1162;
                std::get<5>(state.m_model.m_atoms.m_entries[v1154]) = v1163;
                std::get<6>(state.m_model.m_atoms.m_entries[v1154]) = v1164;
                std::get<7>(state.m_model.m_atoms.m_entries[v1154]) = v1165;
                [[maybe_unused]] size_t loop_v1177;
                loop_v1177 = 0;
                for (std::size_t v1178 = 0; v1178 < 12; ++v1178)
                {
                    const size_t v1179 = (static_cast<size_t>(loop_v1177) * static_cast<size_t>(2));
                    const size_t v1180 = (static_cast<size_t>(v1179) + static_cast<size_t>(1));
                    const bool v1181 = (v1180 < v1154);
                    bool v1326;
                    size_t v1327;
                    if (v1181)
                    {
                        const size_t v1182 = (static_cast<size_t>(v1180) + static_cast<size_t>(1));
                        const bool v1183 = (v1182 < v1154);
                        bool v1324;
                        size_t v1325;
                        if (v1183)
                        {
                            const float v1192 = std::get<6>(state.m_model.m_atoms.m_entries[v1180]);
                            const float v1202 = std::get<6>(state.m_model.m_atoms.m_entries[v1182]);
                            const double v1204 = static_cast<double>(v1192);
                            const bool v1205 = std::isfinite(v1204);
                            const bool v1206 = (v1205 == true);
                            bool v1213;
                            if (v1206)
                            {
                                const double v1207 = static_cast<double>(v1202);
                                const bool v1208 = std::isfinite(v1207);
                                const bool v1209 = !v1208;
                                bool v1212;
                                if (v1209)
                                {
                                    v1212 = true;
                                }
                                else
                                {
                                    const bool v1210 = (v1202 < v1192);
                                    bool v1211;
                                    if (v1210)
                                    {
                                        v1211 = true;
                                    }
                                    else
                                    {
                                        v1211 = false;
                                    }

                                    v1212 = v1211;
                                }

                                v1213 = v1212;
                            }
                            else
                            {
                                v1213 = false;
                            }

                            const bool v1214 = (v1213 == true);
                            size_t v1215;
                            if (v1214)
                            {
                                v1215 = v1182;
                            }
                            else
                            {
                                v1215 = v1180;
                            }

                            const float v1224 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v1177]);
                            const float v1234 = std::get<6>(state.m_model.m_atoms.m_entries[v1215]);
                            const double v1236 = static_cast<double>(v1224);
                            const bool v1237 = std::isfinite(v1236);
                            const bool v1238 = (v1237 == true);
                            bool v1245;
                            if (v1238)
                            {
                                const double v1239 = static_cast<double>(v1234);
                                const bool v1240 = std::isfinite(v1239);
                                const bool v1241 = !v1240;
                                bool v1244;
                                if (v1241)
                                {
                                    v1244 = true;
                                }
                                else
                                {
                                    const bool v1242 = (v1234 < v1224);
                                    bool v1243;
                                    if (v1242)
                                    {
                                        v1243 = true;
                                    }
                                    else
                                    {
                                        v1243 = false;
                                    }

                                    v1244 = v1243;
                                }

                                v1245 = v1244;
                            }
                            else
                            {
                                v1245 = false;
                            }

                            const bool v1246 = (v1245 == true);
                            bool v1268;
                            size_t v1269;
                            if (v1246)
                            {
                                const float v1248 = std::get<0>(state.m_model.m_atoms.m_entries[loop_v1177]);
                                const float v1249 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v1177]);
                                const float v1250 = std::get<2>(state.m_model.m_atoms.m_entries[loop_v1177]);
                                const float v1251 = std::get<3>(state.m_model.m_atoms.m_entries[loop_v1177]);
                                const float v1252 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v1177]));
                                const size_t v1253 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v1177]));
                                const float v1254 = std::get<5>(state.m_model.m_atoms.m_entries[loop_v1177]);
                                const float v1255 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v1177]);
                                const size_t v1256 = std::get<7>(state.m_model.m_atoms.m_entries[loop_v1177]);
                                const float v1258 = std::get<0>(state.m_model.m_atoms.m_entries[v1215]);
                                const float v1259 = std::get<1>(state.m_model.m_atoms.m_entries[v1215]);
                                const float v1260 = std::get<2>(state.m_model.m_atoms.m_entries[v1215]);
                                const float v1261 = std::get<3>(state.m_model.m_atoms.m_entries[v1215]);
                                const float v1262 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1215]));
                                const size_t v1263 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1215]));
                                const float v1264 = std::get<5>(state.m_model.m_atoms.m_entries[v1215]);
                                const float v1265 = std::get<6>(state.m_model.m_atoms.m_entries[v1215]);
                                const size_t v1266 = std::get<7>(state.m_model.m_atoms.m_entries[v1215]);
                                const size_t v1267 = loop_v1177;
                                std::get<0>(state.m_model.m_atoms.m_entries[v1267]) = v1258;
                                std::get<1>(state.m_model.m_atoms.m_entries[v1267]) = v1259;
                                std::get<2>(state.m_model.m_atoms.m_entries[v1267]) = v1260;
                                std::get<3>(state.m_model.m_atoms.m_entries[v1267]) = v1261;
                                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1267])) = v1262;
                                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1267])) = v1263;
                                std::get<5>(state.m_model.m_atoms.m_entries[v1267]) = v1264;
                                std::get<6>(state.m_model.m_atoms.m_entries[v1267]) = v1265;
                                std::get<7>(state.m_model.m_atoms.m_entries[v1267]) = v1266;
                                std::get<0>(state.m_model.m_atoms.m_entries[v1215]) = v1248;
                                std::get<1>(state.m_model.m_atoms.m_entries[v1215]) = v1249;
                                std::get<2>(state.m_model.m_atoms.m_entries[v1215]) = v1250;
                                std::get<3>(state.m_model.m_atoms.m_entries[v1215]) = v1251;
                                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1215])) = v1252;
                                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1215])) = v1253;
                                std::get<5>(state.m_model.m_atoms.m_entries[v1215]) = v1254;
                                std::get<6>(state.m_model.m_atoms.m_entries[v1215]) = v1255;
                                std::get<7>(state.m_model.m_atoms.m_entries[v1215]) = v1256;
                                v1268 = false;
                                v1269 = v1215;
                            }
                            else
                            {
                                v1268 = true;
                                v1269 = loop_v1177;
                            }

                            v1324 = v1268;
                            v1325 = v1269;
                        }
                        else
                        {
                            const float v1278 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v1177]);
                            const float v1288 = std::get<6>(state.m_model.m_atoms.m_entries[v1180]);
                            const double v1290 = static_cast<double>(v1278);
                            const bool v1291 = std::isfinite(v1290);
                            const bool v1292 = (v1291 == true);
                            bool v1299;
                            if (v1292)
                            {
                                const double v1293 = static_cast<double>(v1288);
                                const bool v1294 = std::isfinite(v1293);
                                const bool v1295 = !v1294;
                                bool v1298;
                                if (v1295)
                                {
                                    v1298 = true;
                                }
                                else
                                {
                                    const bool v1296 = (v1288 < v1278);
                                    bool v1297;
                                    if (v1296)
                                    {
                                        v1297 = true;
                                    }
                                    else
                                    {
                                        v1297 = false;
                                    }

                                    v1298 = v1297;
                                }

                                v1299 = v1298;
                            }
                            else
                            {
                                v1299 = false;
                            }

                            const bool v1300 = (v1299 == true);
                            bool v1322;
                            size_t v1323;
                            if (v1300)
                            {
                                const float v1302 = std::get<0>(state.m_model.m_atoms.m_entries[loop_v1177]);
                                const float v1303 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v1177]);
                                const float v1304 = std::get<2>(state.m_model.m_atoms.m_entries[loop_v1177]);
                                const float v1305 = std::get<3>(state.m_model.m_atoms.m_entries[loop_v1177]);
                                const float v1306 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v1177]));
                                const size_t v1307 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v1177]));
                                const float v1308 = std::get<5>(state.m_model.m_atoms.m_entries[loop_v1177]);
                                const float v1309 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v1177]);
                                const size_t v1310 = std::get<7>(state.m_model.m_atoms.m_entries[loop_v1177]);
                                const float v1312 = std::get<0>(state.m_model.m_atoms.m_entries[v1180]);
                                const float v1313 = std::get<1>(state.m_model.m_atoms.m_entries[v1180]);
                                const float v1314 = std::get<2>(state.m_model.m_atoms.m_entries[v1180]);
                                const float v1315 = std::get<3>(state.m_model.m_atoms.m_entries[v1180]);
                                const float v1316 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1180]));
                                const size_t v1317 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1180]));
                                const float v1318 = std::get<5>(state.m_model.m_atoms.m_entries[v1180]);
                                const float v1319 = std::get<6>(state.m_model.m_atoms.m_entries[v1180]);
                                const size_t v1320 = std::get<7>(state.m_model.m_atoms.m_entries[v1180]);
                                const size_t v1321 = loop_v1177;
                                std::get<0>(state.m_model.m_atoms.m_entries[v1321]) = v1312;
                                std::get<1>(state.m_model.m_atoms.m_entries[v1321]) = v1313;
                                std::get<2>(state.m_model.m_atoms.m_entries[v1321]) = v1314;
                                std::get<3>(state.m_model.m_atoms.m_entries[v1321]) = v1315;
                                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1321])) = v1316;
                                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1321])) = v1317;
                                std::get<5>(state.m_model.m_atoms.m_entries[v1321]) = v1318;
                                std::get<6>(state.m_model.m_atoms.m_entries[v1321]) = v1319;
                                std::get<7>(state.m_model.m_atoms.m_entries[v1321]) = v1320;
                                std::get<0>(state.m_model.m_atoms.m_entries[v1180]) = v1302;
                                std::get<1>(state.m_model.m_atoms.m_entries[v1180]) = v1303;
                                std::get<2>(state.m_model.m_atoms.m_entries[v1180]) = v1304;
                                std::get<3>(state.m_model.m_atoms.m_entries[v1180]) = v1305;
                                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1180])) = v1306;
                                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1180])) = v1307;
                                std::get<5>(state.m_model.m_atoms.m_entries[v1180]) = v1308;
                                std::get<6>(state.m_model.m_atoms.m_entries[v1180]) = v1309;
                                std::get<7>(state.m_model.m_atoms.m_entries[v1180]) = v1310;
                                v1322 = false;
                                v1323 = v1180;
                            }
                            else
                            {
                                v1322 = true;
                                v1323 = loop_v1177;
                            }

                            v1324 = v1322;
                            v1325 = v1323;
                        }

                        v1326 = v1324;
                        v1327 = v1325;
                    }
                    else
                    {
                        v1326 = true;
                        v1327 = loop_v1177;
                    }

                    loop_v1177 = v1327;
                    if (v1326)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const bool v1328 = (loop_v914 < input.m_budget);
        size_t v1329;
        if (v1328)
        {
            v1329 = loop_v914;
        }
        else
        {
            v1329 = input.m_budget;
        }

        [[maybe_unused]] size_t loop_v1330;
        loop_v1330 = 0;
        for (std::size_t v1331 = 0; v1331 < v1329; ++v1331)
        {
            const bool v1332 = (loop_v1330 < 256);
            bool v1368;
            size_t v1369;
            if (v1332)
            {
                const float v1357 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v1330]);
                const double v1359 = static_cast<double>(v1357);
                const bool v1360 = std::isfinite(v1359);
                bool v1363;
                if (v1360)
                {
                    const bool v1361 = (0xa7c5acp-40f <= v1357);
                    bool v1362;
                    if (v1361)
                    {
                        v1362 = true;
                    }
                    else
                    {
                        v1362 = false;
                    }

                    v1363 = v1362;
                }
                else
                {
                    v1363 = false;
                }

                const bool v1364 = (v1363 == true);
                bool v1366;
                size_t v1367;
                if (v1364)
                {
                    const size_t v1365 = (static_cast<size_t>(loop_v1330) + static_cast<size_t>(1));
                    v1366 = false;
                    v1367 = v1365;
                }
                else
                {
                    v1366 = true;
                    v1367 = loop_v1330;
                }

                v1368 = v1366;
                v1369 = v1367;
            }
            else
            {
                v1368 = true;
                v1369 = loop_v1330;
            }

            loop_v1330 = v1369;
            if (v1368)
            {
                break;
            }
        }

        const size_t v1370 = loop_v1330;
        state.m_model.m_count = v1370;
        struct loop_v1371_Type
        {
        };

        [[maybe_unused]] loop_v1371_Type loop_v1371;
        for (std::size_t v1372 = 0; v1372 < 256; ++v1372)
        {
            const size_t v1373 = 256;
            state.m_previousToCurrent[v1372] = v1373;
        }

        const size_t v1387 = state.m_model.m_count;
        struct loop_v1392_Type
        {
        };

        [[maybe_unused]] loop_v1392_Type loop_v1392;
        for (std::size_t v1393 = 0; v1393 < v1387; ++v1393)
        {
            const size_t v1420 = std::get<7>(state.m_model.m_atoms.m_entries[v1393]);
            const bool v1421 = (v1420 < 256);
            if (v1421)
            {
                state.m_previousToCurrent[v1420] = v1393;
            }
            else
            {
            }

        }

    }

};
