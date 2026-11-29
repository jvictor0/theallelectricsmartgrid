#pragma once

// Generated from DSP.AHD.Playback.travelFloat. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct AHDHistoryTravel
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        struct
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
        } m_input;

        double m_phase;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const size_t v0 = state.m_core.m_stage;
        const double v1 = state.m_core.m_position;
        const double v4 = state.m_core.m_holdFactor;
        const double v5 = state.m_core.m_idlePhase;
        const bool v7 = state.m_recovery.m_present;
        const bool v8 = state.m_recovery.m_value.m_toIdle;
        const bool v9 = state.m_recovery.m_value.m_armed;
        const double v10 = state.m_recovery.m_value.m_anchor;
        const double v11 = state.m_recovery.m_value.m_startOutput;
        const bool v12 = (v0 == 4);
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
        }
        else
        {
            if (v7)
            {
                const bool v15 = (v8 == true);
                double v16;
                if (v15)
                {
                    v16 = input.m_input.m_attackIncrement;
                }
                else
                {
                    v16 = input.m_input.m_decayIncrement;
                }

                const bool v17 = (input.m_input.m_deltaPhase < 0.0);
                bool v18;
                if (v17)
                {
                    v18 = true;
                }
                else
                {
                    v18 = false;
                }

                bool v21;
                if (v18)
                {
                    const bool v19 = (0.0 < v16);
                    bool v20;
                    if (v19)
                    {
                        v20 = true;
                    }
                    else
                    {
                        v20 = false;
                    }

                    v21 = v20;
                }
                else
                {
                    v21 = false;
                }

                bool v26;
                if (v21)
                {
                    const double v22 = (input.m_input.m_deltaPhase * v16);
                    const double v23 = (v1 + v22);
                    const bool v24 = (v23 <= 0.0);
                    bool v25;
                    if (v24)
                    {
                        v25 = true;
                    }
                    else
                    {
                        v25 = false;
                    }

                    v26 = v25;
                }
                else
                {
                    v26 = false;
                }

                const bool v27 = (v26 == true);
                if (v27)
                {
                    const double v28 = (0.0 - v1);
                    const double v29 = (v28 / v16);
                    const double v30 = (input.m_input.m_deltaPhase - v29);
                    const bool v31 = (0.0 < v30);
                    double v32;
                    if (v31)
                    {
                        v32 = 0.0;
                    }
                    else
                    {
                        v32 = v30;
                    }

                    const double v33 = (input.m_phase - v32);
                    const bool v34 = (v8 == true);
                    size_t v52;
                    double v53;
                    double v54;
                    double v55;
                    bool v56;
                    if (v34)
                    {
                        const bool v35 = (v9 == true);
                        double v40;
                        if (v35)
                        {
                            const double v36 = (v33 - v10);
                            const bool v37 = (v36 < 0.0);
                            double v39;
                            if (v37)
                            {
                                v39 = 0.0;
                            }
                            else
                            {
                                const double v38 = (v33 - v10);
                                v39 = v38;
                            }

                            v40 = v39;
                        }
                        else
                        {
                            v40 = 0.0;
                        }

                        v52 = 0;
                        v53 = 0.0;
                        v54 = 0.0;
                        v55 = v40;
                        v56 = v9;
                    }
                    else
                    {
                        const double v41 = (input.m_input.m_holdLoops * v4);
                        const bool v42 = (0.0 < v41);
                        double v51;
                        if (v42)
                        {
                            const double v43 = (v33 - v10);
                            const double v44 = (v43 / v41);
                            const bool v45 = (v44 < 0.0);
                            double v48;
                            if (v45)
                            {
                                v48 = 0.0;
                            }
                            else
                            {
                                const double v46 = (v33 - v10);
                                const double v47 = (v46 / v41);
                                v48 = v47;
                            }

                            const bool v49 = (1.0 < v48);
                            double v50;
                            if (v49)
                            {
                                v50 = 1.0;
                            }
                            else
                            {
                                v50 = v48;
                            }

                            v51 = v50;
                        }
                        else
                        {
                            v51 = 0.0;
                        }

                        v52 = 2;
                        v53 = v51;
                        v54 = 1.0;
                        v55 = v5;
                        v56 = false;
                    }

                    const bool v57 = false;
                    const bool v58 = bool{};
                    const bool v59 = bool{};
                    const double v60 = double{};
                    const double v61 = double{};
                    state.m_core.m_stage = v52;
                    state.m_core.m_position = v53;
                    state.m_core.m_startOutput = v11;
                    state.m_core.m_rawOutput = v54;
                    state.m_core.m_idlePhase = v55;
                    state.m_core.m_armed = v56;
                    state.m_recovery.m_present = v57;
                    state.m_recovery.m_value.m_toIdle = v58;
                    state.m_recovery.m_value.m_armed = v59;
                    state.m_recovery.m_value.m_anchor = v60;
                    state.m_recovery.m_value.m_startOutput = v61;
                    const size_t v62 = state.m_core.m_stage;
                    const double v66 = state.m_core.m_holdFactor;
                    const double v67 = state.m_core.m_idlePhase;
                    const bool v68 = state.m_core.m_armed;
                    const bool v69 = (v62 == 0);
                    bool v70;
                    if (v69)
                    {
                        v70 = true;
                    }
                    else
                    {
                        v70 = false;
                    }

                    bool v72;
                    if (v70)
                    {
                        const bool v71 = !v68;
                        v72 = v71;
                    }
                    else
                    {
                        v72 = false;
                    }

                    const bool v73 = (v72 == true);
                    if (v73)
                    {
                    }
                    else
                    {
                        const bool v74 = (v62 == 0);
                        bool v75;
                        if (v74)
                        {
                            v75 = true;
                        }
                        else
                        {
                            v75 = false;
                        }

                        const bool v76 = (v75 == true);
                        if (v76)
                        {
                            const double v77 = (v67 + v32);
                            const bool v78 = (v77 < 0.0);
                            if (v78)
                            {
                                const size_t v79 = 3;
                                const double v80 = 1.0;
                                const double v81 = 0.0;
                                const bool v82 = false;
                                state.m_core.m_stage = v79;
                                state.m_core.m_position = v80;
                                state.m_core.m_rawOutput = v81;
                                state.m_core.m_armed = v82;
                                [[maybe_unused]] double loop_v83;
                                loop_v83 = v77;
                                for (std::size_t v84 = 0; v84 < 3; ++v84)
                                {
                                    const bool v85 = (loop_v83 <= 0.0);
                                    bool v86;
                                    if (v85)
                                    {
                                        v86 = true;
                                    }
                                    else
                                    {
                                        v86 = false;
                                    }

                                    bool v89;
                                    if (v86)
                                    {
                                        const bool v87 = (0.0 <= loop_v83);
                                        bool v88;
                                        if (v87)
                                        {
                                            v88 = true;
                                        }
                                        else
                                        {
                                            v88 = false;
                                        }

                                        v89 = v88;
                                    }
                                    else
                                    {
                                        v89 = false;
                                    }

                                    const bool v90 = (v89 == true);
                                    bool v175;
                                    double v176;
                                    if (v90)
                                    {
                                        v175 = true;
                                        v176 = 0.0;
                                    }
                                    else
                                    {
                                        const size_t v91 = state.m_core.m_stage;
                                        const double v92 = state.m_core.m_position;
                                        const double v93 = state.m_core.m_startOutput;
                                        const bool v98 = (0.0 < loop_v83);
                                        bool v99;
                                        if (v98)
                                        {
                                            v99 = true;
                                        }
                                        else
                                        {
                                            v99 = false;
                                        }

                                        const double v100 = (input.m_input.m_holdLoops * v66);
                                        const bool v101 = (v91 == 2);
                                        bool v102;
                                        if (v101)
                                        {
                                            v102 = true;
                                        }
                                        else
                                        {
                                            v102 = false;
                                        }

                                        bool v105;
                                        if (v102)
                                        {
                                            const bool v103 = (v100 <= 0.0);
                                            bool v104;
                                            if (v103)
                                            {
                                                v104 = true;
                                            }
                                            else
                                            {
                                                v104 = false;
                                            }

                                            v105 = v104;
                                        }
                                        else
                                        {
                                            v105 = false;
                                        }

                                        const bool v106 = (v105 == true);
                                        bool v173;
                                        double v174;
                                        if (v106)
                                        {
                                            const bool v107 = (v99 == true);
                                            size_t v108;
                                            if (v107)
                                            {
                                                v108 = 3;
                                            }
                                            else
                                            {
                                                v108 = 1;
                                            }

                                            const bool v109 = (v99 == true);
                                            double v110;
                                            if (v109)
                                            {
                                                v110 = 0.0;
                                            }
                                            else
                                            {
                                                v110 = 1.0;
                                            }

                                            state.m_core.m_stage = v108;
                                            state.m_core.m_position = v110;
                                            v173 = false;
                                            v174 = loop_v83;
                                        }
                                        else
                                        {
                                            const bool v111 = (v91 == 1);
                                            bool v112;
                                            if (v111)
                                            {
                                                v112 = true;
                                            }
                                            else
                                            {
                                                v112 = false;
                                            }

                                            const bool v113 = (v112 == true);
                                            double v119;
                                            if (v113)
                                            {
                                                v119 = input.m_input.m_attackIncrement;
                                            }
                                            else
                                            {
                                                const bool v114 = (v91 == 2);
                                                bool v115;
                                                if (v114)
                                                {
                                                    v115 = true;
                                                }
                                                else
                                                {
                                                    v115 = false;
                                                }

                                                const bool v116 = (v115 == true);
                                                double v118;
                                                if (v116)
                                                {
                                                    const double v117 = (1.0 / v100);
                                                    v118 = v117;
                                                }
                                                else
                                                {
                                                    v118 = input.m_input.m_decayIncrement;
                                                }

                                                v119 = v118;
                                            }

                                            const bool v120 = (v119 <= 0.0);
                                            bool v171;
                                            double v172;
                                            if (v120)
                                            {
                                                v171 = true;
                                                v172 = 0.0;
                                            }
                                            else
                                            {
                                                const double v121 = (loop_v83 * v119);
                                                const double v122 = (v92 + v121);
                                                const bool v123 = !v99;
                                                bool v126;
                                                if (v123)
                                                {
                                                    const bool v124 = (v91 == 1);
                                                    bool v125;
                                                    if (v124)
                                                    {
                                                        v125 = true;
                                                    }
                                                    else
                                                    {
                                                        v125 = false;
                                                    }

                                                    v126 = v125;
                                                }
                                                else
                                                {
                                                    v126 = false;
                                                }

                                                const bool v127 = (v126 == true);
                                                bool v169;
                                                double v170;
                                                if (v127)
                                                {
                                                    const bool v128 = (v122 < v93);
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
                                                    if (v130)
                                                    {
                                                        state.m_core.m_position = v93;
                                                    }
                                                    else
                                                    {
                                                        state.m_core.m_position = v122;
                                                    }

                                                    v169 = true;
                                                    v170 = 0.0;
                                                }
                                                else
                                                {
                                                    const bool v131 = (v99 == true);
                                                    bool v136;
                                                    if (v131)
                                                    {
                                                        const bool v132 = (v122 < 1.0);
                                                        bool v133;
                                                        if (v132)
                                                        {
                                                            v133 = true;
                                                        }
                                                        else
                                                        {
                                                            v133 = false;
                                                        }

                                                        v136 = v133;
                                                    }
                                                    else
                                                    {
                                                        const bool v134 = (0.0 < v122);
                                                        bool v135;
                                                        if (v134)
                                                        {
                                                            v135 = true;
                                                        }
                                                        else
                                                        {
                                                            v135 = false;
                                                        }

                                                        v136 = v135;
                                                    }

                                                    const bool v137 = (v136 == true);
                                                    bool v167;
                                                    double v168;
                                                    if (v137)
                                                    {
                                                        state.m_core.m_position = v122;
                                                        v167 = true;
                                                        v168 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        const bool v138 = (v99 == true);
                                                        double v139;
                                                        if (v138)
                                                        {
                                                            v139 = 1.0;
                                                        }
                                                        else
                                                        {
                                                            v139 = 0.0;
                                                        }

                                                        const double v140 = (v139 - v92);
                                                        const double v141 = (v140 / v119);
                                                        const double v142 = (loop_v83 - v141);
                                                        const bool v143 = (v99 == true);
                                                        double v148;
                                                        if (v143)
                                                        {
                                                            const bool v144 = (v142 < 0.0);
                                                            double v145;
                                                            if (v144)
                                                            {
                                                                v145 = 0.0;
                                                            }
                                                            else
                                                            {
                                                                v145 = v142;
                                                            }

                                                            v148 = v145;
                                                        }
                                                        else
                                                        {
                                                            const bool v146 = (0.0 < v142);
                                                            double v147;
                                                            if (v146)
                                                            {
                                                                v147 = 0.0;
                                                            }
                                                            else
                                                            {
                                                                v147 = v142;
                                                            }

                                                            v148 = v147;
                                                        }

                                                        bool v151;
                                                        if (v99)
                                                        {
                                                            const bool v149 = (v91 == 3);
                                                            bool v150;
                                                            if (v149)
                                                            {
                                                                v150 = true;
                                                            }
                                                            else
                                                            {
                                                                v150 = false;
                                                            }

                                                            v151 = v150;
                                                        }
                                                        else
                                                        {
                                                            v151 = false;
                                                        }

                                                        const bool v152 = (v151 == true);
                                                        bool v165;
                                                        double v166;
                                                        if (v152)
                                                        {
                                                            const size_t v153 = 0;
                                                            const double v154 = 0.0;
                                                            const double v155 = 0.0;
                                                            const bool v156 = true;
                                                            state.m_core.m_stage = v153;
                                                            state.m_core.m_position = v154;
                                                            state.m_core.m_rawOutput = v155;
                                                            state.m_core.m_idlePhase = v148;
                                                            state.m_core.m_armed = v156;
                                                            v165 = true;
                                                            v166 = 0.0;
                                                        }
                                                        else
                                                        {
                                                            const bool v157 = (v91 == 2);
                                                            bool v158;
                                                            if (v157)
                                                            {
                                                                v158 = true;
                                                            }
                                                            else
                                                            {
                                                                v158 = false;
                                                            }

                                                            const bool v159 = (v158 == true);
                                                            size_t v162;
                                                            if (v159)
                                                            {
                                                                const bool v160 = (v99 == true);
                                                                size_t v161;
                                                                if (v160)
                                                                {
                                                                    v161 = 3;
                                                                }
                                                                else
                                                                {
                                                                    v161 = 1;
                                                                }

                                                                v162 = v161;
                                                            }
                                                            else
                                                            {
                                                                v162 = 2;
                                                            }

                                                            const bool v163 = (v99 == true);
                                                            double v164;
                                                            if (v163)
                                                            {
                                                                v164 = 0.0;
                                                            }
                                                            else
                                                            {
                                                                v164 = 1.0;
                                                            }

                                                            state.m_core.m_stage = v162;
                                                            state.m_core.m_position = v164;
                                                            v165 = false;
                                                            v166 = v148;
                                                        }

                                                        v167 = v165;
                                                        v168 = v166;
                                                    }

                                                    v169 = v167;
                                                    v170 = v168;
                                                }

                                                v171 = v169;
                                                v172 = v170;
                                            }

                                            v173 = v171;
                                            v174 = v172;
                                        }

                                        v175 = v173;
                                        v176 = v174;
                                    }

                                    loop_v83 = v176;
                                    if (v175)
                                    {
                                        break;
                                    }
                                }

                                const bool v177 = (state.m_core.m_stage == 1);
                                bool v178;
                                if (v177)
                                {
                                    v178 = true;
                                }
                                else
                                {
                                    v178 = false;
                                }

                                const bool v179 = (v178 == true);
                                double v189;
                                if (v179)
                                {
                                    v189 = state.m_core.m_position;
                                }
                                else
                                {
                                    const bool v180 = (state.m_core.m_stage == 2);
                                    bool v181;
                                    if (v180)
                                    {
                                        v181 = true;
                                    }
                                    else
                                    {
                                        v181 = false;
                                    }

                                    const bool v182 = (v181 == true);
                                    double v188;
                                    if (v182)
                                    {
                                        v188 = 1.0;
                                    }
                                    else
                                    {
                                        const bool v183 = (state.m_core.m_stage == 3);
                                        bool v184;
                                        if (v183)
                                        {
                                            v184 = true;
                                        }
                                        else
                                        {
                                            v184 = false;
                                        }

                                        const bool v185 = (v184 == true);
                                        double v187;
                                        if (v185)
                                        {
                                            const double v186 = (1.0 - state.m_core.m_position);
                                            v187 = v186;
                                        }
                                        else
                                        {
                                            v187 = 0.0;
                                        }

                                        v188 = v187;
                                    }

                                    v189 = v188;
                                }

                                const float v190 = static_cast<float>(v189);
                                const double v191 = static_cast<double>(v190);
                                state.m_core.m_rawOutput = v191;
                            }
                            else
                            {
                                state.m_core.m_idlePhase = v77;
                            }

                        }
                        else
                        {
                            [[maybe_unused]] double loop_v192;
                            loop_v192 = v32;
                            for (std::size_t v193 = 0; v193 < 3; ++v193)
                            {
                                const bool v194 = (loop_v192 <= 0.0);
                                bool v195;
                                if (v194)
                                {
                                    v195 = true;
                                }
                                else
                                {
                                    v195 = false;
                                }

                                bool v198;
                                if (v195)
                                {
                                    const bool v196 = (0.0 <= loop_v192);
                                    bool v197;
                                    if (v196)
                                    {
                                        v197 = true;
                                    }
                                    else
                                    {
                                        v197 = false;
                                    }

                                    v198 = v197;
                                }
                                else
                                {
                                    v198 = false;
                                }

                                const bool v199 = (v198 == true);
                                bool v284;
                                double v285;
                                if (v199)
                                {
                                    v284 = true;
                                    v285 = 0.0;
                                }
                                else
                                {
                                    const size_t v200 = state.m_core.m_stage;
                                    const double v201 = state.m_core.m_position;
                                    const double v202 = state.m_core.m_startOutput;
                                    const bool v207 = (0.0 < loop_v192);
                                    bool v208;
                                    if (v207)
                                    {
                                        v208 = true;
                                    }
                                    else
                                    {
                                        v208 = false;
                                    }

                                    const double v209 = (input.m_input.m_holdLoops * v66);
                                    const bool v210 = (v200 == 2);
                                    bool v211;
                                    if (v210)
                                    {
                                        v211 = true;
                                    }
                                    else
                                    {
                                        v211 = false;
                                    }

                                    bool v214;
                                    if (v211)
                                    {
                                        const bool v212 = (v209 <= 0.0);
                                        bool v213;
                                        if (v212)
                                        {
                                            v213 = true;
                                        }
                                        else
                                        {
                                            v213 = false;
                                        }

                                        v214 = v213;
                                    }
                                    else
                                    {
                                        v214 = false;
                                    }

                                    const bool v215 = (v214 == true);
                                    bool v282;
                                    double v283;
                                    if (v215)
                                    {
                                        const bool v216 = (v208 == true);
                                        size_t v217;
                                        if (v216)
                                        {
                                            v217 = 3;
                                        }
                                        else
                                        {
                                            v217 = 1;
                                        }

                                        const bool v218 = (v208 == true);
                                        double v219;
                                        if (v218)
                                        {
                                            v219 = 0.0;
                                        }
                                        else
                                        {
                                            v219 = 1.0;
                                        }

                                        state.m_core.m_stage = v217;
                                        state.m_core.m_position = v219;
                                        v282 = false;
                                        v283 = loop_v192;
                                    }
                                    else
                                    {
                                        const bool v220 = (v200 == 1);
                                        bool v221;
                                        if (v220)
                                        {
                                            v221 = true;
                                        }
                                        else
                                        {
                                            v221 = false;
                                        }

                                        const bool v222 = (v221 == true);
                                        double v228;
                                        if (v222)
                                        {
                                            v228 = input.m_input.m_attackIncrement;
                                        }
                                        else
                                        {
                                            const bool v223 = (v200 == 2);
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
                                            double v227;
                                            if (v225)
                                            {
                                                const double v226 = (1.0 / v209);
                                                v227 = v226;
                                            }
                                            else
                                            {
                                                v227 = input.m_input.m_decayIncrement;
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
                                            const double v230 = (loop_v192 * v228);
                                            const double v231 = (v201 + v230);
                                            const bool v232 = !v208;
                                            bool v235;
                                            if (v232)
                                            {
                                                const bool v233 = (v200 == 1);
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
                                                const bool v237 = (v231 < v202);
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
                                                    state.m_core.m_position = v202;
                                                }
                                                else
                                                {
                                                    state.m_core.m_position = v231;
                                                }

                                                v278 = true;
                                                v279 = 0.0;
                                            }
                                            else
                                            {
                                                const bool v240 = (v208 == true);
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
                                                    state.m_core.m_position = v231;
                                                    v276 = true;
                                                    v277 = 0.0;
                                                }
                                                else
                                                {
                                                    const bool v247 = (v208 == true);
                                                    double v248;
                                                    if (v247)
                                                    {
                                                        v248 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        v248 = 0.0;
                                                    }

                                                    const double v249 = (v248 - v201);
                                                    const double v250 = (v249 / v228);
                                                    const double v251 = (loop_v192 - v250);
                                                    const bool v252 = (v208 == true);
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
                                                    if (v208)
                                                    {
                                                        const bool v258 = (v200 == 3);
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
                                                        state.m_core.m_stage = v262;
                                                        state.m_core.m_position = v263;
                                                        state.m_core.m_rawOutput = v264;
                                                        state.m_core.m_idlePhase = v257;
                                                        state.m_core.m_armed = v265;
                                                        v274 = true;
                                                        v275 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        const bool v266 = (v200 == 2);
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
                                                            const bool v269 = (v208 == true);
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

                                                        const bool v272 = (v208 == true);
                                                        double v273;
                                                        if (v272)
                                                        {
                                                            v273 = 0.0;
                                                        }
                                                        else
                                                        {
                                                            v273 = 1.0;
                                                        }

                                                        state.m_core.m_stage = v271;
                                                        state.m_core.m_position = v273;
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

                                loop_v192 = v285;
                                if (v284)
                                {
                                    break;
                                }
                            }

                            const bool v286 = (state.m_core.m_stage == 1);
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
                                v298 = state.m_core.m_position;
                            }
                            else
                            {
                                const bool v289 = (state.m_core.m_stage == 2);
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
                                    const bool v292 = (state.m_core.m_stage == 3);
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
                                        const double v295 = (1.0 - state.m_core.m_position);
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
                            state.m_core.m_rawOutput = v300;
                        }

                    }

                }
                else
                {
                    const size_t v301 = state.m_core.m_stage;
                    const double v305 = state.m_core.m_holdFactor;
                    const double v306 = state.m_core.m_idlePhase;
                    const bool v307 = state.m_core.m_armed;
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

                    bool v311;
                    if (v309)
                    {
                        const bool v310 = !v307;
                        v311 = v310;
                    }
                    else
                    {
                        v311 = false;
                    }

                    const bool v312 = (v311 == true);
                    if (v312)
                    {
                    }
                    else
                    {
                        const bool v313 = (v301 == 0);
                        bool v314;
                        if (v313)
                        {
                            v314 = true;
                        }
                        else
                        {
                            v314 = false;
                        }

                        const bool v315 = (v314 == true);
                        if (v315)
                        {
                            const double v316 = (v306 + input.m_input.m_deltaPhase);
                            const bool v317 = (v316 < 0.0);
                            if (v317)
                            {
                                const size_t v318 = 3;
                                const double v319 = 1.0;
                                const double v320 = 0.0;
                                const bool v321 = false;
                                state.m_core.m_stage = v318;
                                state.m_core.m_position = v319;
                                state.m_core.m_rawOutput = v320;
                                state.m_core.m_armed = v321;
                                [[maybe_unused]] double loop_v322;
                                loop_v322 = v316;
                                for (std::size_t v323 = 0; v323 < 3; ++v323)
                                {
                                    const bool v324 = (loop_v322 <= 0.0);
                                    bool v325;
                                    if (v324)
                                    {
                                        v325 = true;
                                    }
                                    else
                                    {
                                        v325 = false;
                                    }

                                    bool v328;
                                    if (v325)
                                    {
                                        const bool v326 = (0.0 <= loop_v322);
                                        bool v327;
                                        if (v326)
                                        {
                                            v327 = true;
                                        }
                                        else
                                        {
                                            v327 = false;
                                        }

                                        v328 = v327;
                                    }
                                    else
                                    {
                                        v328 = false;
                                    }

                                    const bool v329 = (v328 == true);
                                    bool v414;
                                    double v415;
                                    if (v329)
                                    {
                                        v414 = true;
                                        v415 = 0.0;
                                    }
                                    else
                                    {
                                        const size_t v330 = state.m_core.m_stage;
                                        const double v331 = state.m_core.m_position;
                                        const double v332 = state.m_core.m_startOutput;
                                        const bool v337 = (0.0 < loop_v322);
                                        bool v338;
                                        if (v337)
                                        {
                                            v338 = true;
                                        }
                                        else
                                        {
                                            v338 = false;
                                        }

                                        const double v339 = (input.m_input.m_holdLoops * v305);
                                        const bool v340 = (v330 == 2);
                                        bool v341;
                                        if (v340)
                                        {
                                            v341 = true;
                                        }
                                        else
                                        {
                                            v341 = false;
                                        }

                                        bool v344;
                                        if (v341)
                                        {
                                            const bool v342 = (v339 <= 0.0);
                                            bool v343;
                                            if (v342)
                                            {
                                                v343 = true;
                                            }
                                            else
                                            {
                                                v343 = false;
                                            }

                                            v344 = v343;
                                        }
                                        else
                                        {
                                            v344 = false;
                                        }

                                        const bool v345 = (v344 == true);
                                        bool v412;
                                        double v413;
                                        if (v345)
                                        {
                                            const bool v346 = (v338 == true);
                                            size_t v347;
                                            if (v346)
                                            {
                                                v347 = 3;
                                            }
                                            else
                                            {
                                                v347 = 1;
                                            }

                                            const bool v348 = (v338 == true);
                                            double v349;
                                            if (v348)
                                            {
                                                v349 = 0.0;
                                            }
                                            else
                                            {
                                                v349 = 1.0;
                                            }

                                            state.m_core.m_stage = v347;
                                            state.m_core.m_position = v349;
                                            v412 = false;
                                            v413 = loop_v322;
                                        }
                                        else
                                        {
                                            const bool v350 = (v330 == 1);
                                            bool v351;
                                            if (v350)
                                            {
                                                v351 = true;
                                            }
                                            else
                                            {
                                                v351 = false;
                                            }

                                            const bool v352 = (v351 == true);
                                            double v358;
                                            if (v352)
                                            {
                                                v358 = input.m_input.m_attackIncrement;
                                            }
                                            else
                                            {
                                                const bool v353 = (v330 == 2);
                                                bool v354;
                                                if (v353)
                                                {
                                                    v354 = true;
                                                }
                                                else
                                                {
                                                    v354 = false;
                                                }

                                                const bool v355 = (v354 == true);
                                                double v357;
                                                if (v355)
                                                {
                                                    const double v356 = (1.0 / v339);
                                                    v357 = v356;
                                                }
                                                else
                                                {
                                                    v357 = input.m_input.m_decayIncrement;
                                                }

                                                v358 = v357;
                                            }

                                            const bool v359 = (v358 <= 0.0);
                                            bool v410;
                                            double v411;
                                            if (v359)
                                            {
                                                v410 = true;
                                                v411 = 0.0;
                                            }
                                            else
                                            {
                                                const double v360 = (loop_v322 * v358);
                                                const double v361 = (v331 + v360);
                                                const bool v362 = !v338;
                                                bool v365;
                                                if (v362)
                                                {
                                                    const bool v363 = (v330 == 1);
                                                    bool v364;
                                                    if (v363)
                                                    {
                                                        v364 = true;
                                                    }
                                                    else
                                                    {
                                                        v364 = false;
                                                    }

                                                    v365 = v364;
                                                }
                                                else
                                                {
                                                    v365 = false;
                                                }

                                                const bool v366 = (v365 == true);
                                                bool v408;
                                                double v409;
                                                if (v366)
                                                {
                                                    const bool v367 = (v361 < v332);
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
                                                    if (v369)
                                                    {
                                                        state.m_core.m_position = v332;
                                                    }
                                                    else
                                                    {
                                                        state.m_core.m_position = v361;
                                                    }

                                                    v408 = true;
                                                    v409 = 0.0;
                                                }
                                                else
                                                {
                                                    const bool v370 = (v338 == true);
                                                    bool v375;
                                                    if (v370)
                                                    {
                                                        const bool v371 = (v361 < 1.0);
                                                        bool v372;
                                                        if (v371)
                                                        {
                                                            v372 = true;
                                                        }
                                                        else
                                                        {
                                                            v372 = false;
                                                        }

                                                        v375 = v372;
                                                    }
                                                    else
                                                    {
                                                        const bool v373 = (0.0 < v361);
                                                        bool v374;
                                                        if (v373)
                                                        {
                                                            v374 = true;
                                                        }
                                                        else
                                                        {
                                                            v374 = false;
                                                        }

                                                        v375 = v374;
                                                    }

                                                    const bool v376 = (v375 == true);
                                                    bool v406;
                                                    double v407;
                                                    if (v376)
                                                    {
                                                        state.m_core.m_position = v361;
                                                        v406 = true;
                                                        v407 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        const bool v377 = (v338 == true);
                                                        double v378;
                                                        if (v377)
                                                        {
                                                            v378 = 1.0;
                                                        }
                                                        else
                                                        {
                                                            v378 = 0.0;
                                                        }

                                                        const double v379 = (v378 - v331);
                                                        const double v380 = (v379 / v358);
                                                        const double v381 = (loop_v322 - v380);
                                                        const bool v382 = (v338 == true);
                                                        double v387;
                                                        if (v382)
                                                        {
                                                            const bool v383 = (v381 < 0.0);
                                                            double v384;
                                                            if (v383)
                                                            {
                                                                v384 = 0.0;
                                                            }
                                                            else
                                                            {
                                                                v384 = v381;
                                                            }

                                                            v387 = v384;
                                                        }
                                                        else
                                                        {
                                                            const bool v385 = (0.0 < v381);
                                                            double v386;
                                                            if (v385)
                                                            {
                                                                v386 = 0.0;
                                                            }
                                                            else
                                                            {
                                                                v386 = v381;
                                                            }

                                                            v387 = v386;
                                                        }

                                                        bool v390;
                                                        if (v338)
                                                        {
                                                            const bool v388 = (v330 == 3);
                                                            bool v389;
                                                            if (v388)
                                                            {
                                                                v389 = true;
                                                            }
                                                            else
                                                            {
                                                                v389 = false;
                                                            }

                                                            v390 = v389;
                                                        }
                                                        else
                                                        {
                                                            v390 = false;
                                                        }

                                                        const bool v391 = (v390 == true);
                                                        bool v404;
                                                        double v405;
                                                        if (v391)
                                                        {
                                                            const size_t v392 = 0;
                                                            const double v393 = 0.0;
                                                            const double v394 = 0.0;
                                                            const bool v395 = true;
                                                            state.m_core.m_stage = v392;
                                                            state.m_core.m_position = v393;
                                                            state.m_core.m_rawOutput = v394;
                                                            state.m_core.m_idlePhase = v387;
                                                            state.m_core.m_armed = v395;
                                                            v404 = true;
                                                            v405 = 0.0;
                                                        }
                                                        else
                                                        {
                                                            const bool v396 = (v330 == 2);
                                                            bool v397;
                                                            if (v396)
                                                            {
                                                                v397 = true;
                                                            }
                                                            else
                                                            {
                                                                v397 = false;
                                                            }

                                                            const bool v398 = (v397 == true);
                                                            size_t v401;
                                                            if (v398)
                                                            {
                                                                const bool v399 = (v338 == true);
                                                                size_t v400;
                                                                if (v399)
                                                                {
                                                                    v400 = 3;
                                                                }
                                                                else
                                                                {
                                                                    v400 = 1;
                                                                }

                                                                v401 = v400;
                                                            }
                                                            else
                                                            {
                                                                v401 = 2;
                                                            }

                                                            const bool v402 = (v338 == true);
                                                            double v403;
                                                            if (v402)
                                                            {
                                                                v403 = 0.0;
                                                            }
                                                            else
                                                            {
                                                                v403 = 1.0;
                                                            }

                                                            state.m_core.m_stage = v401;
                                                            state.m_core.m_position = v403;
                                                            v404 = false;
                                                            v405 = v387;
                                                        }

                                                        v406 = v404;
                                                        v407 = v405;
                                                    }

                                                    v408 = v406;
                                                    v409 = v407;
                                                }

                                                v410 = v408;
                                                v411 = v409;
                                            }

                                            v412 = v410;
                                            v413 = v411;
                                        }

                                        v414 = v412;
                                        v415 = v413;
                                    }

                                    loop_v322 = v415;
                                    if (v414)
                                    {
                                        break;
                                    }
                                }

                                const bool v416 = (state.m_core.m_stage == 1);
                                bool v417;
                                if (v416)
                                {
                                    v417 = true;
                                }
                                else
                                {
                                    v417 = false;
                                }

                                const bool v418 = (v417 == true);
                                double v428;
                                if (v418)
                                {
                                    v428 = state.m_core.m_position;
                                }
                                else
                                {
                                    const bool v419 = (state.m_core.m_stage == 2);
                                    bool v420;
                                    if (v419)
                                    {
                                        v420 = true;
                                    }
                                    else
                                    {
                                        v420 = false;
                                    }

                                    const bool v421 = (v420 == true);
                                    double v427;
                                    if (v421)
                                    {
                                        v427 = 1.0;
                                    }
                                    else
                                    {
                                        const bool v422 = (state.m_core.m_stage == 3);
                                        bool v423;
                                        if (v422)
                                        {
                                            v423 = true;
                                        }
                                        else
                                        {
                                            v423 = false;
                                        }

                                        const bool v424 = (v423 == true);
                                        double v426;
                                        if (v424)
                                        {
                                            const double v425 = (1.0 - state.m_core.m_position);
                                            v426 = v425;
                                        }
                                        else
                                        {
                                            v426 = 0.0;
                                        }

                                        v427 = v426;
                                    }

                                    v428 = v427;
                                }

                                const float v429 = static_cast<float>(v428);
                                const double v430 = static_cast<double>(v429);
                                state.m_core.m_rawOutput = v430;
                            }
                            else
                            {
                                state.m_core.m_idlePhase = v316;
                            }

                        }
                        else
                        {
                            [[maybe_unused]] double loop_v431;
                            loop_v431 = input.m_input.m_deltaPhase;
                            for (std::size_t v432 = 0; v432 < 3; ++v432)
                            {
                                const bool v433 = (loop_v431 <= 0.0);
                                bool v434;
                                if (v433)
                                {
                                    v434 = true;
                                }
                                else
                                {
                                    v434 = false;
                                }

                                bool v437;
                                if (v434)
                                {
                                    const bool v435 = (0.0 <= loop_v431);
                                    bool v436;
                                    if (v435)
                                    {
                                        v436 = true;
                                    }
                                    else
                                    {
                                        v436 = false;
                                    }

                                    v437 = v436;
                                }
                                else
                                {
                                    v437 = false;
                                }

                                const bool v438 = (v437 == true);
                                bool v523;
                                double v524;
                                if (v438)
                                {
                                    v523 = true;
                                    v524 = 0.0;
                                }
                                else
                                {
                                    const size_t v439 = state.m_core.m_stage;
                                    const double v440 = state.m_core.m_position;
                                    const double v441 = state.m_core.m_startOutput;
                                    const bool v446 = (0.0 < loop_v431);
                                    bool v447;
                                    if (v446)
                                    {
                                        v447 = true;
                                    }
                                    else
                                    {
                                        v447 = false;
                                    }

                                    const double v448 = (input.m_input.m_holdLoops * v305);
                                    const bool v449 = (v439 == 2);
                                    bool v450;
                                    if (v449)
                                    {
                                        v450 = true;
                                    }
                                    else
                                    {
                                        v450 = false;
                                    }

                                    bool v453;
                                    if (v450)
                                    {
                                        const bool v451 = (v448 <= 0.0);
                                        bool v452;
                                        if (v451)
                                        {
                                            v452 = true;
                                        }
                                        else
                                        {
                                            v452 = false;
                                        }

                                        v453 = v452;
                                    }
                                    else
                                    {
                                        v453 = false;
                                    }

                                    const bool v454 = (v453 == true);
                                    bool v521;
                                    double v522;
                                    if (v454)
                                    {
                                        const bool v455 = (v447 == true);
                                        size_t v456;
                                        if (v455)
                                        {
                                            v456 = 3;
                                        }
                                        else
                                        {
                                            v456 = 1;
                                        }

                                        const bool v457 = (v447 == true);
                                        double v458;
                                        if (v457)
                                        {
                                            v458 = 0.0;
                                        }
                                        else
                                        {
                                            v458 = 1.0;
                                        }

                                        state.m_core.m_stage = v456;
                                        state.m_core.m_position = v458;
                                        v521 = false;
                                        v522 = loop_v431;
                                    }
                                    else
                                    {
                                        const bool v459 = (v439 == 1);
                                        bool v460;
                                        if (v459)
                                        {
                                            v460 = true;
                                        }
                                        else
                                        {
                                            v460 = false;
                                        }

                                        const bool v461 = (v460 == true);
                                        double v467;
                                        if (v461)
                                        {
                                            v467 = input.m_input.m_attackIncrement;
                                        }
                                        else
                                        {
                                            const bool v462 = (v439 == 2);
                                            bool v463;
                                            if (v462)
                                            {
                                                v463 = true;
                                            }
                                            else
                                            {
                                                v463 = false;
                                            }

                                            const bool v464 = (v463 == true);
                                            double v466;
                                            if (v464)
                                            {
                                                const double v465 = (1.0 / v448);
                                                v466 = v465;
                                            }
                                            else
                                            {
                                                v466 = input.m_input.m_decayIncrement;
                                            }

                                            v467 = v466;
                                        }

                                        const bool v468 = (v467 <= 0.0);
                                        bool v519;
                                        double v520;
                                        if (v468)
                                        {
                                            v519 = true;
                                            v520 = 0.0;
                                        }
                                        else
                                        {
                                            const double v469 = (loop_v431 * v467);
                                            const double v470 = (v440 + v469);
                                            const bool v471 = !v447;
                                            bool v474;
                                            if (v471)
                                            {
                                                const bool v472 = (v439 == 1);
                                                bool v473;
                                                if (v472)
                                                {
                                                    v473 = true;
                                                }
                                                else
                                                {
                                                    v473 = false;
                                                }

                                                v474 = v473;
                                            }
                                            else
                                            {
                                                v474 = false;
                                            }

                                            const bool v475 = (v474 == true);
                                            bool v517;
                                            double v518;
                                            if (v475)
                                            {
                                                const bool v476 = (v470 < v441);
                                                bool v477;
                                                if (v476)
                                                {
                                                    v477 = true;
                                                }
                                                else
                                                {
                                                    v477 = false;
                                                }

                                                const bool v478 = (v477 == true);
                                                if (v478)
                                                {
                                                    state.m_core.m_position = v441;
                                                }
                                                else
                                                {
                                                    state.m_core.m_position = v470;
                                                }

                                                v517 = true;
                                                v518 = 0.0;
                                            }
                                            else
                                            {
                                                const bool v479 = (v447 == true);
                                                bool v484;
                                                if (v479)
                                                {
                                                    const bool v480 = (v470 < 1.0);
                                                    bool v481;
                                                    if (v480)
                                                    {
                                                        v481 = true;
                                                    }
                                                    else
                                                    {
                                                        v481 = false;
                                                    }

                                                    v484 = v481;
                                                }
                                                else
                                                {
                                                    const bool v482 = (0.0 < v470);
                                                    bool v483;
                                                    if (v482)
                                                    {
                                                        v483 = true;
                                                    }
                                                    else
                                                    {
                                                        v483 = false;
                                                    }

                                                    v484 = v483;
                                                }

                                                const bool v485 = (v484 == true);
                                                bool v515;
                                                double v516;
                                                if (v485)
                                                {
                                                    state.m_core.m_position = v470;
                                                    v515 = true;
                                                    v516 = 0.0;
                                                }
                                                else
                                                {
                                                    const bool v486 = (v447 == true);
                                                    double v487;
                                                    if (v486)
                                                    {
                                                        v487 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        v487 = 0.0;
                                                    }

                                                    const double v488 = (v487 - v440);
                                                    const double v489 = (v488 / v467);
                                                    const double v490 = (loop_v431 - v489);
                                                    const bool v491 = (v447 == true);
                                                    double v496;
                                                    if (v491)
                                                    {
                                                        const bool v492 = (v490 < 0.0);
                                                        double v493;
                                                        if (v492)
                                                        {
                                                            v493 = 0.0;
                                                        }
                                                        else
                                                        {
                                                            v493 = v490;
                                                        }

                                                        v496 = v493;
                                                    }
                                                    else
                                                    {
                                                        const bool v494 = (0.0 < v490);
                                                        double v495;
                                                        if (v494)
                                                        {
                                                            v495 = 0.0;
                                                        }
                                                        else
                                                        {
                                                            v495 = v490;
                                                        }

                                                        v496 = v495;
                                                    }

                                                    bool v499;
                                                    if (v447)
                                                    {
                                                        const bool v497 = (v439 == 3);
                                                        bool v498;
                                                        if (v497)
                                                        {
                                                            v498 = true;
                                                        }
                                                        else
                                                        {
                                                            v498 = false;
                                                        }

                                                        v499 = v498;
                                                    }
                                                    else
                                                    {
                                                        v499 = false;
                                                    }

                                                    const bool v500 = (v499 == true);
                                                    bool v513;
                                                    double v514;
                                                    if (v500)
                                                    {
                                                        const size_t v501 = 0;
                                                        const double v502 = 0.0;
                                                        const double v503 = 0.0;
                                                        const bool v504 = true;
                                                        state.m_core.m_stage = v501;
                                                        state.m_core.m_position = v502;
                                                        state.m_core.m_rawOutput = v503;
                                                        state.m_core.m_idlePhase = v496;
                                                        state.m_core.m_armed = v504;
                                                        v513 = true;
                                                        v514 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        const bool v505 = (v439 == 2);
                                                        bool v506;
                                                        if (v505)
                                                        {
                                                            v506 = true;
                                                        }
                                                        else
                                                        {
                                                            v506 = false;
                                                        }

                                                        const bool v507 = (v506 == true);
                                                        size_t v510;
                                                        if (v507)
                                                        {
                                                            const bool v508 = (v447 == true);
                                                            size_t v509;
                                                            if (v508)
                                                            {
                                                                v509 = 3;
                                                            }
                                                            else
                                                            {
                                                                v509 = 1;
                                                            }

                                                            v510 = v509;
                                                        }
                                                        else
                                                        {
                                                            v510 = 2;
                                                        }

                                                        const bool v511 = (v447 == true);
                                                        double v512;
                                                        if (v511)
                                                        {
                                                            v512 = 0.0;
                                                        }
                                                        else
                                                        {
                                                            v512 = 1.0;
                                                        }

                                                        state.m_core.m_stage = v510;
                                                        state.m_core.m_position = v512;
                                                        v513 = false;
                                                        v514 = v496;
                                                    }

                                                    v515 = v513;
                                                    v516 = v514;
                                                }

                                                v517 = v515;
                                                v518 = v516;
                                            }

                                            v519 = v517;
                                            v520 = v518;
                                        }

                                        v521 = v519;
                                        v522 = v520;
                                    }

                                    v523 = v521;
                                    v524 = v522;
                                }

                                loop_v431 = v524;
                                if (v523)
                                {
                                    break;
                                }
                            }

                            const bool v525 = (state.m_core.m_stage == 1);
                            bool v526;
                            if (v525)
                            {
                                v526 = true;
                            }
                            else
                            {
                                v526 = false;
                            }

                            const bool v527 = (v526 == true);
                            double v537;
                            if (v527)
                            {
                                v537 = state.m_core.m_position;
                            }
                            else
                            {
                                const bool v528 = (state.m_core.m_stage == 2);
                                bool v529;
                                if (v528)
                                {
                                    v529 = true;
                                }
                                else
                                {
                                    v529 = false;
                                }

                                const bool v530 = (v529 == true);
                                double v536;
                                if (v530)
                                {
                                    v536 = 1.0;
                                }
                                else
                                {
                                    const bool v531 = (state.m_core.m_stage == 3);
                                    bool v532;
                                    if (v531)
                                    {
                                        v532 = true;
                                    }
                                    else
                                    {
                                        v532 = false;
                                    }

                                    const bool v533 = (v532 == true);
                                    double v535;
                                    if (v533)
                                    {
                                        const double v534 = (1.0 - state.m_core.m_position);
                                        v535 = v534;
                                    }
                                    else
                                    {
                                        v535 = 0.0;
                                    }

                                    v536 = v535;
                                }

                                v537 = v536;
                            }

                            const float v538 = static_cast<float>(v537);
                            const double v539 = static_cast<double>(v538);
                            state.m_core.m_rawOutput = v539;
                        }

                    }

                    const size_t v540 = state.m_core.m_stage;
                    const bool v552 = (v540 == v0);
                    bool v553;
                    if (v552)
                    {
                        v553 = true;
                    }
                    else
                    {
                        v553 = false;
                    }

                    const bool v554 = !v553;
                    const bool v555 = (v554 == true);
                    if (v555)
                    {
                        const bool v556 = false;
                        const bool v557 = bool{};
                        const bool v558 = bool{};
                        const double v559 = double{};
                        const double v560 = double{};
                        state.m_recovery.m_present = v556;
                        state.m_recovery.m_value.m_toIdle = v557;
                        state.m_recovery.m_value.m_armed = v558;
                        state.m_recovery.m_value.m_anchor = v559;
                        state.m_recovery.m_value.m_startOutput = v560;
                    }
                    else
                    {
                    }

                }

            }
            else
            {
                const size_t v561 = state.m_core.m_stage;
                const double v565 = state.m_core.m_holdFactor;
                const double v566 = state.m_core.m_idlePhase;
                const bool v567 = state.m_core.m_armed;
                const bool v568 = (v561 == 0);
                bool v569;
                if (v568)
                {
                    v569 = true;
                }
                else
                {
                    v569 = false;
                }

                bool v571;
                if (v569)
                {
                    const bool v570 = !v567;
                    v571 = v570;
                }
                else
                {
                    v571 = false;
                }

                const bool v572 = (v571 == true);
                if (v572)
                {
                }
                else
                {
                    const bool v573 = (v561 == 0);
                    bool v574;
                    if (v573)
                    {
                        v574 = true;
                    }
                    else
                    {
                        v574 = false;
                    }

                    const bool v575 = (v574 == true);
                    if (v575)
                    {
                        const double v576 = (v566 + input.m_input.m_deltaPhase);
                        const bool v577 = (v576 < 0.0);
                        if (v577)
                        {
                            const size_t v578 = 3;
                            const double v579 = 1.0;
                            const double v580 = 0.0;
                            const bool v581 = false;
                            state.m_core.m_stage = v578;
                            state.m_core.m_position = v579;
                            state.m_core.m_rawOutput = v580;
                            state.m_core.m_armed = v581;
                            [[maybe_unused]] double loop_v582;
                            loop_v582 = v576;
                            for (std::size_t v583 = 0; v583 < 3; ++v583)
                            {
                                const bool v584 = (loop_v582 <= 0.0);
                                bool v585;
                                if (v584)
                                {
                                    v585 = true;
                                }
                                else
                                {
                                    v585 = false;
                                }

                                bool v588;
                                if (v585)
                                {
                                    const bool v586 = (0.0 <= loop_v582);
                                    bool v587;
                                    if (v586)
                                    {
                                        v587 = true;
                                    }
                                    else
                                    {
                                        v587 = false;
                                    }

                                    v588 = v587;
                                }
                                else
                                {
                                    v588 = false;
                                }

                                const bool v589 = (v588 == true);
                                bool v674;
                                double v675;
                                if (v589)
                                {
                                    v674 = true;
                                    v675 = 0.0;
                                }
                                else
                                {
                                    const size_t v590 = state.m_core.m_stage;
                                    const double v591 = state.m_core.m_position;
                                    const double v592 = state.m_core.m_startOutput;
                                    const bool v597 = (0.0 < loop_v582);
                                    bool v598;
                                    if (v597)
                                    {
                                        v598 = true;
                                    }
                                    else
                                    {
                                        v598 = false;
                                    }

                                    const double v599 = (input.m_input.m_holdLoops * v565);
                                    const bool v600 = (v590 == 2);
                                    bool v601;
                                    if (v600)
                                    {
                                        v601 = true;
                                    }
                                    else
                                    {
                                        v601 = false;
                                    }

                                    bool v604;
                                    if (v601)
                                    {
                                        const bool v602 = (v599 <= 0.0);
                                        bool v603;
                                        if (v602)
                                        {
                                            v603 = true;
                                        }
                                        else
                                        {
                                            v603 = false;
                                        }

                                        v604 = v603;
                                    }
                                    else
                                    {
                                        v604 = false;
                                    }

                                    const bool v605 = (v604 == true);
                                    bool v672;
                                    double v673;
                                    if (v605)
                                    {
                                        const bool v606 = (v598 == true);
                                        size_t v607;
                                        if (v606)
                                        {
                                            v607 = 3;
                                        }
                                        else
                                        {
                                            v607 = 1;
                                        }

                                        const bool v608 = (v598 == true);
                                        double v609;
                                        if (v608)
                                        {
                                            v609 = 0.0;
                                        }
                                        else
                                        {
                                            v609 = 1.0;
                                        }

                                        state.m_core.m_stage = v607;
                                        state.m_core.m_position = v609;
                                        v672 = false;
                                        v673 = loop_v582;
                                    }
                                    else
                                    {
                                        const bool v610 = (v590 == 1);
                                        bool v611;
                                        if (v610)
                                        {
                                            v611 = true;
                                        }
                                        else
                                        {
                                            v611 = false;
                                        }

                                        const bool v612 = (v611 == true);
                                        double v618;
                                        if (v612)
                                        {
                                            v618 = input.m_input.m_attackIncrement;
                                        }
                                        else
                                        {
                                            const bool v613 = (v590 == 2);
                                            bool v614;
                                            if (v613)
                                            {
                                                v614 = true;
                                            }
                                            else
                                            {
                                                v614 = false;
                                            }

                                            const bool v615 = (v614 == true);
                                            double v617;
                                            if (v615)
                                            {
                                                const double v616 = (1.0 / v599);
                                                v617 = v616;
                                            }
                                            else
                                            {
                                                v617 = input.m_input.m_decayIncrement;
                                            }

                                            v618 = v617;
                                        }

                                        const bool v619 = (v618 <= 0.0);
                                        bool v670;
                                        double v671;
                                        if (v619)
                                        {
                                            v670 = true;
                                            v671 = 0.0;
                                        }
                                        else
                                        {
                                            const double v620 = (loop_v582 * v618);
                                            const double v621 = (v591 + v620);
                                            const bool v622 = !v598;
                                            bool v625;
                                            if (v622)
                                            {
                                                const bool v623 = (v590 == 1);
                                                bool v624;
                                                if (v623)
                                                {
                                                    v624 = true;
                                                }
                                                else
                                                {
                                                    v624 = false;
                                                }

                                                v625 = v624;
                                            }
                                            else
                                            {
                                                v625 = false;
                                            }

                                            const bool v626 = (v625 == true);
                                            bool v668;
                                            double v669;
                                            if (v626)
                                            {
                                                const bool v627 = (v621 < v592);
                                                bool v628;
                                                if (v627)
                                                {
                                                    v628 = true;
                                                }
                                                else
                                                {
                                                    v628 = false;
                                                }

                                                const bool v629 = (v628 == true);
                                                if (v629)
                                                {
                                                    state.m_core.m_position = v592;
                                                }
                                                else
                                                {
                                                    state.m_core.m_position = v621;
                                                }

                                                v668 = true;
                                                v669 = 0.0;
                                            }
                                            else
                                            {
                                                const bool v630 = (v598 == true);
                                                bool v635;
                                                if (v630)
                                                {
                                                    const bool v631 = (v621 < 1.0);
                                                    bool v632;
                                                    if (v631)
                                                    {
                                                        v632 = true;
                                                    }
                                                    else
                                                    {
                                                        v632 = false;
                                                    }

                                                    v635 = v632;
                                                }
                                                else
                                                {
                                                    const bool v633 = (0.0 < v621);
                                                    bool v634;
                                                    if (v633)
                                                    {
                                                        v634 = true;
                                                    }
                                                    else
                                                    {
                                                        v634 = false;
                                                    }

                                                    v635 = v634;
                                                }

                                                const bool v636 = (v635 == true);
                                                bool v666;
                                                double v667;
                                                if (v636)
                                                {
                                                    state.m_core.m_position = v621;
                                                    v666 = true;
                                                    v667 = 0.0;
                                                }
                                                else
                                                {
                                                    const bool v637 = (v598 == true);
                                                    double v638;
                                                    if (v637)
                                                    {
                                                        v638 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        v638 = 0.0;
                                                    }

                                                    const double v639 = (v638 - v591);
                                                    const double v640 = (v639 / v618);
                                                    const double v641 = (loop_v582 - v640);
                                                    const bool v642 = (v598 == true);
                                                    double v647;
                                                    if (v642)
                                                    {
                                                        const bool v643 = (v641 < 0.0);
                                                        double v644;
                                                        if (v643)
                                                        {
                                                            v644 = 0.0;
                                                        }
                                                        else
                                                        {
                                                            v644 = v641;
                                                        }

                                                        v647 = v644;
                                                    }
                                                    else
                                                    {
                                                        const bool v645 = (0.0 < v641);
                                                        double v646;
                                                        if (v645)
                                                        {
                                                            v646 = 0.0;
                                                        }
                                                        else
                                                        {
                                                            v646 = v641;
                                                        }

                                                        v647 = v646;
                                                    }

                                                    bool v650;
                                                    if (v598)
                                                    {
                                                        const bool v648 = (v590 == 3);
                                                        bool v649;
                                                        if (v648)
                                                        {
                                                            v649 = true;
                                                        }
                                                        else
                                                        {
                                                            v649 = false;
                                                        }

                                                        v650 = v649;
                                                    }
                                                    else
                                                    {
                                                        v650 = false;
                                                    }

                                                    const bool v651 = (v650 == true);
                                                    bool v664;
                                                    double v665;
                                                    if (v651)
                                                    {
                                                        const size_t v652 = 0;
                                                        const double v653 = 0.0;
                                                        const double v654 = 0.0;
                                                        const bool v655 = true;
                                                        state.m_core.m_stage = v652;
                                                        state.m_core.m_position = v653;
                                                        state.m_core.m_rawOutput = v654;
                                                        state.m_core.m_idlePhase = v647;
                                                        state.m_core.m_armed = v655;
                                                        v664 = true;
                                                        v665 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        const bool v656 = (v590 == 2);
                                                        bool v657;
                                                        if (v656)
                                                        {
                                                            v657 = true;
                                                        }
                                                        else
                                                        {
                                                            v657 = false;
                                                        }

                                                        const bool v658 = (v657 == true);
                                                        size_t v661;
                                                        if (v658)
                                                        {
                                                            const bool v659 = (v598 == true);
                                                            size_t v660;
                                                            if (v659)
                                                            {
                                                                v660 = 3;
                                                            }
                                                            else
                                                            {
                                                                v660 = 1;
                                                            }

                                                            v661 = v660;
                                                        }
                                                        else
                                                        {
                                                            v661 = 2;
                                                        }

                                                        const bool v662 = (v598 == true);
                                                        double v663;
                                                        if (v662)
                                                        {
                                                            v663 = 0.0;
                                                        }
                                                        else
                                                        {
                                                            v663 = 1.0;
                                                        }

                                                        state.m_core.m_stage = v661;
                                                        state.m_core.m_position = v663;
                                                        v664 = false;
                                                        v665 = v647;
                                                    }

                                                    v666 = v664;
                                                    v667 = v665;
                                                }

                                                v668 = v666;
                                                v669 = v667;
                                            }

                                            v670 = v668;
                                            v671 = v669;
                                        }

                                        v672 = v670;
                                        v673 = v671;
                                    }

                                    v674 = v672;
                                    v675 = v673;
                                }

                                loop_v582 = v675;
                                if (v674)
                                {
                                    break;
                                }
                            }

                            const bool v676 = (state.m_core.m_stage == 1);
                            bool v677;
                            if (v676)
                            {
                                v677 = true;
                            }
                            else
                            {
                                v677 = false;
                            }

                            const bool v678 = (v677 == true);
                            double v688;
                            if (v678)
                            {
                                v688 = state.m_core.m_position;
                            }
                            else
                            {
                                const bool v679 = (state.m_core.m_stage == 2);
                                bool v680;
                                if (v679)
                                {
                                    v680 = true;
                                }
                                else
                                {
                                    v680 = false;
                                }

                                const bool v681 = (v680 == true);
                                double v687;
                                if (v681)
                                {
                                    v687 = 1.0;
                                }
                                else
                                {
                                    const bool v682 = (state.m_core.m_stage == 3);
                                    bool v683;
                                    if (v682)
                                    {
                                        v683 = true;
                                    }
                                    else
                                    {
                                        v683 = false;
                                    }

                                    const bool v684 = (v683 == true);
                                    double v686;
                                    if (v684)
                                    {
                                        const double v685 = (1.0 - state.m_core.m_position);
                                        v686 = v685;
                                    }
                                    else
                                    {
                                        v686 = 0.0;
                                    }

                                    v687 = v686;
                                }

                                v688 = v687;
                            }

                            const float v689 = static_cast<float>(v688);
                            const double v690 = static_cast<double>(v689);
                            state.m_core.m_rawOutput = v690;
                        }
                        else
                        {
                            state.m_core.m_idlePhase = v576;
                        }

                    }
                    else
                    {
                        [[maybe_unused]] double loop_v691;
                        loop_v691 = input.m_input.m_deltaPhase;
                        for (std::size_t v692 = 0; v692 < 3; ++v692)
                        {
                            const bool v693 = (loop_v691 <= 0.0);
                            bool v694;
                            if (v693)
                            {
                                v694 = true;
                            }
                            else
                            {
                                v694 = false;
                            }

                            bool v697;
                            if (v694)
                            {
                                const bool v695 = (0.0 <= loop_v691);
                                bool v696;
                                if (v695)
                                {
                                    v696 = true;
                                }
                                else
                                {
                                    v696 = false;
                                }

                                v697 = v696;
                            }
                            else
                            {
                                v697 = false;
                            }

                            const bool v698 = (v697 == true);
                            bool v783;
                            double v784;
                            if (v698)
                            {
                                v783 = true;
                                v784 = 0.0;
                            }
                            else
                            {
                                const size_t v699 = state.m_core.m_stage;
                                const double v700 = state.m_core.m_position;
                                const double v701 = state.m_core.m_startOutput;
                                const bool v706 = (0.0 < loop_v691);
                                bool v707;
                                if (v706)
                                {
                                    v707 = true;
                                }
                                else
                                {
                                    v707 = false;
                                }

                                const double v708 = (input.m_input.m_holdLoops * v565);
                                const bool v709 = (v699 == 2);
                                bool v710;
                                if (v709)
                                {
                                    v710 = true;
                                }
                                else
                                {
                                    v710 = false;
                                }

                                bool v713;
                                if (v710)
                                {
                                    const bool v711 = (v708 <= 0.0);
                                    bool v712;
                                    if (v711)
                                    {
                                        v712 = true;
                                    }
                                    else
                                    {
                                        v712 = false;
                                    }

                                    v713 = v712;
                                }
                                else
                                {
                                    v713 = false;
                                }

                                const bool v714 = (v713 == true);
                                bool v781;
                                double v782;
                                if (v714)
                                {
                                    const bool v715 = (v707 == true);
                                    size_t v716;
                                    if (v715)
                                    {
                                        v716 = 3;
                                    }
                                    else
                                    {
                                        v716 = 1;
                                    }

                                    const bool v717 = (v707 == true);
                                    double v718;
                                    if (v717)
                                    {
                                        v718 = 0.0;
                                    }
                                    else
                                    {
                                        v718 = 1.0;
                                    }

                                    state.m_core.m_stage = v716;
                                    state.m_core.m_position = v718;
                                    v781 = false;
                                    v782 = loop_v691;
                                }
                                else
                                {
                                    const bool v719 = (v699 == 1);
                                    bool v720;
                                    if (v719)
                                    {
                                        v720 = true;
                                    }
                                    else
                                    {
                                        v720 = false;
                                    }

                                    const bool v721 = (v720 == true);
                                    double v727;
                                    if (v721)
                                    {
                                        v727 = input.m_input.m_attackIncrement;
                                    }
                                    else
                                    {
                                        const bool v722 = (v699 == 2);
                                        bool v723;
                                        if (v722)
                                        {
                                            v723 = true;
                                        }
                                        else
                                        {
                                            v723 = false;
                                        }

                                        const bool v724 = (v723 == true);
                                        double v726;
                                        if (v724)
                                        {
                                            const double v725 = (1.0 / v708);
                                            v726 = v725;
                                        }
                                        else
                                        {
                                            v726 = input.m_input.m_decayIncrement;
                                        }

                                        v727 = v726;
                                    }

                                    const bool v728 = (v727 <= 0.0);
                                    bool v779;
                                    double v780;
                                    if (v728)
                                    {
                                        v779 = true;
                                        v780 = 0.0;
                                    }
                                    else
                                    {
                                        const double v729 = (loop_v691 * v727);
                                        const double v730 = (v700 + v729);
                                        const bool v731 = !v707;
                                        bool v734;
                                        if (v731)
                                        {
                                            const bool v732 = (v699 == 1);
                                            bool v733;
                                            if (v732)
                                            {
                                                v733 = true;
                                            }
                                            else
                                            {
                                                v733 = false;
                                            }

                                            v734 = v733;
                                        }
                                        else
                                        {
                                            v734 = false;
                                        }

                                        const bool v735 = (v734 == true);
                                        bool v777;
                                        double v778;
                                        if (v735)
                                        {
                                            const bool v736 = (v730 < v701);
                                            bool v737;
                                            if (v736)
                                            {
                                                v737 = true;
                                            }
                                            else
                                            {
                                                v737 = false;
                                            }

                                            const bool v738 = (v737 == true);
                                            if (v738)
                                            {
                                                state.m_core.m_position = v701;
                                            }
                                            else
                                            {
                                                state.m_core.m_position = v730;
                                            }

                                            v777 = true;
                                            v778 = 0.0;
                                        }
                                        else
                                        {
                                            const bool v739 = (v707 == true);
                                            bool v744;
                                            if (v739)
                                            {
                                                const bool v740 = (v730 < 1.0);
                                                bool v741;
                                                if (v740)
                                                {
                                                    v741 = true;
                                                }
                                                else
                                                {
                                                    v741 = false;
                                                }

                                                v744 = v741;
                                            }
                                            else
                                            {
                                                const bool v742 = (0.0 < v730);
                                                bool v743;
                                                if (v742)
                                                {
                                                    v743 = true;
                                                }
                                                else
                                                {
                                                    v743 = false;
                                                }

                                                v744 = v743;
                                            }

                                            const bool v745 = (v744 == true);
                                            bool v775;
                                            double v776;
                                            if (v745)
                                            {
                                                state.m_core.m_position = v730;
                                                v775 = true;
                                                v776 = 0.0;
                                            }
                                            else
                                            {
                                                const bool v746 = (v707 == true);
                                                double v747;
                                                if (v746)
                                                {
                                                    v747 = 1.0;
                                                }
                                                else
                                                {
                                                    v747 = 0.0;
                                                }

                                                const double v748 = (v747 - v700);
                                                const double v749 = (v748 / v727);
                                                const double v750 = (loop_v691 - v749);
                                                const bool v751 = (v707 == true);
                                                double v756;
                                                if (v751)
                                                {
                                                    const bool v752 = (v750 < 0.0);
                                                    double v753;
                                                    if (v752)
                                                    {
                                                        v753 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        v753 = v750;
                                                    }

                                                    v756 = v753;
                                                }
                                                else
                                                {
                                                    const bool v754 = (0.0 < v750);
                                                    double v755;
                                                    if (v754)
                                                    {
                                                        v755 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        v755 = v750;
                                                    }

                                                    v756 = v755;
                                                }

                                                bool v759;
                                                if (v707)
                                                {
                                                    const bool v757 = (v699 == 3);
                                                    bool v758;
                                                    if (v757)
                                                    {
                                                        v758 = true;
                                                    }
                                                    else
                                                    {
                                                        v758 = false;
                                                    }

                                                    v759 = v758;
                                                }
                                                else
                                                {
                                                    v759 = false;
                                                }

                                                const bool v760 = (v759 == true);
                                                bool v773;
                                                double v774;
                                                if (v760)
                                                {
                                                    const size_t v761 = 0;
                                                    const double v762 = 0.0;
                                                    const double v763 = 0.0;
                                                    const bool v764 = true;
                                                    state.m_core.m_stage = v761;
                                                    state.m_core.m_position = v762;
                                                    state.m_core.m_rawOutput = v763;
                                                    state.m_core.m_idlePhase = v756;
                                                    state.m_core.m_armed = v764;
                                                    v773 = true;
                                                    v774 = 0.0;
                                                }
                                                else
                                                {
                                                    const bool v765 = (v699 == 2);
                                                    bool v766;
                                                    if (v765)
                                                    {
                                                        v766 = true;
                                                    }
                                                    else
                                                    {
                                                        v766 = false;
                                                    }

                                                    const bool v767 = (v766 == true);
                                                    size_t v770;
                                                    if (v767)
                                                    {
                                                        const bool v768 = (v707 == true);
                                                        size_t v769;
                                                        if (v768)
                                                        {
                                                            v769 = 3;
                                                        }
                                                        else
                                                        {
                                                            v769 = 1;
                                                        }

                                                        v770 = v769;
                                                    }
                                                    else
                                                    {
                                                        v770 = 2;
                                                    }

                                                    const bool v771 = (v707 == true);
                                                    double v772;
                                                    if (v771)
                                                    {
                                                        v772 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        v772 = 1.0;
                                                    }

                                                    state.m_core.m_stage = v770;
                                                    state.m_core.m_position = v772;
                                                    v773 = false;
                                                    v774 = v756;
                                                }

                                                v775 = v773;
                                                v776 = v774;
                                            }

                                            v777 = v775;
                                            v778 = v776;
                                        }

                                        v779 = v777;
                                        v780 = v778;
                                    }

                                    v781 = v779;
                                    v782 = v780;
                                }

                                v783 = v781;
                                v784 = v782;
                            }

                            loop_v691 = v784;
                            if (v783)
                            {
                                break;
                            }
                        }

                        const bool v785 = (state.m_core.m_stage == 1);
                        bool v786;
                        if (v785)
                        {
                            v786 = true;
                        }
                        else
                        {
                            v786 = false;
                        }

                        const bool v787 = (v786 == true);
                        double v797;
                        if (v787)
                        {
                            v797 = state.m_core.m_position;
                        }
                        else
                        {
                            const bool v788 = (state.m_core.m_stage == 2);
                            bool v789;
                            if (v788)
                            {
                                v789 = true;
                            }
                            else
                            {
                                v789 = false;
                            }

                            const bool v790 = (v789 == true);
                            double v796;
                            if (v790)
                            {
                                v796 = 1.0;
                            }
                            else
                            {
                                const bool v791 = (state.m_core.m_stage == 3);
                                bool v792;
                                if (v791)
                                {
                                    v792 = true;
                                }
                                else
                                {
                                    v792 = false;
                                }

                                const bool v793 = (v792 == true);
                                double v795;
                                if (v793)
                                {
                                    const double v794 = (1.0 - state.m_core.m_position);
                                    v795 = v794;
                                }
                                else
                                {
                                    v795 = 0.0;
                                }

                                v796 = v795;
                            }

                            v797 = v796;
                        }

                        const float v798 = static_cast<float>(v797);
                        const double v799 = static_cast<double>(v798);
                        state.m_core.m_rawOutput = v799;
                    }

                }

            }

        }

    }

};
