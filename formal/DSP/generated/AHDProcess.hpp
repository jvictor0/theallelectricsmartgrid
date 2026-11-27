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
        bool m_reverseTrigger;
        double m_phaseSinceForwardStart;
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
            const bool v6 = false;
            state.m_stage = v3;
            state.m_position = v2;
            state.m_startOutput = v2;
            state.m_holdFactor = v4;
            state.m_armed = v5;
            state.m_retireBeforeStart = v6;
        }
        else
        {
            const bool v7 = (input.m_reverseTrigger == true);
            if (v7)
            {
                const double v8 = (input.m_holdLoops * input.m_holdFactor);
                const bool v9 = (0.0 < v8);
                double v10;
                if (v9)
                {
                    v10 = v8;
                }
                else
                {
                    v10 = 0.0;
                }

                const double v11 = (1.0 / input.m_attackIncrement);
                const double v12 = (v11 + v10);
                const double v13 = (1.0 / input.m_decayIncrement);
                const double v14 = (v12 + v13);
                const double v15 = (input.m_phaseSinceForwardStart - v14);
                const size_t v16 = 0;
                const double v17 = 0.0;
                const double v18 = 0.0;
                const double v19 = input.m_holdFactor;
                const bool v20 = true;
                const bool v21 = true;
                state.m_stage = v16;
                state.m_startOutput = v17;
                state.m_rawOutput = v18;
                state.m_holdFactor = v19;
                state.m_idlePhase = v15;
                state.m_armed = v20;
                state.m_retireBeforeStart = v21;
            }
            else
            {
                const bool v22 = (input.m_releaseRequested == true);
                if (v22)
                {
                    const bool v23 = (state.m_stage == 0);
                    bool v24;
                    if (v23)
                    {
                        v24 = true;
                    }
                    else
                    {
                        v24 = false;
                    }

                    const bool v25 = (v24 == true);
                    size_t v26;
                    if (v25)
                    {
                        v26 = 0;
                    }
                    else
                    {
                        v26 = 4;
                    }

                    const bool v27 = false;
                    state.m_stage = v26;
                    state.m_armed = v27;
                }
                else
                {
                }

            }

        }

        const size_t v28 = state.m_stage;
        const bool v36 = (v28 == 4);
        bool v37;
        if (v36)
        {
            v37 = true;
        }
        else
        {
            v37 = false;
        }

        const bool v38 = (v37 == true);
        bool v351;
        bool v352;
        if (v38)
        {
            const double v42 = state.m_rawOutput;
            const double v47 = (input.m_releaseDelta * input.m_releaseFactor);
            const double v48 = (input.m_decayIncrement * v47);
            const double v49 = (v42 - v48);
            const bool v50 = (v49 <= 0.0);
            if (v50)
            {
                const size_t v51 = 0;
                const double v52 = 0.0;
                state.m_stage = v51;
                state.m_rawOutput = v52;
            }
            else
            {
                state.m_rawOutput = v49;
            }

            const size_t v53 = state.m_stage;
            const bool v61 = (v53 == 0);
            bool v62;
            if (v61)
            {
                v62 = true;
            }
            else
            {
                v62 = false;
            }

            const bool v63 = (v53 == 4);
            bool v64;
            if (v63)
            {
                v64 = true;
            }
            else
            {
                v64 = false;
            }

            v351 = v62;
            v352 = v64;
        }
        else
        {
            const size_t v65 = state.m_stage;
            const double v69 = state.m_holdFactor;
            const double v70 = state.m_idlePhase;
            const bool v71 = state.m_armed;
            const bool v73 = (v65 == 0);
            bool v74;
            if (v73)
            {
                v74 = true;
            }
            else
            {
                v74 = false;
            }

            bool v76;
            if (v74)
            {
                const bool v75 = !v71;
                v76 = v75;
            }
            else
            {
                v76 = false;
            }

            const bool v77 = (v76 == true);
            if (v77)
            {
            }
            else
            {
                const bool v78 = (v65 == 0);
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
                if (v80)
                {
                    bool v81;
                    if (input.m_trigger)
                    {
                        v81 = true;
                    }
                    else
                    {
                        v81 = input.m_reverseTrigger;
                    }

                    const bool v82 = (v81 == true);
                    double v83;
                    if (v82)
                    {
                        v83 = 0.0;
                    }
                    else
                    {
                        v83 = input.m_deltaPhase;
                    }

                    const double v84 = (v70 + v83);
                    const bool v85 = (v84 < 0.0);
                    if (v85)
                    {
                        const size_t v86 = 3;
                        const double v87 = 1.0;
                        const double v88 = 0.0;
                        const bool v89 = false;
                        state.m_stage = v86;
                        state.m_position = v87;
                        state.m_rawOutput = v88;
                        state.m_armed = v89;
                        [[maybe_unused]] double loop_v90;
                        loop_v90 = v84;
                        for (std::size_t v91 = 0; v91 < 3; ++v91)
                        {
                            const bool v92 = (loop_v90 <= 0.0);
                            bool v93;
                            if (v92)
                            {
                                v93 = true;
                            }
                            else
                            {
                                v93 = false;
                            }

                            bool v96;
                            if (v93)
                            {
                                const bool v94 = (0.0 <= loop_v90);
                                bool v95;
                                if (v94)
                                {
                                    v95 = true;
                                }
                                else
                                {
                                    v95 = false;
                                }

                                v96 = v95;
                            }
                            else
                            {
                                v96 = false;
                            }

                            const bool v97 = (v96 == true);
                            bool v196;
                            double v197;
                            if (v97)
                            {
                                v196 = true;
                                v197 = 0.0;
                            }
                            else
                            {
                                const size_t v98 = state.m_stage;
                                const double v99 = state.m_position;
                                const double v100 = state.m_startOutput;
                                const bool v105 = state.m_retireBeforeStart;
                                const bool v106 = (0.0 < loop_v90);
                                bool v107;
                                if (v106)
                                {
                                    v107 = true;
                                }
                                else
                                {
                                    v107 = false;
                                }

                                bool v108;
                                if (input.m_trigger)
                                {
                                    v108 = true;
                                }
                                else
                                {
                                    v108 = input.m_reverseTrigger;
                                }

                                const bool v109 = (v108 == true);
                                double v110;
                                if (v109)
                                {
                                    v110 = 0.0;
                                }
                                else
                                {
                                    v110 = input.m_deltaPhase;
                                }

                                const double v111 = (input.m_holdLoops * v69);
                                const bool v112 = (v98 == 2);
                                bool v113;
                                if (v112)
                                {
                                    v113 = true;
                                }
                                else
                                {
                                    v113 = false;
                                }

                                bool v116;
                                if (v113)
                                {
                                    const bool v114 = (v111 <= 0.0);
                                    bool v115;
                                    if (v114)
                                    {
                                        v115 = true;
                                    }
                                    else
                                    {
                                        v115 = false;
                                    }

                                    v116 = v115;
                                }
                                else
                                {
                                    v116 = false;
                                }

                                const bool v117 = (v116 == true);
                                bool v194;
                                double v195;
                                if (v117)
                                {
                                    const bool v118 = (v107 == true);
                                    size_t v119;
                                    if (v118)
                                    {
                                        v119 = 3;
                                    }
                                    else
                                    {
                                        v119 = 1;
                                    }

                                    const bool v120 = (v107 == true);
                                    double v121;
                                    if (v120)
                                    {
                                        v121 = 0.0;
                                    }
                                    else
                                    {
                                        v121 = 1.0;
                                    }

                                    state.m_stage = v119;
                                    state.m_position = v121;
                                    v194 = false;
                                    v195 = loop_v90;
                                }
                                else
                                {
                                    const bool v122 = (v98 == 1);
                                    bool v123;
                                    if (v122)
                                    {
                                        v123 = true;
                                    }
                                    else
                                    {
                                        v123 = false;
                                    }

                                    const bool v124 = (v123 == true);
                                    double v136;
                                    if (v124)
                                    {
                                        bool v125;
                                        if (input.m_trigger)
                                        {
                                            v125 = true;
                                        }
                                        else
                                        {
                                            v125 = input.m_reverseTrigger;
                                        }

                                        const bool v126 = (v125 == true);
                                        double v127;
                                        if (v126)
                                        {
                                            v127 = 0.0;
                                        }
                                        else
                                        {
                                            v127 = input.m_deltaPhase;
                                        }

                                        v136 = input.m_attackIncrement;
                                    }
                                    else
                                    {
                                        const bool v128 = (v98 == 2);
                                        bool v129;
                                        if (v128)
                                        {
                                            v129 = true;
                                        }
                                        else
                                        {
                                            v129 = false;
                                        }

                                        const bool v130 = (v129 == true);
                                        double v135;
                                        if (v130)
                                        {
                                            const double v131 = (1.0 / v111);
                                            v135 = v131;
                                        }
                                        else
                                        {
                                            bool v132;
                                            if (input.m_trigger)
                                            {
                                                v132 = true;
                                            }
                                            else
                                            {
                                                v132 = input.m_reverseTrigger;
                                            }

                                            const bool v133 = (v132 == true);
                                            double v134;
                                            if (v133)
                                            {
                                                v134 = 0.0;
                                            }
                                            else
                                            {
                                                v134 = input.m_deltaPhase;
                                            }

                                            v135 = input.m_decayIncrement;
                                        }

                                        v136 = v135;
                                    }

                                    const bool v137 = (v136 <= 0.0);
                                    bool v192;
                                    double v193;
                                    if (v137)
                                    {
                                        v192 = true;
                                        v193 = 0.0;
                                    }
                                    else
                                    {
                                        const double v138 = (loop_v90 * v136);
                                        const double v139 = (v99 + v138);
                                        const bool v140 = !v107;
                                        bool v143;
                                        if (v140)
                                        {
                                            const bool v141 = (v98 == 1);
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
                                        bool v190;
                                        double v191;
                                        if (v144)
                                        {
                                            const bool v145 = (v139 < v100);
                                            bool v146;
                                            if (v145)
                                            {
                                                v146 = true;
                                            }
                                            else
                                            {
                                                v146 = false;
                                            }

                                            const bool v147 = (v146 == true);
                                            if (v147)
                                            {
                                                const bool v148 = (v105 == true);
                                                if (v148)
                                                {
                                                    const size_t v149 = 0;
                                                    const double v150 = 0.0;
                                                    const bool v151 = false;
                                                    state.m_stage = v149;
                                                    state.m_position = v150;
                                                    state.m_armed = v151;
                                                }
                                                else
                                                {
                                                    state.m_position = v100;
                                                }

                                            }
                                            else
                                            {
                                                state.m_position = v139;
                                            }

                                            v190 = true;
                                            v191 = 0.0;
                                        }
                                        else
                                        {
                                            const bool v152 = (v107 == true);
                                            bool v157;
                                            if (v152)
                                            {
                                                const bool v153 = (v139 < 1.0);
                                                bool v154;
                                                if (v153)
                                                {
                                                    v154 = true;
                                                }
                                                else
                                                {
                                                    v154 = false;
                                                }

                                                v157 = v154;
                                            }
                                            else
                                            {
                                                const bool v155 = (0.0 < v139);
                                                bool v156;
                                                if (v155)
                                                {
                                                    v156 = true;
                                                }
                                                else
                                                {
                                                    v156 = false;
                                                }

                                                v157 = v156;
                                            }

                                            const bool v158 = (v157 == true);
                                            bool v188;
                                            double v189;
                                            if (v158)
                                            {
                                                state.m_position = v139;
                                                v188 = true;
                                                v189 = 0.0;
                                            }
                                            else
                                            {
                                                const bool v159 = (v107 == true);
                                                double v160;
                                                if (v159)
                                                {
                                                    v160 = 1.0;
                                                }
                                                else
                                                {
                                                    v160 = 0.0;
                                                }

                                                const double v161 = (v160 - v99);
                                                const double v162 = (v161 / v136);
                                                const double v163 = (loop_v90 - v162);
                                                const bool v164 = (v107 == true);
                                                double v169;
                                                if (v164)
                                                {
                                                    const bool v165 = (v163 < 0.0);
                                                    double v166;
                                                    if (v165)
                                                    {
                                                        v166 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        v166 = v163;
                                                    }

                                                    v169 = v166;
                                                }
                                                else
                                                {
                                                    const bool v167 = (0.0 < v163);
                                                    double v168;
                                                    if (v167)
                                                    {
                                                        v168 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        v168 = v163;
                                                    }

                                                    v169 = v168;
                                                }

                                                bool v172;
                                                if (v107)
                                                {
                                                    const bool v170 = (v98 == 3);
                                                    bool v171;
                                                    if (v170)
                                                    {
                                                        v171 = true;
                                                    }
                                                    else
                                                    {
                                                        v171 = false;
                                                    }

                                                    v172 = v171;
                                                }
                                                else
                                                {
                                                    v172 = false;
                                                }

                                                const bool v173 = (v172 == true);
                                                bool v186;
                                                double v187;
                                                if (v173)
                                                {
                                                    const size_t v174 = 0;
                                                    const double v175 = 0.0;
                                                    const double v176 = 0.0;
                                                    const bool v177 = true;
                                                    state.m_stage = v174;
                                                    state.m_position = v175;
                                                    state.m_rawOutput = v176;
                                                    state.m_idlePhase = v169;
                                                    state.m_armed = v177;
                                                    v186 = true;
                                                    v187 = 0.0;
                                                }
                                                else
                                                {
                                                    const bool v178 = (v98 == 2);
                                                    bool v179;
                                                    if (v178)
                                                    {
                                                        v179 = true;
                                                    }
                                                    else
                                                    {
                                                        v179 = false;
                                                    }

                                                    const bool v180 = (v179 == true);
                                                    size_t v183;
                                                    if (v180)
                                                    {
                                                        const bool v181 = (v107 == true);
                                                        size_t v182;
                                                        if (v181)
                                                        {
                                                            v182 = 3;
                                                        }
                                                        else
                                                        {
                                                            v182 = 1;
                                                        }

                                                        v183 = v182;
                                                    }
                                                    else
                                                    {
                                                        v183 = 2;
                                                    }

                                                    const bool v184 = (v107 == true);
                                                    double v185;
                                                    if (v184)
                                                    {
                                                        v185 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        v185 = 1.0;
                                                    }

                                                    state.m_stage = v183;
                                                    state.m_position = v185;
                                                    v186 = false;
                                                    v187 = v169;
                                                }

                                                v188 = v186;
                                                v189 = v187;
                                            }

                                            v190 = v188;
                                            v191 = v189;
                                        }

                                        v192 = v190;
                                        v193 = v191;
                                    }

                                    v194 = v192;
                                    v195 = v193;
                                }

                                v196 = v194;
                                v197 = v195;
                            }

                            loop_v90 = v197;
                            if (v196)
                            {
                                break;
                            }
                        }

                        const bool v198 = (state.m_stage == 1);
                        bool v199;
                        if (v198)
                        {
                            v199 = true;
                        }
                        else
                        {
                            v199 = false;
                        }

                        const bool v200 = (v199 == true);
                        double v210;
                        if (v200)
                        {
                            v210 = state.m_position;
                        }
                        else
                        {
                            const bool v201 = (state.m_stage == 2);
                            bool v202;
                            if (v201)
                            {
                                v202 = true;
                            }
                            else
                            {
                                v202 = false;
                            }

                            const bool v203 = (v202 == true);
                            double v209;
                            if (v203)
                            {
                                v209 = 1.0;
                            }
                            else
                            {
                                const bool v204 = (state.m_stage == 3);
                                bool v205;
                                if (v204)
                                {
                                    v205 = true;
                                }
                                else
                                {
                                    v205 = false;
                                }

                                const bool v206 = (v205 == true);
                                double v208;
                                if (v206)
                                {
                                    const double v207 = (1.0 - state.m_position);
                                    v208 = v207;
                                }
                                else
                                {
                                    v208 = 0.0;
                                }

                                v209 = v208;
                            }

                            v210 = v209;
                        }

                        const float v211 = static_cast<float>(v210);
                        const double v212 = static_cast<double>(v211);
                        state.m_rawOutput = v212;
                    }
                    else
                    {
                        state.m_idlePhase = v84;
                    }

                }
                else
                {
                    bool v213;
                    if (input.m_trigger)
                    {
                        v213 = true;
                    }
                    else
                    {
                        v213 = input.m_reverseTrigger;
                    }

                    const bool v214 = (v213 == true);
                    double v215;
                    if (v214)
                    {
                        v215 = 0.0;
                    }
                    else
                    {
                        v215 = input.m_deltaPhase;
                    }

                    [[maybe_unused]] double loop_v216;
                    loop_v216 = v215;
                    for (std::size_t v217 = 0; v217 < 3; ++v217)
                    {
                        const bool v218 = (loop_v216 <= 0.0);
                        bool v219;
                        if (v218)
                        {
                            v219 = true;
                        }
                        else
                        {
                            v219 = false;
                        }

                        bool v222;
                        if (v219)
                        {
                            const bool v220 = (0.0 <= loop_v216);
                            bool v221;
                            if (v220)
                            {
                                v221 = true;
                            }
                            else
                            {
                                v221 = false;
                            }

                            v222 = v221;
                        }
                        else
                        {
                            v222 = false;
                        }

                        const bool v223 = (v222 == true);
                        bool v322;
                        double v323;
                        if (v223)
                        {
                            v322 = true;
                            v323 = 0.0;
                        }
                        else
                        {
                            const size_t v224 = state.m_stage;
                            const double v225 = state.m_position;
                            const double v226 = state.m_startOutput;
                            const bool v231 = state.m_retireBeforeStart;
                            const bool v232 = (0.0 < loop_v216);
                            bool v233;
                            if (v232)
                            {
                                v233 = true;
                            }
                            else
                            {
                                v233 = false;
                            }

                            bool v234;
                            if (input.m_trigger)
                            {
                                v234 = true;
                            }
                            else
                            {
                                v234 = input.m_reverseTrigger;
                            }

                            const bool v235 = (v234 == true);
                            double v236;
                            if (v235)
                            {
                                v236 = 0.0;
                            }
                            else
                            {
                                v236 = input.m_deltaPhase;
                            }

                            const double v237 = (input.m_holdLoops * v69);
                            const bool v238 = (v224 == 2);
                            bool v239;
                            if (v238)
                            {
                                v239 = true;
                            }
                            else
                            {
                                v239 = false;
                            }

                            bool v242;
                            if (v239)
                            {
                                const bool v240 = (v237 <= 0.0);
                                bool v241;
                                if (v240)
                                {
                                    v241 = true;
                                }
                                else
                                {
                                    v241 = false;
                                }

                                v242 = v241;
                            }
                            else
                            {
                                v242 = false;
                            }

                            const bool v243 = (v242 == true);
                            bool v320;
                            double v321;
                            if (v243)
                            {
                                const bool v244 = (v233 == true);
                                size_t v245;
                                if (v244)
                                {
                                    v245 = 3;
                                }
                                else
                                {
                                    v245 = 1;
                                }

                                const bool v246 = (v233 == true);
                                double v247;
                                if (v246)
                                {
                                    v247 = 0.0;
                                }
                                else
                                {
                                    v247 = 1.0;
                                }

                                state.m_stage = v245;
                                state.m_position = v247;
                                v320 = false;
                                v321 = loop_v216;
                            }
                            else
                            {
                                const bool v248 = (v224 == 1);
                                bool v249;
                                if (v248)
                                {
                                    v249 = true;
                                }
                                else
                                {
                                    v249 = false;
                                }

                                const bool v250 = (v249 == true);
                                double v262;
                                if (v250)
                                {
                                    bool v251;
                                    if (input.m_trigger)
                                    {
                                        v251 = true;
                                    }
                                    else
                                    {
                                        v251 = input.m_reverseTrigger;
                                    }

                                    const bool v252 = (v251 == true);
                                    double v253;
                                    if (v252)
                                    {
                                        v253 = 0.0;
                                    }
                                    else
                                    {
                                        v253 = input.m_deltaPhase;
                                    }

                                    v262 = input.m_attackIncrement;
                                }
                                else
                                {
                                    const bool v254 = (v224 == 2);
                                    bool v255;
                                    if (v254)
                                    {
                                        v255 = true;
                                    }
                                    else
                                    {
                                        v255 = false;
                                    }

                                    const bool v256 = (v255 == true);
                                    double v261;
                                    if (v256)
                                    {
                                        const double v257 = (1.0 / v237);
                                        v261 = v257;
                                    }
                                    else
                                    {
                                        bool v258;
                                        if (input.m_trigger)
                                        {
                                            v258 = true;
                                        }
                                        else
                                        {
                                            v258 = input.m_reverseTrigger;
                                        }

                                        const bool v259 = (v258 == true);
                                        double v260;
                                        if (v259)
                                        {
                                            v260 = 0.0;
                                        }
                                        else
                                        {
                                            v260 = input.m_deltaPhase;
                                        }

                                        v261 = input.m_decayIncrement;
                                    }

                                    v262 = v261;
                                }

                                const bool v263 = (v262 <= 0.0);
                                bool v318;
                                double v319;
                                if (v263)
                                {
                                    v318 = true;
                                    v319 = 0.0;
                                }
                                else
                                {
                                    const double v264 = (loop_v216 * v262);
                                    const double v265 = (v225 + v264);
                                    const bool v266 = !v233;
                                    bool v269;
                                    if (v266)
                                    {
                                        const bool v267 = (v224 == 1);
                                        bool v268;
                                        if (v267)
                                        {
                                            v268 = true;
                                        }
                                        else
                                        {
                                            v268 = false;
                                        }

                                        v269 = v268;
                                    }
                                    else
                                    {
                                        v269 = false;
                                    }

                                    const bool v270 = (v269 == true);
                                    bool v316;
                                    double v317;
                                    if (v270)
                                    {
                                        const bool v271 = (v265 < v226);
                                        bool v272;
                                        if (v271)
                                        {
                                            v272 = true;
                                        }
                                        else
                                        {
                                            v272 = false;
                                        }

                                        const bool v273 = (v272 == true);
                                        if (v273)
                                        {
                                            const bool v274 = (v231 == true);
                                            if (v274)
                                            {
                                                const size_t v275 = 0;
                                                const double v276 = 0.0;
                                                const bool v277 = false;
                                                state.m_stage = v275;
                                                state.m_position = v276;
                                                state.m_armed = v277;
                                            }
                                            else
                                            {
                                                state.m_position = v226;
                                            }

                                        }
                                        else
                                        {
                                            state.m_position = v265;
                                        }

                                        v316 = true;
                                        v317 = 0.0;
                                    }
                                    else
                                    {
                                        const bool v278 = (v233 == true);
                                        bool v283;
                                        if (v278)
                                        {
                                            const bool v279 = (v265 < 1.0);
                                            bool v280;
                                            if (v279)
                                            {
                                                v280 = true;
                                            }
                                            else
                                            {
                                                v280 = false;
                                            }

                                            v283 = v280;
                                        }
                                        else
                                        {
                                            const bool v281 = (0.0 < v265);
                                            bool v282;
                                            if (v281)
                                            {
                                                v282 = true;
                                            }
                                            else
                                            {
                                                v282 = false;
                                            }

                                            v283 = v282;
                                        }

                                        const bool v284 = (v283 == true);
                                        bool v314;
                                        double v315;
                                        if (v284)
                                        {
                                            state.m_position = v265;
                                            v314 = true;
                                            v315 = 0.0;
                                        }
                                        else
                                        {
                                            const bool v285 = (v233 == true);
                                            double v286;
                                            if (v285)
                                            {
                                                v286 = 1.0;
                                            }
                                            else
                                            {
                                                v286 = 0.0;
                                            }

                                            const double v287 = (v286 - v225);
                                            const double v288 = (v287 / v262);
                                            const double v289 = (loop_v216 - v288);
                                            const bool v290 = (v233 == true);
                                            double v295;
                                            if (v290)
                                            {
                                                const bool v291 = (v289 < 0.0);
                                                double v292;
                                                if (v291)
                                                {
                                                    v292 = 0.0;
                                                }
                                                else
                                                {
                                                    v292 = v289;
                                                }

                                                v295 = v292;
                                            }
                                            else
                                            {
                                                const bool v293 = (0.0 < v289);
                                                double v294;
                                                if (v293)
                                                {
                                                    v294 = 0.0;
                                                }
                                                else
                                                {
                                                    v294 = v289;
                                                }

                                                v295 = v294;
                                            }

                                            bool v298;
                                            if (v233)
                                            {
                                                const bool v296 = (v224 == 3);
                                                bool v297;
                                                if (v296)
                                                {
                                                    v297 = true;
                                                }
                                                else
                                                {
                                                    v297 = false;
                                                }

                                                v298 = v297;
                                            }
                                            else
                                            {
                                                v298 = false;
                                            }

                                            const bool v299 = (v298 == true);
                                            bool v312;
                                            double v313;
                                            if (v299)
                                            {
                                                const size_t v300 = 0;
                                                const double v301 = 0.0;
                                                const double v302 = 0.0;
                                                const bool v303 = true;
                                                state.m_stage = v300;
                                                state.m_position = v301;
                                                state.m_rawOutput = v302;
                                                state.m_idlePhase = v295;
                                                state.m_armed = v303;
                                                v312 = true;
                                                v313 = 0.0;
                                            }
                                            else
                                            {
                                                const bool v304 = (v224 == 2);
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
                                                size_t v309;
                                                if (v306)
                                                {
                                                    const bool v307 = (v233 == true);
                                                    size_t v308;
                                                    if (v307)
                                                    {
                                                        v308 = 3;
                                                    }
                                                    else
                                                    {
                                                        v308 = 1;
                                                    }

                                                    v309 = v308;
                                                }
                                                else
                                                {
                                                    v309 = 2;
                                                }

                                                const bool v310 = (v233 == true);
                                                double v311;
                                                if (v310)
                                                {
                                                    v311 = 0.0;
                                                }
                                                else
                                                {
                                                    v311 = 1.0;
                                                }

                                                state.m_stage = v309;
                                                state.m_position = v311;
                                                v312 = false;
                                                v313 = v295;
                                            }

                                            v314 = v312;
                                            v315 = v313;
                                        }

                                        v316 = v314;
                                        v317 = v315;
                                    }

                                    v318 = v316;
                                    v319 = v317;
                                }

                                v320 = v318;
                                v321 = v319;
                            }

                            v322 = v320;
                            v323 = v321;
                        }

                        loop_v216 = v323;
                        if (v322)
                        {
                            break;
                        }
                    }

                    const bool v324 = (state.m_stage == 1);
                    bool v325;
                    if (v324)
                    {
                        v325 = true;
                    }
                    else
                    {
                        v325 = false;
                    }

                    const bool v326 = (v325 == true);
                    double v336;
                    if (v326)
                    {
                        v336 = state.m_position;
                    }
                    else
                    {
                        const bool v327 = (state.m_stage == 2);
                        bool v328;
                        if (v327)
                        {
                            v328 = true;
                        }
                        else
                        {
                            v328 = false;
                        }

                        const bool v329 = (v328 == true);
                        double v335;
                        if (v329)
                        {
                            v335 = 1.0;
                        }
                        else
                        {
                            const bool v330 = (state.m_stage == 3);
                            bool v331;
                            if (v330)
                            {
                                v331 = true;
                            }
                            else
                            {
                                v331 = false;
                            }

                            const bool v332 = (v331 == true);
                            double v334;
                            if (v332)
                            {
                                const double v333 = (1.0 - state.m_position);
                                v334 = v333;
                            }
                            else
                            {
                                v334 = 0.0;
                            }

                            v335 = v334;
                        }

                        v336 = v335;
                    }

                    const float v337 = static_cast<float>(v336);
                    const double v338 = static_cast<double>(v337);
                    state.m_rawOutput = v338;
                }

            }

            const size_t v339 = state.m_stage;
            const bool v347 = (v339 == 0);
            bool v348;
            if (v347)
            {
                v348 = true;
            }
            else
            {
                v348 = false;
            }

            const bool v349 = (v339 == 4);
            bool v350;
            if (v349)
            {
                v350 = true;
            }
            else
            {
                v350 = false;
            }

            v351 = v348;
            v352 = v350;
        }

        Output output;
        output.m_idle = v351;
        output.m_releasing = v352;
        return output;
    }

};
