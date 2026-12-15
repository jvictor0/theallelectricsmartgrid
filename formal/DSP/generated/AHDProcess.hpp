#pragma once

// Generated from DSP.AHD.processFloat. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct AHDProcess
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        size_t m_stage;
        double m_position;
        double m_startOutput;
        double m_rawOutput;
        double m_holdFactor;
        double m_idlePhase;
        bool m_armed;
    };

    struct Input
    {
        double m_deltaPhase;
        double m_releaseDelta;
        double m_holdFactor;
        double m_attackIncrement;
        double m_holdLoops;
        double m_decayIncrement;
        double m_releaseFactor;
        bool m_trigger;
        bool m_releaseRequested;
    };

    struct Output
    {
        bool m_idle;
        bool m_releasing;
    };

    template<typename State>
    static Output Process(State& state, [[maybe_unused]] const Input& input)
    {
        const bool v0 = (input.m_trigger == true);
        if (v0)
        {
            const float v1 = static_cast<float>(state.m_rawOutput);
            const double v2 = static_cast<double>(v1);
            const size_t v3 = 1;
            const double v4 = input.m_holdFactor;
            const bool v5 = false;
            state.m_stage = v3;
            state.m_position = v2;
            state.m_startOutput = v2;
            state.m_holdFactor = v4;
            state.m_armed = v5;
        }
        else
        {
            const bool v6 = (input.m_releaseRequested == true);
            if (v6)
            {
                const bool v7 = (state.m_stage == 0);
                bool v8;
                if (v7)
                {
                    v8 = true;
                }
                else
                {
                    v8 = false;
                }

                const bool v9 = (v8 == true);
                size_t v10;
                if (v9)
                {
                    v10 = 0;
                }
                else
                {
                    v10 = 4;
                }

                const bool v11 = false;
                state.m_stage = v10;
                state.m_armed = v11;
            }
            else
            {
            }

        }

        const size_t v12 = state.m_stage;
        const bool v19 = (v12 == 4);
        bool v20;
        if (v19)
        {
            v20 = true;
        }
        else
        {
            v20 = false;
        }

        const bool v21 = (v20 == true);
        bool v312;
        bool v313;
        if (v21)
        {
            const double v25 = state.m_rawOutput;
            const double v29 = (input.m_releaseDelta * input.m_releaseFactor);
            const double v30 = (input.m_decayIncrement * v29);
            const double v31 = (v25 - v30);
            const bool v32 = (v31 <= 0.0);
            if (v32)
            {
                const size_t v33 = 0;
                const double v34 = 0.0;
                state.m_stage = v33;
                state.m_rawOutput = v34;
            }
            else
            {
                state.m_rawOutput = v31;
            }

            const size_t v35 = state.m_stage;
            const bool v42 = (v35 == 0);
            bool v43;
            if (v42)
            {
                v43 = true;
            }
            else
            {
                v43 = false;
            }

            const bool v44 = (v35 == 4);
            bool v45;
            if (v44)
            {
                v45 = true;
            }
            else
            {
                v45 = false;
            }

            v312 = v43;
            v313 = v45;
        }
        else
        {
            const size_t v46 = state.m_stage;
            const double v50 = state.m_holdFactor;
            const double v51 = state.m_idlePhase;
            const bool v52 = state.m_armed;
            const bool v53 = (v46 == 0);
            bool v54;
            if (v53)
            {
                v54 = true;
            }
            else
            {
                v54 = false;
            }

            bool v56;
            if (v54)
            {
                const bool v55 = !v52;
                v56 = v55;
            }
            else
            {
                v56 = false;
            }

            const bool v57 = (v56 == true);
            if (v57)
            {
            }
            else
            {
                const bool v58 = (v46 == 0);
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
                if (v60)
                {
                    const bool v61 = (input.m_trigger == true);
                    double v62;
                    if (v61)
                    {
                        v62 = 0.0;
                    }
                    else
                    {
                        v62 = input.m_deltaPhase;
                    }

                    const double v63 = (v51 + v62);
                    const bool v64 = (v63 < 0.0);
                    if (v64)
                    {
                        const size_t v65 = 3;
                        const double v66 = 1.0;
                        const double v67 = 0.0;
                        const bool v68 = false;
                        state.m_stage = v65;
                        state.m_position = v66;
                        state.m_rawOutput = v67;
                        state.m_armed = v68;
                        [[maybe_unused]] double loop_v69;
                        loop_v69 = v63;
                        for (std::size_t v70 = 0; v70 < 3; ++v70)
                        {
                            const bool v71 = (loop_v69 <= 0.0);
                            bool v72;
                            if (v71)
                            {
                                v72 = true;
                            }
                            else
                            {
                                v72 = false;
                            }

                            bool v75;
                            if (v72)
                            {
                                const bool v73 = (0.0 <= loop_v69);
                                bool v74;
                                if (v73)
                                {
                                    v74 = true;
                                }
                                else
                                {
                                    v74 = false;
                                }

                                v75 = v74;
                            }
                            else
                            {
                                v75 = false;
                            }

                            const bool v76 = (v75 == true);
                            bool v167;
                            double v168;
                            if (v76)
                            {
                                v167 = true;
                                v168 = 0.0;
                            }
                            else
                            {
                                const size_t v77 = state.m_stage;
                                const double v78 = state.m_position;
                                const double v79 = state.m_startOutput;
                                const bool v84 = (0.0 < loop_v69);
                                bool v85;
                                if (v84)
                                {
                                    v85 = true;
                                }
                                else
                                {
                                    v85 = false;
                                }

                                const bool v86 = (input.m_trigger == true);
                                [[maybe_unused]] double v87;
                                if (v86)
                                {
                                    v87 = 0.0;
                                }
                                else
                                {
                                    v87 = input.m_deltaPhase;
                                }

                                const double v88 = (input.m_holdLoops * v50);
                                const bool v89 = (v77 == 2);
                                bool v90;
                                if (v89)
                                {
                                    v90 = true;
                                }
                                else
                                {
                                    v90 = false;
                                }

                                bool v93;
                                if (v90)
                                {
                                    const bool v91 = (v88 <= 0.0);
                                    bool v92;
                                    if (v91)
                                    {
                                        v92 = true;
                                    }
                                    else
                                    {
                                        v92 = false;
                                    }

                                    v93 = v92;
                                }
                                else
                                {
                                    v93 = false;
                                }

                                const bool v94 = (v93 == true);
                                bool v165;
                                double v166;
                                if (v94)
                                {
                                    const bool v95 = (v85 == true);
                                    size_t v96;
                                    if (v95)
                                    {
                                        v96 = 3;
                                    }
                                    else
                                    {
                                        v96 = 1;
                                    }

                                    const bool v97 = (v85 == true);
                                    double v98;
                                    if (v97)
                                    {
                                        v98 = 0.0;
                                    }
                                    else
                                    {
                                        v98 = 1.0;
                                    }

                                    state.m_stage = v96;
                                    state.m_position = v98;
                                    v165 = false;
                                    v166 = loop_v69;
                                }
                                else
                                {
                                    const bool v99 = (v77 == 1);
                                    bool v100;
                                    if (v99)
                                    {
                                        v100 = true;
                                    }
                                    else
                                    {
                                        v100 = false;
                                    }

                                    const bool v101 = (v100 == true);
                                    double v111;
                                    if (v101)
                                    {
                                        const bool v102 = (input.m_trigger == true);
                                        [[maybe_unused]] double v103;
                                        if (v102)
                                        {
                                            v103 = 0.0;
                                        }
                                        else
                                        {
                                            v103 = input.m_deltaPhase;
                                        }

                                        v111 = input.m_attackIncrement;
                                    }
                                    else
                                    {
                                        const bool v104 = (v77 == 2);
                                        bool v105;
                                        if (v104)
                                        {
                                            v105 = true;
                                        }
                                        else
                                        {
                                            v105 = false;
                                        }

                                        const bool v106 = (v105 == true);
                                        double v110;
                                        if (v106)
                                        {
                                            const double v107 = (1.0 / v88);
                                            v110 = v107;
                                        }
                                        else
                                        {
                                            const bool v108 = (input.m_trigger == true);
                                            [[maybe_unused]] double v109;
                                            if (v108)
                                            {
                                                v109 = 0.0;
                                            }
                                            else
                                            {
                                                v109 = input.m_deltaPhase;
                                            }

                                            v110 = input.m_decayIncrement;
                                        }

                                        v111 = v110;
                                    }

                                    const bool v112 = (v111 <= 0.0);
                                    bool v163;
                                    double v164;
                                    if (v112)
                                    {
                                        v163 = true;
                                        v164 = 0.0;
                                    }
                                    else
                                    {
                                        const double v113 = (loop_v69 * v111);
                                        const double v114 = (v78 + v113);
                                        const bool v115 = !v85;
                                        bool v118;
                                        if (v115)
                                        {
                                            const bool v116 = (v77 == 1);
                                            bool v117;
                                            if (v116)
                                            {
                                                v117 = true;
                                            }
                                            else
                                            {
                                                v117 = false;
                                            }

                                            v118 = v117;
                                        }
                                        else
                                        {
                                            v118 = false;
                                        }

                                        const bool v119 = (v118 == true);
                                        bool v161;
                                        double v162;
                                        if (v119)
                                        {
                                            const bool v120 = (v114 < v79);
                                            bool v121;
                                            if (v120)
                                            {
                                                v121 = true;
                                            }
                                            else
                                            {
                                                v121 = false;
                                            }

                                            const bool v122 = (v121 == true);
                                            if (v122)
                                            {
                                                state.m_position = v79;
                                            }
                                            else
                                            {
                                                state.m_position = v114;
                                            }

                                            v161 = true;
                                            v162 = 0.0;
                                        }
                                        else
                                        {
                                            const bool v123 = (v85 == true);
                                            bool v128;
                                            if (v123)
                                            {
                                                const bool v124 = (v114 < 1.0);
                                                bool v125;
                                                if (v124)
                                                {
                                                    v125 = true;
                                                }
                                                else
                                                {
                                                    v125 = false;
                                                }

                                                v128 = v125;
                                            }
                                            else
                                            {
                                                const bool v126 = (0.0 < v114);
                                                bool v127;
                                                if (v126)
                                                {
                                                    v127 = true;
                                                }
                                                else
                                                {
                                                    v127 = false;
                                                }

                                                v128 = v127;
                                            }

                                            const bool v129 = (v128 == true);
                                            bool v159;
                                            double v160;
                                            if (v129)
                                            {
                                                state.m_position = v114;
                                                v159 = true;
                                                v160 = 0.0;
                                            }
                                            else
                                            {
                                                const bool v130 = (v85 == true);
                                                double v131;
                                                if (v130)
                                                {
                                                    v131 = 1.0;
                                                }
                                                else
                                                {
                                                    v131 = 0.0;
                                                }

                                                const double v132 = (v131 - v78);
                                                const double v133 = (v132 / v111);
                                                const double v134 = (loop_v69 - v133);
                                                const bool v135 = (v85 == true);
                                                double v140;
                                                if (v135)
                                                {
                                                    const bool v136 = (v134 < 0.0);
                                                    double v137;
                                                    if (v136)
                                                    {
                                                        v137 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        v137 = v134;
                                                    }

                                                    v140 = v137;
                                                }
                                                else
                                                {
                                                    const bool v138 = (0.0 < v134);
                                                    double v139;
                                                    if (v138)
                                                    {
                                                        v139 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        v139 = v134;
                                                    }

                                                    v140 = v139;
                                                }

                                                bool v143;
                                                if (v85)
                                                {
                                                    const bool v141 = (v77 == 3);
                                                    bool v142;
                                                    if (v141)
                                                    {
                                                        v142 = true;
                                                    }
                                                    else
                                                    {
                                                        v142 = false;
                                                    }

                                                    v143 = v142;
                                                }
                                                else
                                                {
                                                    v143 = false;
                                                }

                                                const bool v144 = (v143 == true);
                                                bool v157;
                                                double v158;
                                                if (v144)
                                                {
                                                    const size_t v145 = 0;
                                                    const double v146 = 0.0;
                                                    const double v147 = 0.0;
                                                    const bool v148 = true;
                                                    state.m_stage = v145;
                                                    state.m_position = v146;
                                                    state.m_rawOutput = v147;
                                                    state.m_idlePhase = v140;
                                                    state.m_armed = v148;
                                                    v157 = true;
                                                    v158 = 0.0;
                                                }
                                                else
                                                {
                                                    const bool v149 = (v77 == 2);
                                                    bool v150;
                                                    if (v149)
                                                    {
                                                        v150 = true;
                                                    }
                                                    else
                                                    {
                                                        v150 = false;
                                                    }

                                                    const bool v151 = (v150 == true);
                                                    size_t v154;
                                                    if (v151)
                                                    {
                                                        const bool v152 = (v85 == true);
                                                        size_t v153;
                                                        if (v152)
                                                        {
                                                            v153 = 3;
                                                        }
                                                        else
                                                        {
                                                            v153 = 1;
                                                        }

                                                        v154 = v153;
                                                    }
                                                    else
                                                    {
                                                        v154 = 2;
                                                    }

                                                    const bool v155 = (v85 == true);
                                                    double v156;
                                                    if (v155)
                                                    {
                                                        v156 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        v156 = 1.0;
                                                    }

                                                    state.m_stage = v154;
                                                    state.m_position = v156;
                                                    v157 = false;
                                                    v158 = v140;
                                                }

                                                v159 = v157;
                                                v160 = v158;
                                            }

                                            v161 = v159;
                                            v162 = v160;
                                        }

                                        v163 = v161;
                                        v164 = v162;
                                    }

                                    v165 = v163;
                                    v166 = v164;
                                }

                                v167 = v165;
                                v168 = v166;
                            }

                            loop_v69 = v168;
                            if (v167)
                            {
                                break;
                            }
                        }

                        const bool v169 = (state.m_stage == 1);
                        bool v170;
                        if (v169)
                        {
                            v170 = true;
                        }
                        else
                        {
                            v170 = false;
                        }

                        const bool v171 = (v170 == true);
                        double v181;
                        if (v171)
                        {
                            v181 = state.m_position;
                        }
                        else
                        {
                            const bool v172 = (state.m_stage == 2);
                            bool v173;
                            if (v172)
                            {
                                v173 = true;
                            }
                            else
                            {
                                v173 = false;
                            }

                            const bool v174 = (v173 == true);
                            double v180;
                            if (v174)
                            {
                                v180 = 1.0;
                            }
                            else
                            {
                                const bool v175 = (state.m_stage == 3);
                                bool v176;
                                if (v175)
                                {
                                    v176 = true;
                                }
                                else
                                {
                                    v176 = false;
                                }

                                const bool v177 = (v176 == true);
                                double v179;
                                if (v177)
                                {
                                    const double v178 = (1.0 - state.m_position);
                                    v179 = v178;
                                }
                                else
                                {
                                    v179 = 0.0;
                                }

                                v180 = v179;
                            }

                            v181 = v180;
                        }

                        const float v182 = static_cast<float>(v181);
                        const double v183 = static_cast<double>(v182);
                        state.m_rawOutput = v183;
                    }
                    else
                    {
                        state.m_idlePhase = v63;
                    }

                }
                else
                {
                    const bool v184 = (input.m_trigger == true);
                    double v185;
                    if (v184)
                    {
                        v185 = 0.0;
                    }
                    else
                    {
                        v185 = input.m_deltaPhase;
                    }

                    [[maybe_unused]] double loop_v186;
                    loop_v186 = v185;
                    for (std::size_t v187 = 0; v187 < 3; ++v187)
                    {
                        const bool v188 = (loop_v186 <= 0.0);
                        bool v189;
                        if (v188)
                        {
                            v189 = true;
                        }
                        else
                        {
                            v189 = false;
                        }

                        bool v192;
                        if (v189)
                        {
                            const bool v190 = (0.0 <= loop_v186);
                            bool v191;
                            if (v190)
                            {
                                v191 = true;
                            }
                            else
                            {
                                v191 = false;
                            }

                            v192 = v191;
                        }
                        else
                        {
                            v192 = false;
                        }

                        const bool v193 = (v192 == true);
                        bool v284;
                        double v285;
                        if (v193)
                        {
                            v284 = true;
                            v285 = 0.0;
                        }
                        else
                        {
                            const size_t v194 = state.m_stage;
                            const double v195 = state.m_position;
                            const double v196 = state.m_startOutput;
                            const bool v201 = (0.0 < loop_v186);
                            bool v202;
                            if (v201)
                            {
                                v202 = true;
                            }
                            else
                            {
                                v202 = false;
                            }

                            const bool v203 = (input.m_trigger == true);
                            [[maybe_unused]] double v204;
                            if (v203)
                            {
                                v204 = 0.0;
                            }
                            else
                            {
                                v204 = input.m_deltaPhase;
                            }

                            const double v205 = (input.m_holdLoops * v50);
                            const bool v206 = (v194 == 2);
                            bool v207;
                            if (v206)
                            {
                                v207 = true;
                            }
                            else
                            {
                                v207 = false;
                            }

                            bool v210;
                            if (v207)
                            {
                                const bool v208 = (v205 <= 0.0);
                                bool v209;
                                if (v208)
                                {
                                    v209 = true;
                                }
                                else
                                {
                                    v209 = false;
                                }

                                v210 = v209;
                            }
                            else
                            {
                                v210 = false;
                            }

                            const bool v211 = (v210 == true);
                            bool v282;
                            double v283;
                            if (v211)
                            {
                                const bool v212 = (v202 == true);
                                size_t v213;
                                if (v212)
                                {
                                    v213 = 3;
                                }
                                else
                                {
                                    v213 = 1;
                                }

                                const bool v214 = (v202 == true);
                                double v215;
                                if (v214)
                                {
                                    v215 = 0.0;
                                }
                                else
                                {
                                    v215 = 1.0;
                                }

                                state.m_stage = v213;
                                state.m_position = v215;
                                v282 = false;
                                v283 = loop_v186;
                            }
                            else
                            {
                                const bool v216 = (v194 == 1);
                                bool v217;
                                if (v216)
                                {
                                    v217 = true;
                                }
                                else
                                {
                                    v217 = false;
                                }

                                const bool v218 = (v217 == true);
                                double v228;
                                if (v218)
                                {
                                    const bool v219 = (input.m_trigger == true);
                                    [[maybe_unused]] double v220;
                                    if (v219)
                                    {
                                        v220 = 0.0;
                                    }
                                    else
                                    {
                                        v220 = input.m_deltaPhase;
                                    }

                                    v228 = input.m_attackIncrement;
                                }
                                else
                                {
                                    const bool v221 = (v194 == 2);
                                    bool v222;
                                    if (v221)
                                    {
                                        v222 = true;
                                    }
                                    else
                                    {
                                        v222 = false;
                                    }

                                    const bool v223 = (v222 == true);
                                    double v227;
                                    if (v223)
                                    {
                                        const double v224 = (1.0 / v205);
                                        v227 = v224;
                                    }
                                    else
                                    {
                                        const bool v225 = (input.m_trigger == true);
                                        [[maybe_unused]] double v226;
                                        if (v225)
                                        {
                                            v226 = 0.0;
                                        }
                                        else
                                        {
                                            v226 = input.m_deltaPhase;
                                        }

                                        v227 = input.m_decayIncrement;
                                    }

                                    v228 = v227;
                                }

                                const bool v229 = (v228 <= 0.0);
                                bool v280;
                                double v281;
                                if (v229)
                                {
                                    v280 = true;
                                    v281 = 0.0;
                                }
                                else
                                {
                                    const double v230 = (loop_v186 * v228);
                                    const double v231 = (v195 + v230);
                                    const bool v232 = !v202;
                                    bool v235;
                                    if (v232)
                                    {
                                        const bool v233 = (v194 == 1);
                                        bool v234;
                                        if (v233)
                                        {
                                            v234 = true;
                                        }
                                        else
                                        {
                                            v234 = false;
                                        }

                                        v235 = v234;
                                    }
                                    else
                                    {
                                        v235 = false;
                                    }

                                    const bool v236 = (v235 == true);
                                    bool v278;
                                    double v279;
                                    if (v236)
                                    {
                                        const bool v237 = (v231 < v196);
                                        bool v238;
                                        if (v237)
                                        {
                                            v238 = true;
                                        }
                                        else
                                        {
                                            v238 = false;
                                        }

                                        const bool v239 = (v238 == true);
                                        if (v239)
                                        {
                                            state.m_position = v196;
                                        }
                                        else
                                        {
                                            state.m_position = v231;
                                        }

                                        v278 = true;
                                        v279 = 0.0;
                                    }
                                    else
                                    {
                                        const bool v240 = (v202 == true);
                                        bool v245;
                                        if (v240)
                                        {
                                            const bool v241 = (v231 < 1.0);
                                            bool v242;
                                            if (v241)
                                            {
                                                v242 = true;
                                            }
                                            else
                                            {
                                                v242 = false;
                                            }

                                            v245 = v242;
                                        }
                                        else
                                        {
                                            const bool v243 = (0.0 < v231);
                                            bool v244;
                                            if (v243)
                                            {
                                                v244 = true;
                                            }
                                            else
                                            {
                                                v244 = false;
                                            }

                                            v245 = v244;
                                        }

                                        const bool v246 = (v245 == true);
                                        bool v276;
                                        double v277;
                                        if (v246)
                                        {
                                            state.m_position = v231;
                                            v276 = true;
                                            v277 = 0.0;
                                        }
                                        else
                                        {
                                            const bool v247 = (v202 == true);
                                            double v248;
                                            if (v247)
                                            {
                                                v248 = 1.0;
                                            }
                                            else
                                            {
                                                v248 = 0.0;
                                            }

                                            const double v249 = (v248 - v195);
                                            const double v250 = (v249 / v228);
                                            const double v251 = (loop_v186 - v250);
                                            const bool v252 = (v202 == true);
                                            double v257;
                                            if (v252)
                                            {
                                                const bool v253 = (v251 < 0.0);
                                                double v254;
                                                if (v253)
                                                {
                                                    v254 = 0.0;
                                                }
                                                else
                                                {
                                                    v254 = v251;
                                                }

                                                v257 = v254;
                                            }
                                            else
                                            {
                                                const bool v255 = (0.0 < v251);
                                                double v256;
                                                if (v255)
                                                {
                                                    v256 = 0.0;
                                                }
                                                else
                                                {
                                                    v256 = v251;
                                                }

                                                v257 = v256;
                                            }

                                            bool v260;
                                            if (v202)
                                            {
                                                const bool v258 = (v194 == 3);
                                                bool v259;
                                                if (v258)
                                                {
                                                    v259 = true;
                                                }
                                                else
                                                {
                                                    v259 = false;
                                                }

                                                v260 = v259;
                                            }
                                            else
                                            {
                                                v260 = false;
                                            }

                                            const bool v261 = (v260 == true);
                                            bool v274;
                                            double v275;
                                            if (v261)
                                            {
                                                const size_t v262 = 0;
                                                const double v263 = 0.0;
                                                const double v264 = 0.0;
                                                const bool v265 = true;
                                                state.m_stage = v262;
                                                state.m_position = v263;
                                                state.m_rawOutput = v264;
                                                state.m_idlePhase = v257;
                                                state.m_armed = v265;
                                                v274 = true;
                                                v275 = 0.0;
                                            }
                                            else
                                            {
                                                const bool v266 = (v194 == 2);
                                                bool v267;
                                                if (v266)
                                                {
                                                    v267 = true;
                                                }
                                                else
                                                {
                                                    v267 = false;
                                                }

                                                const bool v268 = (v267 == true);
                                                size_t v271;
                                                if (v268)
                                                {
                                                    const bool v269 = (v202 == true);
                                                    size_t v270;
                                                    if (v269)
                                                    {
                                                        v270 = 3;
                                                    }
                                                    else
                                                    {
                                                        v270 = 1;
                                                    }

                                                    v271 = v270;
                                                }
                                                else
                                                {
                                                    v271 = 2;
                                                }

                                                const bool v272 = (v202 == true);
                                                double v273;
                                                if (v272)
                                                {
                                                    v273 = 0.0;
                                                }
                                                else
                                                {
                                                    v273 = 1.0;
                                                }

                                                state.m_stage = v271;
                                                state.m_position = v273;
                                                v274 = false;
                                                v275 = v257;
                                            }

                                            v276 = v274;
                                            v277 = v275;
                                        }

                                        v278 = v276;
                                        v279 = v277;
                                    }

                                    v280 = v278;
                                    v281 = v279;
                                }

                                v282 = v280;
                                v283 = v281;
                            }

                            v284 = v282;
                            v285 = v283;
                        }

                        loop_v186 = v285;
                        if (v284)
                        {
                            break;
                        }
                    }

                    const bool v286 = (state.m_stage == 1);
                    bool v287;
                    if (v286)
                    {
                        v287 = true;
                    }
                    else
                    {
                        v287 = false;
                    }

                    const bool v288 = (v287 == true);
                    double v298;
                    if (v288)
                    {
                        v298 = state.m_position;
                    }
                    else
                    {
                        const bool v289 = (state.m_stage == 2);
                        bool v290;
                        if (v289)
                        {
                            v290 = true;
                        }
                        else
                        {
                            v290 = false;
                        }

                        const bool v291 = (v290 == true);
                        double v297;
                        if (v291)
                        {
                            v297 = 1.0;
                        }
                        else
                        {
                            const bool v292 = (state.m_stage == 3);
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
                            double v296;
                            if (v294)
                            {
                                const double v295 = (1.0 - state.m_position);
                                v296 = v295;
                            }
                            else
                            {
                                v296 = 0.0;
                            }

                            v297 = v296;
                        }

                        v298 = v297;
                    }

                    const float v299 = static_cast<float>(v298);
                    const double v300 = static_cast<double>(v299);
                    state.m_rawOutput = v300;
                }

            }

            const size_t v301 = state.m_stage;
            const bool v308 = (v301 == 0);
            bool v309;
            if (v308)
            {
                v309 = true;
            }
            else
            {
                v309 = false;
            }

            const bool v310 = (v301 == 4);
            bool v311;
            if (v310)
            {
                v311 = true;
            }
            else
            {
                v311 = false;
            }

            v312 = v309;
            v313 = v311;
        }

        Output output;
        output.m_idle = v312;
        output.m_releasing = v313;
        return output;
    }

};
